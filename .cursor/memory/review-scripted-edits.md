---
name: review-scripted-edits
description: after any scripted (python/sed) edit of main.c, read the result and check blank lines, duplicates and style before reporting
metadata:
  type: feedback
---

Python/sed edits that cut or replace functions leave stray blank lines (double `\n\n`) and unreviewed code.

**Why:** the user found `\n\n\n` runs left behind after the merge refactor and said the code was edited by scripts without being reviewed.

**How to apply:** after a scripted edit, collapse blank-line runs, print and read every changed function, check line lengths and duplicated checks, then run the suites. Never report a refactor as done before reading the result. See [[same-paradigm]].
