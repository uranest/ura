---
name: small-edits-wait
description: "never batch many functions in one edit; one small edit per step, then wait for the user to read it"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T09:22:24.028Z
---

When applying C changes, make one small edit (one function or one hunk) per step and stop for the user to read/approve it. Never write a whole feature (parser + codegen + main) in one large edit, even after a "go".

**Why:** on 2026-11-27 the user got angry ("wtf ???") because Claude added the whole parser/codegen (type_of, codegen_fn, codegen, ...) in one edit before the user had read any of it; the user had only meant to approve a naming change.

**How to apply:** (updated 2026-11-27, to save tokens) show the next 3-4 code changes together in one message as small code blocks, ask "go" once, then apply exactly those and stop. Never apply anything that was not shown first. After each implemented feature (once the user's test passes / they say next), `git add` only the compiler files (src/main.c, src/ucg.c, src/includes/*) and commit with a short lowercase message, no attribution; never the scratch .ura files or binaries in src/. Ask for names of new functions before writing them (the user rejected `exe_of`). Naming (2026-11-27, option A): pipeline steps / entry points of ura get the `ura_` prefix like ucg's `ucg_` (`ura_tokenize`, `ura_add_file`, `ura_use_file`, `ura_parse`, `ura_codegen`, `ura_compile`, `ura_bin_name`); small helpers keep family names (`parse_x`, `new_x`, `find_x`). In ucg.c, functions that touch LLVM state start with the locals `Module mod = gb_ucg.module; Context ctx = gb_ucg.ctx; Builder lmb = gb_ucg.builder;` and use those, never `gb_ucg.x` inline. Related: [[one-step-at-a-time]], [[user-writes-code]].

Repeated 2026-12-11 (M3a, calls and params): a design of 9 new functions shown as one "go" was too much ("you did add too much functions all at once, never do this again"). Limit one step to 1-2 new functions, with the code they need, then wait. A feature like calls is split: parse, analyze, codegen, text/llvm as separate steps.
