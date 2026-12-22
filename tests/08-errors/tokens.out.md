# tokens out

## 004 — parser error: a function with no name

```stdout
```
```stderr
error: expected a name after 'fn'
at test.ura:4:1
  |
4 | fn () i32:
  | ^^
help: use fn name() i32:
aborting due to 1 error
```
```status
1
```

## 005 — parser error: nothing after =

```stdout
```
```stderr
error: expected a value after '='
at test.ura:4:11
  |
4 |     x i32 =
  |           ^
aborting due to 1 error
```
```status
1
```

## 006 — parser error: nothing after an operator

```stdout
```
```stderr
error: expected a value after '+'
at test.ura:4:15
  |
4 |     x i32 = 1 +
  |               ^
aborting due to 1 error
```
```status
1
```

## 007 — if: basic if: first floor greeting

```stdout
Fresh start
```
```stderr
```
```status
0
```

## 008 — if: if-else: alive or dead check

```stdout
Hero has fallen
```
```stderr
```
```status
0
```

## 009 — if: if-elif-else: floor difficulty rating

```stdout
Normal
```
```stderr
```
```status
0
```

## 010 — function: void fn: announce dungeon floor

```stdout
=== Entering floor 1 ===
=== Entering floor 5 ===
BOSS: The Lich King appears!
```
```stderr
```
```status
0
```

## 011 — function: fn with return value + single-line fns

```stdout
Floor 3 bonus: 150
Hero alive:    True
Boss floor:    True
```
```stderr
```
```status
0
```

## 012 — function: multi-fn: clamp, damage, is_dead

```stdout
Orc takes 17 damage
Orc dead: True
```
```stderr
```
```status
0
```

## 013 — function: value parameters: take_damage

```stdout
<82>
```
```stderr
```
```status
0
```

## 014 — function: a bare return in a void function

```stdout
floor cleared
down
still up
```
```stderr
```
```status
0
```

## 015 — lexer: an unknown escape sequence

```stdout
```
```stderr
error: unknown escape '\q'
at test.ura:5:15
  |
5 |     c char = '\q'
  |               ^^
aborting due to 1 error
```
```status
1
```

## 016 — lexer: a function declaration missing its colon

```stdout
```
```stderr
error: expected ':' after the function header
at test.ura:4:13
  |
4 | fn answer() i32
  |             ^^^
help: use fn answer() i32:
aborting due to 1 error
```
```status
1
```

## 017 — lexer: a function declaration missing its name

```stdout
```
```stderr
error: expected a name after 'fn'
at test.ura:4:1
  |
4 | fn () i32:
  | ^^
help: use fn name() i32:
aborting due to 1 error
```
```status
1
```

## 018 — function: a fn without a return type returns nothing

```stdout
hi
```
```stderr
```
```status
0
```

## 019 — literal: char literals: declare, print, escapes, in a function

```stdout
z
!
A

```
```stderr
```
```status
0
```

## 020 — loop: basic while: count enemy kills

```stdout
<5>
```
```stderr
```
```status
0
```

## 069 — tokenizer error: character with two letters

```stdout
```
```stderr
error: a character holds one letter, found 'ab'
at test.ura:5:14
  |
5 |     c char = 'ab'
  |              ^^^^
help: use "ab" for a string
aborting due to 1 error
```
```status
1
```

## 070 — name error: a variable used before its declaration

```stdout
```
```stderr
error: 'x' is used before its declaration, on line 6
at test.ura:5:13
  |
5 |     y i32 = x + 1
  |             ^
help: move the declaration above this line
aborting due to 1 error
```
```status
1
```

## 071 — name error: a variable declared twice

```stdout
```
```stderr
error: 'x' is already declared, on line 5
at test.ura:6:5
  |
6 |     x i32 = 2
  |     ^
help: use x = 2
aborting due to 1 error
```
```status
1
```

## 072 — name error: a function declared twice

```stdout
```
```stderr
error: 'f' is already defined with these parameters
at test.ura:6:1
  |
6 | fn f() i32:
  | ^^
aborting due to 1 error
```
```status
1
```

## 073 — function: redeclaring a function

```stdout
```
```stderr
error: 'dup' is already defined with these parameters
at test.ura:7:1
  |
7 | fn dup() i32:
  | ^^
aborting due to 1 error
```
```status
1
```

## 074 — function: too many arguments

```stdout
```
```stderr
error: 'add' expects 2 arguments, found 3
at test.ura:8:13
  |
8 |     x i32 = add(1, 2, 3)
  |             ^^^
aborting due to 1 error
```
```status
1
```

## 075 — function: an argument of the wrong type

```stdout
```
```stderr
error: expected 'i8[]', found 'i32'
at test.ura:8:10
  |
8 |     show(42)
  |          ^^
aborting due to 1 error
```
```status
1
```

## 076 — function: two parameters with the same name

