---
name: no-comments-in-commands
description: "Command blocks for the user must have no trailing # comments; the user's zsh passes them as arguments"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-21T01:06:12.741Z
---

Never put `# ...` comments inside command blocks given to the user. The user's zsh has no interactivecomments, so `tail -3 build-tests.log # expect 721` passed "#", "expect", ... to tail and broke it (2026-11-21). Put expectations in the text above the block instead. Use absolute paths for files in commands (the user runs them from the repo root, src/, src/hello-world, ...): `/goinfre/mhrima/workspace/ura-lang/build-tests.log`. Also: config.sh runs under zsh, where an unquoted `$var` does not word-split; use `xargs` or a read loop, not `cmd $list`.

**Why:** a broken command costs the user a run and a paste.
**How to apply:** every command block; every config.sh edit. Related: [[token-saving-rules]].
