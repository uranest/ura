---
name: string-from-array
description: core String should later inherit from the Array<char> template (struct String from Array<char>)
metadata:
  type: project
---

Later, ura's `String` should be `struct String from Array<char>` instead of its own data/size struct (user, 2026-12-14). Needs `struct A from B` inheritance with templates in the compiler (not ported yet) and a working `Array<T>`.

**How to apply:** the plain `String` (in src/utils.ura, where `Array<T>` will also go) written for testing `$` is a first step; do not grow it into a second Array. Related: [[no-virtual-methods]], [[ura-string-array-not-raw]].
