---
name: update-vscode-extension
description: every new language feature or keyword must also be added to the VS Code extension in _extension/ (grammar, parser, completion)
metadata:
  type: feedback
---

When a milestone adds syntax (keyword, builtin, macro, operator, `use` path form), update the VS Code extension in `_extension/` in the same step or batch.

**Why:** user said "make sure we update the vscode extension" while adding `sizeof` (M7 step 3); the extension has its own parser/analysis (`_extension/server/src/core/parser.ts`, `imports.ts` for `@/` packages, TextMate grammar) that otherwise drifts from the compiler.

**How to apply:** after each feature, grep `_extension` for a neighbour keyword (e.g. `typeof`, `isZero`) and add the new one in each place; mention it in the step report; run the extension unit tests only once per batch. Related: M12b in [[rewrite-plan]], [[batch-tests]].
