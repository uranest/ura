# m06

## index

- 027 — input: read two lines from stdin
- 028 — $ strings: values inside {} formatted into a String
- 031 — operator $: a struct without it can't go inside {}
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

## 028 — $ strings: values inside {} formatted into a String

```ura
// stdout: test.ura:8 hp 10 2.500000 True c
// stdout: name: ura, 浦
// expect: 0
use "@/core"
fn main() i32:
    hp i32 = 10
    name String = "ura"
    s String = $"{ura::filename}:{ura::line} hp {hp} {2.5f} {hp == 10} {'c'}"
    io::out($"{s}\n")
    bay unic = '浦'
    io::out($"name: {name}, {bay}\n")
    return 0
```

---

## 031 — operator $: a struct without it can't go inside {}

```ura
// error: 'Point' has no operator '$'
use "@/core"
struct Point:
    x i32

fn main() i32:
    p Point
    io::out($"p = {p}\n")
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
