---
name: null-default-then-if
description: "a ternary whose else branch is NULL becomes \"T *x = NULL; if (cond) x = ...;\" in the compiler C code"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2799c791-88f3-4920-bf0c-c9d99404d0b4
  modified: 2026-11-27T12:48:39.706Z
---

When a value is either computed or NULL, write it as a NULL default plus an `if`, not a ternary:

```c
Node *decl = NULL;
if (token->type == ID && !is_local)
    decl = find_node(DECLARE, token->name);
```

never `Node *decl = cond ? find_node(...) : NULL;`.

**Why:** the user finds the two-line form clearer and asked to follow it as the paradigm (2026-11-27, codegen_closure review).

**How to apply:** every new line in src/main.c, src/ucg.c and src/includes/*.h with a `: NULL` ternary. Existing ones can be converted when touched. Related: [[compiler-c-style-2026-11]].
