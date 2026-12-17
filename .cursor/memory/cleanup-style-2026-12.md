---
name: cleanup-style-2026-12
description: how the user wants cleanup and comments done in the compiler: merge copies, no extra layers, short plain comments
metadata:
  type: feedback
---

- Big multi-job functions are fine (one switch / one walk). Merge near duplicates with a
  parameter or a table row. Keep `goto` for one exit label.
- User rejected new structs and macros that only add a layer (`struct Output`, `prepend`).
  Use a table or a plain function.
- Comments: short, plain English like the user writes, 1 to 5 lines, a tiny example or
  pseudo code. No long prose, nothing that reads like AI text.
- Show the whole design first (also the clear/free of lists) before editing; think about
  edge points like "empty the list" in the first design, not after.

**Why:** user said the comments "look more like AI generated", and that a late clear line was
something I should have thought of earlier. User feels code is sometimes added "just to make
it work" instead of a clean pattern.

**How to apply:** before each step check: is there an existing pattern? Does it shrink the
code? Say what is not checked. See [[less-code-reusable]], [[same-paradigm]].
