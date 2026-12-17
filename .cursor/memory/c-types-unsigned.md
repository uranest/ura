---
name: c-types-unsigned
description: libc protos in tests must use the real C signedness: size_t/strlen/malloc size/write count are u64, not i32/i64
metadata:
  type: feedback
---

`proto strlen(s i8[]) u64`, `malloc(size u64)`, `write(fd i32, ptr i8[], len u64) i64`. User noticed many signed/unsigned mistakes.

**Why:** repeated signed/unsigned errors in tests I wrote or moved.
**How to apply:** check every proto param/return against the C header before writing it.
