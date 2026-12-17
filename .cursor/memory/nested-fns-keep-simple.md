---
name: nested-fns-keep-simple
description: nested functions reading parent variables must be a simple design; the old.c version was far too complicated
metadata:
  type: feedback
---

The old.c implementation of nested (local) functions that reach their parent's data was way over complicated, especially the code that reads variables from parent scopes. Do not port it.

**Why:** the user's own review of it, said unprompted during the M2 work.

**How to apply:** at M11 (local fns, closures) design it fresh and small before writing: one clear rule for how an inner fn gets a parent variable, no chains of scope walking in codegen. Show the design first and wait for the user. Until then, variable lookup stays the plain `find_declare` scope walk in analyze. Related: [[analyze-before-codegen]], [[rewrite-plan]].
