# Status (2026-12-14)

## Goal

Rewrite the compiler from `src/old-code/old.c` into `src/main.c`, `src/assert.c` and
`src/header.h`, milestone by milestone, with better code. Plan:
`~/.claude/plans/optimized-beaming-magpie-of-1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5.md`.

## Done (branch `dev`)

| milestone | content |
|---|---|
| M0 to M5 | tokenizer, parser, analyze, codegen, variables, ops, functions, arrays, structs, methods |
| M6 | `use`, `mod`, `link`, `@if` macros, `ura::line`, templates, `sizeof`, `typeof` |
| M8 | enum, match, operators on structs, `for x in v` |
| M9 | `operator drop`, `operator =`, copy and move, `pub fn` + `::`, globals dropped |

- Floats work: literals, math, compare, negate, casts, `...` argument promotion.
- The backend follows `old.c`: `llvm_op` with four tables, `ucg_op` as the builder.
- All `assert_*` functions are in `src/assert.c`.
- Compiler crashes from the pending tests are fixed.
- All suites pass except one nested-function test in `01-basics` (expected until M11).
- M7 (core lib: Array, String, io, memory) is parked.

## Open problems

1. `ucg_drop_until` looks up `main` and modules inside codegen.
2. "already declared" is two long functions and lost the `old.c` help line.
3. `assert_true` is never called.
4. Names against the rules: `is_mark` (tokenize_number), `temps` / `is_temp` / `temp:`
   (ucg printer). Some functions were added without asking for names.
5. No error for: `return` at top level, `&f()`, a `link` library that is not installed,
   a template used outside its scope, `operator =` taking its right side by value.
6. No runtime check for divide by zero or stack overflow.
7. Reassigning a struct that needs a drop does not drop the old value.

## Next

Fix 1 to 5 one small step at a time (ask before commit).

Then: M10 try/catch/throw with the memory redesign, M11 builtins and function values,
M12 CLI and optimize, M12b VS Code extension, M13 dependencies, M14 remove `old.c`.

396 tests are still in `tests/pending`; most need the core library.
