# Tests

## Layout

- `tests/NN-name/` holds few themed `.md` files (`basics.md`, `structs.md`, ...).
- Each `x.md` has `x.ucg.md`, `x.llvm.md`, `x.out.md` next to it.
- Test numbers are unique inside a folder.
- `tests/pending/` holds old-compiler tests not moved yet. It shrinks to empty.

## Commands (from the repo root)

- `lua config/main.lua tests <folder>`
- `lua config/main.lua record <folder>`
- `lua config/main.lua copy <file.ura> <folder>/<file> "<description>"`

`copy` restarts numbers at 001 in a new file. To continue the folder's numbers, create
the file with a placeholder section holding the last number, copy, then remove it.

## Moving a pending test

- Run it first. Move it when it passes or gives the same error as the old compiler.
- Remove it from the pending `.md` and from `llvm-ir.md`.

## Writing test programs

- C prototypes use the real C signedness: `strlen` returns `u64`, `malloc` and `write`
  sizes are `u64`. Check each one against the C header.
- No implicit anything except lossless integer widening.

## Leaks

- `tests` runs a program that calls `malloc`, `calloc`, `realloc` or `strdup` a second
  time under valgrind and fails the test on a definite leak or a bad access. `record` does not. Valgrind missing: no check.
- Write test programs that free what they allocate (`operator clean`). A test that leaks on
  purpose gets a line `// leaks: ok`.
