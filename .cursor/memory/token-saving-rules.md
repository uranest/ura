---
name: token-saving-rules
description: "Rules agreed 2026-11-20 to cut token usage - never run commands, minimal reads, no subagents, sketch first, caveman replies, new chat per feature"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-29T03:51:33.428Z
---

Agreed with the user on 2026-11-20 ("don't ever run any command, give me the command, I run it myself, so we reduce token usage"):

1. Never run any shell command (not even build). Give one command block at the end of a feature; the user runs it and pastes only the error or last line. Repeated on 2026-11-20 after Claude built during the unic work: "don't ever compile or build or run tests, I run them". This overrides CLAUDE.md's "only build" line. Read-only grep is the only command allowed.
2. Read only the lines needed: Grep first, then Read with offset/limit. Never read a whole big file.
3. Only two subagents (2026-11-29): `ura-locator` (Haiku, big read-only searches and logs) and `ura-reviewer` (Opus, the diff before a commit), in `.claude/agents/`. No others, no verification loops, no re-reading after an edit. The main model is `opusplan` (`.claude/settings.json`): Opus in plan mode, Sonnet otherwise.
4. Design first: show a sketch, edit only after the user says "go".
5. Replies: caveman, max ~5 lines + one code block.
6. Logs: the user pastes `tail -20 build-tests.log`, not the full log.
7. One chat per feature: the user runs /clear between features; CLAUDE.md and memory carry the context.
8. Extras (READMEs, videos, artifacts) only when asked.

**Why:** a long session with Claude running builds, renders and probes burned too many tokens.
**How to apply:** every session in this repo. Related: [[one-step-at-a-time]].
