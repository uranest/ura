---
name: no-code-for-later
description: "port steps contain only what the current step needs; no parameters, fields or helpers added for a later milestone"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-11T16:03:22.136Z
---

Write only the code the current step uses. No parameter, field, case or helper that a later milestone will need; rewrite the function when that milestone comes.

**Why:** 2026-12-11, in the old.c -> main.c port I added an `expected` parameter to `ura_analyze` for literals, though only `return 42` existed. User: "i don't want to write extra code just because i need it later, i want to keep my thought chain clean like i'm writing the code manually myself". Rewriting later is fine for them.

**How to apply:** before showing a step, check each line against "does a test of this step run it". Cut it if not. Related: [[small-edits-wait]], [[same-paradigm]].
