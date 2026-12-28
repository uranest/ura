# Project bugs

Found on 2026-12-23. Rechecked 2026-12-28. Project repos are clean on `main`, except raycaster on `fallback-operator`.

| Repo | Still in the tree | Note |
|---|---|---|
| ura-study | login cookie | Server sets `studyToken`. Frontend reads `document.cookie`. |
| ura-lantern | same cookie pattern | `lanternToken`. Guest chat may still work. |
| ura-chatroom | `operator clean(hub &Hub)` closes the listener | Confirm the server still refuses connections. |
| ura-booking | `db` pulls postgres | Binary may still need `libpq` for a SQLite app. |
| mongo | Makefile wants `mongoc-1.0` | Support `mongoc2` too. See [02-native.md](../02-compiler/02-native.md). |

Media from the old review, if still stale: chatroom GIF, snake GIF, donut GIF/mp4, raytracer SVG text, study BLAS line.

## Decision, 2026-12-28

Fix these bugs.
