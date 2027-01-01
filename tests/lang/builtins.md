# lang/builtins

## index

- 001 — sizeof: types, values, structs and template parameters
- 002 — typeof: the type name as text, also in a template
- 003 — builtin: output picks the spec from each argument
- 004 — builtin: output with literals and escapes
- 005 — output: basic output: strings, ints, floats, bools
- 006 — output: output with expressions: arithmetic inline
- 007 — output: output all supported types in one block
- 008 — output: output() auto-formats each argument by its type
- 009 — builtin: typeof on a value, a string and a struct
- 010 — builtin: typeof on a ref and on a type name
- 011 — builtin: typeof / sizeof on scalars
- 012 — builtin: typeof / sizeof on an array
- 013 — builtin: sizeof of every scalar type
- 014 — builtin: sizeof of a struct honours ABI padding
- 015 — builtin: typeof of a struct gives its name
- 016 — cast: as casting + i64 / i16 via explicit cast
- 017 — cast: as converts between f32 and the integer types
- 018 — cast: char arithmetic and an expression cast back to char
- 019 — literal: f32 literals: declare, print, zero-init, in a function
- 020 — literal: f32 arithmetic + comparison, compound assignment
- 021 — literal: f64 declaration, arithmetic and compound assignment
- 022 — literal: a f32 literal takes the type of its target
- 023 — literal: casts between f64, f32 and the integer types
- 024 — literal: integer literals at the edge of each type's range
- 025 — literal: a negative literal at the low edge still fits
- 026 — operator: bitwise & | ^ << >>
- 027 — operator: unary not / minus / bitwise-not
- 028 — operator: compound bitwise assignment
- 029 — directive: a platform-gated top-level proto
- 030 — function: nested non-capturing helper function
- 031 — function: infinite recursion overflows the stack
- 032 — dungeon: floor04
- 033 — dungeon: floor09b
- 034 — libft: isalnum
- 035 — libft: isalpha
- 036 — libft: isdigit
- 037 — builtin: sizeof without parentheses
- 038 — builtin: typeof without parentheses
- 039 — literal: a return that does not match the function's type
- 040 — operator: bitwise operator on f32 operands is rejected
- 041 — joined strings: three pieces, one of them a space
- 042 — literal: an integer literal too wide for i32 keeps its width
- 043 — builtin: sizeof folds to a constant
- 044 — literal: f32 and f64 math, casts and printf
- 045 — builtin: default argument promotion in a user variadic call
- 046 — builtins: typeof without an argument
- 047 — builtins: sizeof with two arguments
- 048 — builtin: typeof and sizeof on chars, bool, and a literal
- 049 — input: read two lines from stdin
- 050 — io: io::out, io::err and io::readline from ura-core
- 051 — assert: a true check keeps going
- 052 — assert: a false check prints the file and the line
- 053 — assert: a false check can print a message
- 054 — assert: the condition must be a bool
- 055 — assert: the message must be a string
- 056 — pack: `...args` holds mixed extras as `Any`
- 061 — pack: `...args i32` holds extras as `i32[]`
- 062 — pack: `args.size` is the extra count
- 063 — pack: a pack fills a list param of the same item type
- 057 — pack: a Ura fn with bare `...` is rejected
- 058 — io: out and err write to the two streams
- 059 — io: err then exit 1
- 060 — io: exit can take a status code

---

## 001 — sizeof: types, values, structs and template parameters

```ura
proto printf(fmt i8[], ...) i32

struct P:
    a i32
    b i64

template<T>:
    fn size() u64:
        return sizeof(T)

fn main() i32:
    x i16
    printf("%lu %lu %lu %lu\n", sizeof(i8), sizeof(i64), sizeof(P), sizeof(x))
    printf("%lu %lu %lu\n", size<i16>(), size<P>(), size<i32[]>())
    return 0
```

---

## 002 — typeof: the type name as text, also in a template

```ura
proto printf(fmt i8[], ...) i32

struct P:
    a i32

template<T>:
    fn name() i8[]:
        return typeof(T)

fn main() i32:
    x i16
    p P
    ps P[]
    printf("%s %s %s %s\n", typeof(x), typeof(P), typeof(p), typeof(ps))
    printf("%s %s %s\n", typeof(i32[]), typeof(1 as u8), name<f64>())
    return 0
```

