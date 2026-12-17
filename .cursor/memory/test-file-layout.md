---
name: test-file-layout
description: tests/mNN/ holds few themed .md files, each with .ucg/.llvm/.out recordings next to it; moves from pending follow the same layout
metadata:
  type: feedback
---

Each test file `x.md` has `x.ucg.md`, `x.llvm.md`, `x.out.md` next to it (no shared llvm.md/ucg.md/output.md). Keep few files: one themed file per mNN folder (basics, arrays, structs, ...), numbers stay unique per folder.

**Why:** user asked for the per-file layout and fewer .md files without fewer tests.
**How to apply:** use `lua config/main.lua copy <ura> mNN/<file> "<desc>"` (placeholder trick for numbering), triage pending tests by running them, move the ones that pass or give the same error, delete them from pending (md + llvm-ir.md).
