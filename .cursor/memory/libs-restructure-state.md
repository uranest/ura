---
name: libs-restructure-state
description: state on 2026-11-25 of the ura-libs restructure (cstd mod + CamelCase wrapper mods); read first when resuming that work
metadata:
  node_type: memory
  type: project
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-25T05:28:12.245Z
---

`ura-libs/` (repo root, untracked, not in .gitignore yet) holds symlinks to `~/.ura/deps/<lib>/0.0.1` (core, math, posix, graphics). Edits there apply to every project's `deps/`. `projects/` no longer exists.

Design (user decisions):
- raw C goes in `mod cstd:` (posix `cstd.ura` + `cstd/<header>.ura`, pasted with indented `use`), each proto once, `@if os` for OS values, exact libc struct names (`stat`, `sockaddr_in`, `timespec`...);
- wrappers are mods with CamelCase structs built on them (`net::Address { raw cstd::sockaddr_in }`, `net::Socket`, `net::Server`, `fs::File`, `fs::Stat`, `time::Clock`, `process::Process`, `env::get`), struct folder style, `throw fail("call")` on failure;
- use String/Array methods (`mode.contains("r")`).

Compiler support (ura-lang commit 61eda69): protos in a mod get the prefix, but link to the bare C name; `@if` bodies at a mod's top level count as top level; `name type` declares only at line start; `sizeof(Struct)`; a struct name wins in type position.

Done and committed: posix `3357f7b` (on main, local only, not pushed).
Not committed yet:
- math: `math.ura` wrapped in `mod math:` (dropped isnan/isinf/isfinite/signbit, which are C macros);
- core: `core/io.ura` with write/read protos moved inside `mod io:`. core also holds the user's own `array/modify.ura` and `os.ura` changes.
The posix, math and core clones are switched to `main` tracking origin; graphics is still a shallow detached `0.0.1` clone.

Next:
- graphics: raw SDL/GL/raylib into mods plus wrappers (`sdl::Window`...);
- port callers to `cstd::`, `math::`, `net::` (tests in tests/m*, ura-chatroom, ura-raytracer, ura-donut);
- push the lib repos and move their `0.0.1` tags;
- TODO.md: `expand <mod>` (like using namespace).

User TODOs left in the lib code:
- time/clock.ura: `use "../cstd"` failed;
- net/server/methods.ura: chained `socket.reuse().bind(...).listen(...)`, and should bind read the address itself;
- process wait: is `(status / 256) % 256` valid?
