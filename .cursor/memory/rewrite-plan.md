---
name: rewrite-plan
description: "plan, decisions and current state (2026-11-27, commit 81f24c8) of the ura-lang compiler rewrite in src/main.c + src/ucg.c; what is done, the agreed next step (#9 value forms), open questions"
metadata:
  node_type: memory
  type: project
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T14:15:43.473Z
---

The compiler is being rewritten from scratch in `src/main.c` + `src/ucg.c` + `src/includes/*.h`; `src/old-code/old.c` is the old bloated version, reference only. Branch `refactor`, last commit `81f24c8` (pushed up to `8d7e636`; everything after is local, push only when the user says).

Order (user decision 2026-11-27): plain compile end to end first (`ura main.ura` builds `./main`), feature by feature. `ura init`, ura.conf (`ura run`) and deps come after.

**Done in the rewrite (each tested, exit 42):** tokenizer (joined strings, /* */, exponents 1e40), use/paste once-rule, parser, ints/floats/uints/bool, casts `as`, ops with lossless widening on both sides, literal fit checks, if/elif/else, while, break/continue, fns/params/calls, proto, strings as char arrays, structs (attrs, p.x, by value), indexing a[i], stack arrays as values `a i32[][] = i32[2][3]` and `Point[3]` (a size in a type is an error), array literals `[1, 2]` (nested, empty with a target type), if as a value + inline `if a: x else: y`, local fns + closures (hidden ref params, `codegen_closure` pre-walk, `main.other.down` names), return outside fn error, struct-name variable error.

**Codebase shape (after the cleanup pass the user asked for):** one `codegen(Node *node, Ucg *type)` (expected type flows down; widen + `check_type` once at the end); `codegen_number`/`is_literal`; `find_node(type, name)` (unwraps ASSIGN), `find_variable(node)` (ID/DOT/ACCESS locations, captures), `find_scope(type)`; `parse_type(token)` is the only bracket parser; `sizes_of(sizes, node)` + `codegen_stack_array`; all three switches (`parse_prime`, `codegen`, `llvm_compile`) in Type-enum order; no `: NULL` ternaries.

**Agreed next step, shown but NOT applied (user went to sleep):** #9 value forms: `ucg_is_location(ucg)` (VAR PARAM ACCESS POINT_TO, ATTR if its base is); `ucg_load` of a value returns it; ATTR on a value = `LLVMBuildExtractValue`; ACCESS on a value = one GEP on the pointer; `find_variable` takes a non-name base through `codegen(base, NULL)`; assigning to a value is an error; `parse_fn` accepts a struct return type (ID). Test: `make().x + make().y + [0, 10][1]` = 42. Wait for "go" before applying.

**Then (in TODO.md):** rename `ura::argc ura::argv ura::line ura::filename ura::function` to `@argc @argv @line @filename @function` (user wrote "@args", read as @argc); anonymous structs `{q i32, r i32}` (literal `{q: 1}`, destructure by name, structural equality), heap `new` (HEAP_ALLOC, no auto free, drop), tests for the shorthand if, test reorganization (move unimplemented tests to tests/pending, remove `a i32[3]` declaration tests, let the user run `tests`).

**Done after 81f24c8, committed as `c5ad82b` (amended with TODO.md and .claude/CLAUDE.md, force-pushed to origin/refactor; everything is pushed):** `Ucg *ucg` moved from Token to Node (`node->ucg`; `codegen_capture` now reuses the outer token); `va_end` in `includes`; a local fn inside a block is named `parent.<block line>.name` (`main.3.add`).

Literals (user decision): ura checks an integer literal with `fits_int` against the target; constant math (`1 << 200`) is not done in C, later via LLVM constant folding.

CLI / deps design (later): `ura main.ura` ignores ura.conf, `@/x` from `$HOME/.ura/deps` with a warning; `ura run` loads ura.conf; `ura install a b c` (version 0.0.1 default, reuse `$HOME/.ura/deps/<name>/<version>`, clone from github.com/ura-computing, symlink `@ura-deps/`, append `@dependency`); `ura add <name> <url> [version]`; `ura init` writes ura.conf + hello world.

**Why:** the old code got messy; the user wants a small, linear, consistent compiler built one tested feature at a time.

**How to apply:** start the next session from the #9 proposal; test with `src/main.ura` (one file, previous tests commented out) plus the scratch tests; propose 3-4 changes, wait for "go" ([[compiler-c-style-2026-11]], [[small-edits-wait]], [[build-workflow]], [[null-default-then-if]], [[collector-param-first]]).
