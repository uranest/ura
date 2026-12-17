---
name: never-name-place
description: never use the word "place" in a variable or function name in ura code (is_place, same_place)
metadata:
  type: feedback
---

Never name a variable or function with "place" (is_place, same_place).

**Why:** user said "i said million time never use place as a name" after is_place appeared in the ADDR codegen.

**How to apply:** pick a concrete name (is_addressable, is_aligned); scan new code for "place" before showing it. See [[consistent-names]].
