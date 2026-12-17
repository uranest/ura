---
name: no-array-len
description: "ura has no `.len` on `T[]`; length lives in containers (Array<T>, String), never add it to the compiler"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-11T15:25:52.179Z
---

There is no `.len` field on `T[]`, and the compiler must not get one. A `T[]` carries no length. Code that needs a length, or a `for ... in`, uses `Array<T>` or `String`.

**Why:** the user built the containers precisely so arrays would not need `.len` (said 2026-12-11, when asked to choose a representation for it).

**How to apply:** if an old test or example uses `.len`, remove or rewrite it; do not implement it. Related: [[ura-string-array-not-raw]], [[ura-use-containers]].
