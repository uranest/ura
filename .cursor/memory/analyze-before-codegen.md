---
name: analyze-before-codegen
description: "the compiler pipeline must have an analyze pass between parse and codegen; analyze decides everything (names, types, errors), codegen only emits ucg"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T20:21:25.228Z
---

The rewrite's pipeline is tokenize -> use -> parse -> **analyze** -> codegen. Analyze resolves every name (variables, fns, structs, captures), decides types and reports every error; codegen is a flat switch that reads what analyze stored on the nodes and calls `ucg_*`, with no lookups and no checks.

**Why:** the user was angry (2026-11-27) that the rewrite skipped analyze and put lookups, closures, struct-or-array decisions and type checks into codegen: "it's the one that clears the path for codegen because I don't want to handle complex logic in codegen".

**How to apply:** any new feature first decides in analyze and stores the result on the node; never add a lookup or a check to codegen. Related: [[rewrite-plan]], [[compiler-c-style-2026-11]].
