# builtins out

## 001 — sizeof: types, values, structs and template parameters

```stdout
1 8 16 2
2 16 8
```
```stderr
```
```status
0
```

## 002 — typeof: the type name as text, also in a template

```stdout
i16 P P P[]
i32[] u8 f64
```
```stderr
```
```status
0
```

## 003 — builtin: output picks the spec from each argument

```stdout
42 122 hi True
```
```stderr
```
```status
0
```

## 004 — builtin: output with literals and escapes

```stdout
n=3	tab
no newline
```
```stderr
```
```status
0
```

## 005 — output: basic output: strings, ints, floats, bools

```stdout
=== Aldric enters the dungeon ===
Floor: 1
Alive: True
Speed: 1.500000
Ready to fight!
```
```stderr
```
```status
0
```

## 006 — output: output with expressions: arithmetic inline

```stdout
Damage dealt: 17
XP gained:    150
Gold split:   30
Bonus:        37
```
```stderr
```
```status
0
```

## 007 — output: output all supported types in one block

```stdout
Name:  Aldric
HP:    100
Grade: S
Alive: True
Speed: 1.750000
```
```stderr
```
```status
0
```

## 008 — output: output() auto-formats each argument by its type

```stdout
hello ura 42 True
```
```stderr
```
```status
0
```

## 009 — builtin: typeof on a value, a string and a struct

```stdout
i32 i8[] User
```
```stderr
```
```status
0
```

## 010 — builtin: typeof on a ref and on a type name

```stdout
&User i32
```
```stderr
```
```status
0
```

## 011 — builtin: typeof / sizeof on scalars

```stdout
typeof x = i32, sizeof x = 4
typeof f = f32, sizeof f = 4
sizeof i64 = 8
```
```stderr
```
```status
0
```

## 012 — builtin: typeof / sizeof on an array

```stdout
typeof a = i32[], sizeof a = 8
```
```stderr
```
```status
0
```

## 013 — builtin: sizeof of every scalar type

```stdout
1 2 4 8
1 4 4 8
1 1
```
```stderr
```
```status
0
```

## 014 — builtin: sizeof of a struct honours ABI padding

```stdout
16
```
```stderr
```
```status
0
```

## 015 — builtin: typeof of a struct gives its name

```stdout
Point
```
```stderr
```
```status
0
```

## 016 — cast: as casting + i64 / i16 via explicit cast

```stdout
300
300
300
5
```
```stderr
```
```status
0
```

## 017 — cast: as converts between f32 and the integer types

```stdout
i32->f32 300.000000
f32->i32 2 -2
i64->f32 7.000000
i16->f32 5.000000
char->f32 65.000000 char->i32 65
bool->f32 1.000000 bool->i32 1
f32->i64 9
round trip 4.000000
```
```stderr
```
```status
0
```

## 018 — cast: char arithmetic and an expression cast back to char

```stdout
A 65 B
'd' - 'a' = 3
spider
```
```stderr
```
```status
0
```

## 019 — literal: f32 literals: declare, print, zero-init, in a function

```stdout
3.140000
2.710000
0.500000
0.000000
```
```stderr
```
```status
0
```

## 020 — literal: f32 arithmetic + comparison, compound assignment

```stdout
5.000000
1.000000
6.000000
1.500000
True
False
4.500000
9.000000
```
```stderr
```
```status
0
```

## 021 — literal: f64 declaration, arithmetic and compound assignment

```stdout
3.141593 2.000000
5.141593 1.141593 6.283185 1.570796
True True True
6.000000
0.000000
```
```stderr
```
```status
0
```

## 022 — literal: a f32 literal takes the type of its target

```stdout
False
-5.000000 3.000000
0.500000
```
```stderr
```
```status
0
```

## 023 — literal: casts between f64, f32 and the integer types

