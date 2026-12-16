# m07

## index

- 022 — match: a String subject compares through operator ==, break and continue drop it once

---

## 022 — match: a String subject compares through operator ==, break and continue drop it once

```ura
// stdout: 1120
// stdout: test
// expect: 0
use "@/core"
use "@/posix"

fn kind(s String) i32:
    match s:
        case "hello", "test":
            return 1
        case "stop":
            break
        default:
            return 0
    return 2

fn main() i32:
    name String = String::create("test")
    io::out($"{kind(String::create("hello"))}{kind(name)}{kind(String::create("stop"))}{kind(String::create("x"))}\n")
    i i32 = 0
    while i < 3:
        i += 1
        match String::create("abc"):
            case "abc":
                continue
        io::out("never\n")
    io::out($"{name}\n")
    return 0
```