```stdout
```
```stderr
error: 'a' is already declared, on line 4
at test.ura:4:15
  |
4 | fn add(a i32, a i32) i32:
  |               ^
aborting due to 1 error
```
```status
1
```

## 077 — lexer: unterminated block comment

```stdout
```
```stderr
error: unterminated comment
at test.ura:4:1
  |
4 | /* this comment never closes
  | ^^
help: close it with */
aborting due to 1 error
```
```status
1
```

## 078 — lexer: a parameter missing its type

```stdout
```
```stderr
error: expected a type after 'a'
at test.ura:4:8
  |
4 | fn add(a, b i32) i32:
  |        ^
aborting due to 1 error
```
```status
1
```

## 079 — lexer: if and while missing their colon

```stdout
```
```stderr
error: expected ':' after the condition
at test.ura:6:12
  |
6 |     if x > 0
  |            ^
help: use if x > 0:
aborting due to 1 error
```
```status
1
```

## 080 — lexer: a struct declaration missing its name

```stdout
```
```stderr
error: expected a struct name after 'struct'
at test.ura:4:1
  |
4 | struct:
  | ^^^^^^
help: use struct Name:
aborting due to 1 error
```
```status
1
```

## 092 — tokenizer: character with two letters

```stdout
```
```stderr
error: a character holds one letter, found 'ab'
at test.ura:4:12
  |
4 |     c i8 = 'ab'
  |            ^^^^
help: use "ab" for a string
aborting due to 1 error
```
```status
1
```

## 093 — functions: missing name

```stdout
```
```stderr
error: expected a name after 'fn'
at test.ura:3:1
  |
3 | fn () i32:
  | ^^
help: use fn name() i32:
aborting due to 1 error
```
```status
1
```

## 094 — functions: defined twice

```stdout
```
```stderr
error: 'f' is already defined with these parameters
at test.ura:6:1
  |
6 | fn f() i32:
  | ^^
aborting due to 1 error
```
```status
1
```

## 095 — functions: overloaded on return type only

```stdout
```
```stderr
error: 'f' can't be overloaded on its return type
at test.ura:6:1
  |
6 | fn f() i8:
  | ^^
aborting due to 1 error
```
```status
1
```

## 096 — expressions: missing operand

```stdout
```
```stderr
error: expected a value after '+'
at test.ura:4:15
  |
4 |     a i32 = 1 +
  |               ^
aborting due to 1 error
```
```status
1
```

## 097 — expressions: assign to a literal

```stdout
```
```stderr
error: undeclared variable 'a'
at test.ura:5:9
  |
5 |     1 = a
  |         ^
help: declare it first, like: a i32 = 0
error: can't assign to a value
at test.ura:4:11
  |
4 |     a i32 = 1
  |           ^
help: assign to a variable, an attribute or an item
error: undeclared variable 'a'
at test.ura:6:12
  |
6 |     return a
  |            ^
help: declare it first, like: a i32 = 0
aborting due to 3 errors
```
```status
1
```

## 098 — expressions: assign to a call

```stdout
```
```stderr
error: can't assign to a value
at test.ura:7:5
  |
7 |     f() = 3
  |     ^
help: assign to a variable, an attribute or an item
aborting due to 1 error
```
```status
1
```

## 099 — expressions: compare a number and a string

```stdout
```
```stderr
error: can't apply '==' to 'i32' and 'i8[]'
at test.ura:5:10
  |
5 |     if a == "x":
  |          ^^
aborting due to 1 error
```
```status
1
```

## 100 — calls: trailing comma

```stdout
```
```stderr
error: expected an argument after ','
at test.ura:7:15
  |
7 |     return f(1,)
  |               ^
help: remove the ','
aborting due to 1 error
```
```status
1
```

## 101 — calls: use a void result

```stdout
```
```stderr
error: expected 'i32', found 'void'
at test.ura:7:13
  |
7 |     x i32 = v()
  |             ^
aborting due to 1 error
```
```status
1
```

## 102 — types: bool into i32

```stdout
```
```stderr
error: expected 'i32', found 'bool'
at test.ura:4:13
  |
4 |     a i32 = True
  |             ^^^^
aborting due to 1 error
```
```status
1
```

## 103 — types: number into bool

```stdout
```
```stderr
error: expected 'bool', found 'i32'
at test.ura:4:14
  |
4 |     b bool = 1
  |              ^
aborting due to 1 error
```
```status
1
```

## 112 — functions: parameter declared twice

```stdout
```
```stderr
error: 'a' is already declared, on line 3
at test.ura:3:13
  |
3 | fn f(a i32, a i32) i32:
  |             ^
aborting due to 1 error
```
```status
1
```

## 113 — variables: declared twice

```stdout
```
```stderr
error: 'a' is already declared, on line 4
at test.ura:5:5
  |
5 |     a i32 = 2
  |     ^
help: use a = 2
aborting due to 1 error
```
```status
1
```

