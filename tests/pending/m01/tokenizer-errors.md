# m01

## index

- 084 — tokenizer error: character with two letters
- 093 — parser error: a function with no name
- 100 — parser error: nothing after =
- 101 — parser error: nothing after an operator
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
- 130 — functions: return at top level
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
- 180 — if: basic if: first floor greeting
- 181 — if: if-else: alive or dead check
- 182 — if: if-elif-else: floor difficulty rating
- 183 — function: void fn: announce dungeon floor
- 184 — function: fn with return value + single-line fns
- 185 — function: multi-fn: clamp, damage, is_dead
- 191 — function: value parameters: take_damage
- 193 — function: redeclaring a function
- 195 — function: too many arguments
- 196 — function: an argument of the wrong type
- 197 — function: two parameters with the same name
- 199 — function: a bare return in a void function
- 202 — lexer: unterminated block comment
- 204 — lexer: an unknown escape sequence
- 207 — lexer: a function declaration missing its colon
- 208 — lexer: a function declaration missing its name
- 209 — lexer: a parameter missing its type
- 210 — function: a fn without a return type returns nothing
- 211 — lexer: if and while missing their colon
- 212 — lexer: proto not followed by fn
- 213 — lexer: a struct declaration missing its name
- 215 — lexer: member access with no member name after .
- 217 — literal: char literals: declare, print, escapes, in a function
- 218 — loop: basic while: count enemy kills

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

## 093 — parser error: a function with no name

```ura
// error: expected a name after 'fn'
// help: use fn name() i32:
use "@/core"
fn () i32:
    return 0
```

---

## 100 — parser error: nothing after =

```ura
// error: expected a value after '='
use "@/core"
fn main() i32:
    x i32 =
    return 0
```

---

## 101 — parser error: nothing after an operator

```ura
// error: expected a value after '+'
use "@/core"
fn main() i32:
    x i32 = 1 +
    return x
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

## 130 — functions: return at top level

```ura
use "@/core"
return 1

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

## 180 — if: basic if: first floor greeting

```ura
// stdout: Fresh start
// expect: 0
use "@/core"

fn main() i32:
    floor i32 = 1
    if floor == 1:
        io::out("Fresh start\n")
    return 0
```

---

## 181 — if: if-else: alive or dead check

```ura
// stdout: Hero has fallen
// expect: 0
use "@/core"

fn main() i32:
    hp i32 = 0
    if hp > 0:
        io::out("Hero is alive\n")
    else:
        io::out("Hero has fallen\n")
    return 0
```

---

## 182 — if: if-elif-else: floor difficulty rating

```ura
// stdout: Normal
// expect: 0
use "@/core"

fn main() i32:
    floor i32 = 6
    if floor < 3:
        io::out("Easy\n")
    elif floor < 7:
        io::out("Normal\n")
    else:
        io::out("Hard\n")
    return 0
```

---

## 183 — function: void fn: announce dungeon floor

```ura
// stdout: === Entering floor 1 ===
// stdout: === Entering floor 5 ===
// stdout: BOSS: The Lich King appears!
// expect: 0
use "@/core"

fn announce_floor(floor i32):
    io::out($"=== Entering floor {floor} ===\n")

fn announce_boss(name char[]):
    io::out($"BOSS: {name} appears!\n")

fn main() i32:
    announce_floor(1)
    announce_floor(5)
    announce_boss("The Lich King")
    return 0
```

---

## 184 — function: fn with return value + single-line fns

```ura
// stdout: Floor 3 bonus: 150
// stdout: Hero alive:    True
// stdout: Boss floor:    True
// expect: 0
use "@/core"

fn victory_bonus(floor i32) i32:
    return floor * 50

fn is_alive(hp i32) bool: return hp > 0
fn is_boss_floor(floor i32) bool: return floor == 10

fn main() i32:
    bonus i32 = victory_bonus(3)
    io::out($"Floor 3 bonus: {bonus}\n")
    io::out($"Hero alive:    {is_alive(80)}\n")
    io::out($"Boss floor:    {is_boss_floor(10)}\n")
    return 0
```

---

## 185 — function: multi-fn: clamp, damage, is_dead

```ura
// stdout: Orc takes 17 damage
// stdout: Orc dead: True
// expect: 0
use "@/core"

fn clamp(val i32, lo i32, hi i32) i32:
    if val < lo:
        return lo
    if val > hi:
        return hi
    return val

fn damage(atk i32, def i32) i32:
    return clamp(atk - def, 0, 999)

fn is_dead(hp i32) bool:
    return hp <= 0

fn main() i32:
    d i32 = damage(25, 8)
    io::out($"Orc takes {d} damage\n")
    io::out($"Orc dead: {is_dead(d - 60)}\n")
    return 0
```

---

## 191 — function: value parameters: take_damage

```ura
// stdout: <82>
// expect: 0
use "@/core"

fn take_damage(hp i32, atk i32) i32:
    return hp - atk

fn main() i32:
    result i32 = take_damage(100, 18)
    io::out($"<{result}>\n")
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

## 199 — function: a bare return in a void function

```ura
// stdout: floor cleared
// stdout: down
// stdout: still up
// expect: 0
use "@/core"

fn announce():
    io::out("floor cleared\n")
    return

fn guard(hp i32):
    if hp <= 0:
        io::out("down\n")
        return
    io::out("still up\n")

fn main() i32:
    announce()
    guard(0)
    guard(5)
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

## 204 — lexer: an unknown escape sequence

```ura
// error: unknown escape '\q'
use "@/core"

fn main() i32:
    c char = '\q'
    io::out($"{c}\n")
    return 0
```

---

## 207 — lexer: a function declaration missing its colon

```ura
// error: expected ':' after the function header
use "@/core"

fn answer() i32
    return 42

fn main() i32:
    io::out($"{answer()}\n")
    return 0
```

---

## 208 — lexer: a function declaration missing its name

```ura
// error: expected a name after 'fn'
use "@/core"

fn () i32:
    return 0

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

## 210 — function: a fn without a return type returns nothing

```ura
// stdout: hi
// expect: 0
use "@/core"

fn greet():
    io::out("hi\n")

fn main() i32:
    greet()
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

---

## 217 — literal: char literals: declare, print, escapes, in a function

```ura
// stdout: z
// stdout: !
// stdout: A
// expect: 0
use "@/core"

fn grade() char:
    return 'A'

fn main() i32:
    c char = 'z'
    io::out($"{c}\n")
    io::out("!\n")
    io::out($"{grade()}\n")
    io::out("\n")
    return 0
```

---

## 218 — loop: basic while: count enemy kills

```ura
// stdout: <5>
// expect: 0
use "@/core"

fn main() i32:
    kills i32 = 0
    while kills < 5:
        kills = kills + 1
    io::out($"<{kills}>\n")
    return 0
```
