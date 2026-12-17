---
name: push-main-except-ura-lang
description: "Which branch to push to: every repo except ura-lang gets pushed straight to main"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-20T03:03:16.283Z
---

For every repo of the user except ura-lang (ura-core, ura-posix, ura-math, ura-graphics, ura-lib, the extension repo, ura-tcp-server...), commit and push directly to `main`. ura-lang itself keeps its branch flow (work on `refactor`, merge to dev/main only when the user says).

**Why:** On 2026-11-20 the user said "for all repos except ura-lang push to the main directly".

**How to apply:** Still confirm before any push (and before moving or deleting tags), but don't create branches or PRs for those repos. Related: [[no-version-bumps-in-dev]], [[no-anthropic-coauthor]].