---

## 003 — builtin: output picks the spec from each argument

```ura
use "@/core"
fn main() i32:
   n i32 = 42
   c i8 = 'z'
   s i8[] = "hi"
   flag bool = n > 1
   io::out($"{n} {c} {s} {flag}\n")
   return 0
```

---

## 004 — builtin: output with literals and escapes

```ura
use "@/core"
fn main() i32:
   n i32 = 3
   io::out($"n={n}\ttab\n")
   io::out("no newline")
   io::out("\n")
   return 0
```

---

## 005 — output: basic output: strings, ints, floats, bools

```ura
// stdout: === Aldric enters the dungeon ===
// stdout: Floor: 1
// stdout: Alive: True
// stdout: Speed: 1.500000
// stdout: Ready to fight!
// expect: 0
use "@/core"

fn main() i32:
    io::out("=== Aldric enters the dungeon ===\n")
    io::out($"Floor: {1}\n")
    io::out($"Alive: {True}\n")
    io::out($"Speed: {1.5}\n")
    io::out("Ready to fight!\n")
    return 0
```

---

## 006 — output: output with expressions: arithmetic inline

```ura
// stdout: Damage dealt: 17
// stdout: XP gained:    150
// stdout: Gold split:   30
// stdout: Bonus:        37
// expect: 0
use "@/core"

fn main() i32:
    io::out($"Damage dealt: {25 - 8}\n")
    io::out($"XP gained:    {3 * 50}\n")
    io::out($"Gold split:   {120 / 4}\n")
    io::out($"Bonus:        {7 + 3 * 10}\n")
    return 0
```

---

## 007 — output: output all supported types in one block

```ura
// stdout: Name:  Aldric
// stdout: HP:    100
// stdout: Grade: S
// stdout: Alive: True
// stdout: Speed: 1.750000
// expect: 0
use "@/core"

fn main() i32:
    name  char[] = "Aldric"
    hp    i32   = 100
    grade char  = 'S'
    alive bool  = True
    speed f32 = 1.75

    io::out($"Name:  {name}\n")
    io::out($"HP:    {hp}\n")
    io::out($"Grade: {grade}\n")
    io::out($"Alive: {alive}\n")
    io::out($"Speed: {speed}\n")
    return 0
```

---

## 008 — output: output() auto-formats each argument by its type

```ura
// stdout: hello ura 42 True
// expect: 0
use "@/core"

fn main() i32:
    name char[] = "ura"
    n i32 = 42
    ok bool = True
    io::out($"hello {name} {n} {ok}\n")
    return 0
```

---

## 009 — builtin: typeof on a value, a string and a struct

```ura
use "@/core"
struct User:
   count i32

fn main() i32:
   x i32 = 1
   s i8[] = "abc"
   u User
   io::out($"{typeof(x)} {typeof(s)} {typeof(u)}\n")
   return 0
```

---

## 010 — builtin: typeof on a ref and on a type name

```ura
use "@/core"
struct User:
   count i32

fn main() i32:
   u User
   p &User = &u
   io::out($"{typeof(&p)} {typeof(i32)}\n")
   return 0
```

---

## 011 — builtin: typeof / sizeof on scalars

```ura
// stdout: typeof x = i32, sizeof x = 4
// stdout: typeof f = f32, sizeof f = 4
// stdout: sizeof i64 = 8
// expect: 0
use "@/core"

fn main() i32:
    x i32   = 5
    f f32 = 1.5
    io::out($"typeof x = {typeof(x)}, sizeof x = {sizeof(x)}\n")
    io::out($"typeof f = {typeof(f)}, sizeof f = {sizeof(f)}\n")
    io::out($"sizeof i64 = {sizeof(1 as i64)}\n")
    return 0
```

---

## 012 — builtin: typeof / sizeof on an array

```ura
// stdout: typeof a = i32[], sizeof a = 8
// expect: 0
use "@/core"

fn main() i32:
    a i32[] = [1, 2, 3]
    io::out($"typeof a = {typeof(a)}, sizeof a = {sizeof(a)}\n")
    return 0
```

---

## 013 — builtin: sizeof of every scalar type

