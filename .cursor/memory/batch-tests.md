---
name: batch-tests
description: "don't run the test suite after every small change; finish the whole change, then test once"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-11T14:22:13.509Z
---

Do not run tests after each small edit. Make all the edits first, then run the tests once at the end.

**Why:** the user interrupted a step-by-step verify loop (a full test run after each struct swap, 2026-12-11): too slow.

**How to apply:** on multi-step changes, at most a quick compile check when really needed; one full test run when the whole change is done.
