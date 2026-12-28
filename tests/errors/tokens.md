# errors/tokens

## index

- 004 — parser error: a function with no name
- 005 — parser error: nothing after =
- 006 — parser error: nothing after an operator
- 007 — if: basic if: first floor greeting
- 008 — if: if-else: alive or dead check
- 009 — if: if-elif-else: floor difficulty rating
- 010 — function: void fn: announce dungeon floor
- 011 — function: fn with return value + single-line fns
- 012 — function: multi-fn: clamp, damage, is_dead
- 013 — function: value parameters: take_damage
- 014 — function: a bare return in a void function
- 015 — lexer: an unknown escape sequence
- 016 — lexer: a function declaration missing its colon
- 017 — lexer: a function declaration missing its name
- 018 — function: a fn without a return type returns nothing
- 019 — literal: char literals: declare, print, escapes, in a function
- 020 — loop: basic while: count enemy kills
- 069 — tokenizer error: character with two letters
- 070 — name error: a variable used before its declaration
- 071 — name error: a variable declared twice
- 072 — name error: a function declared twice
- 073 — function: redeclaring a function
- 074 — function: too many arguments
- 075 — function: an argument of the wrong type
- 076 — function: two parameters with the same name
- 077 — lexer: unterminated block comment
- 078 — lexer: a parameter missing its type
- 079 — lexer: if and while missing their colon
- 080 — lexer: a struct declaration missing its name
- 092 — tokenizer: character with two letters
- 093 — functions: missing name
- 094 — functions: defined twice
- 095 — functions: overloaded on return type only
- 096 — expressions: missing operand
- 097 — expressions: assign to a literal
- 098 — expressions: assign to a call
- 099 — expressions: compare a number and a string
- 100 — calls: trailing comma
- 101 — calls: use a void result
- 102 — types: bool into i32
- 103 — types: number into bool
- 112 — functions: parameter declared twice
- 113 — variables: declared twice
- 114 — variables: used before its declaration
- 116 — type: compound assignment/unary operator
- 118 — lexer: member access with no member name after .
- 119 — name error: unknown type
- 120 — functions: variadic not last
- 121 — functions: unknown return type
- 122 — functions: unknown parameter type
- 123 — variables: unknown type
- 124 — control flow: if without a condition
- 125 — lexer: proto not followed by fn
- 126 — builtin: custom putchar via write: print dungeon tiles
- 127 — lexer: a newline inside a string is an error, join two strings instead
- 128 — operator: calling .clean() yourself is rejected
- 129 — structs: method called on the type
- 130 — struct: from a struct that doesn't exist
- 131 — ref: a reference function must return a reference, not a bare value
- 132 — struct: an unknown type as a parameter
- 133 — lexer: a trailing underscore in a number
- 134 — lexer: a double underscore in a number

---

## 004 — parser error: a function with no name

```ura
// error: expected a name after 'fn'
// help: use fn name() i32:
use "@/core"
fn () i32:
    return 0
```

---

## 005 — parser error: nothing after =

```ura
// error: expected a value after '='
use "@/core"
fn main() i32:
    x i32 =
    return 0
```

---

## 006 — parser error: nothing after an operator

```ura
// error: expected a value after '+'
use "@/core"
fn main() i32:
    x i32 = 1 +
    return x
```

---

## 007 — if: basic if: first floor greeting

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

## 008 — if: if-else: alive or dead check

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

## 009 — if: if-elif-else: floor difficulty rating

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

## 010 — function: void fn: announce dungeon floor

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

## 011 — function: fn with return value + single-line fns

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

## 012 — function: multi-fn: clamp, damage, is_dead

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

## 013 — function: value parameters: take_damage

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

## 014 — function: a bare return in a void function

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

## 015 — lexer: an unknown escape sequence

```ura
// error: unknown escape '\q'
use "@/core"

fn main() i32:
    c char = '\q'
    io::out($"{c}\n")
    return 0
```

---

## 016 — lexer: a function declaration missing its colon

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

## 017 — lexer: a function declaration missing its name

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

## 018 — function: a fn without a return type returns nothing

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

## 019 — literal: char literals: declare, print, escapes, in a function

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

## 020 — loop: basic while: count enemy kills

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

---

## 069 — tokenizer error: character with two letters

