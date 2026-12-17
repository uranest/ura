---
name: linkedin-post-notes
description: Things the user wants mentioned in their LinkedIn post when ura is finished (not in TODO.md)
metadata:
  node_type: memory
  type: project
  originSessionId: c686fc85-a043-4fd6-9976-eb6958732a32
  modified: 2026-11-20T22:02:07.008Z
---

When the user writes the LinkedIn post about finishing ura, remind them to mention these points. The user said to remember them and not to put them in TODO.md.

- `ura install` keeps one global cache, `~/.ura/packages/<name>@<version>`, and links every project's `dependencies/<name>@<version>` to it with a symlink (the pnpm idea). Each version is cloned once per machine and linked instantly after that. A package's own dependencies are linked once, inside the cache. Added on 2026-11-20; the idea came from the user, after they saw ura-math copied twice.

**Why:** the user asked on 2026-11-20 ("make sure that i mention the symlink thing in linkedin post when i finish").
**How to apply:** bring this up when the user talks about the release, a LinkedIn post, or announcing ura (milestone 8).
