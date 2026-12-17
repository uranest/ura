---
name: errors-in-assert-c
description: "in the rewrite, error checks belong in src/assert.c (assert_* functions), not inline in main.c"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-28T02:35:32.643Z
---

src/assert.c stays in the rewrite and will hold the error checks as assert_* functions. Analyze and the parser call them; the checks themselves don't live inline in main.c.

**Why:** the user said (2026-11-28) the checks "make the codebase huge" when they sit in the code; keeping them in assert.c keeps main.c small and readable. assert.c today still holds the old compiler's asserts.

**How to apply:** never delete src/assert.c; when adding a new error to analyze, propose an assert_x in assert.c. The add_error calls written inline in the rewrite's analyze should move there in a later step. Related: [[analyze-before-codegen]], [[refactor-lessons]].
