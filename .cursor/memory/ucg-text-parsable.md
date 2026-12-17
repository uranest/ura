---
name: ucg-text-parsable
description: the ucg text format must stay parsable with readable keywords, so ucg can become its own language later
metadata:
  type: project
---

The ucg text (what `-ucg` prints) is a real syntax, not just a debug dump: one instruction per line, a readable keyword first (`declare`, `assign`, `return`, `fn ... :` / `end`) or `tN = <op> ...` for a result. Every new instruction must follow it.

**Why:** the user may turn ucg into a separate programming language later, so a parser for the text must stay easy to write (no ambiguous forms, no printer-only decoration).

**How to apply:** when adding an instruction to `ucg_text`, give it a readable keyword and a fixed operand order; keep literals as `<value> <type>`; keep names and temps distinguishable. Colors and line numbers belong to the printer only, never the syntax. Related: [[analyze-before-codegen]].
