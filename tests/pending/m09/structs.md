# m09

## index

- 028 — struct: pub inside struct must be followed by fn
- 029 — struct: instance method called via :: instead of .
- 037 — struct: from a struct that doesn't exist
- 038 — struct: String from Array<char> in "@/posix/string", temporaries are dropped

---

## 028 — struct: pub inside struct must be followed by fn

```ura
// error: Expected 'fn' after 'pub'
use "@/core"
use "@/posix"

struct Counter:
    n i32

    pub n i32

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 029 — struct: instance method called via :: instead of .

```ura
// error: 'Counter::bump' needs a receiver; call it on a value, or declare it 'pub fn' to make it static
use "@/core"
use "@/posix"

struct Counter:
    n i32

    fn bump():
        self.n += 1

fn main() i32:
    c Counter
    c.n = 0
    Counter::bump()
    return 0
```

---

## 038 — struct: String from Array<char> in "@/posix/string", temporaries are dropped

```ura
use "@/core"
use "@/posix"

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

