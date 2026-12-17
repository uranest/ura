---
name: index-not-star
description: "C style: read through a pointer with p[0], never *p"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-11T16:35:22.373Z
---

Never dereference a pointer with `*p` (`*at == ';'`, `while (*text)`). Write `p[0]`.

**Why:** user said "never dereference a pointer like this *at, use [] instead" (2026-12-11, in print_line of main.c). Same idea as the rest of their style: readable, one repeated pattern.

**How to apply:** in new C code use `at[0]`, `text[0]`, `digits[0]`. Declarations (`char *at`) and pointer arithmetic (`at + 1`) stay. Check own diff for `*name` reads before reporting. Related: [[same-paradigm]], [[compiler-c-style-2026-11]].
