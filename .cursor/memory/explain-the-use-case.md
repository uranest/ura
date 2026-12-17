---
name: explain-the-use-case
description: "2026-12-17: never propose a change without the Ura use case"
metadata:
  node_type: memory
  type: feedback
---

On 2026-12-17 the user said: never assume a change is worth doing without explaining the use case.

The miss: rewriting the `else` that queues a method of a struct written inside a function. The output was already right.

```ura
fn main() i32:
    struct Point:
        x i32
        fn move(dx i32):
            self.x += dx
    p Point
    p.move(3)
    return p.x
```

`Point.move` is already emitted after `main`. LLVM is fine. The `else` in C changes nothing a program can see.

**How to apply:** a sketch starts with the Ura program and what is wrong in its output. Same program, same IR: do not propose the change. Related: [[one-step-at-a-time]], [[one-main-found]].
