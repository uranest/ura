---
name: bool-ok-naming
description: "name a pass/fail bool `ok` (assert_true(bool ok, ...)), not cond or other vague names"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-23T16:08:48.411Z
---

Name a bool that says "this passed" `ok`: `void assert_true(bool ok, char *msg, char *help)`, `bool ok = is_version(text); if (ok) return;`.

**Why:** On 2026-11-23 the user saw `assert_true(bool ok, ...)` and said "i loved this one, use it in the code base, instead of cond or weird name use bool ok".

**How to apply:** For assert_* checks and any success/failure flag, use `ok`. Rename `cond`-style or vague bool names to `ok` when touching that code. Other bools still follow the `is_x` / `has_x` families.
