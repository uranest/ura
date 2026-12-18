# m06

## index

- 016 — string: String constructors and accessors

---

## 016 — string: String constructors and accessors

```ura
// stdout: 0 True
// stdout: hello 5 False
// stdout: 0 True
// stdout: 42
// stdout: -123
// stdout: 0
// stdout: h o 0 0
// stdout: hello
// expect: 0
use "@/core"

fn main() i32:
    s1 String = String::create("")
    io::out($"{s1.size()} {s1.is_empty()}\n")

    s2 String = String::create("hello")
    io::out($"{s2} {s2.size()} {s2.is_empty()}\n")

    s3 String = String::create("")
    io::out($"{s3.size()} {s3.is_empty()}\n")

    s4 String = String::create(42)
    io::out($"{s4}\n")

    s5 String = String::create(-123)
    io::out($"{s5}\n")

    s6 String = String::create(0)
    io::out($"{s6}\n")

    io::out($"{s2.at(0)} {s2.at(4)} {s2.at(-1) as i32} {s2.at(99) as i32}\n")
    io::out($"{s2.chars()}\n")
    return 0
```

---