## 114 — variables: used before its declaration

```stdout
```
```stderr
error: 'a' is used before its declaration, on line 5
at test.ura:4:13
  |
4 |     b i32 = a
  |             ^
help: move the declaration above this line
aborting due to 1 error
```
```status
1
```

## 116 — type: compound assignment/unary operator

```stdout
```
```stderr
```
```status
0
```

## 118 — lexer: member access with no member name after .

```stdout
```
```stderr
error: expected an attribute or method name after '.'
at test.ura:10:6
   |
10 |     p.
   |      ^
help: write it like: item.name
aborting due to 1 error
```
```status
1
```

## 119 — name error: unknown type

```stdout
```
```stderr
error: unknown type 'Point'
at test.ura:5:7
  |
5 |     p Point
  |       ^^^^^
help: declare it first, like: struct Point:
aborting due to 1 error
```
```status
1
```

## 120 — functions: variadic not last

```stdout
```
```stderr
error: '...' must be the last parameter
at test.ura:3:9
  |
3 | proto p(..., a i32) i32
  |         ^^^
help: move it to the end
aborting due to 1 error
```
```status
1
```

## 121 — functions: unknown return type

```stdout
```
```stderr
error: unknown type 'Foo'
at test.ura:3:8
  |
3 | fn f() Foo:
  |        ^^^
help: declare it first, like: struct Foo:
aborting due to 1 error
```
```status
1
```

## 122 — functions: unknown parameter type

```stdout
```
```stderr
error: unknown type 'Foo'
at test.ura:3:8
  |
3 | fn f(a Foo) i32:
  |        ^^^
help: declare it first, like: struct Foo:
aborting due to 1 error
```
```status
1
```

## 123 — variables: unknown type

```stdout
```
```stderr
error: unknown type 'Foo'
at test.ura:4:7
  |
4 |     x Foo
  |       ^^^
help: declare it first, like: struct Foo:
aborting due to 1 error
```
```status
1
```

## 124 — control flow: if without a condition

```stdout
```
```stderr
error: expected a condition after 'if'
at test.ura:4:5
  |
4 |     if:
  |     ^^
help: write it, like: if x > 0:
aborting due to 1 error
```
```status
1
```

## 125 — lexer: proto not followed by fn

```stdout
```
```stderr
error: expected '(' after the function name
at test.ura:4:9
  |
4 | proto x i32
  |         ^^^
help: use proto x() i32
aborting due to 1 error
```
```status
1
```

## 126 — builtin: custom putchar via write: print dungeon tiles

```stdout
DUNGEON
```
```stderr
```
```status
0
```

## 127 — lexer: a newline inside a string is an error, join two strings instead

```stdout
```
```stderr
error: unterminated "
at test.ura:3:14
  |
3 |     a i8[] = "hello
  |              ^^^^^^
help: close it with " on the same line
error: unterminated "
at test.ura:4:14
  |
4 |         world"
  |              ^
help: close it with " on the same line
aborting due to 2 errors
```
```status
1
```

## 128 — operator: calling .clean() yourself is rejected

```stdout
```
```stderr
error: 'Vec' has no method 'clean'
at test.ura:12:7
   |
12 |     v.clean()
   |       ^^^^^
aborting due to 1 error
```
```status
1
```

## 129 — structs: method called on the type

```stdout
```
```stderr
error: undeclared variable 'User'
at test.ura:8:12
  |
8 |     return User.get()
  |            ^^^^
help: declare it first, like: User i32 = 0
aborting due to 1 error
```
```status
1
```

## 130 — struct: from a struct that doesn't exist

```stdout
```
```stderr
error: no struct named 'Missing' to take from
at test.ura:3:19
  |
3 | struct Child from Missing:
  |                   ^^^^^^^
aborting due to 1 error
```
```status
1
```

## 131 — ref: a reference function must return a reference, not a bare value

```stdout
```
```stderr
error: expected '&N', found 'N'
at test.ura:7:12
  |
7 |     return n
  |            ^
help: pass its address: &n
aborting due to 1 error
```
```status
1
```

## 132 — struct: an unknown type as a parameter

```stdout
```
```stderr
error: unknown type 'Widget'
at test.ura:3:14
  |
3 | fn process(p Widget):
  |              ^^^^^^
help: declare it first, like: struct Widget:
aborting due to 1 error
```
```status
1
```

## 133 — lexer: a trailing underscore in a number

```stdout
```
```stderr
error: underscore in a number must sit between digits
at test.ura:4:13
  |
4 |     n i32 = 100_
  |             ^^^^
help: write it like 100_000
aborting due to 1 error
```
```status
1
```

## 134 — lexer: a double underscore in a number

```stdout
```
```stderr
error: underscore in a number must sit between digits
at test.ura:4:13
  |
4 |     n i32 = 100__000
  |             ^^^^^^^^
help: write it like 100_000
aborting due to 1 error
```
```status
1
```

