---
name: compiler-c-style-2026-11
description: "C rules for the ura-lang rewrite (2026-11-27): fewer bigger functions, ucg/ura split, ura_/ucg_ naming, no exit, ucg_error, print/eprint, no out-params"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T09:55:47.611Z
---

The user judged old.c "messy": too many tiny helper functions that could be fewer functions. The rewrite in src/main.c + src/ucg.c follows these rules (all from corrections on 2026-11-27):

Structure
- Prefer fewer, complete functions over many small helpers. Before adding a helper, check whether it can merge into an existing function (example: `new_file` + `open_file` + `find_file` + `add_file` became `ucg_find_file` + `ucg_open_file` + `ura_open_file`). Never a 1-3 line wrapper unless it removes real repetition.
- One scan loop instead of lookbacks / state machines (tokenizer: one `if/else` chain over the current char; joined strings: keep scanning while the next line starts with `"`).
- Split by owner: ucg.c = library work (files, errors, LLVM, link), never tokens or ura's AST; main.c = ura (tokenize, use, parse, codegen into ucg).

Naming
- ura pipeline steps / entry points: `ura_` prefix (`ura_tokenize`, `ura_open_file`, `ura_use_file`, `ura_parse`, `ura_codegen`, `ura_bin_name`); ucg library: `ucg_` (`ucg_open_file`, `ucg_find_file`, `ucg_emit_obj`, `ucg_bin`, `ucg_error`). Small helpers keep family names (`parse_x`, `new_x`). Ask for any new name first.
- In ucg.c functions that touch LLVM state, start with locals `Module mod = gb_ucg.module; Context ctx = gb_ucg.ctx; Builder lmb = gb_ucg.builder;` (and `TargetMachine machine = gb_ucg.machine;`) and use them.

Errors and output
- Never `exit()` in compiler code: `ucg_error(file, s, e, msg, help)` then `ucg_check_errors()`; `file == NULL` for CLI errors (prints msg + help only). Only system failures with no position (calloc, LLVM init) may still exit.
- Output only through `print` / `eprint` (fputs(format(...))), never fprintf/printf outside fmt.h.

C details
- Never pass a variable by pointer just to modify it; shared state lives in `ura` (`ura.line`, `ura.space`).
- Generic helpers go in `src/includes/*.h`, never duplicated.
- No `static inline` (generated protos.h is non-static).
- Use the descriptive union names of Node / Ucg (`node->to_ret`, `node->cond`, `ucg->to_dref`), never a generic `left` for something that has its own meaning; add a union alias when missing (that is not a new field).
- `append(ura.scopes, node)` and `ura.scope = node` always go together (codegen_block), and the pop restores `ura.scope`.
- Scope searches go backward from the innermost scope (`for (i = ura.scopes_count - 1; i >= 0; i--)` + return/break on the first hit), one `find_scope(type)` for loops / functions; loops nest.
- One name per concept across ura and ucg: function parameters and call arguments are both `params` (`fn.params`, `Ucg **params`), the Node field stays `node->args`.
- Lists that grow use the codebase's `expand(T, name); zero_init(name); append(name, x)` (count in `name_count`), never `arena_alloc(count + 1, ...)` plus an index.
- Strings are arrays in ucg: `ucg_string_value` = `ucg_array_value(char, len + 1)` with one char value appended per byte; `T[]` is ARRAY with count 0 (a pointer at LLVM level); types compare with `ucg_same_type`, no interning lists.
- `includes(type, A, B, NULL)`: the sentinel is `NULL`, never `0` (`-Werror,-Wsentinel` in main.c).
- Pass/fail bools are `ok`/`failed`; long conditions split into named bools.
- Variable names say what the value is (`expected_elem`, `got_elem`, `param`, `value`), never `a`/`b`/`x`/`tmp`; one concept keeps one name everywhere, and repeating that name across functions is fine (old.c's names were irrelevant and inconsistent).
- No long lines: put call arguments in named locals first (`Ucg *var = ...; Ucg *value = codegen(...); return ucg_assign(var, value);`), also inside switch cases (then the case gets braces).

**Why:** explicit corrections during the rewrite; the user wants a codebase much smaller and more linear than old.c.

**How to apply:** check every proposed C change against this list before showing it; apply in small edits and wait ([[small-edits-wait]]). Related: [[same-paradigm]], [[refactor-lessons]], [[rewrite-plan]].
