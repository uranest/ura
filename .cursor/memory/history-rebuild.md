---
name: history-rebuild
description: 2026-12-04 dev now holds the rebuilt clean history; refactor and random are deleted; main still old
metadata:
  node_type: memory
  type: project
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-04T04:17:55.656Z
---

On 2026-12-04 the git history was reconstructed for going public (110 merged branches, `Merge branch '...'` messages, anvil and avatar removed, the short `.pn` / `pan` period spelled as ura). The user then had it moved onto `refactor` (tip `42206d72`, force-pushed) and `random` deleted locally and on origin.

The tooling files (`.claude/`, `CLAUDE.md`, `.vscode/`, `.codegraph/`, `.cavemanrc`) are no longer tracked. They stay on disk and are listed in `.git/info/exclude`, so git does not sync them to other machines.

Final move, same day: the clean history is on `dev` (local and origin), and `refactor` is deleted in both places. Still holding the old history: `main` and tag `legacy`. The user does not want `main` edited for now and rewrites it after the compiler rewrite is finished. The paragraphs above about `refactor` describe the step before this one.

Report, builder, original bundle and a tar of the tooling files: `/goinfre/mhrima/ura-history/` (copies in `~/ura-history-backup/`).

**Why:** the user wants a clean, navigable history before publishing, without private tooling files.

**How to apply:** never merge or push an old clone of `refactor` into the new one, it brings the old history back. Do not commit the tooling files. The user's first titles-check complaint came from splitting commits without reading each part. See [[commit-message-voice]] and [[language-names]].
