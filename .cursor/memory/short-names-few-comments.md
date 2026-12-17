---
name: short-names-few-comments
description: "C style in main.c: short names (fmt, fnode, pir, cmd, no underscore for helpers) and no unnecessary comments"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-11T16:48:46.366Z
---

Names are short, always: `format` -> `fmt`, `format_node` -> `fnode`, `print_ir` -> `pir`, `command` -> `cmd`, `format_line_number` -> `fnum`. Helpers drop the underscore (`ptitle`, `pline`, `pword`). Stage prefixes stay (`ura_`, `ucg_`, `llvm_`, `parse_`, `find_`, `new_`, `assert_`, `tokenize_`).

No unnecessary comments. Comment only what the code cannot say (why, a non-obvious rule); never restate the function name or the next line. Section banners (`// PARSER`) stay.

**Why:** user, 2026-12-11: "format_line_number is big name, chose small names always", "try format -> fmt, print_token -> ptoken, print_ir -> pir etc....", "avoid adding unnecessary comments", "command -> cmd".

**How to apply:** when proposing a name, pick the short form first, still ask before adding (see [[compiler-c-style-2026-11]]). Before showing a step, drop every comment that only paraphrases the code. Related: [[consistent-names]], [[no-multiline-calls]].

The user deleted the comments I added to src/main.c twice (2026-12-14, operator $ loop and tokenize_format). Add no comments in compiler C code unless they ask.
