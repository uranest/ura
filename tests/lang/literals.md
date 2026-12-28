# lang/literals

## index

- 001 — literal: a literal that does not fit its target type
- 002 — literal: underscores in floats and unsigned
- 003 — literal: spaces in floats and unsigned

---

## 001 — literal: a literal that does not fit its target type

```ura
// error: 300 does not fit in 'i8' (range -128 to 127); widen the type, or convert explicitly with 'as'

fn main() i32:
    small i8 = 300
    return 0
```

---

## 002 — literal: underscores in floats and unsigned

```ura
// expect: 0
use "@/core"

fn main() i32:
    x f64 = 1_000.000_5
    y f64 = 1_2e1_0
    u u32 = 1_000u
    io::out($"{x} {y} {u}\n")
    if u != 1000:
        return 1
    return 0
```

---

## 003 — literal: spaces in floats and unsigned

```ura
// expect: 0
use "@/core"

fn main() i32:
    x f64 = 1 000.5
    u u32 = 1 000u
    io::out($"{x} {u}\n")
    if u != 1000:
        return 1
    return 0
```

