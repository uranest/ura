---
name: collector-param-first
description: "a function that fills a list takes that list as its first parameter, e.g. sizes_of(sizes, node)"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T13:41:23.778Z
---

When a compiler function collects results into a list it is given (a Node used as a list, an expand array), the list is the first parameter and the input comes after it: `sizes_of(Node *sizes, Node *node)`, not `sizes_of(node, sizes)`.

**Why:** the user corrected `sizes_of(node, sizes)` to `sizes_of(sizes, node)` (2026-11-27, stack arrays of structs).

**How to apply:** new collector functions in src/main.c and src/ucg.c; mention it when an existing one (like `codegen_closure(fn, locals, node)`) breaks the rule instead of silently changing it. Related: [[compiler-c-style-2026-11]].
