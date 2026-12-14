# m07

## index

- 005 — enum: match over an enum inside a function
- 011 — match: a single-value case matches
- 012 — match: a case with several values
- 013 — match: default runs when nothing matches
- 014 — match: break leaves the match early
- 015 — match: break exits the match, not the enclosing loop
- 016 — match: continue applies to the loop, skipping the rest of the iteration
- 017 — match: a case needs at least one value
- 018 — match: case value type must match the subject
- 019 — match: a case with no enclosing match
- 020 — match: a default with no enclosing match
- 022 — match: a String subject compares through operator ==, break and continue drop it once

---

## 005 — enum: match over an enum inside a function

```ura
// stdout: 1 -1
// expect: 0
use "@/core"
enum Signal: LOW, HIGH, FLOAT

fn describe(s Signal) i32:
    match s:
        case Signal::LOW:
            return 0
        case Signal::HIGH:
            return 1
        default:
            return -1
    return -2

fn main() i32:
    io::out($"{describe(Signal::HIGH)} {describe(Signal::FLOAT)}\n")
    return 0
```

---

## 011 — match: a single-value case matches

```ura
// stdout: one
// expect: 0
use "@/core"
fn main() i32:
    a i32 = 1
    match a:
        case 1:
            io::out("one\n")
        default:
            io::out("other\n")
    return 0
```

---

## 012 — match: a case with several values

```ura
// stdout: small
// expect: 0
use "@/core"
fn main() i32:
    a i32 = 3
    match a:
        case 1, 2, 3:
            io::out("small\n")
        default:
            io::out("big\n")
    return 0
```

---

## 013 — match: default runs when nothing matches

```ura
// stdout: fallback
// expect: 0
use "@/core"
fn main() i32:
    a i32 = 99
    match a:
        case 1:
            io::out("one\n")
        default:
            io::out("fallback\n")
    return 0
```

---

## 014 — match: break leaves the match early

```ura
// stdout: before
// expect: 0
use "@/core"
fn main() i32:
    a i32 = 1
    match a:
        case 1:
            io::out("before\n")
            break
            io::out("after\n")
    return 0
```

---

## 015 — match: break exits the match, not the enclosing loop

```ura
// stdout: 1
// stdout: 2
// stdout: 3
// expect: 0
use "@/core"
fn main() i32:
    i i32 = 0
    while i < 3:
        i = i + 1
        match i:
            case 2:
                break
        io::out($"{i}\n")
    return 0
```

---

## 016 — match: continue applies to the loop, skipping the rest of the iteration

```ura
// stdout: 1
// stdout: 3
// expect: 0
use "@/core"
fn main() i32:
    i i32 = 0
    while i < 3:
        i = i + 1
        match i:
            case 2:
                continue
        io::out($"{i}\n")
    return 0
```

---

## 017 — match: a case needs at least one value

```ura
// error: expected a value after 'case'
// errors/match/001 — a case needs at least one value
use "@/core"
fn main() i32:
    a i32 = 1
    match a:
        case:
            io::out("x\n")
    return 0
```

---

## 018 — match: case value type must match the subject

```ura
// error: expected 'i32', found 'i8[]'
// errors/match/002 — case value type must match the subject
use "@/core"
fn main() i32:
    a i32 = 1
    match a:
        case "x":
            io::out("x\n")
    return 0
```

---

## 019 — match: a case with no enclosing match

```ura
// error: 'case' without a matching 'match'
// errors/match/003 — a case with no enclosing match
use "@/core"
fn main() i32:
    case 1:
        io::out("x\n")
    return 0
```

---

## 020 — match: a default with no enclosing match

```ura
// error: 'default' without a matching 'match'
// errors/match/004 — a default with no enclosing match
use "@/core"
fn main() i32:
    default:
        io::out("x\n")
    return 0
```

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