```ura
// stdout: 1 2 4 8
// stdout: 1 4 4 8
// stdout: 1 1
// expect: 0
use "@/core"
fn main() i32:
    io::out($"{sizeof(i8)} {sizeof(i16)} {sizeof(i32)} {sizeof(i64)}\n")
    io::out($"{sizeof(u8)} {sizeof(u32)} {sizeof(f32)} {sizeof(f64)}\n")
    io::out($"{sizeof(bool)} {sizeof(char)}\n")
    return 0
```

---

## 014 — builtin: sizeof of a struct honours ABI padding

```ura
// stdout: 16
// expect: 0
use "@/core"
struct Point:
    x i32
    y i64

fn main() i32:
    p Point
    io::out($"{sizeof(p)}\n")
    return 0
```

---

## 015 — builtin: typeof of a struct gives its name

```ura
// stdout: Point
// expect: 0
use "@/core"
struct Point:
    x i32
    y i64

fn main() i32:
    p Point
    io::out($"{typeof(p)}\n")
    return 0
```

---

## 016 — cast: as casting + i64 / i16 via explicit cast

```ura
// stdout: 300
// stdout: 300
// stdout: 300
// stdout: 5
// expect: 0
use "@/core"

fn main() i32:
    a i32   = 300
    big i64  = a as i64
    small i16 = a as i16
    c i32   = big as i32
    io::out($"{big}\n")
    io::out($"{small}\n")
    io::out($"{c}\n")
    io::out($"{5 as i64}\n")
    return 0
```

---

## 017 — cast: as converts between f32 and the integer types

```ura
// stdout: i32->f32 300.000000
// stdout: f32->i32 2 -2
// stdout: i64->f32 7.000000
// stdout: i16->f32 5.000000
// stdout: char->f32 65.000000 char->i32 65
// stdout: bool->f32 1.000000 bool->i32 1
// stdout: f32->i64 9
// stdout: round trip 4.000000
// expect: 0
use "@/core"

fn main() i32:
    i i32   = 300
    f f32 = i as f32
    io::out($"i32->f32 {f}\n")
    io::out($"f32->i32 {2.9 as i32} {(0.0 - 2.9) as i32}\n")
    l i64  = 7 as i64
    io::out($"i64->f32 {l as f32}\n")
    s i16 = 5 as i16
    io::out($"i16->f32 {s as f32}\n")
    c char  = 'A'
    io::out($"char->f32 {c as f32} char->i32 {c as i32}\n")
    b bool  = True
    io::out($"bool->f32 {b as f32} bool->i32 {b as i32}\n")
    io::out($"f32->i64 {9.75 as i64}\n")
    io::out($"round trip {4.9 as i32 as f32}\n")
    return 0
```

---

## 018 — cast: char arithmetic and an expression cast back to char

```ura
// stdout: A 65 B
// stdout: 'd' - 'a' = 3
// stdout: spider
// expect: 0
use "@/core"

fn main() i32:
    grade char = 'A'
    code  i32  = grade as i32
    // an expression cast back to char
    back  char = (code + 1) as char
    io::out($"{grade} {code} {back}\n")

    // arithmetic on two char literals
    diff i32 = 'd' as i32 - 'a' as i32
    io::out($"'d' - 'a' = {diff}\n")

    // an expression used as an array index
    roll i32 = 7
    names char[][] = ["orc", "spider", "dragon"]
    io::out($"{names[roll % 3]}\n")
    return 0
```

---

## 019 — literal: f32 literals: declare, print, zero-init, in a function

```ura
// stdout: 3.140000
// stdout: 2.710000
// stdout: 0.500000
// stdout: 0.000000
// expect: 0
use "@/core"

fn half() f32:
    return 0.5

fn main() i32:
    x f32 = 3.14
    io::out($"{x}\n")
    io::out($"{2.71}\n")
    io::out($"{half()}\n")
    y f32
    io::out($"{y}\n")
    return 0
```

---

## 020 — literal: f32 arithmetic + comparison, compound assignment

