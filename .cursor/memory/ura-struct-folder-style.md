---
name: ura-struct-folder-style
description: "Prefer one file per type/area; do not split methods/operators into tiny use trees"
metadata:
  node_type: memory
  type: feedback
  modified: 2026-12-18
---

**Simplicity over complexity.** Do not split a struct into `x.ura` + `x/methods.ura` + `x/operators.ura` just for layout.

Put attributes, `pub fn create`, methods, and nearby operators in **one file**. Area packages (posix net/fs/process/time) are one `.ura` each. Keep `cstd/` as many small proto files (C surface).

Old Vec3 folder split is retired for ura-lang libs (2026-12-18).
