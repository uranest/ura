---
name: recursion-ok
description: "prefer a recursive shape when it reads simpler than a loop that walks a chain (if/elif/else, nested nodes)"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T22:38:06.563Z
---

When a check or walk can happen naturally while recursing (each node checks itself), prefer that over a separate loop that walks to the end of a chain.

**Why:** the user said "recursive approaches are sometimes easy to read and understand", after the missing-else check moved from a `while (last->next)` loop into analyze_block's own recursion over `node->next` (2026-11-27).

**How to apply:** when proposing code that walks linked nodes (next chains, base chains), consider whether the existing recursion already visits them. This is not the same as "no recursion via format" in [[refactor-lessons]].
