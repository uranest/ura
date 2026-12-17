---
name: one-main-found
description: "2026-12-17: do not mark each return with is_top; one ura.main_found"
metadata:
  node_type: memory
  type: feedback
---

The user called `Token.is_top` a bad design on 2026-12-17. Remember it.

A script `return` next to a real `main` is an error. Parse then pastes that script into `main`, so the two returns look the same.

Do not put a flag on each token to remember which return was the script. One field on `ura` is enough: `main_found`. The script returns are still in hand before the paste, so the error is reported there.

```
ura.main_found     the file has fn main
tops               the script returns, still in hand
```

A file with no `main` leaves `main_found` false. Its `return` is allowed, because the script becomes `main`.

**How to apply:** do not add `is_top` or a per-token mark for this. Use `ura.main_found`. Related: [[one-ref-flat-ifs]], [[errors-in-assert-c]].
