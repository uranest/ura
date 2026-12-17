---
name: guard-break-do-while
description: user's preferred shape for a guarded block: named bool, then do { if (!ok) break; ... } while (0); instead of wrapping the body in if or repeating if (flag)
metadata:
  type: feedback
---

For a block that only runs under a condition (flag, mode), write it as:

```c
bool is_tokens = ura.flags & PRINT_TOKENS;
do {
    if (!is_tokens)
        break;
    ...body at one indent level...
} while (0);
```

**Why:** the user rewrote the tokens dump in `main` this way and said "here is an example of a modification I made that I liked, I want the code to be clean". It removes repeated `if (flag)` checks and extra nesting.

**How to apply:** use it when a flag is tested more than once around one block, or when the body would otherwise nest to depth 3. Keep a plain `if` for one or two lines. Related: [[refactor-lessons]], [[cond-numbered-bools]].