```ura
// error: a character holds one letter, found 'ab'
// help: use "ab" for a string
use "@/core"
fn main() i32:
    c char = 'ab'
    return 0
```

---

## 070 — name error: a variable used before its declaration

```ura
// error: 'x' is used before its declaration, on line 6
// help: move the declaration above this line
use "@/core"
fn main() i32:
    y i32 = x + 1
    x i32 = 1
    return y
```

---

## 071 — name error: a variable declared twice

```ura
// error: 'x' is already declared, on line 5
// help: use x = 2
use "@/core"
fn main() i32:
    x i32 = 1
    x i32 = 2
    return x
```

---

## 072 — name error: a function declared twice

```ura
// error: 'f' is already defined with these parameters
use "@/core"
fn f() i32:
    return 1

fn f() i32:
    return 2

fn main() i32:
    return f()
```

---

## 073 — function: redeclaring a function

```ura
// error: 'dup' is already defined with these parameters
use "@/core"

fn dup() i32:
    return 1

fn dup() i32:
    return 2

fn main() i32:
    return dup()
```

---

## 074 — function: too many arguments

```ura
// error: 'add' expects 2 arguments, found 3
use "@/core"

fn add(a i32, b i32) i32:
    return a + b

fn main() i32:
    x i32 = add(1, 2, 3)
    io::out($"{x}\n")
    return 0
```

---

## 075 — function: an argument of the wrong type

```ura
// error: expected 'i8[]', found 'i32'
use "@/core"

fn show(s char[]):
    io::out($"{s}\n")

fn main() i32:
    show(42)
    return 0
```

---

## 076 — function: two parameters with the same name

```ura
// error: 'a' is already declared, on line 4
use "@/core"

fn add(a i32, a i32) i32:
    return a

fn main() i32:
    io::out($"{add(1, 2)}\n")
    return 0
```

---

## 077 — lexer: unterminated block comment

```ura
// error: unterminated comment
use "@/core"

/* this comment never closes
fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 078 — lexer: a parameter missing its type

```ura
// error: expected a type after 'a'
use "@/core"

fn add(a, b i32) i32:
    return a + b

fn main() i32:
    io::out($"{add(1, 2)}\n")
    return 0
```

---

## 079 — lexer: if and while missing their colon

```ura
// error: expected ':' after the condition
use "@/core"

fn main() i32:
    x i32 = 5
    if x > 0
        io::out("positive\n")
    return 0
```

---

## 080 — lexer: a struct declaration missing its name

```ura
// error: expected a struct name after 'struct'
use "@/core"

struct:
    x i32

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 092 — tokenizer: character with two letters

```ura
// error: a character holds one letter, found 'ab'
use "@/core"
fn main() i32:
    c i8 = 'ab'
    return 0
```

---

## 093 — functions: missing name

```ura
// error: expected a name after 'fn'
use "@/core"
fn () i32:
    return 0

fn main() i32:
    return 0
```

---

## 094 — functions: defined twice

```ura
// error: 'f' is already defined with these parameters
use "@/core"
fn f() i32:
    return 1

fn f() i32:
    return 2

fn main() i32:
    return 0
```

---

## 095 — functions: overloaded on return type only

```ura
// error: 'f' can't be overloaded on its return type
use "@/core"
fn f() i32:
    return 1

fn f() i8:
    return 'a'

fn main() i32:
    return 0
```

---

## 096 — expressions: missing operand

```ura
// error: expected a value after '+'
use "@/core"
fn main() i32:
    a i32 = 1 +
    return a
```

---

## 097 — expressions: assign to a literal

```ura
// error: can't assign to a value
use "@/core"
fn main() i32:
    a i32 = 1
    1 = a
    return a
```

---

## 098 — expressions: assign to a call

```ura
// error: can't assign to a value
use "@/core"
fn f() i32:
    return 1

fn main() i32:
    f() = 3
    return 0
```

---

## 099 — expressions: compare a number and a string

```ura
// error: can't apply '==' to 'i32' and 'i8[]'
use "@/core"
fn main() i32:
    a i32 = 1
    if a == "x":
        return 1
    return 0
```

---

## 100 — calls: trailing comma

```ura
// error: expected an argument after ','
use "@/core"
fn f(a i32) i32:
    return a

fn main() i32:
    return f(1,)
```

---

## 101 — calls: use a void result