```stdout
d->f32 3.750000  f->f64 1.500000
d->i32 3  d->i64 3
d->i16 3  d->char 
i32->d 7.000000  bool->d 1.000000
round trip 3.000000
```
```stderr
```
```status
0
```

## 024 — literal: integer literals at the edge of each type's range

```stdout
9223372036854775807 -9223372036854775807
2147483647 -2147483647
9007199254740993
```
```stderr
```
```status
0
```

## 025 — literal: a negative literal at the low edge still fits

```stdout
-128 -32768 255 65535
```
```stderr
```
```status
0
```

## 026 — operator: bitwise & | ^ << >>

```stdout
8
14
6
48
6
```
```stderr
```
```status
0
```

## 027 — operator: unary not / minus / bitwise-not

```stdout
-5
False
-6
True
5
```
```stderr
```
```status
0
```

## 028 — operator: compound bitwise assignment

```stdout
and 8  or 15  xor 6
shl 48  shr 12
unsigned shr 2000000000
signed shr -4
```
```stderr
```
```status
0
```

## 029 — directive: a platform-gated top-level proto

```stdout
True
```
```stderr
```
```status
0
```

## 030 — function: nested non-capturing helper function

```stdout
```
```stderr
```
```status
42
```

## 031 — function: infinite recursion overflows the stack

```stdout
```
```stderr
timeout: the monitored command dumped core
Segmentation fault
```
```status
139
```

## 032 — dungeon: floor04

```stdout
Orc takes 17 damage — dead: True
4 squared: 16
```
```stderr
```
```status
0
```

## 033 — dungeon: floor09b

```stdout
100
```
```stderr
```
```status
0
```

## 034 — libft: isalnum

```stdout
is alnum
```
```stderr
```
```status
0
```

## 035 — libft: isalpha

```stdout
is not alpha
```
```stderr
```
```status
0
```

## 036 — libft: isdigit

```stdout
is alnum
```
```stderr
```
```status
0
```

## 037 — builtin: sizeof without parentheses

```stdout
```
```stderr
error: expected '(' after 'sizeof'
at test.ura:5:23
  |
5 |     io::out($"{sizeof x}")
  |                       ^
help: use io::out($"{sizeof( x}")
error: expected ')' after the type or value
at test.ura:5:24
  |
5 |     io::out($"{sizeof x}")
  |                        ^
help: use io::out($"{sizeof x)}")
aborting due to 2 errors
```
```status
1
```

## 038 — builtin: typeof without parentheses

```stdout
```
```stderr
error: expected '(' after 'typeof'
at test.ura:5:23
  |
5 |     io::out($"{typeof x}")
  |                       ^
help: use io::out($"{typeof( x}")
error: expected ')' after the type or value
at test.ura:5:24
  |
5 |     io::out($"{typeof x}")
  |                        ^
help: use io::out($"{typeof x)}")
aborting due to 2 errors
```
```status
1
```

## 039 — literal: a return that does not match the function's type

```stdout
```
```stderr
error: expected 'i32', found 'f64'
at test.ura:5:12
  |
5 |     return 1.5
  |            ^^^
aborting due to 1 error
```
```status
1
```

## 040 — operator: bitwise operator on f32 operands is rejected

```stdout
```
```stderr
error: can't apply '&' to 'f64'
at test.ura:5:17
  |
5 |     x f32 = 1.5 & 2.0
  |                 ^
help: bitwise operators work on integers
error: expected 'f32', found 'f64'
at test.ura:5:17
  |
5 |     x f32 = 1.5 & 2.0
  |                 ^
aborting due to 2 errors
```
```status
1
```

## 041 — joined strings: three pieces, one of them a space

```stdout
hello world 12
```
```stderr
```
```status
0
```

## 042 — literal: an integer literal too wide for i32 keeps its width

```stdout
9000000000
9000000000
9000000001
9000000001
18000000000
42 2147483647
```
```stderr
```
```status
0
```

## 043 — builtin: sizeof folds to a constant

```stdout
```
```stderr
```
```status
20
```