```ura
// stdout: 5.000000
// stdout: 1.000000
// stdout: 6.000000
// stdout: 1.500000
// stdout: True
// stdout: False
// stdout: 4.500000
// stdout: 9.000000
// expect: 0
use "@/core"

fn main() i32:
    a f32 = 3.0
    b f32 = 2.0
    io::out($"{a + b}\n")
    io::out($"{a - b}\n")
    io::out($"{a * b}\n")
    io::out($"{a / b}\n")
    io::out($"{a > b}\n")
    io::out($"{a == b}\n")
    a += 1.5
    io::out($"{a}\n")
    a *= 2.0
    io::out($"{a}\n")
    return 0
```

---

## 021 — literal: f64 declaration, arithmetic and compound assignment

```ura
// stdout: 3.141593 2.000000
// stdout: 5.141593 1.141593 6.283185 1.570796
// stdout: True True True
// stdout: 6.000000
// stdout: 0.000000
// expect: 0
use "@/core"

fn main() i32:
    d f64 = 3.141592653589793
    e f64 = 2.0
    io::out($"{d} {e}\n")
    io::out($"{d + e} {d - e} {d * e} {d / e}\n")
    io::out($"{d > e} {d == d} {d != e}\n")

    c f64 = 10.0
    c += 2.5
    c -= 0.5
    c *= 2.0
    c /= 4.0
    io::out($"{c}\n")

    // zero-init
    z f64
    io::out($"{z}\n")
    return 0
```

---

## 022 — literal: a f32 literal takes the type of its target

```ura
// stdout: False
// stdout: -5.000000 3.000000
// stdout: 0.500000
// expect: 0
use "@/core"

fn half() f64:
    return 0.5

fn scale(x f64) f64:
    return x * 2.0

fn main() i32:
    // same digits, two different types
    d f64 = 3.141592653589793
    f f32  = 3.141592653589793
    // the f32 rounding is lossy, so widening it back does NOT equal d
    io::out($"{(f as f64) == d}\n")

    // an expression built only from literals adopts too, and unary minus
    // desugars to 0 - x, so its synthesised zero must be a f32
    io::out($"{scale(-2.5)} {scale(1.0 + 0.5)}\n")

    // inference at a return
    io::out($"{half()}\n")
    return 0
```

---

## 023 — literal: casts between f64, f32 and the integer types

```ura
// stdout: d->f32 3.750000  f->f64 1.500000
// stdout: d->i32 3  d->i64 3
// stdout: d->i16 3  d->char 
// stdout: i32->d 7.000000  bool->d 1.000000
// stdout: round trip 3.000000
// expect: 0
use "@/core"

fn main() i32:
    d f64 = 3.75
    f f32  = 1.5
    io::out($"d->f32 {d as f32}  f->f64 {f as f64}\n")
    io::out($"d->i32 {d as i32}  d->i64 {d as i64}\n")
    io::out($"d->i16 {d as i16}  d->char {d as char}\n")
    io::out($"i32->d {7 as f64}  bool->d {True as f64}\n")
    io::out($"round trip {d as i32 as f64}\n")
    return 0
```

---

## 024 — literal: integer literals at the edge of each type's range

```ura
// stdout: 9223372036854775807 -9223372036854775807
// stdout: 2147483647 -2147483647
// stdout: 9007199254740993
// expect: 0
use "@/core"

fn main() i32:
    i64_max i64 = 9223372036854775807
    i64_min i64 = -9223372036854775807
    i32_max i32 = 2147483647
    i32_min i32 = -2147483647
    exact   i64 = 9007199254740993

    io::out($"{i64_max} {i64_min}\n")
    io::out($"{i32_max} {i32_min}\n")
    io::out($"{exact}\n")
    return 0
```

---

## 025 — literal: a negative literal at the low edge still fits

```ura
// stdout: -128 -32768 255 65535
// expect: 0
use "@/core"

fn main() i32:
    a i8  = -128
    b i16 = -32768
    c u8  = 255
    d u16 = 65535
    io::out($"{a as i32} {b} {c} {d}\n")
    return 0
```

---

## 026 — operator: bitwise & | ^ << >>

```ura
// stdout: 8
// stdout: 14
// stdout: 6
// stdout: 48
// stdout: 6
// expect: 0
use "@/core"

fn main() i32:
    a i32 = 12
    b i32 = 10
    io::out($"{a & b}\n")
    io::out($"{a | b}\n")
    io::out($"{a ^ b}\n")
    io::out($"{a << 2}\n")
    io::out($"{a >> 1}\n")
    return 0
```

