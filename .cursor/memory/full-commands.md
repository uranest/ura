---
name: full-commands
description: "command blocks for the user always start with cd to the absolute folder, ready to paste"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-23T16:12:13.719Z
---

Every command block given to the user starts with `cd <absolute path>` (for example `cd /goinfre/mhrima/workspace/ura-lang`) and holds every step, so it runs from any folder when pasted.

**Why:** On 2026-11-23 the user said "always give full command that cd to the directory etc..." after a block that assumed the repo root.

**How to apply:** Start each block with an absolute `cd`; chain with `&&` where a failure should stop the rest. No `# comments` in the block ([[no-comments-in-commands]]).
