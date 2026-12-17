---
name: project-rules-folder
description: ura-lang rules live in .claude/rules/ and progress in .claude/status.md; keep status current
metadata:
  type: reference
---

On 2026-12-14 the user asked to rewrite the `.claude` folder with the rules and everything done. Rules: `.claude/rules/{working,compiler-c,tests,language}.md`. Progress and open problems: `.claude/status.md`. Update status.md after each committed step. See [[backend-op-tables]].

Since 2026-12-14 the user wants `.claude/` tracked in git ("add .claude to the git"), replacing the earlier keep-tooling-files-untracked choice in [[history-rebuild]] for this folder.
