# m01

## index

- 084 — tokenizer error: character with two letters
- 105 — name error: a variable used before its declaration
- 106 — name error: a variable declared twice
- 107 — name error: unknown type
- 111 — name error: a function declared twice
- 118 — tokenizer: character with two letters
- 120 — functions: missing name
- 124 — functions: variadic not last
- 125 — functions: unknown return type
- 126 — functions: unknown parameter type
- 127 — functions: parameter declared twice
- 128 — functions: defined twice
- 129 — functions: overloaded on return type only
- 132 — variables: unknown type
- 133 — variables: declared twice
- 134 — variables: used before its declaration
- 137 — expressions: missing operand
- 140 — expressions: assign to a literal
- 141 — expressions: assign to a call
- 142 — expressions: compare a number and a string
- 150 — calls: trailing comma
- 152 — calls: use a void result
- 154 — types: bool into i32
- 155 — types: number into bool
- 169 — control flow: if without a condition
- 175 — type: compound assignment/unary operator
- 179 — builtin: custom putchar via write: print dungeon tiles
- 193 — function: redeclaring a function
- 195 — function: too many arguments
- 196 — function: an argument of the wrong type
- 197 — function: two parameters with the same name
- 202 — lexer: unterminated block comment
- 209 — lexer: a parameter missing its type
- 211 — lexer: if and while missing their colon
- 212 — lexer: proto not followed by fn
- 213 — lexer: a struct declaration missing its name
- 215 — lexer: member access with no member name after .

---

## 084 — tokenizer error: character with two letters

```ura
// error: a character holds one letter, not 2
// help: use "ab" for a string
use "@/core"
fn main() i32:
    c char = 'ab'
    return 0
```

---

## 105 — name error: a variable used before its declaration

```ura
// error: 'x' is used before its declaration, on line 5
// help: move the declaration above this line
use "@/core"
fn main() i32:
    y i32 = x + 1
    x i32 = 1
    return y
```

---

## 106 — name error: a variable declared twice

```ura
// error: 'x' is already declared, on line 4
// help: use x = 2
use "@/core"
fn main() i32:
    x i32 = 1
    x i32 = 2
    return x
```

---

## 107 — name error: unknown type

```ura
// error: unknown type 'Point'
// help: declare it: struct Point:
use "@/core"
fn main() i32:
    p Point
    return 0
```

---

## 111 — name error: a function declared twice

```ura
// error: function 'f' is already declared, on line 2
use "@/core"
fn f() i32:
    return 1

fn f() i32:
    return 2

fn main() i32:
    return f()
```

---

## 118 — tokenizer: character with two letters

```ura
use "@/core"
fn main() i32:
    c i8 = 'ab'
    return 0
```

---

## 120 — functions: missing name

```ura
use "@/core"
fn () i32:
    return 0

fn main() i32:
    return 0
```

---

## 124 — functions: variadic not last

```ura
use "@/core"
proto p(..., a i32) i32

fn main() i32:
    return 0
```

---

## 125 — functions: unknown return type

```ura
use "@/core"
fn f() Foo:
    return 0

fn main() i32:
    return 0
```

---

## 126 — functions: unknown parameter type

```ura
use "@/core"
fn f(a Foo) i32:
    return 0

fn main() i32:
    return 0
```

---

## 127 — functions: parameter declared twice

```ura
use "@/core"
fn f(a i32, a i32) i32:
    return a

fn main() i32:
    return 0
```

---

## 128 — functions: defined twice

```ura
use "@/core"
fn f() i32:
    return 1

fn f() i32:
    return 2

fn main() i32:
    return 0
```

---

## 129 — functions: overloaded on return type only

```ura
use "@/core"
fn f() i32:
    return 1

fn f() i8:
    return 'a'

fn main() i32:
    return 0
```

---

## 132 — variables: unknown type

```ura
use "@/core"
fn main() i32:
    x Foo
    return 0
```

---

## 133 — variables: declared twice

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    a i32 = 2
    return a
