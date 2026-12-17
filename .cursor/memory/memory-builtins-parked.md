---
name: memory-builtins-parked
description: memory_alloc/memory_copy/memory_free are parked; redesign them to return Result (spec), not to throw
metadata:
  type: project
---

Decided 2026-12-14: skip `memory_alloc`, `memory_copy`, `memory_free` for now (neither as compiler builtins nor as plain ura fns in `ura-libs/core/core/memory.ura`).

**Why:** the user said the memory implementation is something they got wrong ("i fucked up") and wants it redesigned like C++, with errors thrown (allocation failure, bad copy). That needs try/catch/throw (M10) first.

**How to apply:** `sizeof` and `typeof` are done and committed. Core's `Array<T>`, `String` and `io` depend on memory, so core waits. Do independent milestones first (enum/match/for M8, ownership M9, try/catch M10), then redesign memory with throwing errors. Pending tests that need memory: tests/pending/m04/templates.md 008, 016, 017 and anything using `new<T>`. Related: [[rewrite-plan]], [[deps-design]].

Update 2026-12-16: try/catch was dropped. The redesign now returns `Result` values built with `spec` ([[spec-instead-of-try-catch]]).
