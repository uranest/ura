# Ura handoff (other laptop + Cursor)

Clone this repo on another machine with Cursor; read this first, then
`.cursor/status.md` → `.cursor/memory/MEMORY.md` → matching notes. See `AGENTS.md`.

## Clone / bootstrap

```
git clone git@github.com:uranest/ura.git
cd ura   # or ura-lang if the folder name differs
git checkout dev
make dev
build
```

- Branch: **`dev`** only. Merge → `main` when the refactor is finished (user does it).
- Org: **uranest**. Libs/apps live in `uranest/{core,math,posix,graphics,calc,chatroom,donut,raytracer}`.
- Never edit `src/old-code/old.c` (reference only). Version stays **0.0.1** until release.
- Remote may still say `mohammedhrima/ura-lang` moved → `uranest/ura`.

## What’s done (compiler)

M0–M6, M8–M9, M13, `spec`, floats, `from`, captures, normalize, all suites + valgrind.

This slice (2026-12-18):

- `ura init` / `ura install` (lock-only init; install from cwd `ura.lock`)
- project `./deps/<pkg>` → `~/.ura/deps/<pkg>` (gitignored; editor sees sources)
- package-local dep links (`core@ver/posix` → `../posix`) created by `ura install`
- `-san` (ASan/UBSan via clang on `.ll`) + `-O` / `-O0`…`-O3` / `-Os` / `-Oz` + LLVM passes
- Dreaming hello sample; colors via `io::cyan` … `io::reset` in core `io`

Not a full port of `old.c` yet:

| still open | note |
|---|---|
| M11 | fn values (`FN_TYPE`), sized arrays `i32[5]` (`STACK_ALLOC`) |
| CLI | `ura run`, shebang, shell completion (prod), `-live` |
| M14 | delete `old.c` when nothing left to port |
| M7 depth | parked on purpose |

## Packages / UX (user feedback)

| Decision | Do this |
|---|---|
| No bare libc `proto` in core | call **`cstd::`** (e.g. `use "./posix/cstd"`) |
| node_modules style | symlink, not copy: global `~/.ura/deps` + project `deps/` + beside-package links |
| `ura install` | reads **cwd `ura.lock`**; links `./deps/` |
| `ura init` | writes lock + sample; tells user to run **`ura install`**; phelp-colored next steps |
| Init sample | Sandman-flavored, clear English — not opaque comic poem |
| Colors | **`io::`** globals in core, not a local `mod ink` |
| Unknown flags | help must list **-san -O\*** as well as -ll/-ast |
| Convenient UX | obvious programs over cute opaque ones |

**Local-only risk:** edits under `~/.ura/deps/core` (cstd migration, `io::` colors) may not be on GitHub yet. After clone, either `ura install` from published core or re-apply / push `uranest/core`.

## How the agent should work

- Sketch → wait **`go` / `apply`** (default: snippets only).
- Caveman + ASCII/tables; short replies; one step at a time.
- Ask before **every** add/commit/push. `"go"` ≠ commit.
- Commit: one short lowercase English line; no Claude/Anthropic trailer.
- Never commit: `src/main`, `main.ura`, `.ll`, `.ucg`, `.ast`, `.vscode/`, `.codegraph/`.
- Build: **`make dev`** then **`lua config/main.lua build`** — never `source src/config.sh` alone.
- New syntax → also `_extension/`.
- Prefer `strchr2`, tables, fewer flags (`opt == 0` = unset; no `has_opt`).
- Never edit `old.c`.

## Memory (already in repo)

| Path | What |
|---|---|
| `.cursor/memory/MEMORY.md` | index of ~72 micro-rules |
| `.cursor/memory/*.md` | full feedback notes |
| `.cursor/rules/*.mdc` | digests (working, status, tests) |
| `.cursor/rules/claude-rules/` | working · compiler-c · language · tests |
| `.cursor/status.md` | longer done/open/next |

Highlights: sketch-first; `spec` not try/catch; String/Array not raw buffers; constants in `mod`; uranest org; never commit unasked; batch tests; no version bumps; libs push to **main**; ura-lang stays on branches.

## Later (plan)

1. ~~Push cstd~~ done (`uranest/cstd` @ `0.0.1`)
2. ~~Push core → cstd~~ done (`depend on cstd for libc protos`)
3. ~~Fill agent~~ done (`uranest/agent`)
4. ~~Drop posix~~ done (init → core+cstd; user removed GH repo)
5. ~~Arena stack~~ done (`@heap` push/pop; soft free on arena)
6. ~~agent/core notes pushed~~ done
7. ~~M11 FN_TYPE + sized arrays~~ **parked** (user skip both). Callbacks later as
   `app.get("/x", req Req) Res:` for a FastAPI-style framework — not raw fn pointers.
8. ~~42libft rewrite~~ pushed (`rewrite for cstd and core`, tag `0.0.1`)
9. **Queue:**
   1. ~~Shell completion (prod)~~ done (`config/completion` + build install)
   2. ~~`ura run`~~ done
   3. ~~`ura -live`~~ done (poll sources, re-exec)
   4. M14 delete `old.c` — **wait** until handler / last ports settled (still reference)
   5. ~~Invent handler concept~~ design: `.cursor/concepts/handler.md`
   6. **`@thread`** — thread pool attr, same push/pop as `@heap` (`.cursor/concepts/thread.md`)
   7. Commit + push `dev` (ask) — do **before** implementing `@thread` unless you say otherwise

## Open bugs

- i256 `/` `%` on LLVM 12 — unreproducible on current 12
- ~~`unic` prints as a number~~ — fixed (test 141 + smoke; `$"..."` → UTF-8 via `codegen_unic`)

## Git

- Work on `dev`. Next push may need `--force-with-lease` if history was rewritten (ask first).
- Autosync may stage junk `main*` — unstage before a real commit.