---

## 027 — operator: unary not / minus / bitwise-not

```ura
// stdout: -5
// stdout: False
// stdout: -6
// stdout: True
// stdout: 5
// expect: 0
use "@/core"

fn main() i32:
    a i32 = 5
    t bool = True
    io::out($"{-a}\n")
    io::out($"{not t}\n")
    io::out($"{~a}\n")
    io::out($"{not (a < 3)}\n")
    io::out($"{-a + 10}\n")
    return 0
```

---

## 028 — operator: compound bitwise assignment

```ura
// stdout: and 8  or 15  xor 6
// stdout: shl 48  shr 12
// stdout: unsigned shr 2000000000
// stdout: signed shr -4
// expect: 0
use "@/core"

fn main() i32:
    a i32 = 12
    a &= 10
    b i32 = 12
    b |= 3
    c i32 = 12
    c ^= 10
    io::out($"and {a}  or {b}  xor {c}\n")

    d i32 = 3
    d <<= 4
    e i32 = 48
    e >>= 2
    io::out($"shl {d}  shr {e}\n")

    // an unsigned right shift is logical, not arithmetic
    u u32 = 4000000000 as u32
    u >>= 1
    io::out($"unsigned shr {u}\n")

    // a signed one keeps the sign
    s i32 = 0 - 16
    s >>= 2
    io::out($"signed shr {s}\n")
    return 0
```

---

## 029 — directive: a platform-gated top-level proto

```ura
// stdout: True
// expect: 0
use "@/core"
@if os("macos") or os("linux"):
    proto getpid() i32
@else:
    proto GetCurrentProcessId() u32
@end

fn main() i32:
    io::out($"{getpid() > 0}\n")
    return 0
```

---

## 030 — function: nested non-capturing helper function

```ura
// expect: 42
use "@/core"

fn main() i32:
    fn dbl(k i32) i32:
        return k + k
    return dbl(21)
```

---

## 031 — function: infinite recursion overflows the stack

```ura
// expect: 139
// leaks: ok
use "@/core"

fn recurse(n i32) i32:
    return recurse(n)

fn main() i32:
    return recurse(1)
```

---

## 032 — dungeon: floor04

```ura
// stdout: Orc takes 17 damage — dead: True
// stdout: 4 squared: 16
// expect: 0
// dungeon/floor04.ura
use "@/core"
fn clamp(val i32, lo i32, hi i32) i32:
    if val < lo: return lo
    if val > hi: return hi
    return val

fn damage(atk i32, def i32) i32:
    return clamp(atk - def, 0, 999)

fn is_dead(hp i32) bool:
    return hp <= 0

fn square(n i32) i32:      return n * n
fn is_digit(c char) bool:  return c >= '0' and c <= '9'

fn main() i32:
    d i32 = damage(25, 8)
    io::out($"Orc takes {d} damage — dead: {is_dead(d - 60)}\n")
    io::out($"4 squared: {square(4)}\n")
    return 0
```

---

## 033 — dungeon: floor09b

```ura
// stdout: 100
// expect: 0
// dungeon/floor09b.ura
use "@/core"
fn main() i32:
    hp  i32     = 80
    r &i32 = &hp
    r   = 100
    io::out($"{hp}\n")
    return 0
```

---

## 034 — libft: isalnum

```ura
// stdout: is alnum
// expect: 0
// libft/isalnum.ura
use "@/core"
fn isalpha(c char) bool: return c >= 'a' and c <= 'z'
fn isdigit(c char) bool: return c >= '1' and c <= '9'
fn isalnum(c char) bool: return isalpha(c) or isdigit(c)

fn main() i32:
    if isalnum('1'):
        io::out("is alnum\n")
    else:
        io::out("is not alnum\n")
    return 0
```

---

## 035 — libft: isalpha

```ura
// stdout: is not alpha
// expect: 0
// libft/isalpha.ura
use "@/core"
fn isalpha(c char) bool: return c >= 'a' and c <= 'z'

fn main() i32:
    if isalpha('1'):
        io::out("is alpha\n")
    else:
        io::out("is not alpha\n")
    return 0
```

---

## 036 — libft: isdigit

