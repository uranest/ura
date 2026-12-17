---
name: one-ref-flat-ifs
description: "2026-12-17: as is not an operator; one & only; two followed ifs, not nested"
metadata:
  node_type: memory
  type: feedback
---

From the pending-test pass on 2026-12-17. The user said to remember all of it.

- `as` is a compiler cast, not an overloadable operator. A struct changes meaning with `operator =`. `p as i8[]` is an error.
- One `&` only. `&&T` and `& &T` are "a ref can't point to a ref". No stack of pointers (`&&`, `***`).
- A bad case and a good case are two followed `if`s, not a nest:

```
bool is_error = is_and || is_two;
if (is_error) { ... }
if (is_one) { ... }
```

- Show one change, wait for yes. This project is his life's work.

**How to apply:** do not propose `operator as`. Do not accept `&&T`. Do not nest the error `if` inside the success `if`. Related: [[no-implicit-conversions]], [[one-step-at-a-time]].
