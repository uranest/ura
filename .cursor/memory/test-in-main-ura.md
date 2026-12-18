---
name: test-in-main-ura
description: "After each implemented step, write a test program for it into src/main.ura so the user can run it"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 1bbccf56-5fba-47a6-8ebc-36be0c1dbdb5
  modified: 2026-12-14T05:31:39.909Z
---

After implementing a step, write a small program that exercises it into `src/main.ura`, so the user can run it from the editor. Do it every step, without being asked.

**Why:** the user tests by hand in the IDE; the smoke file in the scratchpad is invisible to them. They said it twice ("i already told you whenever you implemented something i can see write it to main.ura").

**How to apply:** read main.ura first, then overwrite it with the new test (it is fine to replace the user's old content once they asked for this). Print results with `io::out` (and `// stdout:` in suite tests), not only a return code. This replaces the older rule "never touch main.ura". See [[user-writes-code]].

Update 2026-12-18: user said "from now on make sure to io::out in the example".
