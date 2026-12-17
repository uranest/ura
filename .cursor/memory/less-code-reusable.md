---
name: less-code-reusable
description: prefer smaller reusable code (tables, one function doing several jobs), nothing hardcoded; refactor is fine if it shrinks and stays readable
metadata:
  type: feedback
---

The user wants lean code: reusable parts, one part doing several jobs without hardcoding, as little code as possible. Refactoring existing code is fine as long as it gets smaller, cleaner and readable.

**Why:** "quantity does not mean quality" (2026-12-14), said while I ported llvm_op.
**How to apply:** before adding code, look for a table or an existing function that covers it; after a change, check whether it grew more than needed. See [[backend-op-tables]].
