---
name: github-via-node
description: "Never ask the user to install or use gh; do GitHub API work (create repo, PRs) with Node.js fetch; pushes go over SSH"
metadata:
  node_type: memory
  type: feedback
  originSessionId: c686fc85-a043-4fd6-9976-eb6958732a32
  modified: 2026-11-20T21:32:34.715Z
---

Never ask the user for `gh` (installing it, `gh auth login`, anything). For GitHub API work, such as creating a repo in the ura-computing organization, use Node.js: `/goinfre/mhrima/tools/node/bin/node` with `fetch` against api.github.com.

On this machine (2026-11-20): `gh` is not installed. SSH auth to GitHub works (`git@github.com`, user mohammedhrima), so pushes go over SSH. No API token was found (no env var, no `~/.config/gh` token, no keyring entry). Creating a repo through the API needs a token in `GITHUB_TOKEN`.

**Why:** the user said "never ask me for gh, always use nodejs for the gh stuff".
**How to apply:** for repo creation, run a node fetch script that reads `process.env.GITHUB_TOKEN`; push with `git push git@github.com:ura-computing/<repo>.git`. Related: [[push-main-except-ura-lang]].
