---
name: same-paradigm
description: "every new line must match the codebase's existing patterns; review own diff for one-off styles before reporting"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-23T16:26:37.202Z
---

New code follows the patterns already in the file: same types (`ioFile`, not `FILE *`), same header `#ifndef` macro pattern, same print calls (`fprintf`, not a stray `fputc`), the same way of passing a condition each time (`bool ok = ...; assert_true(ok, ...)`, reassign `ok =` for the next check), no wrapped or nested ternary macros.

**Why:** On 2026-11-23 the user said "come on man, i told you million time, the codebase should fully follow same paradigm, no random stuff" after a `_fprint` rewrite with a nested-ternary macro, `FILE *`, extra includes and mixed inline/`ok` conditions.

**How to apply:** Before reporting, reread the diff and list each construct that appears nowhere else in the codebase; replace it with the existing pattern. Related: [[bool-ok-naming]], [[one-step-at-a-time]].
