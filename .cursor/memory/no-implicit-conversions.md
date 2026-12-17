---
name: no-implicit-conversions
description: "ura converts types implicitly only for lossless integer widening (Zig rule, 2026-11-27); every other conversion is written with `as`"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T08:40:26.374Z
---

ura has no implicit conversions except one: lossless integer widening (decided 2026-11-27, Zig rule). `i8 → i32`, `u8 → u32`, `u8 → i16` are inserted by the compiler (`codegen_as` → `ucg_cast`, sext/zext). Not allowed implicitly: narrowing (`i32 → i8`), signed to unsigned (`i8 → u32`), `u8 → i8`, `bool → int`; those need `as`.

Everything else stays explicit, as the user said on 2026-11-21 ("never use any implicit thing. never"): no compiler-inserted `.data`, no automatic `operator as` at call sites, no lowering of String/Array parameters. A conversion is written: `strncmp(a as char[], b as char[], 3)`.

**Why:** explicit code shows what crosses into C; lossless widening can't lose a value, so the user allowed it after seeing `y i32 = x` (x i8) rejected.

**How to apply:** only the widening rule is implicit; any other feature that would change a value's type without the user writing it: propose the explicit form. Related: [[types-not-names]], [[ura-string-array-not-raw]].
