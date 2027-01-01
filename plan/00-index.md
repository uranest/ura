# Plan

Working notes for Ura. Start here, then open the numbered folder.

Old files `PLAN.md`, `PLAN.XX2.md`, and `PLAN.XXX.md` were merged into this folder on 2026-12-28.

The plan comes first. Implementation waits until the notes match the tree.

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

## Done on `dev`

These landed after the plan folder was written.

```text
1  checkout is dev; urac2 is gone
2  native library hunt; no URA_LIBC in the compiler
3  platform work in the compiler: LLVM, OS, arch
4  tests live in lang/, errors/, packages/, programs/
5  config/ layout, completion from the installed ura
6  user compile links with lld
7  @if os("linux"), lib("SDL2"), bin("clang")
```

`fallback-operator` was merged into `dev` and the remote branch is deleted. The `?` operator stays.

## Next, unless we decide otherwise

1. Macros leftover: local `~/.ura/deps` libraries now write `os("windows")`. Those edits sit on uncommitted `macros` branches.
2. Language: packs, spec operators, `operator clean` returning `Status`, unnamed struct overloads, and short-name clash errors are in the C compiler. Postfix `?` is still planning. Value match + `io::fatal` is still open. See [02-compiler/11-now.md](02-compiler/11-now.md).
3. Libraries: File `open(path, mode)`, Socket `new(host, port)` then `connect()`, Server `open(port)` and `new(port)` then `listen()`, Process and Thread via `Pool` and `@run`, Array `size()`, Address, Mutex, and Cond errors, destructor `operator clean` instead of app `close()`, C number or pointer becomes `Status` or `Promise`, HTTP server `listen`, Client `new` then `connect()`, `send({method, url, ...})`, Docker `new(name, image, opts)`, ORM `db.table(name, cols)`, JSON stays `object` / `put` / `parse`, Graphics `Window::open` with `event()` and `pixel({x, y})`, Llama `open`, AI `send({mode, text})`, CSV `parse(file)`, GPU `open`, test `serve({cmd, port, ms})`, term `hit({code, method, url, ms})`, cstd stays C protos, llvm UCG-style builder with the rest covered during its refactor
4. HTTP after that API: server TLS, Windows sockets/threads/locks used by HTTP. See [07-libs/06-http.md](07-libs/06-http.md)
5. Fix the project bugs in `04-projects`. Study and lantern frontends are UraJS work
6. Tests leftover: empty numbered folders, drop duplicate basics, run each OS
7. Rewrite: split `src/ura` by the C compiler steps, review after each step. Null `T[]` checks in `src/ura/c/` still wait on [02-compiler/09-empty.md](02-compiler/09-empty.md)

Do not start the Windows runtime or server TLS before those plan notes are the source of truth.

## This checkout

```text
branch     dev
compiler   bin/ura 0.5.0
rewrite    src/ura/compiler; bin/ura-rewrite is built by tests2
leftover   src/ura/c/
stopped    2027-01-01, see 02-compiler/11-now.md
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
