-- tools/platforms.lua - build ura and run tests on other Linux architectures
-- in Docker, with QEMU for the ones this machine can't run natively.
--
--   lua config/main.lua platforms [arch|all] [target|libs|all] [number]
--   libs runs each library's tests/_.ura, and all runs the whole suite and libs
--
-- One architecture runs at a time, on at most URA_CPUS cores (2 by default).
-- The toolchain of each architecture is kept as the image ura-platforms:<arch>.

local base = require("base")

local quote, quote_all, capture, succeeds = base.quote, base.quote_all, base.capture, base.succeeds
local read_file, write_file, lines, command_lines, trim = base.read_file, base.write_file, base.lines, base.command_lines, base.trim
local green, red, die, REPO = base.green, base.red, base.die, base.REPO

-- the same images and LLVM versions as .github/workflows/release.yml
local PLATFORMS = {
    { arch = "i686",    docker = "linux/386",     image = "i386/debian:bookworm",    llvm = 14 },
    { arch = "arm64",   docker = "linux/arm64",   image = "arm64v8/ubuntu:22.04",    llvm = 12, qemu = "aarch64" },
    { arch = "arm",     docker = "linux/arm/v7",  image = "arm32v7/debian:bookworm", llvm = 14, qemu = "arm" },
    { arch = "riscv64", docker = "linux/riscv64", image = "riscv64/ubuntu:24.04",    llvm = 18, qemu = "riscv64" },
    { arch = "ppc64le", docker = "linux/ppc64le", image = "ppc64le/ubuntu:22.04",    llvm = 12, qemu = "ppc64le" },
    { arch = "s390x",   docker = "linux/s390x",   image = "s390x/ubuntu:22.04",      llvm = 12, qemu = "s390x" },
    { arch = "x86_64",  docker = "linux/amd64",   image = "amd64/ubuntu:22.04",      llvm = 12 },
}

-- a short set when no target is given, so an emulated run stays quick
local DEFAULT_TARGETS = { "lang/libc", "lang/literals", "lang/templates" }

-- touches the parts of core that depend on the OS and the architecture
local CORE_CHECK = [[
use "@/core"

fn check(ok bool, what String):
    if not ok:
        io::fatal($"core check failed: {what}")

fn work(arg i8[]) i8[]:
    count &i32 = arg as &i32
    count += 1
    return []

fn checks() Promise<i32>:
    now i64 = time::now()
    check(now > 1700000000 and now < 4000000000, "time::now")
    clock time::Clock = time::Clock::new()
    time::sleep(20)
    spent i64 = clock.elapsed()
    check(spent >= 15 and spent < 60000, "time::sleep")

    check(os::cpuCount() >= 1 and os::cpuCount() < 4096, "os::cpuCount")
    check(fs::isFile(os::self()), "os::self")
    check(fs::isDir(os::cwd()), "os::cwd")

    path String = "check.txt"
    file File = match File::create(path):
                case fail(e):   return Promise::fail(e)
                case pending(): return Promise::fail("create")
                case ok(got):   got
    file.write("hello")
    file.close()

    st Stat = match Stat::new(path):
              case fail(e):   return Promise::fail(e)
              case pending(): return Promise::fail("stat")
              case ok(got):   got
    check(st.size() == 5 and st.isFile(), "Stat size")
    check(st.mtime() > now - 600 and st.mtime() < now + 600, "Stat mtime")

    again File = match File::open(path):
                 case fail(e):   return Promise::fail(e)
                 case pending(): return Promise::fail("open")
                 case ok(got):   got
    text String = match again.readfull():
                  case fail(e):   return Promise::fail(e)
                  case pending(): return Promise::fail("read")
                  case ok(got):   got
    check(text == "hello", "File read")
    again.close()
    names Array<String> = fs::list(".")
    check(names.size > 0, "fs::list")
    fs::remove(path)

    count i32 = 0
    thread Thread = match Thread::start(work, &count as i8[]):
                    case fail(e):   return Promise::fail(e)
                    case pending(): return Promise::fail("thread")
                    case ok(got):   got
    thread.join()
    check(count == 1, "Thread")

    pool Pool = Pool::thread(2)
    check(pool.workers == 2, "Pool")
    pool.close()

    server Server = match Server::new(18477, 4):
                    case fail(e):   return Promise::fail(e)
                    case pending(): return Promise::fail("server")
                    case ok(got):   got
    address Address = match Address::new("127.0.0.1", 18477):
                      case fail(e):   return Promise::fail(e)
                      case pending(): return Promise::fail("address")
                      case ok(got):   got
    client Socket = match Socket::new():
                    case fail(e):   return Promise::fail(e)
                    case pending(): return Promise::fail("socket")
                    case ok(got):   got
    match client.connect(&address):
        case fail(e):   io::fatal(e)
        case pending(): io::fatal("connect")
    peer Address = match client.peer():
                   case fail(e):   return Promise::fail(e)
                   case pending(): return Promise::fail("peer")
                   case ok(got):   got
    check(peer.port() == 18477 and peer.ip() == "127.0.0.1", "Address")

    other Socket = match server.accept():
                   case fail(e):   return Promise::fail(e)
                   case pending(): return Promise::fail("accept")
                   case ok(got):   got
    client.sendAll("ping")
    got String = match other.recv(16):
                 case fail(e):   return Promise::fail(e)
                 case pending(): return Promise::fail("recv")
                 case ok(data):  data
    check(got == "ping", "Socket")
    other.close()
    client.close()
    server.close()

    code i32 = match run("exit 3"):
               case fail(e):   return Promise::fail(e)
               case pending(): return Promise::fail("run")
               case ok(n):     n
    check(code == 3, "run")

    return Promise::ok(0)

fn main():
    match checks():
        case fail(e):   io::fatal(e)
        case pending(): io::fatal("pending")
        case ok(_):     io::out("core checks passed\n")
]]

