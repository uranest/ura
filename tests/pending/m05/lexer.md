# m05

## index

- 022 — os: argc and argv from mod os

---

## 022 — os: argc and argv from mod os

```ura
// stdout: argc: 1
// stdout: argv: 1
// expect: 0
use "@/core"

fn main() i32:
    io::out($"argc: {os::argc}\n")
    io::out($"argv: {os::argv.len()}\n")
    return 0
```

