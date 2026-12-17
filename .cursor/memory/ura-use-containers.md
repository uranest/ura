---
name: ura-use-containers
description: "in ura code, lean on String/Array methods (contains, find, trim, append...) and named bools instead of manual char loops or == chains"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d51e8af-d022-4a8d-b182-dea737e23cb4
  modified: 2026-11-25T02:00:52.591Z
---

In ura library and project code, use the containers' own features as much as possible: `mode.contains("r")`, `text.find(...)`, `trim()`, `starts_with`, `append`, `pop`, `is_empty`... read into named bools (`reads bool = mode.contains("r")`), instead of `==` chains, manual char loops or raw buffers.

**Why:** On 2026-11-25 the user loved `fs::File::create(path, mode)` reading mode letters with `contains` ("niiiice ... always use containers and all their features as much as possible"); `==` chains fail for "rw" vs "wr".

**How to apply:** before writing a loop or comparison in ura, check ura-core's String/Array API (string/search, transform, array/access, modify) and use it; if a needed method is missing, add it to ura-core rather than inlining. Related: [[ura-string-array-not-raw]].
