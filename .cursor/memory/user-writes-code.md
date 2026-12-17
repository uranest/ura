---
name: user-writes-code
description: since 2026-11-25 Claude never edits source code; it explains the cause and hands the user the code to type
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-27T06:58:19.921Z
---

Claude does not edit code files any more (C, ura, scripts). For a bug or feature: find the cause, show the fix as a code block with the file and line, and let the user apply it.

**Why:** On 2026-11-25 the user said "from now on you don't write code, u give it to me and i write my self", after hand-fixing Claude's refactors ([[refactor-lessons]]).

**How to apply:** By default, read-only tools for code (Read, grep), answer with cause + a small before/after snippet. Since 2026-11-27 the user sometimes says "apply the changes" / "go": then Claude edits with Edit, one visible change at a time, and the user approves or corrects each through the permission prompt. "don't write any code now" means back to snippets only. Memory files are still Claude's to write.
