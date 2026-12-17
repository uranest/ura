---
name: errors-via-assert
description: every error message is created inside an assert_* function (assert_error, assert_error_at, assert_true); never raw ucg_error/ucg_token/ucg_help
metadata:
  type: feedback
---

No raw `ucg_error`/`ucg_token`/`ucg_fail`/`ucg_help` outside the assert core. Use `assert_error(token, msg, fix)`, `assert_error_at(file, s, e, msg, fix)`, `assert_true(ok, token, msg, fix)`; reuse them to shrink assert_* functions (`return assert_error(...)`).

**Why:** user wants one place that makes errors and smaller assert code.
**How to apply:** new error checks become/extend an assert_* function.
