---
name: no-version-bumps-in-dev
description: "ura-lang is still in development: never bump version numbers (repos, tags, extension) on my own"
metadata:
  node_type: memory
  type: feedback
  originSessionId: cb169c87-d767-4e27-acaa-d05d1a64cba3
  modified: 2026-11-21T01:46:09.488Z
---

Do not bump version numbers (extension `version`, library tags like 0.1.1 / 0.1.2, `@version` in ura.conf) to work around a problem or after every change. Keep the current dev version and update it in place.

**Why:** On 2026-11-20 the user noticed I kept moving versions (extension 0.0.1 -> 0.0.2 -> 0.0.3 to beat VS Code's icon cache, ura-core/math/graphics 0.1.0 -> 0.1.1, ura-posix -> 0.1.2) and said: "you keep changing the a.b.c values randomly, nothing was released yet, we are still in dev".

2026-11-21: the user set the dev version: "only 0.0.1 always, until we move to production". Every repo (`@version`, `@dependency` versions, tags, URA_VERSION, the `ura init` template) is 0.0.1; a library update moves its 0.0.1 tag in place.

**How to apply:** For a stale cache, uninstall + reinstall or rename the file instead of bumping. For a library fix during dev, move the existing dev tag (ask before force-pushing a tag). Bump only when the user says a release happens. Related: [[one-step-at-a-time]].
