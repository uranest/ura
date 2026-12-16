# Status (2026-12-16)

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
| M9 | `operator clean`, `operator =`, copy and move, `pub fn` + `::`, globals dropped |

- Floats work: literals, math, compare, negate, casts, `...` argument promotion.
- The backend follows `old.c`: `llvm_op` with four tables, `ucg_op` as the builder.
- All `assert_*` functions are in `src/assert.c`.
- `$"..."` format strings: built-in types by the compiler, others through `operator $`.
  `char` prints as a letter. `String`, `io::out` / `io::err` and wide integers are in
  `ura-libs/core/core.ura`.
- A struct with no `operator $` prints its attributes; a `&` attribute prints as `&T`.
- String literals are program data (writable, shared between runs of the same line).
- `operator []` returns `&T`, so `b[i]` reads and writes.
- Templates can hold operators that name `Array<T>`; `as` takes any type, arrays too.
- `clean(x)` cleans one value and clears it. A `for` variable is dropped.
- `ura-libs/core/core.ura` (`use "@/core"`) has `Array<T>` like `std::vector`: `data`, `size`, `room` (2, 4, 8, ...),
  `push`, `pop`, `clear`, `reserve`, `front`, `back`, `[]`, `for x in`, copy, drops its items.
- `struct B from A and C:` (steps 1 and 2): `parse_from` is a token pass before parsing.
  It copies each parent body into the child (grandparents first, parent name becomes the
  child name, tokens get `is_inherited`). A child method replaces an inherited one with the
  same name and parameter types (`is_overridden`, `same_params`). Errors: `assert_parent`.
  Tests 093 to 095 in `07-language`. `same_type` compares struct names too, so it works
  before analyze.
- `[]` is no array; reassigning drops the old value; `a & b` is bit and.
- The language word `drop` is now `clean` (`operator clean`, `clean(x)`); C names too
  (`needs_clean`, `codegen_clean`, token `CLEAN`). Pending tests still say `drop`.
- Local functions (`fn` inside a fn): a call finds them in the enclosing scopes. Parent
  variables work: `find_declare` saves a `CAPTURE` node (fn + variable) in `ura.captures`
  (`capture`, read by `capture_from`); normalize adds
  one hidden `&` PARAM per capture, points the IDs at it, adds `&var` to every call, then moves
  the fn to the top level as `outer.name`. No closures or function values. The user owns the
  risk when the parent cleans or moves a captured value. Tests 057, 186, 187.
- `lua config/main.lua tests` also runs valgrind on each program (leaks fail the test;
  `// leaks: ok` allows one). All suites are leak free.
- New pass `ura_assert` (analyze -> assert -> normalize), in `assert.c`: one switch over the
  finished tree. It holds the checks that only read the tree: enum, unique, struct size,
  `pub`, `operator clean`, return, break/continue, `default` last, bool conditions, array
  items. Checks that gate analyze (`assert_found`, `assert_call`, ...) stay inline.
- New pass `ura_normalize` (analyze -> normalize -> codegen), step n1: it appends a `CLEAN`
  node (with `declared` = the variable) at every way out of a scope: end of body, `return`,
  `break`, `continue` (as children of those nodes). Codegen only emits them. Still in
  codegen: the clean of the old value on reassign. n2 is done: `new_hold` wraps a value
  that is not a variable (`&make()`, `make().id`, a call statement) in a `HOLD` node, and
  `new_clean` adds a `CLEAN` after the statement (`ura.holds`, shared values are held
  once). n3 (`for` / `match` / `+=` into normalize) is skipped: same code size, ucg output
  changes. n4 is done: normalize flattens each `mod` into the top-level list and names its
  members `mod.member`, so codegen has no `case MODULE` and no `ucg_module`.
- Node slot 2 now holds `right`, `next` and `declared` (a link, not a child); `fnode`
  prints no slot 2 for link kinds. `for x in it`: iterable in `left`, `in` fn in `declared`.
  Global variables are analyzed once; struct attributes still twice (a struct inside a
  function needs the second call, a "done" flag would fix it).
- `ucg_inst` numbers the registers (`ucg.numbers`, reset at each `FN_DEC`); `ucg_text`
  only prints.
- Cleanup (steps 7 and 7b): renames (`set_literal_type`, `convert_args`, `analyze_copy`,
  `codegen_*`, `has_ref_type`); `Type` and `to_string` come from `TYPE_LIST(NAME)`;
  `ucg_text` uses the `ucg_words` table; `main` loops the `stages` table for the flags and
  calls `ura_output` (`ast_text`, `ucg_text`, `llvm_text`); `parse_items` is shared by
  calls and array literals; `fmt` conversions are switches; `ura_parse` is one pass.
  Step 8: comments with a small example on the hard functions.
- LLVM features report: `LLVM_RAPPORT.md`.
- Compiler crashes from the pending tests are fixed.
- All suites pass.
- M7 (core lib: Array, String, io, memory) is parked.

- Libs: `ura-libs/<name>/` holds real files (only `core` for now). `make dev` links each one
  to `~/.ura/deps/<name>` (`_ura_link_libs` in `config/config.sh`), so `use "@/core"` reads
  them. Later each folder moves to its own repo with its history. Next: `ura.lock`.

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

## Watch out

- Autosync on logout commits everything, also `src/main`, `src/main.ura`, `src/main.ll`,
  `src/main.ucg`, `src/main.ast`. Unstage them before a real commit.
- Nothing of the `from` work is committed yet (the 2026-12-14 autosync commits were reset
  locally to `0c40228`; `origin/dev` still has them, so the next push needs
  `--force-with-lease` after the user agrees).

## Next

Features first. Most pending tests use `use "@/core"`; `ura-libs/core` now holds the
first part of it (`Array`, `String`, `io`). `math`, `posix`, `graphics` are still empty.

Now: `from` steps 1 to 3b are done (parent passes behind `&`, child clean calls the parent
clean). `from Array<char>` (with `<>`) parses with `use "@/core"`.
`String` is now `struct String from Array<char>` (own `push`, `pop`, `=`).

Later: `String` inherits from `Array<char>` (`struct String from Array<char>`; needs its
own push that keeps the trailing 0 for C), then struct literals `{ x: 1 }`.

Then: M10 try/catch/throw with the memory redesign, M11 builtins and function values,
M12 CLI and optimize, M12b VS Code extension, M13 dependencies, M14 remove `old.c`.

Wait for M13 (`ura.lock`):
- the `-help` text still describes `ura.conf` and `ura deps`;
- the check for a `link` library that is not installed, which likely goes through `ura.lock`.

392 tests are still in `tests/pending`; most need the core library.