```

---

## 134 — variables: used before its declaration

```ura
use "@/core"
fn main() i32:
    b i32 = a
    a i32 = 1
    return b
```

---

## 137 — expressions: missing operand

```ura
use "@/core"
fn main() i32:
    a i32 = 1 +
    return a
```

---

## 140 — expressions: assign to a literal

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    1 = a
    return a
```

---

## 141 — expressions: assign to a call

```ura
use "@/core"
fn f() i32:
    return 1

fn main() i32:
    f() = 3
    return 0
```

---

## 142 — expressions: compare a number and a string

```ura
use "@/core"
fn main() i32:
    a i32 = 1
    if a == "x":
        return 1
    return 0
```

---

## 150 — calls: trailing comma

```ura
use "@/core"
fn f(a i32) i32:
    return a

fn main() i32:
    return f(1,)
```

---

## 152 — calls: use a void result

```ura
use "@/core"
fn v():
    return

fn main() i32:
    x i32 = v()
    return x
```

---

## 154 — types: bool into i32

```ura
use "@/core"
fn main() i32:
    a i32 = True
    return a
```

---

## 155 — types: number into bool

```ura
use "@/core"
fn main() i32:
    b bool = 1
    return 0
```

---

## 169 — control flow: if without a condition

```ura
use "@/core"
fn main() i32:
    if:
        return 1
    return 0
```

---

## 175 — type: compound assignment/unary operator

```ura
use "@/core"
fn main() i32:
    a i32 = -10
    a += +2
    a *= 4
    a /= 2
    a -= 2
    a %= 3
```

---

## 179 — builtin: custom putchar via write: print dungeon tiles

```ura
// stdout: DUNGEON
// expect: 0
use "@/core"

fn putchar(c char) i32:
    buf char[] = [c, '\0']
    io::write(1, buf, 1)
    return 0

fn main() i32:
    putchar('D')
    putchar('U')
    putchar('N')
    putchar('G')
    putchar('E')
    putchar('O')
    putchar('N')
    putchar('\n')
    return 0
```

---

## 193 — function: redeclaring a function

```ura
// error: Redeclaration of function 'dup'
use "@/core"

fn dup() i32:
    return 1

fn dup() i32:
    return 2

fn main() i32:
    return dup()
```

---

## 195 — function: too many arguments

```ura
// error: Wrong number of arguments to 'add'
use "@/core"

fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    x i32 = add(1, 2, 3)
    io::out($"{x}\n")
    return 0
```

---

## 196 — function: an argument of the wrong type

```ura
// error: Argument 1 type mismatch in call to 'show'
use "@/core"

fn show(s char[]):
    io::out($"{s}\n")

fn main() i32:
    show(42)
    return 0
```

---

## 197 — function: two parameters with the same name

```ura
// error: Redeclaration of variable 'a'
use "@/core"

fn add(a i32, a i32) i32:
    return a

fn main() i32:
    io::out($"{add(1, 2)}\n")
    return 0
```

---

## 202 — lexer: unterminated block comment

```ura
// error: unclosed comment
use "@/core"

/* this comment never closes
fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 209 — lexer: a parameter missing its type

```ura
// error: Expected a type
use "@/core"

fn add(a, b i32) i32:
    return a + b

fn main() i32:
    io::out($"{add(1, 2)}\n")
    return 0
```

---

## 211 — lexer: if and while missing their colon

```ura
// error: expected ':' after the if condition
use "@/core"

fn main() i32:
    x i32 = 5
    if x > 0
        io::out("positive\n")
    return 0
```

---

## 212 — lexer: proto not followed by fn

```ura
// error: Expected 'fn' after 'proto'
use "@/core"

proto x i32

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 213 — lexer: a struct declaration missing its name

```ura
// error: Expected a struct name after 'struct'
use "@/core"

struct:
    x i32

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 215 — lexer: member access with no member name after .

```ura
// error: Expected a member name after '.'
use "@/core"
use "@/posix"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    p.
    return 0
```

