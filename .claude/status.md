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

Deep error checks are for later (features come first).

1. No error for: a template used outside its scope, `operator =` taking its right side by
   value.
2. No runtime check for divide by zero or stack overflow.
3. Storing into an item of `malloc`ed memory drops whatever bytes are there. It matters for
   a future `Array<String>`.

## Next

Features first. `$"..."` format strings and `io` block most pending tests; the core
library symlinks in `ura-libs/` point to `~/.ura/deps`, which does not exist here.

Later: `String` inherits from the `Array<i8>` template (`struct String from Array<i8>`).
This needs `from` in the compiler and `Array<T>` first.

Then: M10 try/catch/throw with the memory redesign, M11 builtins and function values,
M12 CLI and optimize, M12b VS Code extension, M13 dependencies, M14 remove `old.c`.

Wait for M13 (`ura.lock`):
- the `-help` text still describes `ura.conf` and `ura deps`;
- the check for a `link` library that is not installed, which likely goes through `ura.lock`.

395 tests are still in `tests/pending`; most need the core library.
