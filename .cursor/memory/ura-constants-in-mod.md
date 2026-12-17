---
name: ura-constants-in-mod
description: "Global constants in ura code live inside a mod (net::POLLIN, config::WIDTH), never as bare globals"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-21T02:16:45.049Z
---

In ura code, global constants and other global values go inside a `mod` named after their topic: `mod net: POLLIN i32 = 1` used as `net::POLLIN`; a project's settings as `mod config:` (`config::WIDTH`). Never bare top-level globals. The user decided this on 2026-11-21 after reading ura-posix's net.ura ("putting global stuff inside a mod will be a good practice, and that should be followed everywhere").

**Why:** bare globals pollute every program that uses the library; a mod gives them a namespace and reads clearly at the call site.
**How to apply:** ura-posix (net, errno, fcntl, signals, ...), ura-raytracer's config.ura, ura-core, ura-math, ura-graphics, new code. Related: [[ura-struct-folder-style]], [[ura-constants-in-mod]].
