# arrays out

## 001 — array: literal and indexing

```stdout
```
```stderr
```
```status
10
```

## 002 — array: write through an index

```stdout
```
```stderr
```
```status
9
```

## 003 — array: index from a variable

```stdout
```
```stderr
```
```status
9
```

## 004 — array: index from an expression

```stdout
```
```stderr
```
```status
8
```

## 005 — array: literal made of variables

```stdout
```
```stderr
```
```status
16
```

## 006 — array: compound assignment on an element

```stdout
```
```stderr
```
```status
18
```

## 007 — array: loop over an array

```stdout
3 1 4 1 5
```
```stderr
```
```status
14
```

## 008 — array: an array passed to a function

```stdout
```
```stderr
```
```status
6
```

## 009 — array: a function writes into the caller's array

```stdout
```
```stderr
```
```status
7
```

## 010 — array: a string is a writable i8[]

```stdout
xbc
```
```stderr
```
```status
1
```

## 011 — array: an array of bools

```stdout
```
```stderr
```
```status
2
```

## 012 — proto: a string in a variable

```stdout
<abcdef>
```
```stderr
```
```status
0
```

## 014 — proto: proto variadic function

```stdout
<abcdef>
```
```stderr
```
```status
0
```

## 015 — proto: chars type

```stdout
```
```stderr
```
```status
0
```

## 016 — ref: write through a ref

```stdout
a = 12
```
```stderr
```
```status
12
```

## 017 — ref: read through a ref, then write

```stdout
p = 10, a = 15
```
```stderr
```
```status
15
```

## 018 — ref: compound assignment through a ref

```stdout
```
```stderr
```
```status
24
```

## 019 — ref: swap with ref parameters

```stdout
a = 2, b = 1
```
```stderr
```
```status
21
```

## 020 — ref: a ref parameter changes the caller

```stdout
```
```stderr
```
```status
3
```

## 021 — ref: p1 = p2 copies the value

```stdout
a = 2, b = 2
```
```stderr
```
```status
2
```

## 022 — ref: p1 = &p2 rebinds

```stdout
a = 1, b = 9
```
```stderr
```
```status
9
```

## 023 — ref: pass a ref parameter on to another function

```stdout
```
```stderr
```
```status
2
```

## 024 — ref: a ref to a bool

```stdout
```
```stderr
```
```status
1
```

## 025 — ref: a ref in a loop

```stdout
1 2 3 4 5 
```
```stderr
```
```status
15
```

## 026 — ref: take the address of a variable

```stdout
```
```stderr
```
```status
0
```

## 027 — crazy: fibonacci with a memo array

```stdout
```
```stderr
```
```status
109
```

## 028 — crazy: upper-case a string in place

```stdout
HELLO, URA
```
```stderr
```
```status
10
```

## 029 — crazy: not and ! on bools, in a loop

```stdout
```
```stderr
```
```status
12
```

## 030 — crazy: count trues with as, then a cast that wraps

```stdout
```
```stderr
```
```status
6
```

## 031 — crazy: caesar cipher: char arithmetic with as

```stdout
khoor, zruog | hello, world
```
```stderr
```
```status
104
```

## 032 — crazy: print the alphabet with a char counter

```stdout
abcde
```
```stderr
```
```status
102
```

## 034 — crazy: transpose a 3x3 matrix stored flat

```stdout
```
```stderr
```
```status
154
```

## 035 — crazy: a ref to an array element

```stdout
```
```stderr
```
```status
92
```

## 036 — crazy: an array literal made of calls

```stdout
```
```stderr
```
```status
50
```

## 037 — crazy: elif chain on one line each, with not / and / or

```stdout
```
```stderr
```
```status
31
```

## 038 — crazy: reverse a string, palindromes, a while on one line

```stdout
gnal aru
```
```stderr
```
```status
83
```

## 039 — crazy: sieve of eratosthenes on a bool array

```stdout
```
```stderr
```
```status
77
```

## 040 — crazy: atoi: parse numbers from strings

```stdout
```
```stderr
```
```status
85
```

## 041 — crazy: itoa: write a number's digits into a buffer

```stdout
9071
```
```stderr
```
```status
57
```

## 042 — crazy: print a number in hex with as

```stdout
0000beef
```
```stderr
```
```status
98
```

## 043 — crazy: a string builder on a global buffer

