# 11-literals

## index

- 001 — literal: a literal that does not fit its target type

---

## 001 — literal: a literal that does not fit its target type

```ura
// error: 300 does not fit in 'i8' (range -128 to 127); widen the type, or convert explicitly with 'as'

fn main() i32:
    small i8 = 300
    return 0
```

