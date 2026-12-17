---
name: deps-design
description: "deps design, revised 2026-12-14: no ura.conf; convention over config (package = git repo with <name>.ura, version = git tag, use \"@/name\" is the declaration, ura.lock written by ura, cache in ~/.ura/deps)"
metadata:
  type: project
---

Revised 2026-12-14 (user picked option A; supersedes the 2026-11-28 ura.conf design, which the user now dislikes).

- No `ura.conf`, no `@name/@version/@entry/@dep`. `use "@/json"` in code is the dependency declaration. No urls or versions in `use`.
- A package is a git repo `ura-<name>` with `<name>.ura` at its root; version = git tag. So ura-libs graphics (entry sdl2.ura) and posix (entry header.ura) must be renamed `graphics.ura`, `posix.ura`.
- Cache: `~/.ura/deps/<name>@<version>/`; `@/name` resolves to `$HOME/.ura/deps/<name>/<name>.ura` (symlink/dir). For dev, `~/.ura/deps/core` symlinks to `ura-libs/core` (`make dev` creates it).
- `ura install <name> [url] [version]` fetches and records exact commits in `ura.lock`; only ura writes it. Compatible versions (same major, same minor for 0.x) share one copy; incompatible get a copy each (user insisted each lib keeps its own version).
- Flags (-san, -O2) go on the command line (`ura build -release`); profiles have no file for now.
- C libraries are the user's job; `has("lib")` checks and prints a hint.

**Why:** the user wants ura to be a compiler and an npm-like tool but dislikes hand-written ura.conf.

**How to apply:** M7 step 1 resolves `@/name` through `~/.ura/deps`; M13 adds install/lock. See [[rewrite-plan]].

**Later (M13):** the `can't find '@/name'` help in `tokenize_path` says `install it first, like: ura install <name>`; `ura install` does not exist yet, build it then (user asked to remember).
