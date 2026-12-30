#!/usr/bin/env lua
-- main.lua - build and test workflow for ura-lang (needs Lua 5.3 or newer).
--
--   lua config/main.lua <command> [arguments]
--
-- commands:
--   build [-D DEBUG=true]      rebuild <repo>/bin/ura, plus the prototypes at the bottom of src/c/header.h
--   tests [target] [number]    rebuild, compile and run the tests, compare their ucg, LLVM IR and
--                              output with <name>.ucg.md, <name>.llvm.md and <name>.out.md (and "// stdout:", "// expect:");
--                              failures also land in <repo>/failed.log (full diffs) for sharing
--   tests2 [target] [number]   build the rewrite compiler in src/ura, then run the same tests with it
--   platforms [arch|all] [target|libs|all] [number]
--                              build and test on another Linux architecture in Docker with QEMU
--   record [target] [number]   rebuild, then (re)write <name>.ucg.md, <name>.llvm.md and <name>.out.md for the tests
--   copy <ura_file> <file> <description>
--                              add <ura_file> to tests/<file>.md as a new entry
--                              (an entry with the same description is replaced)
--   run <target> <number>      compile one entry and run its program in the terminal
--   extension                  package the VS Code extension and install it
--   set-llvm [version]         list the LLVM versions, or pick the one build uses
--
-- The code lives in lua/: base.lua (helpers, paths), build.lua, tests.lua, platforms.lua.

package.path = (arg[0]:gsub("\\", "/"):match("^(.*)/[^/]*$") or ".") .. "/lua/?.lua;" .. package.path

local build = require("build")
local tests = require("tests")
local platforms = require("platforms")

local commands = {
    build = build.build,
    ["set-llvm"] = build.set_llvm,
    extension = build.extension,
    tests = tests.tests,
    tests2 = tests.tests2,
    platforms = platforms.platforms,
    record = tests.record,
    copy = tests.copy,
    run = tests.run,
}

local command = commands[arg[1] or ""]
if not command then
    print("commands: build, tests, tests2, platforms, record, copy, run, extension, set-llvm")
    os.exit(1)
end
command({ (table.unpack or unpack)(arg, 2) })