```stdout
x=1234, y=7
```
```stderr
```
```status
12
```

## 044 — parser error: unclosed [ in an array literal

```stdout
```
```stderr
error: expected ']' after the items
at test.ura:4:19
  |
4 |     a i32[] = [1, 2
  |                   ^
help: use a i32[] = [1, 2]
aborting due to 1 error
```
```status
1
```

## 045 — refs: address of a literal

```stdout
```
```stderr
error: can't take the address of this
at test.ura:2:14
  |
2 |     p &i32 = &5
  |              ^
help: use a variable, an item or an attribute, like: &a or &a[0]
aborting due to 1 error
```
```status
1
```

## 046 — refs: address of an expression

```stdout
```
```stderr
error: can't take the address of this
at test.ura:3:14
  |
3 |     p &i32 = &(a + 1)
  |              ^
help: use a variable, an item or an attribute, like: &a or &a[0]
aborting due to 1 error
```
```status
1
```

## 047 — refs: ref to a different type

```stdout
```
```stderr
error: expected '&i32', found '&i8'
at test.ura:3:14
  |
3 |     p &i32 = &c
  |              ^
aborting due to 1 error
```
```status
1
```

## 048 — calls: missing & on a ref argument

```stdout
```
```stderr
error: expected '&i32', found 'i32'
at test.ura:6:7
  |
6 |     f(a)
  |       ^
help: pass its address: &a
aborting due to 1 error
```
```status
1
```

## 049 — arrays: unclosed type

```stdout
```
```stderr
error: expected ']' after the index
at test.ura:3:12
  |
3 |     return 0
  |            ^
help: use return 0]
aborting due to 1 error
```
```status
1
```

## 050 — arrays: index a non-array

```stdout
```
```stderr
error: can't index 'i32'
at test.ura:3:13
  |
3 |     return a[0]
  |             ^
aborting due to 1 error
```
```status
1
```

## 051 — arrays: index with a string

```stdout
```
```stderr
error: the index must be an integer, not 'i8[]'
at test.ura:3:13
  |
3 |     return x["a"]
  |             ^
aborting due to 1 error
```
```status
1
```

## 052 — arrays: mixed element types

```stdout
```
```stderr
error: expected 'i32', found 'i8[]'
at test.ura:2:19
  |
2 |     x i32[] = [1, "a"]
  |                   ^^^
aborting due to 1 error
```
```status
1
```

## 053 — arrays: array into a scalar

```stdout
```
```stderr
error: expected 'i32', found 'i32[]'
at test.ura:2:13
  |
2 |     a i32 = [1, 2]
  |             ^
aborting due to 1 error
```
```status
1
```

## 054 — arrays: unclosed literal

```stdout
```
```stderr
error: expected ']' after the items
at test.ura:2:19
  |
2 |     x i32[] = [1, 2
  |                   ^
help: use x i32[] = [1, 2]
aborting due to 1 error
```
```status
1
```

## 055 — array: string as i8[] is writable

```stdout
```
```stderr
```
```status
1
```

## 056 — array: array passed to a function

```stdout
```
```stderr
```
```status
6
```

## 057 — ref: write through a ref

```stdout
```
```stderr
```
```status
12
```

## 058 — ref: ref as parameter

```stdout
```
```stderr
```
```status
2
```

## 059 — ref: read through a ref

```stdout
```
```stderr
```
```status
10
```

## 060 — ref: math through a ref

```stdout
```
```stderr
```
```status
15
```

## 061 — ref: copy the pointed value between refs

```stdout
```
```stderr
```
```status
2
```

## 062 — ref: rebind a ref

```stdout
```
```stderr
```
```status
9
```

## 063 — function: fn returns ref

```stdout
```
```stderr
```
```status
6
```

## 064 — function: swap

```stdout
```
```stderr
```
```status
21
```

## 065 — function: overloaded function

```stdout
int 42
str hi
```
```stderr
```
```status
0
```

## 066 — array: array literal with mixed element types

```stdout
```
```stderr
error: expected 'i32', found 'bool'
at test.ura:3:19
  |
3 |     a i32[] = [1, True, 3]
  |                   ^^^^
aborting due to 1 error
```
```status
1
```

## 067 — array: missing closing bracket on index

```stdout
```
```stderr
error: expected ']' after the index
at test.ura:4:15
  |
4 |     output(a[0)
  |               ^
help: use output(a[0])
aborting due to 1 error
```
```status
1
```

