# m09

## index

- 042 — ownership: a method called before its definition still copies a by-value String

---

## 042 — ownership: a method called before its definition still copies a by-value String

```ura
// stdout: hi one
// stdout: hi two
// stdout: kept one
// expect: 0
use "@/core"
struct Greeter:
    count i32

    fn run(name String):
        self.greet(name)
        self.greet(String::create("two"))
        io::out($"kept {name}\n")

    fn greet(name String):
        io::out($"hi {name}\n")

fn main() i32:
    g Greeter
    g.run(String::create("one"))
    return 0
```
