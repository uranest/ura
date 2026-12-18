# Ura — agent entry (Cursor)

**Full Claude micro-memory:**

| Path | What |
|---|---|
| `.cursor/HANDOFF.md` | Other-laptop / new-chat state (feedback + session delta) |
| `.cursor/memory/` | All micro-rules (~72 notes) + `MEMORY.md` |
| `/goinfre/mhrima/ura-history/chat-dumps/` | Raw Claude chats (kept off the repo tree) |
| `.cursor/status.md` | Done / open / next |
| `.cursor/rules/claude-rules/` | working · compiler-c · language · tests |
| `.cursor/rules/*.mdc` | Digests + `00-load-full-memory.mdc` |

**Before coding:** `HANDOFF.md` (if new machine/chat) → `status.md` → `MEMORY.md` → matching notes. Never edit `old.c`.

Work on `dev`; merge to `main` when refactor finishes.
