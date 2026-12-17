---
name: no-multiline-calls
description: "C style: a call or declaration never spans lines; put the arguments in named locals so it fits one line"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-11T16:44:54.205Z
---

A function call or declaration must fit on one line (.clang-format ColumnLimit 87). When it does not, save the arguments in short named locals (`s`, `e1`, `e2`, `buff`, `file`, `level`) first. Never split arguments over several lines.

**Why:** user, 2026-12-11, about `ucg_add(` with 4 argument lines and `ucg_help(` wrapped: "i hate when i call a function that takes multiline in the call or declaration".

**How to apply:** before showing code, scan for lines ending in `(` and for lines over 87 columns. Long help/usage text made of string literals is the one exception. Related: [[compiler-c-style-2026-11]] (named locals instead of long lines), [[consistent-names]].
