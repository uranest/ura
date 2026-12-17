---
name: unic-design
description: "unic type is done (2026-11-20, test m5 025): INT shift 21, UTF-8 literals, printed through ura.unic"
metadata:
  node_type: memory
  type: project
  originSessionId: c686fc85-a043-4fd6-9976-eb6958732a32
  modified: 2026-11-20T20:31:54.112Z
---

unic was finished on 2026-11-20. Test m5 025 passes (the user confirmed "it worked").

How it works:
- A `keywords[]` row: `{ "unic", { .type = INT, .is_type = true, .shift = 21 } }`. `type_name` prints `unic`.
- ucg now stores the bit count in `shift` (it used to store log2 of the bit count). This made i21 possible.
- `parse_char` decodes a multi-byte UTF-8 literal in base 64, with no bit operations. A literal of more than 1 byte gets shift 21.
- The check in check.c counts a continuation byte (0x80..0xBF) as part of the letter before it.
- `ucg_write`: a unic becomes `%s` of `ura.unic(code, text)`. That function fills a 5-byte stack array literal. `output(...)` stays one dprintf call.

Open: unic is a signed i21, so code points from 1048576 up become negative (only the last private-use plane). Making it unsigned was offered; the user has not decided.
Later: `s.unics()` on String, in ura-core.

The user hates bit shifting. Explain with base-64 digits and tables, and use short visual comments in code. Related: [[token-saving-rules]].
