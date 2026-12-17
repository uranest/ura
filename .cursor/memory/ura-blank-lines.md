---
name: ura-blank-lines
description: "In ura code, separate related groups of statements inside a function with a blank line; don't pack bodies tight"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-21T02:47:52.713Z
---

Inside ura function bodies, put a blank line between groups of related statements (setup / checks / the work / the reply), the way a paragraph break reads. The user said on 2026-11-21, looking at the chat server's extras.ura: "the code looks close to each other, put some new line between sections that are related to each other".

**Why:** dense bodies are hard to scan; grouping shows the steps.
**How to apply:** every .ura file written or ported (projects/, ura-core, tests). C code keeps its own style (CLAUDE.md). Related: [[ura-struct-folder-style]].
