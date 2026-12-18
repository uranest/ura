# m04

## index

- 017 — template: an array type as the type argument, sizeof(T) with T = char[]

---

## 017 — template: an array type as the type argument, sizeof(T) with T = char[]

```ura
// stdout: a b
// expect: 0
use "@/core"

fn main() i32:
    rows char[][] = new<char[]>(2)
    rows[0] = "a"
    rows[1] = "b"
    io::out($"{rows[0]} {rows[1]}\n")
    free<char[]>(rows)
    return 0
```