local LIMITS = "--cpus=" .. (tonumber(os.getenv("URA_CPUS")) or 2) .. " --cpu-shares=256 --memory=4g"

-- installs the toolchain once and keeps it as an image
local function prepare(platform)
    local tag = "ura-platforms:" .. platform.arch
    if platform.qemu and not read_file("/proc/sys/fs/binfmt_misc/qemu-" .. platform.qemu) then
        print("platforms: enabling QEMU for " .. platform.arch)
        if not base.run("docker run --privileged --rm tonistiigi/binfmt --install " .. platform.qemu) then
            die("platforms: can't enable QEMU for " .. platform.arch)
        end
    end
    if succeeds("docker image inspect " .. tag) then return tag end

    print("platforms: installing the " .. platform.arch .. " toolchain, once")
    local llvm = platform.llvm
    local install = table.concat({
        "export DEBIAN_FRONTEND=noninteractive",
        "apt-get update -q",
        "apt-get install -y -q --no-install-recommends ca-certificates binutils lua5.4 diffutils" ..
            " clang-" .. llvm .. " llvm-" .. llvm .. "-dev lld-" .. llvm ..
            " libssl-dev libsqlite3-dev libpq-dev libcrypt-dev zlib1g-dev libzstd-dev libxml2-dev",
        -- the native libraries of the other packages, where this architecture has them
        "extra=; for p in curl git make cmake g++ pkg-config libclang-rt-" .. llvm .. "-dev libmongoc-dev libbson-dev" ..
            " libsdl2-dev libglfw3-dev libgl1-mesa-dev libvulkan-dev ocl-icd-opencl-dev; do" ..
            " apt-cache show $p >/dev/null 2>&1 && extra=\"$extra $p\" || true; done",
        "apt-get install -y -q --no-install-recommends $extra",
        "ln -sf /usr/bin/ld.lld-" .. llvm .. " /usr/local/bin/ld.lld",
        "ln -sf /usr/bin/clang-" .. llvm .. " /usr/local/bin/clang",
        "ln -sf /usr/bin/llvm-config-" .. llvm .. " /usr/local/bin/llvm-config",
        "ln -sf /usr/bin/lua5.4 /usr/local/bin/lua",
        "rm -rf /var/lib/apt/lists/*",
    }, "\n")

    local name = "ura-platforms-setup-" .. platform.arch
    base.run("docker rm -f " .. name .. " >/dev/null 2>&1")
    local ok = base.run("docker run --name " .. name .. " " .. LIMITS .. " --platform " .. platform.docker ..
        " " .. platform.image .. " sh -ec " .. quote(install))
    ok = ok and base.run("docker commit " .. name .. " " .. tag .. " >/dev/null")
    base.run("docker rm -f " .. name .. " >/dev/null 2>&1")
    if not ok then die("platforms: can't install the " .. platform.arch .. " toolchain") end
    return tag
end

