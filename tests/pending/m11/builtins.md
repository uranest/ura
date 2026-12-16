# m11

## index

- 001 — builtins: typeof without an argument
- 002 — builtins: sizeof with two arguments
- 005 — builtin: sizeof folds to a constant
- 008 — builtin: sizeof without parentheses
- 009 — builtin: typeof without parentheses
- 010 — builtin: typeof and sizeof on chars, bool, and a literal
- 017 — cast: a struct cannot be cast to or from a scalar
- 018 — cast: casting a scalar to a struct
- 024 — literal: a return that does not match the function's type
- 026 — literal: an integer literal too wide for i32 keeps its width
- 032 — operator: bitwise operator on f32 operands is rejected
- 033 — operator: divide by zero prints file:line and exits 1
- 034 — operator: f32 division by zero traps (not inf)
- 035 — literal: f32 and f64 math, casts and printf

---

## 001 — builtins: typeof without an argument

```ura
// error: 'typeof' takes one argument, got 0
use "@/core"
fn main() i32:
   x i32 = 1
   return typeof()
```

---

## 002 — builtins: sizeof with two arguments

```ura
// error: 'sizeof' takes one argument, got 2
use "@/core"
fn main() i32:
   x i32 = 1
   return sizeof(x, x)
```

---

## 005 — builtin: sizeof folds to a constant

```ura
use "@/core"
struct Pad:
   flag i8
   count i32

fn main() i32:
   x i32
   s i8[]
   p Pad
   return sizeof(x) + sizeof(s) + sizeof(p)
```

---

## 008 — builtin: sizeof without parentheses

```ura
// error: Expected '(' after 'sizeof'
use "@/core"
fn main() i32:
    x i32 = 5
    io::out($"{sizeof x}")
    return 0
```

---

## 009 — builtin: typeof without parentheses

```ura
// error: Expected '(' after 'typeof'
use "@/core"
fn main() i32:
    x i32 = 5
    io::out($"{typeof x}")
    return 0
```

---

## 010 — builtin: typeof and sizeof on chars, bool, and a literal

```ura
// stdout: i8[] bool
// stdout: 16 8 1
// expect: 0
use "@/core"

fn main() i32:
    s char[] = "hello"
    b bool  = True
    io::out($"{typeof(s)} {typeof(b)}\n")
    io::out($"{sizeof("hello")} {sizeof(s)} {sizeof(b)}\n")
    return 0
```

---

## 017 — cast: a struct cannot be cast to or from a scalar

```ura
// error: Cannot cast Point to i32
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    n i32 = p as i32
    io::out($"{n}\n")
    return 0
```

---

## 018 — cast: casting a scalar to a struct

```ura
// error: Cannot cast i32 to Point
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point = 5 as Point
    io::out($"{p.x}\n")
    return 0
```

---

## 024 — literal: a return that does not match the function's type

```ura
// error: 'f' returns i32, but this returns f32
use "@/core"

fn f() i32:
    return 1.5

fn main() i32:
    io::out($"{f()}\n")
    return 0
```

---

## 026 — literal: an integer literal too wide for i32 keeps its width

```ura
// stdout: 9000000000
// stdout: 9000000000
// stdout: 9000000001
// stdout: 9000000001
// stdout: 18000000000
// stdout: 42 2147483647
// expect: 0
use "@/core"

fn twice(n i64) i64:
    return n * 2

fn main() i32:
    with_target i64 = 9000000000
    io::out($"{with_target}\n")
    io::out($"{9000000000}\n")
    io::out($"{9000000000 + 1}\n")
    io::out($"{1 + 9000000000}\n")
    io::out($"{twice(9000000000)}\n")
    io::out($"{42} {2147483647}\n")
    return 0
```

---

## 032 — operator: bitwise operator on f32 operands is rejected

```ura
// error: Bitwise and shift operators require integer operands
use "@/core"

fn main() i32:
    x f32 = 1.5 & 2.0
    return 0
```

---

## 033 — operator: divide by zero prints file:line and exits 1

```ura
// stderr: runtime error: Division by zero
// expect: 1
use "@/core"

fn main() i32:
    b i32 = 0
    a i32 = 10
    c i32 = a / b
    return 0
```

---

## 034 — operator: f32 division by zero traps (not inf)

```ura
// stderr: runtime error: Division by zero
// expect: 1
use "@/core"

fn main() i32:
    b f32 = 0.0
    a f32 = 10.0
    c f32 = a / b
    return 0
```

---

## 035 — literal: f32 and f64 math, casts and printf

```ura
// stdout: 5.000000 1.000000 6.000000 1.500000
// stdout: 4.500000 9.000000 -9.000000
// stdout: 3.750000 3 7.000000 1.000000
// expect: 7
use "@/core"
proto printf(fmt i8[], ...) i32

fn half() f32:
    return 0.5

fn main() i32:
    a f32 = 3.0
    b f32 = 2.0
    printf("%f %f %f %f\n", a + b, a - b, a * b, a / b)
    a += 1.5
    c f64 = 4.5
    c *= 2.0
    printf("%f %f %f\n", a, c, -c)
    d f64 = 3.75
    printf("%f %d %f %f\n", d, d as i32, 7 as f64, True as f64)
    if a > b and half() == 0.5:
        return 7
    return 0
```
