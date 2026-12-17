---
name: refactor-lessons
description: "what the user fixed by hand on 2026-11-23 after Claude's assert.c / _fprint refactor (commit 88fc542); read before any C refactor"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-23T20:47:30.803Z
---

The user rewrote Claude's refactor by hand on 2026-11-23 ("a lot of brocalage solutions", commit `88fc542`). What was wrong and the pattern the user wants instead:

1. **Splitting a condition must keep its short-circuit.** `bool x = is_math(v) && is_numeric(type_of(v->left))` was split into `bool l = is_numeric(type_of(v->left));` computed before the `is_math` guard, so `type_of(NULL)` crashed. Only hoist an expression into its own bool when it is safe without the guards in front of it; otherwise keep the guard inside it (`bool l = is_math(v) && ...`) or use an early return.
2. **No recursion through the function being implemented.** `_fprint` (the engine behind `format`) called `format(...)` to build its spec string, so `format` → `_fprint` → `format` looped until the stack overflowed. The user's fix: a local `char spec[128]` filled with `snprintf`. Inside a printer or allocator, use only lower-level calls.
3. **A long function becomes an orchestrator of named steps.** `assert_operation` was split into `assert_assign_operation`, `assert_ref_initialization`, `assert_struct_operation`, `assert_math_operation`, `assert_bitwise_operation` (each returns `bool`, true = ok, guard first: `if (!is_bitwise || ...) return true;` then the error) plus `is_assign_operation` / `is_compare_operation`. The orchestrator reads like a book: `if (!assert_math_operation(node, left_type, right_type)) return;`, with local aliases (`Node *left = node->left; Type op = node->token->type;`) and blank lines between steps.
4. **Single-use helpers that only wrap one expression get inlined** (`is_operation(type)` became `bool is_op = precedence[type] && precedence[type] < precedence[AS];` at both call sites).
5. **Group related enum values on one line** in `includes(...)` and multi-label cases (`ASSIGN, ADD_ASSIGN, SUB_ASSIGN,` / `MUL_ASSIGN, DIV_ASSIGN, MOD_ASSIGN,`), not one per line, and group table rows with blank lines and a short comment (`// macros`).
6. **Wrapped ternary or long assignment:** `if/else` into a local (`Ucg *stmt = NULL; if (...) stmt = ...; else stmt = ...;`), or compute into a local first (`Ucg *ucg = ucg_struct_value(...); node->token->ucg = ucg;`).

**Why:** each of these cost the user hours of debugging or hand-fixing.

**How to apply:** before reporting any C refactor, check every hoisted bool for a lost guard, check that no helper calls back into the function it serves, and prefer named step functions plus blank lines over one long function. See [[same-paradigm]], [[bool-ok-naming]].
