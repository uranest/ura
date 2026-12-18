# Status (2026-12-16, evening)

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
| M13 | packages: `use "@/name"`, `ura.lock`, `ura install / update / remove / list` |
| spec | `spec` (tagged union), build, `match` with names, clean of the stored case |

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

- Libs: published only under `uranest/{core,math,posix,graphics}`. `make dev` links
  `~/.ura/deps/<name>` → `~/.ura/deps/<name>@0.0.1`. Sample apps stay in `projects/`
  (calc, donut, chatroom, Raytracer) and pull deps via `ura.lock`.
- Packages: `ura.lock` next to the first file, one line per package
  (`dep <name> <version> <url> <commit>`), read once into `ura.locks`. Packages live in
  `~/.ura/deps/<name>@<version>`. `ura -help` explains everything with examples, in color.
- Struct literals `{x: 1, y: 2}` (or `{x = 1}`): the type comes from the place
  (`set_literal_type`), missing attributes are 0, a hidden `attr` variable is filled.
- Every `alloca` goes to the top of its fn (`llvm_alloc`, from `old.c`): a variable in a
  loop no longer grows the stack each pass.
- `&&` / `||` and `and` / `or` are one token each (`AND`, `OR`); errors print what was
  written. `fn f() void:` is the same as `fn f():` (`ret_type` NULL).
- `Array<T>` has `size()` too (same number as `.size`).
- `spec` (errors and "no value" are values, no try/catch, no null for ura values):
  `spec Age: ok(value i32), empty()`. Each case is written like a fn and built like a
  call: `Age::ok(5)`. Layout `{ i32 tag, [n x word] room }`, the room sized and aligned by
  the biggest case (LLVM data layout). `match a: case ok(v):` tests the tag; names are refs
  into the value (no copy); a match may leave cases out. A spec cleans only the case it
  holds (`codegen_clean_spec`); copying one whose case needs a clean is an error. No
  `Result`, `Option` or `?`: each fn declares its own spec (user's choice). Tests 101-119 in
  `07-language`. try/catch/throw are removed.
- Pending sweep: 454 of 702 pending tests moved or dropped as duplicates (scanner in the
  session scratchpad: compile each entry, check `// error`, `// stdout`, `// expect`).

## Open problems

Deep error checks are for later (features come first).

1. No error for: a template used outside its scope, `operator =` taking its right side by
   value.
2. No runtime check for divide by zero or stack overflow.
3. ~~malloc-item drop garbage~~ — raw `T[]` slot assign skips clean; prefer `calloc`/`Heap`
   / `Array<T>` for droppable items.
4. `/` and `%` on `i256` — unreproducible on current LLVM 12 (kept listed if it returns).
5. ~~`$"..."` as `i8[]` frees~~ — rejected on assign/return; use `String`.
6. ~~`unic` prints as a number~~ — done (141). Sized arrays `i8[40]` still not ported.
7. ~~LLVM verifier~~ — `LLVMVerifyModule` after compile.
8. ~~A `&` attribute can't be read through (`box.at.x`).~~ Done: unwrap REF in DOT / `codegen_dest`, method recv drops extra `&`.
9. ~~String thin.~~ Done: `+` `+=` `==` `!=` `<` `>` , transforms, `create`, `to_int`, `compare` (tests 163-165).
10. ~~`Mem<T>` + `Heap<T>` double-instantiate.~~ Done: `parse_instance` remembers every top name for the suffix.

## Watch out

- Autosync on logout commits everything, also `src/main`, `src/main.ura`, `src/main.ll`,
  `src/main.ucg`, `src/main.ast`. Unstage them before a real commit.
- `dev` history was rewritten (2026-12-16) to remove the `created:` / `updated:` header
  lines. `origin/dev` still has the old history: the next push needs `--force-with-lease`
  after the user agrees. Backup: `/goinfre/mhrima/ura-history/dev-before-header-clean.bundle`.
- A change in `ura-libs/core` changes the recorded ucg / LLVM of every test that uses core:
  re-record and check that only lines were added.
- `opt-12 -verify -disable-output file.ll` finds bad IR when LLVM crashes in its passes.

## Next

Pending cleared. M11 FN_TYPE + sized arrays parked. Next: 42libft rewrite / CLI.

- A done; Array `reserve`→`Heap`; `Arena` bump allocator (chunked).
- Bugs: format/`i8[]` reject; LLVM verify; raw `T[]` assign no clean.

- `os::argc` / `os::argv` (`ura::argc`/`argv` → `Array<String>`); `io::input` readline-style.
  Tests: `05-modules` 034, `06-builtins` 049–050. `move_inits` no longer double-cleans
  assigned mod globals.
- Pending m07/m08 adapted → `07-language` 168–171; rest of pending deleted.

Later: M11 builtins and function values (`FN_TYPE`), sized arrays `i32[5]`
(`STACK_ALLOC`), `ura run`, shell completion (prod), M14 remove `old.c`.

**Handoff (other laptop):** full state + feedback in `.cursor/HANDOFF.md`.

Done this slice (2026-12-18): `-san` / `-O*` + LLVM passes; `ura init` /
`ura install` + project `deps/`; package-local dep symlinks; Dreaming hello;
`io::` ANSI colors in core; unknown-flag help lists build flags.

Later:
5. `ura -live`: watch the `.ura` tree, recompile on change (nodemon-style).
6. Shorter specs: aliases / `define` so `Maybe<i32>::none()` is not typed every
   time (e.g. `define none = Maybe<i32>::none`, or a shorter call form).
7. Template type inference from context: `a Maybe = ...` when the place already
   fixes `T` (same idea as struct / spec literal inference; overlaps Next item 1).
8. Spec room: STRUCT bodies before SPEC sizing (fixed 2026-12-18) — keep in
   mind if LLVM layout bugs return.
9. Shell completion (zsh/bash) shipped with install + hooked in `make dev`.