## 044 — literal: f32 and f64 math, casts and printf

```stdout
5.000000 1.000000 6.000000 1.500000
4.500000 9.000000 -9.000000
3.750000 3 7.000000 1.000000
```
```stderr
```
```status
7
```

## 045 — builtin: default argument promotion in a user variadic call

```stdout
3.50 A 7 1 42
123456789
2.50 Z 9
7.00 43
1 0
none
```
```stderr
```
```status
0
```

## 046 — builtins: typeof without an argument

```stdout
```
```stderr
error: unexpected ')'
at test.ura:5:18
  |
5 |    return typeof()
  |                  ^
error: expected ')' after the type or value
at test.ura:5:18
  |
5 |    return typeof()
  |                  ^
help: use return typeof())
aborting due to 2 errors
```
```status
1
```

## 047 — builtins: sizeof with two arguments

```stdout
```
```stderr
error: expected ')' after the type or value
at test.ura:5:19
  |
5 |    return sizeof(x, x)
  |                   ^
help: use return sizeof(x), x)
error: unexpected ','
at test.ura:5:19
  |
5 |    return sizeof(x, x)
  |                   ^
error: unexpected ')'
at test.ura:5:22
  |
5 |    return sizeof(x, x)
  |                      ^
aborting due to 3 errors
```
```status
1
```

## 048 — builtin: typeof and sizeof on chars, bool, and a literal

```stdout
i8[] bool
8 8 1
```
```stderr
```
```status
0
```

## 049 — input: read two lines from stdin

```stdout
name? hello Aldric
age? you said 30
```
```stderr
```
```status
0
```

## 050 — io: io::out, io::err and io::readline from ura-core

```stdout
name? hello Aldric
3 letters? no, 6
```
```stderr
this goes to stderr
```
```status
0
```

## 051 — assert: a true check keeps going

```stdout
ok
```
```stderr
```
```status
0
```

## 052 — assert: a false check prints the file and the line

```stdout
```
```stderr
test.ura:4: assertion failed
timeout: the monitored command dumped core
Aborted
```
```status
134
```

## 053 — assert: a false check can print a message

```stdout
```
```stderr
test.ura:5: assertion failed: n is 0
timeout: the monitored command dumped core
Aborted
```
```status
134
```

## 054 — assert: the condition must be a bool

```stdout
```
```stderr
error: expected 'bool', found 'i32'
at test.ura:4:12
  |
4 |     assert(1)
  |            ^
aborting due to 1 error
```
```status
1
```

## 055 — assert: the message must be a string

```stdout
```
```stderr
error: the assert message is a string
at test.ura:4:18
  |
4 |     assert(True, 1)
  |                  ^
help: write it like: assert(n > 0, "n is 0")
aborting due to 1 error
```
```status
1
```

## 056 — pack: `...args` holds mixed extras as `Any`

```stdout
i32 4 7
String 32 hi
```
```stderr
```
```status
0
```

## 057 — pack: a Ura fn with bare `...` is rejected

```stdout
```
```stderr
error: a Ura fn packs extras with '...args'
at test.ura:2:9
  |
2 | fn dump(...):
  |         ^^^
help: write proto for C '...'
aborting due to 1 error
```
```status
1
```

## 058 — io: out and err write to the two streams

```stdout
ok
```
```stderr
skip
```
```status
0
```

## 059 — io: err then exit 1

```stdout
```
```stderr
no file
```
```status
1
```

## 060 — io: exit can take a status code

```stdout
```
```stderr
no file
```
```status
2
```

## 061 — pack: `...args i32` holds extras as `i32[]`

```stdout
12
12
```
```stderr
```
```status
0
```

## 062 — pack: `args.size` is the extra count

```stdout
3
0
```
```stderr
```
```status
0
```

## 063 — pack: a pack fills a list param of the same item type

```stdout
2 4 5
2
0
0
```
```stderr
```
```status
0
```
