# Project bugs

Found on 2026-12-23. Rechecked 2026-12-31.

| Repo | Still in the tree | Note |
|---|---|---|
| ura-study | login cookie | Server sets HttpOnly `studyToken`. The backend can read `req.session("studyToken")`. The UraJS frontend still reads `document.cookie` and sends Bearer. |
| ura-lantern | same cookie pattern | HttpOnly `lanternToken`. Guest chat may still work. Frontend cookie read is UraJS work. |
| ura-chatroom | `operator clean(hub &Hub)` closes the listener | Confirm the server still refuses connections. |
| ura-booking | `db` pulls postgres | Binary may still need `libpq` for a SQLite app. |
| mongo | Makefile wants `mongoc-1.0` | Support `mongoc2` too. See [02-native.md](../02-compiler/02-native.md). |

Media from the old review, if still stale: chatroom GIF, snake GIF, donut GIF/mp4, raytracer SVG text, study BLAS line.

## Decision, 2026-12-28

Fix these bugs.
