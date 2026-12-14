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
- `$"..."` format strings: built-in types by the compiler, others through `operator $`.
  `char` prints as a letter. `String`, `io::out` / `io::err` and wide integers are in
  `src/utils.ura`.
- A struct with no `operator $` prints its attributes; a `&` attribute prints as `&T`.
- String literals are program data (writable, shared between runs of the same line).
- `operator []` returns `&T`, so `b[i]` reads and writes.
- Templates can hold operators that name `Array<T>`; `as` takes any type, arrays too.
- `drop(x)` drops one value and clears it. A `for` variable is dropped.
- `src/utils.ura` has `Array<T>`: `push`, `[]`, `for x in`, drops its items.
- `[]` is no array; reassigning drops the old value; `a & b` is bit and.
- LLVM features report: `LLVM_RAPPORT.md`.
- Compiler crashes from the pending tests are fixed.
- All suites pass except one nested-function test in `01-basics` (expected until M11).
- M7 (core lib: Array, String, io, memory) is parked.

## Open problems

Deep error checks are for later (features come first).

1. No error for: a template used outside its scope, `operator =` taking its right side by
   value.
2. No runtime check for divide by zero or stack overflow.
3. Storing into an item of `malloc`ed memory drops garbage. Use `calloc` for droppable
   items, and clear grown memory.
4. `/` and `%` on `i256` crash LLVM 12.
5. A function returning `$"..."` as `i8[]` returns freed memory. Return a `String`.
6. `unic` prints as a number. Sized arrays `i8[40]` are not ported.
7. The LLVM verifier is never called.
8. A `&` attribute can't be read through (`box.at.x`).

## Next

Features first. Most pending tests use `use "@/core"`; the core library symlinks in
`ura-libs/` point to `~/.ura/deps`, which does not exist here.

Later: `String` inherits from the `Array<char>` template (`struct String from Array<char>`).
Next is `from` in the compiler.

Then: M10 try/catch/throw with the memory redesign, M11 builtins and function values,
M12 CLI and optimize, M12b VS Code extension, M13 dependencies, M14 remove `old.c`.

Wait for M13 (`ura.lock`):
- the `-help` text still describes `ura.conf` and `ura deps`;
- the check for a `link` library that is not installed, which likely goes through `ura.lock`.

395 tests are still in `tests/pending`; most need the core library.
