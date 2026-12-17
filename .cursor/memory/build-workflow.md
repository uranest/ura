---
name: build-workflow
description: "since 2026-11-27 ura-lang builds through the Makefile + lua (config/main.lua, config/tools/build.lua), not `source src/config.sh`"
metadata:
  node_type: memory
  type: project
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T06:11:14.478Z
---

`src/config.sh` is gone. The repo root has a Makefile: `make install`, `make check`, `make dev` (opens bash with `config/dev.bashrc`, which loads `config/config.sh`; its `build` runs the lua tools in `config/tools/`, e.g. `build.lua`). `make dev LLVM=12` pins an LLVM version. The user runs `build` from inside that dev shell (works from `src/` too).

**Why:** the user said on 2026-11-27 "i no longer use config.sh i have makefile and lua"; `.claude/CLAUDE.md` section 4 is outdated on this.

**How to apply:** give build commands as `make dev` then `build`, never `source src/config.sh`. See [[full-commands]].