```ura
// stdout: is alnum
// expect: 0
// libft/isdigit.ura
use "@/core"
fn isdigit(c char) bool: return c >= '1' and c <= '9'

fn main() i32:
    if isdigit('1'):
        io::out("is alnum\n")
    else:
        io::out("is not alnum\n")
    return 0
```

---

## 037 — builtin: sizeof without parentheses

```ura
// error: expected '(' after 'sizeof'
use "@/core"
fn main() i32:
    x i32 = 5
    io::out($"{sizeof x}")
    return 0
```

---

## 038 — builtin: typeof without parentheses

```ura
// error: expected '(' after 'typeof'
use "@/core"
fn main() i32:
    x i32 = 5
    io::out($"{typeof x}")
    return 0
```

---

## 039 — literal: a return that does not match the function's type

```ura
// error: expected 'i32', found 'f64'
use "@/core"

fn f() i32:
    return 1.5

fn main() i32:
    io::out($"{f()}\n")
    return 0
```

---

## 040 — operator: bitwise operator on f32 operands is rejected

```ura
// error: can't apply '&' to 'f64'
use "@/core"

fn main() i32:
    x f32 = 1.5 & 2.0
    return 0
```

---

## 041 — joined strings: three pieces, one of them a space

```ura
// stdout: hello world 12
// expect: 0
use "@/core"
fn main() i32:
    a i32 = 12
    text String = "hello"
        " "
        "world"
    io::out($"{text} {a}\n")
    return 0
```

---

## 042 — literal: an integer literal too wide for i32 keeps its width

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

## 043 — builtin: sizeof folds to a constant

```ura
use "@/core"
struct Pad:
   flag i8
   count i32

fn main() i32:
   x i32
   s i8[]
   p Pad
   return (sizeof(x) + sizeof(s) + sizeof(p)) as i32
```

---

## 044 — literal: f32 and f64 math, casts and printf

```ura
// stdout: 5.000000 1.000000 6.000000 1.500000
// stdout: 4.500000 9.000000 -9.000000
// stdout: 3.750000 3 7.000000 1.000000
// expect: 7
use "@/core"

fn half() f32:
    return 0.5

fn main() i32:
    a f32 = 3.0
    b f32 = 2.0
    cstd::printf("%f %f %f %f\n", a + b, a - b, a * b, a / b)
    a += 1.5
    c f64 = 4.5
    c *= 2.0
    cstd::printf("%f %f %f\n", a, c, -c)
    d f64 = 3.75
    cstd::printf("%f %d %f %f\n", d, d as i32, 7 as f64, True as f64)
    if a > b and half() == 0.5:
        return 7
    return 0
```

---

## 045 — builtin: default argument promotion in a user variadic call

```ura
// stdout: 3.50 A 7 1 42
// stdout: 123456789
// stdout: 2.50 Z 9
// stdout: 7.00 43
// stdout: 1 0
// stdout: none
// expect: 0
use "@/core"


fn main() i32:
    f f32 = 3.5
    c char  = 'A'
    s i16 = 7 as i16
    b bool  = True
    l i64  = 123456789 as i64
    i i32   = 42

    cstd::printf("%.2f %c %d %d %d\n", f, c, s, b, i)
    cstd::printf("%ld\n", l)
    cstd::printf("%.2f %c %d\n", 2.5, 'Z', 9)
    cstd::printf("%.2f %d\n", f + f, i + 1)
    cstd::printf("%d %d\n", 1 < 2, 3 == 4)
    cstd::printf("none\n")
    return 0
```

---

## 046 — builtins: typeof without an argument

```ura
// error: 'typeof' takes one argument, got 0
use "@/core"
fn main() i32:
   x i32 = 1
   return typeof()
```

---

## 047 — builtins: sizeof with two arguments

```ura
// error: 'sizeof' takes one argument, got 2
use "@/core"
fn main() i32:
   x i32 = 1
   return sizeof(x, x)
```

---

## 048 — builtin: typeof and sizeof on chars, bool, and a literal

