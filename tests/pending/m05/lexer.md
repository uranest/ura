# m05

## index

- 022 — os: argc and argv from mod os
- 025 — unic: utf-8 char literals, printed as utf-8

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

---

## 025 — unic: utf-8 char literals, printed as utf-8

```ura
// stdout: a é 浦 🌊 🐚 🐙
// stdout: 233 28006 127754
// expect: 0
use "@/core"
fn main() i32:
    a unic = 'a'
    e unic = 'é'
    bay unic = '浦'
    wave unic = '🌊'
    shell unic = '🐚'
    octopus unic = '🐙'
    io::out($"{a} {e} {bay} {wave} {shell} {octopus}\n")
    io::out($"{e as i32} {bay as i32} {wave as i32}\n")
    return 0
```

