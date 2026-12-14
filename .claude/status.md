# Status (2026-12-14)

## Goal

Rewrite the compiler from `src/old-code/old.c` into `src/main.c` + `src/header.h`,
milestone by milestone, with better code. Plan:
`~/.claude/plans/optimized-beaming-magpie-of-1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5.md`.

## Done and committed (branch `dev`, last `5f107ae`)

| milestone | content |
|---|---|
| M0 to M5 | tokenizer, parser, analyze, codegen, variables, ops, functions, arrays, structs, methods |
| M6 | `use`, `mod`, `link`, `@if` macros, `ura::line`, templates, `sizeof`, `typeof` |
| M8 | enum, match, operators on structs, `for x in v` |
| M9 | `operator drop`, `operator =`, copy and move, `pub fn` + `::`, globals dropped |

- All error messages go through `assert_*` functions.
- Tests are in `tests/NN-name/`, recordings per file.
- M7 (core lib: Array, String, io, memory) is parked.

## Not committed

`src/main.c`, `src/header.h`, `tests/01-basics` recordings:

- Fixes for compiler crashes and missing errors: missing names, missing values, trailing
  comma, duplicate names, struct containing itself, unary on wrong types, use before
  declaration, void result used, bool never widens, long character literal.
- `foo(True)` now picks `foo(bool)` (two recordings changed).
- Float support (literals, math, compare, negate, casts, `...` promotion). It builds.
  The suites were NOT run after it. One line is 88 columns.

Last full run, before the float edit: every suite passed except one nested-function test
in `01-basics` (expected until M11). 451 pass, 1 fails.

## Open problems

1. Float backend does not follow `old.c`. Port `llvm_op` (four tables),
   `llvm_is_float`, `llvm_cast`, `llvm_neg`, with the typedefs in `header.h`; add
   `RealPredicate`. Include f16, f80 and f128 as floats.
2. `a &= 2.0` on an `f64` compiles with no error.
3. `ucg_drop_until` looks up `main` and modules inside codegen.
4. "already declared" is two long functions and lost the `old.c` help line.
5. `assert_true` is never called.
6. Names against the rules: `is_mark` (tokenize_number), `temps` / `is_temp` / `temp:`
   (ucg printer). About 15 functions were added without asking for names.
7. `&f()` should be an error; `return` at top level should be an error.
8. Array size that is not an integer crashes; `-2.5` into `f32` crashes without floats.
9. No error for a `link` library that is not installed.
10. A template declared in a function is visible outside it.
11. No runtime check for divide by zero or stack overflow.
12. Reassigning a struct that needs a drop does not drop the old value.

## Next

Fix 1 to 6 one small step at a time, run the suites, then commit (ask first).

Then: M10 try/catch/throw with the memory redesign, M11 builtins and function values,
M12 CLI and optimize, M12b VS Code extension, M13 dependencies, M14 remove `old.c`.

About 396 tests are still in `tests/pending`; most need the core library.
