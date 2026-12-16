# m12

## index

- 001 — nullable: comparing a never-null value to null is rejected
- 002 — nullable: a char[] (C string) can be null, an i32 can't

---

## 001 — nullable: comparing a never-null value to null is rejected

```ura
// error: 's1' is never null, so this comparison is always the same
use "@/core"

fn main() i32:
    s1 String = String::create("hello")
    if s1 != null:
        io::out("never\n")
    return 0
```

---

## 002 — nullable: a char[] (C string) can be null, an i32 can't

```ura
// error: 'i32' can't be null
use "@/core"

fn main() i32:
    x char[] = null
    if x == null:
        io::out("x is null\n")
    n i32 = null
    return 0
```