## 068 — function: ref parameter mutates the caller (counter)

```stdout
```
```stderr
```
```status
2
```

## 069 — function: a void function with a ref parameter

```stdout
```
```stderr
```
```status
6
```

## 070 — ref: binding a reference to the wrong type

```stdout
```
```stderr
error: expected '&i8[]', found '&i32'
at test.ura:5:17
  |
5 |     y &char[] = &x
  |                 ^
aborting due to 1 error
```
```status
1
```

## 071 — ref: a ref parameter given a value

```stdout
```
```stderr
error: expected '&i32', found 'i32'
at test.ura:8:17
  |
8 |     return tick(5)
  |                 ^
aborting due to 1 error
```
```status
1
```

## 072 — ref: taking a reference to a literal

```stdout
```
```stderr
error: can't take the address of this
at test.ura:4:14
  |
4 |     r &i32 = &5
  |              ^
help: use a variable, an item or an attribute, like: &a or &a[0]
aborting due to 1 error
```
```status
1
```

## 073 — ref: a by-value parameter given a reference

```stdout
```
```stderr
error: expected 'i32', found '&i32'
at test.ura:8:18
  |
8 |     return twice(&x)
  |                  ^
aborting due to 1 error
```
```status
1
```

## 074 — ref: a reference to a name that does not exist

```stdout
```
```stderr
error: undeclared variable 'ghost'
at test.ura:4:15
  |
4 |     r &i32 = &ghost
  |               ^^^^^
help: declare it first, like: ghost i32 = 0
aborting due to 1 error
```
```status
1
```

## 075 — use: an error after a use points at the user's file and line

```stdout
```
```stderr
error: can't find '@/missing/string'
at test.ura:1:5
  |
1 | use "@/missing/string"
  |     ^^^^^^^^^^^^^^^^^^
help: install it first, like: ura install missing/string
aborting due to 1 error
```
```status
1
```

## 076 — refs: address of a call

```stdout
```
```stderr
error: can't take the address of this
at test.ura:5:14
  |
5 |     p &i32 = &f()
  |              ^
help: use a variable, an item or an attribute, like: &a or &a[0]
aborting due to 1 error
```
```status
1
```

## 077 — array: an empty literal is no array, safe to compare and free

```stdout
empty
set
empty
```
```stderr
```
```status
0
```

## 078 — (was milestone08 001) array: 2D array literal and nested indexing

```stdout
m[0][0]=1 m[1][1]=4
m[0][1]=99
```
```stderr
```
```status
0
```

## 079 — lexer: :: must be followed by a name

```stdout
```
```stderr
error: 'String' has no pub variable or call ''
at test.ura:6:5
  |
6 |     return 0
  |     ^^^^^^
help: call a pub fn, like: String::new()
aborting due to 1 error
```
```status
1
```

## 080 — struct: destructor must take no parameters

```stdout
```
```stderr
error: 'operator clean' takes one &Struct and returns nothing or Status
at test.ura:7:1
  |
7 | operator clean(value &Box, extra i32) void:
  | ^^^^^^^^
help: write it like: operator clean (value &Vec):
aborting due to 1 error
```
```status
1
```

## 081 — array: Array push, insert, pop, first, last, resize, reverse

```stdout
10 1 7 2 3 size 5
3 10 7 1 9 2 False
2 2 9 1 cap 6
0 True
104105 Array<i8>
```
```stderr
```
```status
0
```

## 082 — array: heap array with calloc, zero-init, write, free

```stdout
a[0]=0 a[2]=42
```
```stderr
```
```status
0
```

## 083 — array: heap array with a runtime size via calloc

```stdout
a[5]=7 a[0]=0
```
```stderr
```
```status
0
```

## 084 — array: fill a heap char buffer by index, print it, free it

```stdout
DUNGEON
```
```stderr
```
```status
0
```

## 085 — array: array literals: one element, expressions, and strings

```stdout
42
5 6 10 10
ada grace alan
```
```stderr
```
```status
0
```

## 086 — array: indexed literal with holes, an enum index, and a u32 index

```stdout
4 0 10 0 40
3 add (null) mul
3 7
```
```stderr
```
```status
0
```

## 087 — array: indexed literal as an argument, a return, and an assignment

```stdout
3 4 9
2 0 8
```
```stderr
```
```status
0
```

