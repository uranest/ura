---
name: commit-message-voice
description: "commit messages short, plain, in the user's own old English; never long or AI-looking"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-04T03:14:53.460Z
---

Commit messages are minimal and self-explanatory, in the plain English the user used in older commits ("implement while loop", "add ast", "fix some bugs"). No long subjects, no list bodies.

**Why:** user said messages should not be too big or look AI-written (2026-12-04, during the history rebuild).

**How to apply:** one short lowercase line, no explanations. Rebuilt merge commits look like local merges: `Merge branch '<branch>'`, dated on the branch's last commit, no numbers or account name. Branch names are standard (`feat/structs`, `feat/structs-v2`), no internal era codes. The user dropped the `Merge pull request #N` style because plain `#N` text is not a real GitHub link.