```ura
// error: expected 'i32', found 'void'
use "@/core"
fn v():
    return

fn main() i32:
    x i32 = v()
    return x
```

---

## 102 — types: bool into i32

```ura
// error: expected 'i32', found 'bool'
use "@/core"
fn main() i32:
    a i32 = True
    return a
```

---

## 103 — types: number into bool

```ura
// error: expected 'bool', found 'i32'
use "@/core"
fn main() i32:
    b bool = 1
    return 0
```

---

## 112 — functions: parameter declared twice

```ura
// error: 'a' is already declared, on line 3
use "@/core"
fn f(a i32, a i32) i32:
    return a

fn main() i32:
    return 0
```

---

## 113 — variables: declared twice

```ura
// error: 'a' is already declared, on line 4
use "@/core"
fn main() i32:
    a i32 = 1
    a i32 = 2
    return a
```

---

## 114 — variables: used before its declaration

```ura
// error: 'a' is used before its declaration, on line 5
use "@/core"
fn main() i32:
    b i32 = a
    a i32 = 1
    return b
```

---

## 116 — type: compound assignment/unary operator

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

## 118 — lexer: member access with no member name after .

```ura
// error: expected an attribute or method name after '.'
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    p.
    return 0
```

---

## 119 — name error: unknown type

```ura
// error: unknown type 'Point'
// help: declare it: struct Point:
use "@/core"
fn main() i32:
    p Point
    return 0
```

---

## 120 — functions: variadic not last

```ura
// error: '...' must be the last parameter
use "@/core"
proto p(..., a i32) i32

fn main() i32:
    return 0
```

---

## 121 — functions: unknown return type

```ura
// error: unknown type 'Foo'
use "@/core"
fn f() Foo:
    return 0

fn main() i32:
    return 0
```

---

## 122 — functions: unknown parameter type

```ura
// error: unknown type 'Foo'
use "@/core"
fn f(a Foo) i32:
    return 0

fn main() i32:
    return 0
```

---

## 123 — variables: unknown type

```ura
// error: unknown type 'Foo'
use "@/core"
fn main() i32:
    x Foo
    return 0
```

---

## 124 — control flow: if without a condition

```ura
// error: expected a condition after 'if'
use "@/core"
fn main() i32:
    if:
        return 1
    return 0
```

---

## 125 — lexer: proto not followed by fn

```ura
// error: expected '(' after the function name
use "@/core"

proto x i32

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 126 — builtin: custom putchar via write: print dungeon tiles

```ura
// stdout: DUNGEON
// expect: 0
use "@/core"

fn putchar(c char) i32:
    buf char[] = [c, '\0']
    cstd::write(1, buf, 1)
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

## 127 — lexer: a newline inside a string is an error, join two strings instead

```ura
// error: unterminated "
fn main() i32:
    a i8[] = "hello
        world"
    return 0
```

---

## 128 — operator: calling .clean() yourself is rejected

```ura
// error: 'Vec' has no method 'clean'
use "@/core"

struct Vec:
    x i32

operator clean(value &Vec):
    io::out("dropping\n")

fn main() i32:
    v Vec
    v.clean()
    return 0
```

---

## 129 — structs: method called on the type

```ura
// error: undeclared variable 'User'
use "@/core"
struct User:
    a i32
    fn get() i32:
        return self.a
fn main() i32:
    return User.get()
```

---

## 130 — struct: from a struct that doesn't exist

```ura
// error: no struct named 'Missing' to take from
use "@/core"
struct Child from Missing:
    x i32
fn main() i32:
    return 0
```

---

## 131 — ref: a reference function must return a reference, not a bare value

```ura
// error: returns a reference
use "@/core"
struct N:
    v i32
fn g() &N:
    n N
    return n
fn main() i32:
    return 0
```

---

## 132 — struct: an unknown type as a parameter

```ura
// error: unknown type 'Widget'
use "@/core"
fn process(p Widget):
    return
fn main() i32:
    return 0
```

---

## 133 — lexer: a trailing underscore in a number

```ura
// error: underscore in a number must sit between digits

fn main() i32:
    n i32 = 100_
    return 0
```

---

## 134 — lexer: a double underscore in a number

```ura
// error: underscore in a number must sit between digits

fn main() i32:
    n i32 = 100__000
    return 0
```

