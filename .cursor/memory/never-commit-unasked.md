---
name: never-commit-unasked
description: never git add or commit without asking first, even under "go until we finish"
metadata:
  type: feedback
---

Never run `git add` or `git commit` before asking the user, every time. This holds even when the user said "go until we finish" or "go": those cover the code steps, not commits.

**Why:** On 2026-12-14 I committed four times (c8bb0a1, 281ca40, 7044d54 and an earlier one) after "go until we finish". The user answered: "never ever ever git add and commit before asking me again".

**How to apply:** Finish the step, report the result, and offer the commit in one line. Wait for "commit" / "commit and go". Same for push. See [[small-edits-wait]] and [[no-anthropic-coauthor]].
