# Plan

Working notes for Ura. Start here, then open the numbered folder.

Old files `PLAN.md`, `PLAN.XX2.md`, and `PLAN.XXX.md` were merged into this folder on 2026-12-28.

## Order now

| # | Folder | What |
|--:|---|---|
| 01 | [01-rules](01-rules.md) | Standing rules |
| 02 | [02-compiler](02-compiler/) | Binaries, native libs, macros, rewrite |
| 03 | [03-runtime](03-runtime/) | Platforms and tests |
| 04 | [04-projects](04-projects/) | App bugs still in the tree |
| 05 | [05-ecosystem](05-ecosystem/) | What the Dec 23 handoff already finished |
| 06 | [06-config](06-config/) | Clean `config/`, install path, completion from `ura` |
| 07 | [07-libs](07-libs/) | Same way to use every library, short type names, C errors as `Status` or `Promise` |
| 99 | [99-archive](99-archive/) | Condensed old handoff notes |

## Next, unless we decide otherwise

1. Move to `dev` and delete `urac2`
2. Native libraries: all LLVM versions, all OS, no `URA_LIBC`, compiler finds each package's `native/`
3. Platforms: every LLVM version, OS, and architecture
4. Tests: `lang/` `errors/` `packages/` `programs/`, complex programs, then run each OS
5. Config: clean `config/`, copy `bin/ura` to `~/.local/bin/ura`, completion from the installed binary, public installer sets up everything `ura` needs on each OS
6. Link: user compile links with `lld`
7. Macros: `@if os("linux")`, `lib("SDL2")`, `bin("clang")`
8. Language: `operator clean` may return nothing or `Status`, overloads on different unnamed structs, error on clashing short type names
9. Libraries: File `open(path, mode)`, Socket `new(host, port)` then `connect()`, Server `open(port)` and `new(port)` then `listen()`, Process and Thread via `Pool` and `@run`, Array `size()`, Address, Mutex, and Cond errors, destructor `operator clean` instead of app `close()`, C number or pointer becomes `Status` or `Promise`, HTTP server `listen`, Client `new` then `connect()`, `send({method, url, ...})`, Docker `new(name, image, opts)`, ORM `db.table(name, cols)`, JSON `new({...})`, Graphics `Window::open` with `event()` and `pixel({x, y})`, Llama `open`, AI `send({mode, text})`, CSV `parse(file)`, GPU `open`, test `serve({cmd, port, ms})`, term `hit({code, method, url, ms})`, cstd stays C protos, llvm UCG-style builder with the rest covered during its refactor
10. Fix the project bugs in `04-projects`
11. Rewrite: split `src/ura` by the C compiler steps, review after each step

## This checkout

```text
branch     fallback-operator, plan is to move to dev
compiler   bin/ura 0.5.0
rewrite    bin/ura-rewrite, older than 50 src/ura files
leftover   src/ura/urac2 (delete), src/ura/c/
```

## End

When the compiler and the libraries are ready, test both on every architecture and every OS.

```text
compiler     tests and tests2
libraries    core, cstd, json, http, docker, sqlite, postgres, clickhouse,
             mongo, db, orm, csv, graphics, llama, gpu, ai, llvm, vulkan,
             opencl, cuda, term, test
machines     linux, macOS, Windows
arch         x86_64, arm64, and any other arch the compiler claims
```

This machine is weak. Run linux here. Use a light container or VM for another OS or arch only when needed.

## Left from native libraries

Decision, 2026-12-28.

`tests2` can't build against the `core` in `~/.ura/deps`, and the compiler from before the native library work fails the same way. The rewrite's native lookup was checked against an older `core` commit, `11f1592`.

The `booking`, `study`, and `lantern` Makefiles still set `URA_LIBC`, which is now ignored. Remove it from them.

Check the tests while rewriting Ura in the Ura language, and fix the failing tests.
