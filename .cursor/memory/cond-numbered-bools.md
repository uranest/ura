---
name: cond-numbered-bools
description: "an if condition with && or || becomes `bool condN = ...; if (condN)`, numbered from cond0 per function"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-14T22:38:40.044Z
---

An `if` whose condition has `&&` or `||` is written as a numbered bool first: `bool cond0 = a && b; if (cond0)`. A long one is chained: `bool cond1 = cond0 || c;`. Numbering starts at cond0 in each function and keeps counting (cond3, cond4 for the next if).

**Why:** the user rewrote my `is_open || type == X` form this way ("this is much better"), then asked for cond0, cond1, cond2 over the whole codebase for bool checks.

**How to apply:** all new code. Swept over main.c on 2026-12-11 for plain `if (...)` lines; left alone on purpose: `else if` chains, `while`/`for` conditions, `return a && b`, and bools that already have a meaning name (has_dot, is_common). Single-meaning pass/fail bools in assert_* still use `ok` ([[bool-ok-naming]]). Related: [[refactor-lessons]].

2026-12-14: a long line that joins two tests is ALWAYS split into 2 bools, `return a && b` included (this narrows the "left alone" list above). User: "long lines like this should be split to 2 boolean variables alwaaaays", on `return left->declared == right->declared && strcmp2(first->name, second->name);`.