-- copies the sources, the tests and the local libraries into a folder the container reads
local function stage()
    local dir = trim((capture("mktemp -d")))
    local deps = dir .. "/deps"
    base.run("mkdir -p " .. quote(dir .. "/ura/src") .. " " .. quote(deps) .. " " .. quote(dir .. "/out"))
    base.run("cd " .. quote(REPO) .. " && tar --exclude='*.ucg.md' --exclude='*.llvm.md' -cf - config src/c tests" ..
        " | tar -xf - -C " .. quote(dir .. "/ura"))

    -- projects/libs holds the working copies; without it, the installed packages
    local libs = REPO .. "/projects/libs"
    if not succeeds("test -d " .. quote(libs)) then libs = os.getenv("HOME") .. "/.ura/deps" end

    local versions, names = {}, {}
    for _, name in ipairs(command_lines("ls " .. quote(libs))) do
        if not name:find("@", 1, true) and succeeds("test -d " .. quote(libs .. "/" .. name)) then
            names[#names + 1] = name
            versions[name] = { "0.0.1" }
        end
    end
    for _, name in ipairs(names) do
        for _, line in ipairs(lines(read_file(libs .. "/" .. name .. "/ura.lock") or "")) do
            local dep, version = line:match("^dep (%S+) (%S+)")
            if dep and versions[dep] then
                local known = false
                for _, have in ipairs(versions[dep]) do known = known or have == version end
                if not known then table.insert(versions[dep], version) end
            end
        end
    end

    for _, name in ipairs(names) do
        for _, version in ipairs(versions[name]) do
            local dest = deps .. "/" .. name .. "@" .. version
            base.run("mkdir -p " .. quote(dest) .. " && tar -h --exclude=.git --exclude=native --exclude=@ -cf - -C " ..
                quote(libs .. "/" .. name) .. " . | tar -xf - -C " .. quote(dest))
        end
        base.run("ln -s " .. quote(name .. "@" .. versions[name][1]) .. " " .. quote(deps .. "/" .. name))
    end

    write_file(dir .. "/check.ura", CORE_CHECK)
    return dir
end

local function run_platform(platform, dir, targets)
    local tag = prepare(platform)
    local log = REPO .. "/failed-" .. platform.arch .. ".log"
    os.remove(log)
    os.remove(dir .. "/out/failed.log")

    local script = {
        "set -e",
        "cp -a /stage/ura /ura",
        'mkdir -p "$HOME/.ura"',
        'cp -a /stage/deps "$HOME/.ura/deps"',
        "cd /ura",
        "lua config/main.lua build",
        "./bin/ura -version",
        "set +e",
        "failed=0",
        "mkdir /tmp/check && cp /stage/check.ura /tmp/check/",
        "(cd /tmp/check && /ura/bin/ura check.ura && timeout 120 ./check) || failed=1",
    }
    for _, target in ipairs(targets) do
        if target[1] == "libs" then
            -- each library with tests/_.ura runs it
            script[#script + 1] = table.concat({
                'for lib in "$HOME"/.ura/deps/*@0.0.1; do',
                '    [ -f "$lib/tests/_.ura" ] || continue',
                '    name=$(basename "$lib" @0.0.1); echo "libs/$name"',
                '    mkdir -p "/tmp/libs/$name" && cp -r "$lib/tests" "/tmp/libs/$name/"',
                '    (cd "/tmp/libs/$name" && timeout 600 /ura/bin/ura tests/_.ura -o test && timeout 600 ./test) > "/tmp/libs/$name.log" 2>&1 \\',
                '        || { failed=1; echo "libs/$name failed"; { echo "libs/$name"; cat "/tmp/libs/$name.log"; } >> /out/failed.log; }',
                'done',
            }, "\n")
        else
            script[#script + 1] = "rm -f failed.log"
            script[#script + 1] = "lua config/main.lua tests " .. quote_all(target) .. " || failed=1"
            script[#script + 1] = "[ -f failed.log ] && cat failed.log >> /out/failed.log"
        end
    end
    script[#script + 1] = "exit $failed"
    write_file(dir .. "/run.sh", table.concat(script, "\n") .. "\n")

    print("platforms: " .. platform.arch)
    local ok = base.run("docker run --rm " .. LIMITS .. " --platform " .. platform.docker ..
        " -e LLVM_CONFIG=/usr/local/bin/llvm-config -e URA_TIMEOUT=120 -e URA_OUTPUT=1" ..
        " -v " .. quote(dir .. ":/stage:ro") .. " -v " .. quote(dir .. "/out:/out") ..
        " " .. tag .. " nice -n 10 sh /stage/run.sh")

    local failures = read_file(dir .. "/out/failed.log")
    if failures then write_file(log, failures) end
    if ok then green("platforms: " .. platform.arch .. " passed")
    else red("platforms: " .. platform.arch .. " failed" .. (failures and (", see " .. log) or "")) end
    return ok
end

local function platforms(args)
    local names = {}
    for _, platform in ipairs(PLATFORMS) do names[#names + 1] = platform.arch end
    if not args[1] then
        print("usage: platforms <arch|all> [target|libs|all] [number]")
        print("archs: " .. table.concat(names, ", "))
        return
    end
    if not succeeds("docker info") then die("platforms: Docker is not running") end

    local chosen = {}
    for _, platform in ipairs(PLATFORMS) do
        if args[1] == "all" or args[1] == platform.arch then chosen[#chosen + 1] = platform end
    end
    if #chosen == 0 then die("platforms: unknown arch " .. args[1] .. ", use one of " .. table.concat(names, ", ")) end

    local targets = {}
    if args[2] == "all" then targets = { {}, { "libs" } }
    elseif args[2] then targets = { { args[2], args[3] } }
    else for _, target in ipairs(DEFAULT_TARGETS) do targets[#targets + 1] = { target } end end

    local dir = stage()
    local failed = 0
    for _, platform in ipairs(chosen) do
        if not run_platform(platform, dir, targets) then failed = failed + 1 end
    end
    base.run("rm -rf " .. quote(dir))
    if failed > 0 then os.exit(1) end
end

return { platforms = platforms }
