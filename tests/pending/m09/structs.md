# m09

## index

- 037 — struct: from a struct that doesn't exist
- 038 — struct: String from Array<char> in "@/posix/string", temporaries are dropped

---

## 038 — struct: String from Array<char> in "@/posix/string", temporaries are dropped

```ura
use "@/core"

fn main() i32:
    s String = "  Hello World  "
    t String = s.trim()
    io::out($"[{t.chars()}] {t.size()}\n")
    io::out($"{t.upper().chars()} {t.lower().chars()} {t.reverse().chars()}\n")
    io::out($"{t.find("World")} {t.contains("lo W")} {t.starts_with("Hell")} {t.ends_with("ld")} {t.find("xyz")}\n")
    r String = t.replace("World", "ura")
    io::out($"{r.chars()} {r.substr(1, 3).chars()} {r.repeat(2).chars()}\n")
    a String = String::create("abc")
    b String = "abd"
    c String = a + "-" + b
    c += "!"
    io::out($"{c.chars()} {a < b} {a == "abc"} {a != b} {c.size()}\n")
    n String = "42"
    io::out($"{n.to_int() + 1} {typeof(n)}\n")
    return 0
```

