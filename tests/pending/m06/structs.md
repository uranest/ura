# m06

## index

- 027 — input: read two lines from stdin
- 032 — io: io::out, io::err and io::input from ura-core

---

## 027 — input: read two lines from stdin

```ura
// stdin: Aldric
// stdin: 30
// stdout: name? hello Aldric
// stdout: age? you said 30
// expect: 0
use "@/core"
fn main() i32:
    io::out("name? ")
    name String = io::input()
    io::out($"hello {name}\n")
    io::out("age? ")
    age String = io::input()
    io::out($"you said {age}\n")
    return 0
```

---

## 032 — io: io::out, io::err and io::input from ura-core

```ura
// stdin: Aldric
// stdout: name? hello Aldric
// stdout: 3 letters? no, 6
// expect: 0
use "@/core"
fn main() i32:
    io::out("name? ")
    name String = io::input()
    io::out($"hello {name}\n")
    io::err("this goes to stderr\n")
    io::out($"3 letters? no, {name.len()}\n")
    return 0
```
