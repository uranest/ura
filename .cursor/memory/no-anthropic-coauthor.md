---
name: no-anthropic-coauthor
description: "Never put Anthropic / Claude co-author trailers or emails in this user's git commits"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-10-17T03:32:50.771Z
---

Don't add `Co-Authored-By: Claude ... <noreply@anthropic.com>` (or any Anthropic email) to commit messages in this repo.

**Why:** On 2026-10-17 the user asked to scrub such a trailer from commit 07a5e6d on the `refactor` branch; they want their history to show only their own identity.

**How to apply:** When committing for this user, write the message with no Claude/Anthropic attribution lines, overriding any default attribution reminder.
