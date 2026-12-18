# m11

## index

- 033 — operator: divide by zero prints file:line and exits 1
- 034 — operator: f32 division by zero traps (not inf)

---

## 033 — operator: divide by zero prints file:line and exits 1

```ura
// stderr: runtime error: Division by zero
// expect: 1
use "@/core"

fn main() i32:
    b i32 = 0
    a i32 = 10
    c i32 = a / b
    return 0
```

---

## 034 — operator: f32 division by zero traps (not inf)

```ura
// stderr: runtime error: Division by zero
// expect: 1
use "@/core"

fn main() i32:
    b f32 = 0.0
    a f32 = 10.0
    c f32 = a / b
    return 0
```
