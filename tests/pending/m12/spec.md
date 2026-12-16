# m12

## index

- 007 — spec: a return inside a match case leaves the function
- 008 — spec: a return inside a match inside a loop stops the loop
- 009 — spec: an error that reaches main is printed and main returns 1
- 010 — spec: one spec holds several kinds of error, match takes the one stored
- 011 — spec: a case without a matching match is an error
- 012 — spec: code after a return does not run, the caller matches the error

---

## 007 — spec: a return inside a match case leaves the function

```ura
// stdout: ret = 5
// expect: 0
use "@/core"

spec Pick:
    ok(value i32)
    error(message i8[])

fn get() Pick:
    return Pick::ok(5)

fn pick() i32:
    match get():
        case ok(value):
            return value
        case error(message):
            return 0
    return -1

fn main() i32:
    io::out($"ret = {pick()}\n")
    return 0
```

---

## 008 — spec: a return inside a match inside a loop stops the loop

```ura
// stdout: 1
// stdout: 2
// stdout: stop at 3
// expect: 0
use "@/core"

spec Step:
    go(value i32)
    stop(at i32)

fn step(i i32) Step:
    if i == 3:
        return Step::stop(i)
    return Step::go(i)

fn run() i32:
    i i32 = 1
    while i < 10:
        match step(i):
            case go(value):
                io::out($"{value}\n")
            case stop(at):
                io::out($"stop at {at}\n")
                return at
        i += 1
    return 0

fn main() i32:
    run()
    return 0
```

---

## 009 — spec: an error that reaches main is printed and main returns 1

```ura
// stderr: no file
// expect: 1
use "@/core"

spec Opened:
    ok(fd i32)
    error(message i8[])

fn open(path i8[]) Opened:
    return Opened::error("no file\n")

fn main() i32:
    match open("a.txt"):
        case ok(fd):
            io::out("opened\n")
        case error(message):
            io::err(message)
            return 1
    return 0
```

---

## 010 — spec: one spec holds several kinds of error, match takes the one stored

```ura
// stdout: code 42
// stdout: after
// expect: 0
use "@/core"

spec Failed:
    ok()
    message(text i8[])
    code(number i32)

fn fail() Failed:
    return Failed::code(42)

fn main() i32:
    match fail():
        case ok:
            io::out("ok\n")
        case message(text):
            io::out($"error {text}\n")
        case code(number):
            io::out($"code {number}\n")
    io::out("after\n")
    return 0
```

---

## 011 — spec: a case without a matching match is an error

```ura
// error: 'case' without a matching 'match'
use "@/core"
fn main() i32:
    case ok(value):
        io::out("x\n")
    return 0
```

---

## 012 — spec: code after a return does not run, the caller matches the error

```ura
// stdout: caught: x
// expect: 0
use "@/core"

spec Done:
    ok()
    error(text i8[])

fn boom() Done:
    return Done::error("x")
    io::out("dead\n")

fn main() i32:
    match boom():
        case ok:
            io::out("fine\n")
        case error(text):
            io::out($"caught: {text}\n")
    return 0
```
