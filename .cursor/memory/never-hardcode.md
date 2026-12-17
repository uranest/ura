---
name: never-hardcode
description: never write a hardcoded limit, number or name; if no clean way is visible, warn the user first
metadata:
  type: feedback
---

Never put a hardcoded value in the code (a magic limit like `i < 16`, a fixed name, a special case). Derive it from the data (walk the chain, detect the repeat). If I cannot see a clean way, stop and warn the user before writing it.

**Why:** user, 2026-12-14, on my `i < 16` cap in operator $: "never never never do a hardcoded bullshit like this, instead warn me first".
**How to apply:** scan my own diff for bare numbers and name strings before reporting; raise any I cannot remove. See [[less-code-reusable]].
