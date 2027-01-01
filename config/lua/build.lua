-- lua/build.lua - building the compiler: LLVM discovery, build, set-llvm, extension.

local base = require("base")

local quote, quote_all, capture, succeeds = base.quote, base.quote_all, base.capture, base.succeeds
local read_file, write_file = base.read_file, base.write_file
local lines, command_lines, words, append = base.lines, base.command_lines, base.words, base.append
local trim, starts_with = base.trim, base.starts_with
local green, die = base.green, base.die
local REPO, SRC_DIR, BIN_DIR, BIN, REWRITE = base.REPO, base.SRC_DIR, base.BIN_DIR, base.BIN, base.REWRITE

-- production compiler: parse holds lexer/tokenizer/AST, ucg holds UCG and LLVM
local C_FILES = {
    "utils.c", "parse.c", "package.c", "analyze.c",
    "assert.c", "ucg.c",
    "platform.c", "main.c",
}
local C_SOURCES = table.concat(C_FILES, " ")

local ENABLE_SANITIZER = false -- set true to hunt compiler bugs

-- ---------------------------------------------------------------------------
-- LLVM: find the versions on this machine
-- ---------------------------------------------------------------------------

local function version_less(a, b)
    local x, y = {}, {}
    for n in a:gmatch("%d+") do x[#x + 1] = tonumber(n) end
    for n in b:gmatch("%d+") do y[#y + 1] = tonumber(n) end
    for i = 1, math.max(#x, #y) do
        local p, q = x[i] or 0, y[i] or 0
        if p ~= q then return p < q end
    end
    return false
end

-- every llvm-config in sight as {version, config}, oldest first, one per version
local function llvm_list()
    local names = { "llvm-config" }
    for v = 3, 40 do names[#names + 1] = "llvm-config-" .. v end
    local command = "for c in " .. table.concat(names, " ") .. "; do command -v $c; done; " ..
        "ls /usr/lib/llvm-*/bin/llvm-config /usr/local/opt/llvm*/bin/llvm-config " ..
        '/opt/homebrew/opt/llvm*/bin/llvm-config "$HOME"/.local/opt/llvm*/bin/llvm-config ' ..
        '/opt/local/bin/llvm-config-mp-* /opt/local/libexec/llvm*/bin/llvm-config ' ..
        '"/c/Program Files/LLVM/bin/llvm-config.exe" /mingw64/bin/llvm-config.exe /ucrt64/bin/llvm-config.exe ' ..
        '/clang64/bin/llvm-config.exe /clangarm64/bin/llvm-config.exe 2>/dev/null; true'

    local found, seen = {}, {}
    for _, config in ipairs(command_lines(command)) do
        local version = trim((capture(quote(config) .. " --version 2>/dev/null")))
        if version ~= "" and not seen[version] then
            seen[version] = true
            found[#found + 1] = { version = version, config = config }
        end
    end
    table.sort(found, function(a, b) return version_less(a.version, b.version) end)
    return found
end

-- the llvm-config of the newest LLVM matching want: exact (15.0.6) or a prefix
-- ending at a dot (15, 15.0); no want: the newest
local function llvm_find(want)
    local pick
    for _, llvm in ipairs(llvm_list()) do
        if want == "" or llvm.version == want or starts_with(llvm.version, want .. ".") then
            pick = llvm.config
        end
    end
    return pick
end

-- LLVM_CONFIG from the environment wins, then LLVM_VERSION (see set-llvm), then the newest
local function pick_llvm_config()
    local from_env = os.getenv("LLVM_CONFIG")
    if from_env and from_env ~= "" then
        if not succeeds("command -v " .. quote(from_env)) then die("build: " .. from_env .. " not found") end
        return from_env
    end
    local want = os.getenv("LLVM_VERSION") or ""
    local config = llvm_find(want)
    if not config and want ~= "" then
        die("build: LLVM " .. want .. " (LLVM_VERSION) not found, run set-llvm to list them")
    elseif not config then
        die("build: no llvm-config found, run as: LLVM_CONFIG=/path/to/llvm-config lua main.lua build")
    end
    return config
end

-- ---------------------------------------------------------------------------
-- build
-- ---------------------------------------------------------------------------

-- the flags that link LLVM; also returns a temporary folder of library links
-- (or nil) that the caller removes once the compile is done
local function link_flags(llvm)
    local libs = words(llvm("--ldflags"))
    -- Link the LLVM archives. A release binary must run without the builder's libLLVM.
    append(libs, words(llvm("--link-static --libs core native bitwriter passes ipo")))

    -- Static LLVM needs the C++ runtime.
    if base.OS == "macos" then
        libs[#libs + 1] = "-lc++"
    elseif base.OS == "linux" then
        libs[#libs + 1] = "-lstdc++"
    else
        libs[#libs + 1] = "-static"
    end

    -- LLVM's system libraries; one that can't be linked by name (no libX.so,
    -- only libX.so.N) gets a link to the installed runtime in a temporary folder
    local shim
    for _, lib in ipairs(words(llvm("--link-static --system-libs"))) do
        libs[#libs + 1] = lib
        local name = lib:match("^%-l(.+)")
        local links = name and succeeds("echo 'int main(void) { return 0; }' | clang -x c - " ..
            quote(lib) .. " -o /dev/null")
        if name and not links and base.OS == "linux" then
            for _, entry in ipairs(lines((capture("ldconfig -p 2>/dev/null")))) do
                local file, runtime = entry:match("^%s*(%S+)%s.*=>%s*(%S+)$")
                if file and starts_with(file, "lib" .. name .. ".so.") then
                    if not shim then
                        shim = trim((capture("mktemp -d")))
                        table.insert(libs, 1, "-L" .. shim)
                    end
                    base.run("ln -sf " .. quote(runtime) .. " " .. quote(shim .. "/lib" .. name .. ".so"))
                    break
                end
            end
        end
    end

    libs[#libs + 1] = "-lm" -- log2, sin, cos, ...
    return libs, shim
end

-- the function prototypes of a C file, found with Universal Ctags
local function prototypes(file)
    local out = {}
    local command = "cd " .. quote(SRC_DIR) .. " && ctags -x --c-kinds=f --language-force=C " ..
        "--_xformat='%{typeref} %{name}%{signature};' " .. file
    for _, line in ipairs(command_lines(command)) do
        line = line:gsub("^%l+:", ""):gsub(" (%*+) ", " %1"):gsub(",", ", ")
        if not line:find(" main(", 1, true) then out[#out + 1] = line end
    end
    return out
end

local PROTOTYPES_BEGIN = "// prototype start"
local PROTOTYPES_END = "// prototype end"
local OLD_BEGIN = "// generated by build in main.lua - do not edit"
local OLD_END = "// end generated prototypes"

local function generate_prototypes()
    local header = read_file(SRC_DIR .. "/header.h")
    if not header then
        io.stderr:write("build: header.h not found, prototypes not regenerated\n")
        return
    end
    if not capture("ctags --version 2>/dev/null"):find("Universal Ctags") then
        io.stderr:write("build: Universal Ctags not found, prototypes not regenerated\n")
        return
    end

    -- keep both markers, drop whatever a previous build wrote between them
    local kept, skipping = {}, false
    for _, line in ipairs(lines(header)) do
        if line == PROTOTYPES_BEGIN then
            skipping = true
            kept[#kept + 1] = line
        elseif line == PROTOTYPES_END then
            skipping = false
            kept[#kept + 1] = line
        elseif line == OLD_BEGIN then
            skipping = true
        elseif line == OLD_END then
            skipping = false
        elseif not skipping then
            kept[#kept + 1] = line
        end
    end

    local found = {}
    for _, file in ipairs(C_FILES) do
        if read_file(SRC_DIR .. "/" .. file) then append(found, prototypes(file)) end
    end

    -- and a prototype header.h already has by hand is not added again
    local seen = {}
    for _, line in ipairs(kept) do seen[trim(line)] = true end
    local fresh = {}
    for _, prototype in ipairs(found) do
        local key = trim(prototype)
        if not seen[key] then
            seen[key] = true
            fresh[#fresh + 1] = prototype
        end
    end

    local begin_at, end_at
    for i, line in ipairs(kept) do
        if line == PROTOTYPES_BEGIN and not begin_at then begin_at = i end
        if line == PROTOTYPES_END and begin_at and not end_at then end_at = i end
    end

    local result = {}
    if begin_at and end_at and begin_at < end_at then
        for i = 1, begin_at do result[#result + 1] = kept[i] end
        append(result, fresh)
        for i = end_at, #kept do result[#result + 1] = kept[i] end
    else
        while kept[#kept] == "" do kept[#kept] = nil end
        result = kept
        if #result > 0 then result[#result + 1] = "" end
        result[#result + 1] = PROTOTYPES_BEGIN
        append(result, fresh)
        result[#result + 1] = PROTOTYPES_END
    end

    write_file(SRC_DIR .. "/header.h", table.concat(result, "\n") .. "\n")
end

-- compiles <source> with LLVM into bin/<name>; extra_flags go to the C compiler.
-- llvm_config, when given, is the llvm-config to use instead of pick_llvm_config.
local function build_binary(source, name, extra_flags, llvm_config)
    llvm_config = llvm_config or pick_llvm_config()

    local function llvm(args)
        return trim(capture(quote(llvm_config) .. " " .. args))
    end

    print("using LLVM " .. llvm("--version") .. " (" .. llvm_config .. ")")

    local flags = {}

    if ENABLE_SANITIZER then
        append(flags, { "-fsanitize=address", "-g3" })
    else
        append(flags, { "-O2" })
    end

    flags[#flags + 1] = "-Werror"
    append(flags, extra_flags)

    local cflags = words(llvm("--cflags"))
    local libs, shim = link_flags(llvm)

    -- clangd reads this; gitignored, paths are for this machine
    local cmds = {}
    for _, file in ipairs(C_FILES) do
        cmds[#cmds + 1] = string.format(
            '  {\n    "directory": %q,\n    "command": %q,\n    "file": %q\n  }',
            SRC_DIR, "clang " .. table.concat(cflags, " ") .. " -c " .. file, file)
    end
    write_file(REPO .. "/compile_commands.json", "[\n" .. table.concat(cmds, ",\n") .. "\n]\n")

    generate_prototypes()

    base.run("mkdir -p " .. quote(BIN_DIR))

    local ok = base.run(
        "cd " .. quote(SRC_DIR) .. " && clang " ..
        quote_all(flags) .. " " ..
        quote_all(cflags) .. " " ..
        quote_all(words(source)) .. " " ..
        quote_all(libs) ..
        " -o " .. quote(BIN_DIR .. "/" .. name .. base.EXE)
    )

    if shim then
        base.run("rm -rf " .. quote(shim))
    end

    if not ok then
        die("build: failed")
    end

    green("build: bin/" .. name .. " ready")
end

-- `ura` from any folder: a copy of bin/ura in ~/.local/bin, which is on PATH.
-- The shell hooks only ask that copy for completions.
local function install_binary()
    local target = '"${URA_PREFIX:-$HOME/.local}/bin"'
    base.run("mkdir -p " .. target .. " && rm -f " .. target .. "/ura" .. base.EXE ..
        " && cp " .. quote(BIN) .. " " .. target .. "/ura" .. base.EXE)
    if base.OS == "windows" then return end

    local data = '"${XDG_DATA_HOME:-$HOME/.local/share}"'
    local bash, zsh = data .. "/bash-completion/completions", data .. "/zsh/site-functions"
    base.run("mkdir -p " .. bash .. " " .. zsh ..
        " && " .. quote(BIN) .. " -complete bash > " .. bash .. "/ura" ..
        " && " .. quote(BIN) .. " -complete zsh > " .. zsh .. "/_ura")
    print("completion: bash and zsh ask the installed ura")
    print("completion: zsh needs once in ~/.zshrc: fpath=(~/.local/share/zsh/site-functions $fpath)")
end

local function build(flags)
    build_binary(C_SOURCES, "ura", flags)
    install_binary()
end

-- rebuild only when a source is newer than bin/ura
local function c_compiler_stale()
    if not succeeds("test -x " .. quote(BIN)) then
        return true
    end
    local newer = capture("find " .. quote(SRC_DIR) .. " -maxdepth 2 \\( -name '*.c' -o -name '*.h' " ..
        "\\) ! -name header.h -newer " .. quote(BIN) .. " -print -quit")
    return trim(newer) ~= ""
end

local function build_if_changed()
    if not c_compiler_stale() then return end
    build({})
end

-- LLVM 12 llvm-config; recorded tests and the rewrite compiler need it
local function llvm12_config()
    return llvm_find("12") or die("build: rewrite compiler needs LLVM 12, run set-llvm 12")
end

-- C compiler builds src/ura/main.ura into bin/ura-rewrite
local function build_rewrite()
    local llvm_config = llvm12_config()
    if c_compiler_stale() then
        build_binary(C_SOURCES, "ura", {}, llvm_config)
        install_binary()
    end
    if not succeeds("test -x " .. quote(BIN)) then
        die("build: bin/ura not found - run 'build' first")
    end

    local rewrite_dir = REPO .. "/src/ura"
    if succeeds("test -x " .. quote(REWRITE)) then
        local newer = capture("find " .. quote(rewrite_dir) .. " -name '*.ura' -newer " ..
            quote(REWRITE) .. " -print -quit")
        if trim(newer) == "" then
            green("build: bin/ura-rewrite ready")
            return
        end
    end

    print("building rewrite compiler from src/ura")
    print("using LLVM 12 (" .. llvm_config .. "); recorded tests need set-llvm 12")
    if not base.run("cd " .. quote(rewrite_dir) .. " && " .. quote(BIN) .. " install") then
        die("build: rewrite ura install failed")
    end

    base.run("mkdir -p " .. quote(BIN_DIR))
    local ura = quote(BIN)
    if base.have_timeout then
        ura = base.TIMEOUT .. " 60 " .. ura
    end
    local env = "LLVM_VERSION=12"
    local compile = "cd " .. quote(rewrite_dir) .. " && " .. env .. " " .. ura ..
        " main.ura -o " .. quote(REWRITE)
    if not base.run(compile) then
        die("build: rewrite compiler failed")
    end
    green("build: bin/ura-rewrite ready")
end

-- ---------------------------------------------------------------------------
-- set-llvm and extension
-- ---------------------------------------------------------------------------

-- with no version, lists the LLVMs on this machine (* marks the one build uses);
-- with one, checks that it exists. dev.sh's set-llvm then exports LLVM_VERSION,
-- because only the shell can change its own environment.
local function set_llvm(args)
    local want = args[1]
    if not want then
        local wanted = os.getenv("LLVM_VERSION") or ""
        local active = llvm_find(wanted)
        for _, llvm in ipairs(llvm_list()) do
            print(string.format("%s %-8s %s", llvm.config == active and "*" or " ", llvm.version, llvm.config))
        end
        if wanted == "" then print("LLVM_VERSION not set: build uses the newest") end
        return
    end
    local config = llvm_find(want) or die("set-llvm: no LLVM " .. want .. ", run set-llvm to list them")
    green("set-llvm: build uses LLVM " .. trim((capture(quote(config) .. " --version"))) .. " (" .. config .. ")")
end

-- make dev clones uranest/editors into projects/apps/editors.
-- ura-extension, quill, vscode, and _extension are older local folder names.
local function extension_dir()
    local editors = REPO .. "/projects/apps/editors"
    local cloned = REPO .. "/projects/apps/ura-extension"
    local quill = REPO .. "/projects/apps/quill"
    local older = REPO .. "/projects/apps/vscode"
    local legacy = REPO .. "/_extension"
    if read_file(editors .. "/Makefile") then return editors end
    if read_file(cloned .. "/Makefile") then return cloned end
    if read_file(quill .. "/Makefile") then return quill end
    if read_file(older .. "/Makefile") then return older end
    if read_file(legacy .. "/Makefile") then return legacy end
    die("extension: no editors tree, run make dev")
end

local function extension()
    if base.run("make -C " .. quote(extension_dir()) .. " install") then
        green("extension: installed, reload VS Code or Cursor to use it")
    else
        die("extension: failed")
    end
end

return {
    build = build,
    build_if_changed = build_if_changed,
    build_rewrite = build_rewrite,
    set_llvm = set_llvm,
    extension = extension,
}