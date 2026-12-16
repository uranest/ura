# m01

## index

- 220 — operator: all arithmetic ops in dungeon combat context
- 229 — operator: type mismatch between operands
- 230 — operator: a comparison result is a bool, not an i32
- 234 — variable: a use before a shadowing declaration binds to the outer one
- 235 — variable: redeclaring a variable in the same scope
- 236 — variable: using a name that was never declared
- 237 — variable: assigning to a name that was never declared
- 238 — variable: a variable does not outlive the block that declared it
- 239 — variable: redeclaring a global
- 240 — variable: a bool takes only True or False
- 241 — variable: assigning a string or a struct to an integer
- 246 — bool: i1 and bool are the same type
- 251 — variables: a variable with the name of a parameter
- 254 — variables: the type written before the name

---

## 220 — operator: all arithmetic ops in dungeon combat context

```ura
// stdout: atk + def:       33
// stdout: atk - def:       17
// stdout: kills * 50:      150
// stdout: total / count:   25
// stdout: atk % xp_cap:    25
// stdout: 10 + 5:          15
// stdout: base_atk + atk:  35
// stdout: 2 + 3 * 4:       14
// stdout: (2 + 3) * 4:     20
// stdout: add:  1.800000
// stdout: sub:  1.200000
// stdout: mul:  0.450000
// stdout: div:  5.000000
// stdout: lt:   False
// stdout: gt:   True
// stdout: lte:  False
// stdout: gte:  True
// stdout: clamp(0.52): 0.520000
// stdout: clamp(0.01): 0.050000
// expect: 0
use "@/core"

fn base_atk() i32:
    return 10

fn clamp(t f32) f32:
    if t < 0.05:
        return 0.05
    return t

fn main() i32:
    atk     i32 = 25
    def     i32 = 8
    kills   i32 = 3
    total   i32 = 100
    count   i32 = 4
    xp_cap  i32 = 70

    // var + var
    io::out($"atk + def:       {atk + def}\n")
    // var - var
    io::out($"atk - def:       {atk - def}\n")
    // var * var
    io::out($"kills * 50:      {kills * 50}\n")
    // var / var
    io::out($"total / count:   {total / count}\n")
    // var % var
    io::out($"atk % xp_cap:    {atk % xp_cap}\n")
    // val + val
    io::out($"10 + 5:          {10 + 5}\n")
    // fn + var
    io::out($"base_atk + atk:  {base_atk() + atk}\n")
    // chained with precedence
    io::out($"2 + 3 * 4:       {2 + 3 * 4}\n")
    io::out($"(2 + 3) * 4:     {(2 + 3) * 4}\n")

    a f32 = 1.5
    b f32 = 0.3

    io::out($"add:  {a + b}\n")  // 1.8
    io::out($"sub:  {a - b}\n")  // 1.2
    io::out($"mul:  {a * b}\n")  // 0.45
    io::out($"div:  {a / b}\n")  // 5.0

    io::out($"lt:   {a < b}\n")  // 0 (false)
    io::out($"gt:   {a > b}\n")  // 1 (true)
    io::out($"lte:  {a <= b}\n")  // 0
    io::out($"gte:  {a >= b}\n")  // 1

    t f32 = 0.8 - 0.28
    io::out($"clamp(0.52): {clamp(t)}\n")  // 0.52
    io::out($"clamp(0.01): {clamp(0.01)}\n")  // 0.05
    return 0
```

---

## 229 — operator: type mismatch between operands

```ura
// error: Cannot use '+' with fn and i32
use "@/core"

fn twice(n i32) i32:
    return n + n
fn main() i32:
    return twice + 1
```

---

## 230 — operator: a comparison result is a bool, not an i32

```ura
// error: Cannot assign bool to i32
use "@/core"

fn main() i32:
    a i32 = 5
    n i32 = a < 9
    return 0
```

---

## 234 — variable: a use before a shadowing declaration binds to the outer one

```ura
// stdout: outer 1
// stdout: inner 2
// stdout: after 1
// stdout: loop y 6
// stdout: shadow y 0
// expect: 0
use "@/core"

fn pick(n i32) i32:
    return n * 2

fn main() i32:
    x i32 = 1
    if 1 < 2:
        // resolves to the OUTER x, even though an inner x follows
        io::out($"outer {x}\n")
        x i32 = 2
        io::out($"inner {x}\n")
    io::out($"after {x}\n")

    y i32 = pick(3)
    while y > 0:
        io::out($"loop y {y}\n")
        y i32 = 0
        io::out($"shadow y {y}\n")
        break
    return 0
```

---

## 235 — variable: redeclaring a variable in the same scope

```ura
// error: Redeclaration of variable 'a'
use "@/core"

fn main() i32:
    a i32 = 1
    a i32 = 2
    return a
```

---

## 236 — variable: using a name that was never declared

```ura
// error: Undeclared variable 'y'
use "@/core"

fn main() i32:
    x i32 = 5
    io::out($"{y}\n")
    return 0
```

---

## 237 — variable: assigning to a name that was never declared

```ura
// error: Undeclared variable 'score'
use "@/core"

fn main() i32:
    score = 100
    io::out($"{score}\n")
    return 0
```

---

## 238 — variable: a variable does not outlive the block that declared it

```ura
// error: Undeclared variable 'y'
use "@/core"

fn main() i32:
    x i32 = 1
    if x > 0:
        y i32 = 5
    io::out($"{y}\n")
    return 0
```

---

## 239 — variable: redeclaring a global

```ura
// error: Redeclaration of variable 'score'
use "@/core"

score i32 = 0
score i32 = 10

fn main() i32:
    io::out($"{score}\n")
    return 0
```

---

## 240 — variable: a bool takes only True or False

```ura
// error: Cannot assign i32 to bool
use "@/core"

fn main() i32:
    b bool = 5
    return 0
```

---

## 241 — variable: assigning a string or a struct to an integer

```ura
// error: Cannot assign array to i32
use "@/core"

struct Point:
    x i32

fn main() i32:
    a i32 = "hello"
    p Point
    b i32 = p
    io::out($"{a}{b}\n")
    return 0
```

---

## 246 — bool: i1 and bool are the same type

```ura
// expect: 2
use "@/core"
fn main() i32:
    a i1 = True
    b bool = a
    if b:
        return 2
    return 0
```

---

## 251 — variables: a variable with the name of a parameter

```ura
use "@/core"
fn f(r i32) i32:
    r i32 = 2
    return r

fn main() i32:
    return f(1)
```

---

## 254 — variables: the type written before the name

```ura
use "@/core"
struct Point:
    x i32

fn main() i32:
    i32 x = 1
    i8[] s = "ab"
    Point p
    p.x = x
    return p.x
```

