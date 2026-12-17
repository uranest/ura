---
name: consistent-names
description: "one name per concept across the compiler code; repeated simple names (token0, token1, tmp) are fine when the code stays readable"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T20:21:30.571Z
---

Variable and function names in src/main.c, src/ucg.c and src/includes must be consistent: the same thing always has the same name, and there should be few distinct names. Simple numbered or generic names like `token0`, `token1`, `token2`, `tmp` are acceptable as long as the code stays readable.

**Why:** the user noticed "too much names" in the rewrite (2026-11-27) and asked for a full scan.

**How to apply:** when writing code, reuse the name already used for that concept instead of inventing a synonym; after the analyze refactor, scan the codebase and propose a rename table before changing anything. Related: [[compiler-c-style-2026-11]].