```ura
// stdout: i8[] bool
// stdout: 8 8 1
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

## 049 — input: read two lines from stdin

```ura
// stdin: Aldric
// stdin: 30
// stdout: name? hello Aldric
// stdout: age? you said 30
// expect: 0
use "@/core"
fn main() i32:
    io::out("name? ")
    name String = io::readline()
    io::out($"hello {name}\n")
    io::out("age? ")
    age String = io::readline()
    io::out($"you said {age}\n")
    return 0
```

---

## 050 — io: io::out, io::err and io::readline from ura-core

```ura
// stdin: Aldric
// stdout: name? hello Aldric
// stdout: 3 letters? no, 6
// expect: 0
use "@/core"
fn main() i32:
    io::out("name? ")
    name String = io::readline()
    io::out($"hello {name}\n")
    io::err("this goes to stderr\n")
    io::out($"3 letters? no, {name.size()}\n")
    return 0
```

---

## 051 — assert: a true check keeps going

```ura
// stdout: ok
// expect: 0
use "@/core"
fn main() i32:
    n i32 = 2
    assert(n > 0)
    io::out("ok\n")
    return 0
```

---

## 052 — assert: a false check prints the file and the line

```ura
// expect: 134
use "@/core"
fn main() i32:
    assert(False)
    return 0
```

---

## 053 — assert: a false check can print a message

```ura
// expect: 134
use "@/core"
fn main() i32:
    n i32 = 0
    assert(n > 0, "n is 0")
    return 0
```

---

## 054 — assert: the condition must be a bool

```ura
// error: expected 'bool'
use "@/core"
fn main() i32:
    assert(1)
    return 0
```

---

## 055 — assert: the message must be a string

```ura
// error: the assert message is a string
use "@/core"
fn main() i32:
    assert(True, 1)
    return 0
```

---

## 056 — pack: `...args` holds mixed extras as `Any`

```ura
// stdout: i32 4 7
// stdout: String 32 hi
// expect: 0
use "@/core"

fn dump(...args):
    for a in args:
        io::out($"{a.type} {a.size}")
        if a.type == typeof(i32):
            io::out($" {a as i32}")
        if a.type == typeof(String):
            io::out($" {a as String}")
        io::out("\n")

fn main() i32:
    text String = "hi"
    dump(7, text)
    return 0
```

---

## 061 — pack: `...args i32` holds extras as `i32[]`

```ura
// stdout: 12
// stdout: 12
// expect: 0
use "@/core"

fn sum(...args i32) i32:
    total i32 = 0
    for n in args:
        total += n
    return total

fn main() i32:
    io::out($"{sum(4, 8)}\n")
    io::out($"{sum(1, 2, 3, 6)}\n")
    return 0
```

---

## 062 — pack: `args.size` is the extra count

```ura
// stdout: 3
// stdout: 0
// expect: 0
use "@/core"

fn nsize(...args i32) i32:
    return args.size

fn main() i32:
    io::out($"{nsize(1, 2, 3)}\n")
    io::out($"{nsize()}\n")
    return 0
```

---

## 063 — pack: a pack fills a list param of the same item type

```ura
// stdout: 2 4 5
// stdout: 2
// stdout: 0
// expect: 0
use "@/core"

fn take(xs Array<i32>) i32:
    io::out($"{xs.size}")
    if xs.size > 0:
        io::out($" {xs[0]}")
    if xs.size > 1:
        io::out($" {xs[1]}")
    io::out("\n")
    return xs.size

fn pass(...args i32) i32:
    return take(args)

fn main() i32:
    io::out($"{pass(4, 5)}\n")
    io::out($"{pass()}\n")
    return 0
```

---

## 057 — pack: a Ura fn with bare `...` is rejected

```ura
// error: a Ura fn packs extras with '...args'
fn dump(...):
    return

fn main() i32:
    return 0
```

---

## 058 — io: out and err write to the two streams

```ura
// stdout: ok
// expect: 0
use "@/core"
fn main() i32:
    io::err("skip\n")
    io::out("ok\n")
    return 0
```

---

## 059 — io: err then exit 1

```ura
// leaks: ok
// expect: 1
use "@/core"
fn main() i32:
    io::err("no file\n")
    exit(1)
    return 0
```

---

## 060 — io: exit can take a status code

```ura
// leaks: ok
// expect: 2
use "@/core"
fn main() i32:
    io::err("no file\n")
    exit(2)
    return 0
```

