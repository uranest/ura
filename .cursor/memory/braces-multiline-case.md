---
name: braces-multiline-case
description: C switch cases and default with more than one line of body get { } braces
metadata:
  type: feedback
---

In C switches, a `case` or `default` whose body is more than one line is wrapped in `{ }`. One-line cases stay aligned in `// clang-format off` blocks.

**Why:** the user asked for it directly ("always use {} in case and default where there is more than 1 line").

**How to apply:** `case X: {` ... `break; }` in parse_prime, ura_analyze, ura_codegen, llvm_compile, fucg and any new switch.
