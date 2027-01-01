# structs out

## 001 — global scope: no main: the file is the program

```stdout
```
```stderr
```
```status
40
```

## 002 — struct: declare: attributes start at zero

```stdout
```
```stderr
```
```status
0
```

## 003 — struct: write an attribute, read it back

```stdout
```
```stderr
```
```status
7
```

## 004 — struct: attributes don't overlap

```stdout
```
```stderr
```
```status
34
```

## 005 — struct: compound assignment on an attribute

```stdout
```
```stderr
```
```status
21
```

## 006 — struct: two variables of one struct are separate

```stdout
```
```stderr
```
```status
12
```

## 007 — struct: attributes of different types

```stdout
```
```stderr
```
```status
4
```

## 008 — struct: nested struct: r.b.x

```stdout
```
```stderr
```
```status
6
```

## 009 — struct: attributes in a loop

```stdout
```
```stderr
```
```status
10
```

## 010 — struct: array attribute

```stdout
```
```stderr
```
```status
12
```

## 011 — struct: print attributes

```stdout
ura 42
```
```stderr
```
```status
0
```

## 012 — struct: a function returns a struct

```stdout
```
```stderr
```
```status
5
```

## 013 — struct: a ref variable to a struct

```stdout
```
```stderr
```
```status
8
```

## 014 — struct: write through a ref parameter

```stdout
```
```stderr
```
```status
3
```

## 015 — struct: read through a ref parameter

```stdout
```
```stderr
```
```status
7
```

## 016 — method: a method reads self

```stdout
```
```stderr
```
```status
4
```

## 017 — method: a method writes self

```stdout
```
```stderr
```
```status
9
```

## 018 — method: a method reads and writes self

```stdout
```
```stderr
```
```status
7
```

## 019 — method: a method with arguments

```stdout
```
```stderr
```
```status
8
```

## 020 — method: a method calls another method

```stdout
```
```stderr
```
```status
12
```

## 021 — method: a method returns a bool

```stdout
```
```stderr
```
```status
1
```

## 022 — method: a method in a loop

```stdout
3
```
```stderr
```
```status
3
```

## 023 — method: two structs, one method name

```stdout
```
```stderr
```
```status
21
```

## 024 — method: a method on a nested attribute

```stdout
```
```stderr
```
```status
7
```

## 025 — method: overloaded method

```stdout
```
```stderr
```
```status
6
```

## 026 — method: a method on a ref receiver

```stdout
```
```stderr
```
```status
4
```

## 027 — method: a method through a ref changes the caller

```stdout
```
```stderr
```
```status
11
```

## 028 — crazy: a method called three times through a ref

```stdout
```
```stderr
```
```status
21
```

## 029 — crazy: methods of a nested struct, called through self

```stdout
```
```stderr
```
```status
30
```

## 030 — crazy: bubble sort: a struct with an array, methods calling methods

```stdout
1 3 4 5 9
```
```stderr
```
```status
19
```

## 031 — crazy: bank account: methods, a ref parameter, an array of bills

```stdout
balance 10, ops 4, failed 1
```
```stderr
```
```status
10
```

## 032 — crazy: an array of structs is a copy

```stdout
```
```stderr
```
```status
10
```

## 033 — crazy: vectors: struct parameters, struct returns, chained calls

```stdout
```
```stderr
```
```status
27
```

## 034 — crazy: a recursive method that counts its calls

```stdout
```
```stderr
```
```status
125
```

## 035 — crazy: a method takes a ref to its own struct type

```stdout
```
```stderr
```
```status
100
```

## 036 — crazy: stack: push squares, pop until empty

```stdout
```
```stderr
```
```status
173
```

## 037 — crazy: ring-buffer queue: full, wrap around, drain

```stdout
```
```stderr
```
```status
242
```

## 038 — crazy: assigning a struct copies it

```stdout
```
```stderr
```
```status
63
```

## 039 — crazy: a struct parameter is a copy

```stdout
```
```stderr
```
```status
61
```

## 040 — crazy: a method on an array element

```stdout
```
```stderr
```
```status
45
```

## 041 — crazy: a struct holding an array of structs

```stdout
```
```stderr
```
```status
12
```

## 042 — crazy: a function returns a ref into a struct, the caller binds it

```stdout
```
```stderr
```
```status
103
```

## 043 — crazy: fibonacci as a pair: recursion returning a struct, .a on a call

```stdout
```
```stderr
```
```status
55
```

## 044 — crazy: method calls nested as arguments

```stdout
```
```stderr
```
```status
160
```

## 045 — crazy: sort structs in an array by an attribute

```stdout
abc
```
```stderr
```
```status
123
```

## 046 — crazy: ping pong: two structs that name each other, before either is declared

```stdout
```
```stderr
```
```status
33
```

## 047 — crazy: while True with break and return inside a method

```stdout
```
```stderr
```
```status
40
```

## 048 — crazy: script: a global stack evaluates postfix 3 4 + 2 *

```stdout
```
```stderr
```
```status
14
```

## 049 — crazy: structs used before declared, a struct local to a function

```stdout
```
```stderr
```
```status
203
```

## 050 — crazy: 2x2 matrix product with methods and ref parameters

```stdout
```
```stderr
```
```status
134
```

## 051 — name error: unknown attribute

```stdout
```
```stderr
error: 'User' has no attribute 'age'
at test.ura:9:14
  |
9 |     return u.age
  |              ^^^
aborting due to 1 error
```
```status
1
```

## 052 — name error: unknown method

```stdout
```
```stderr
error: 'User' has no method 'run'
at test.ura:11:14
   |
11 |     return u.run()
   |              ^^^
aborting due to 1 error
```
```status
1
```

## 053 — name error: self outside a method

```stdout
```
```stderr
error: undeclared variable 'self'
at test.ura:3:12
  |
3 |     return self.a
  |            ^^^^
help: declare it first, like: self i32 = 0
aborting due to 1 error
```
```status
1
```

## 054 — structs: missing colon

```stdout
```
```stderr
error: expected ':' after the struct name
at test.ura:1:8
  |
1 | struct User
  |        ^^^^
help: use struct User:
aborting due to 1 error
```
```status
1
```

## 055 — structs: unknown attribute

```stdout
```
```stderr
error: 'User' has no attribute 'zz'
at test.ura:6:14
  |
6 |     return u.zz
  |              ^^
aborting due to 1 error
```
```status
1
```

## 056 — structs: unknown method

```stdout
```
```stderr
error: 'User' has no method 'zz'
at test.ura:6:14
  |
6 |     return u.zz()
  |              ^^
aborting due to 1 error
```
```status
1
```

## 057 — structs: bare attribute inside a method

```stdout
```
```stderr
error: undeclared variable 'value'
at test.ura:5:16
  |
5 |         return value
  |                ^^^^^
help: declare it first, like: value i32 = 0
aborting due to 1 error
```
```status
1
```

## 058 — structs: bare method call inside a method

```stdout
```
```stderr
error: undeclared function 'get'
at test.ura:8:16
  |
8 |         return get() * 2
  |                ^^^
help: declare it first, like: fn get() i32:
aborting due to 1 error
```
```status
1
```

## 059 — structs: self outside a method

```stdout
```
```stderr
error: undeclared variable 'self'
at test.ura:2:12
  |
2 |     return self.a
  |            ^^^^
help: declare it first, like: self i32 = 0
aborting due to 1 error
```
```status
1
```

## 060 — expressions: add a struct and a number

```stdout
```
```stderr
error: 'User' has no operator '+' that takes 'i32'
at test.ura:6:14
  |
6 |     return u + 1
  |              ^
help: add it, like: operator + (left &User, right &i32) User:
aborting due to 1 error
```
```status
1
```

## 061 — expressions: compare structs

```stdout
```
```stderr
error: 'User' has no operator '==' that takes 'User'
at test.ura:7:10
  |
7 |     if u == v:
  |          ^^
help: add it, like: operator == (left &User, right &User) bool:
aborting due to 1 error
```
```status
1
```

## 062 — types: struct into another struct

```stdout
```
```stderr
error: expected 'User', found 'Addr'
at test.ura:9:14
  |
9 |     u User = v
  |              ^
aborting due to 1 error
```
```status
1
```

## 063 — struct: init a struct

```stdout
```
```stderr
```
```status
0
```

## 064 — struct: modify struct attribute

```stdout
```
```stderr
```
```status
0
```

## 065 — struct: method reads and writes self

```stdout
```
```stderr
```
```status
0
```

## 066 — struct: overloaded method

```stdout
```
```stderr
```
```status
1
```

## 067 — method: calling a method the struct does not have

```stdout
```
```stderr
error: 'Room' has no method 'nope'
at test.ura:8:7
  |
8 |     r.nope()
  |       ^^^^
aborting due to 1 error
```
```status
1
```

## 068 — method: calling a method on a non-struct

```stdout
```
```stderr
error: 'i32' has no methods
at test.ura:5:7
  |
5 |     x.nope()
  |       ^^^^
aborting due to 1 error
```
```status
1
```

## 069 — struct: a struct declared in a block is not visible outside it

```stdout
```
```stderr
error: unknown type 'Inner'
at test.ura:9:7
  |
9 |     i Inner
  |       ^^^^^
help: declare it first, like: struct Inner:
aborting due to 1 error
```
```status
1
```

## 070 — struct: accessing an undefined field

```stdout
```
```stderr
error: 'Point' has no attribute 'z'
at test.ura:10:7
   |
10 |     p.z = 5
   |       ^
aborting due to 1 error
```
```status
1
```

## 071 — struct: calling undefined method on struct

```stdout
```
```stderr
error: 'Point' has no method 'normalize'
at test.ura:10:7
   |
10 |     p.normalize()
   |       ^^^^^^^^^
aborting due to 1 error
```
```status
1
```

## 072 — struct: a struct as a parameter and as a return value

```stdout
```
```stderr
```
```status
21
```

## 073 — struct: assigning a struct copies it

```stdout
```
```stderr
```
```status
15
```

## 074 — struct: a struct declared inside a function

```stdout
```
```stderr
```
```status
9
```

## 075 — struct: a nested struct as a parameter and a copy

```stdout
```
```stderr
```
```status
10
```

## 076 — struct: a struct value {x: 10, y: 11}: missing attributes are zero, nested, returned

```stdout
```
```stderr
```
```status
39
```

## 077 — struct: a struct value with an unknown attribute

```stdout
```
```stderr
error: 'Point' has no attribute 'z'
at test.ura:8:22
  |
8 |     p Point = {x: 1, z: 2}
  |                      ^
aborting due to 1 error
```
```status
1
```

## 078 — struct: a struct value given to an i32

```stdout
```
```stderr
error: expected 'i32', found a struct value
at test.ura:4:13
  |
4 |     n i32 = {x: 1}
  |             ^
aborting due to 1 error
```
```status
1
```

## 079 — struct: a struct value with = and :, passed to a fn, assigned again

```stdout
```
```stderr
```
```status
40
```

## 080 — struct: a struct value with no ':' or '='

```stdout
```
```stderr
error: expected ':' or '=' after the attribute name
at test.ura:5:14
  |
5 |     p P = {x 1}
  |              ^
help: use p P = {x: 1}
aborting due to 1 error
```
```status
1
```

## 081 — struct: struct values with operator clean: reassign cleans the old one, a param is cleaned

```stdout
clean 1
show 3
clean 3
end
clean 4
clean 2
```
```stderr
```
```status
0
```

## 082 — struct: struct values that own malloc memory, nested and returned, no leak

```stdout
22
```
```stderr
```
```status
0
```

## 083 — output: output and errput print every scalar type in one call

```stdout
hp: 100 speed: 1.500000 alive: True grade: S 100%
```
```stderr
bad value: 7
```
```status
0
```

## 084 — $ strings: \{ and \} are literal braces

```stdout
set { x: 5 }
{}
```
```stderr
```
```status
0
```

## 085 — operator $: a struct formats itself inside {}

```stdout
p = (1, 2)
line = (1, 2) -> (3, 4)
0 (0, 0)
1 (1, 1)
```
```stderr
```
```status
0
```

## 086 — method: a pub fn is static: no self, called with ::

```stdout
floor = 7
```
```stderr
```
```status
0
```

## 087 — method: two structs declare the same pub fn, and statics compose

```stdout
room 3 tower 9
zero 0
level 40
method 5
mixed 3
```
```stderr
```
```status
0
```

## 088 — operator: operator + on two structs

```stdout
11 22
```
```stderr
```
```status
0
```

## 089 — operator: two overloads of + with different right-hand types

```stdout
11 6
```
```stderr
```
```status
0
```

## 090 — operator: operator == returning bool

```stdout
True False
```
```stderr
```
```status
0
```

## 091 — operator: indexing an array literal directly

```stdout
20
```
```stderr
```
```status
0
```

## 092 — operator: operators and a method on the same struct

```stdout
(11, 22)
a == a  True
a == b  False
(11, 22)
```
```stderr
```
```status
0
```

## 093 — ownership: operator = taking the other side by value

```stdout
```
```stderr
```
```status
0
```

## 094 — operator: operator = copies on declaration and on reassignment

```stdout
decl   5 99
assign 5 99
```
```stderr
```
```status
0
```

## 095 — operator: compound assignment operators

```stdout
after += 14
after -= 11
```
```stderr
```
```status
0
```

## 096 — operator: every operator on one struct, and = from an i32 overload

```stdout
(11, 22) tag 0
(6, 7) tag 0
a == a  True
a == b  False
(11, 22) tag 0
(1, 2) tag 99
(1, 2) tag 99
(20, 30) tag 0
(17, 27) tag 0
```
```stderr
```
```status
0
```

## 097 — operator: every overloadable operator on one struct

```stdout
a + b   (11, 15)
a - b   (7, 9)
a * 3   (27, 36)
a / 2   (4, 6)
a mod 4 (1, 0)
== False  != True
<  False  >  True
<= False  >= True
c = a    (9, 12)
c += b   (11, 15)
c -= b   (9, 12)
c *= 2   (18, 24)
c /= 3   (6, 8)
c %= 5   (1, 3)
a is longer
steps to pass a: 4
```
```stderr
```
```status
0
```

## 098 — operator: compound bitwise assignment overloads

```stdout
8 11 14 56 28
```
```stderr
```
```status
0
```

## 099 — operator: operator drop declares a destructor named Vec.drop

```stdout
done
dropping 7
```
```stderr
```
```status
0
```

## 100 — operator: operator drop beside operator = does not warn

```stdout
done
drop 5
```
```stderr
```
```status
0
```

## 101 — operator: a destructor fires on break and on continue

```stdout
drop 100
drop 101
after break
drop 200
drop 201
after continue
```
```stderr
```
```status
0
```

## 102 — operator: drop on fall-through: an if block, each iteration, reverse order

```stdout
inside
drop 1
after if
drop 10
drop 11
drop 12
after loop
end of main
drop 8
drop 7
```
```stderr
```
```status
0
```

## 103 — operator: a struct drops the structs it owns, at any depth, but not what it borrows

```stdout
built
drop 1
drop 3
drop 9
```
```stderr
```
```status
0
```

## 104 — variable: a global struct is initialised and dropped like a local

```stdout
start 10
after 12
DROP at 12
```
```stderr
```
```status
0
```

## 105 — variable: a global is dropped on an early return too

```stdout
body
early
DROP 2
DROP 1
```
```stderr
```
```status
0
```

## 106 — operator: return unwinds every scope, and keeps the returned local

```stdout
drop 10
drop 1
early 7
g.id 99
drop 99
```
```stderr
```
```status
0
```

## 107 — operator: a temporary is destroyed at the end of its statement

```stdout
DROP 2
show 3
DROP 3
--
DROP 2
3
DROP 3
--
DROP 2
DROP 1
show 4
DROP 4
DROP 3
--
DROP 2
show 3
DROP 3
DROP 2
show 3
DROP 3
--
DROP 2
DROP 3
DROP 2
DROP 1
3
--
9
DROP 9
--
7
end
DROP 2
DROP 1
```
```stderr
```
```status
0
```

## 108 — operator: copying a struct with drop needs operator =

```stdout
```
```stderr
error: 'Buffer' can't be copied: it has operator clean and no operator =
at test.ura:10:16
   |
10 |     b Buffer = a
   |                ^
help: define operator = (left &Buffer, right &Buffer), or take it as &Buffer
aborting due to 1 error
```
```status
1
```

## 109 — operator: passing a struct with drop by value

```stdout
```
```stderr
error: 'Buffer' can't be copied: it has operator clean and no operator =
at test.ura:13:17
   |
13 |     return take(a)
   |                 ^
help: define operator = (left &Buffer, right &Buffer), or take it as &Buffer
aborting due to 1 error
```
```status
1
```

## 110 — struct: a plain fn drop() is a normal method, only operator drop runs by itself

```stdout
plain drop 1
owned drop 2
```
```stderr
```
```status
0
```

## 111 — operator: drop runs at the end of blocks, on continue, and not on a returned local

```stdout
loop 1
drop 10
drop 11
loop 3
drop 12
drop 5
1 2 5
drop 1
```
```stderr
```
```status
0
```

## 112 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```stdout
4 0 HIU greeting z Text
```
```stderr
```
```status
0
```

## 113 — ownership: nested arrays, an Array attribute, reassignment, drop(x), returning an attribute copies

```stdout
2 4 2 5 3
2 3 8 12
2 0 1
```
```stderr
```
```status
0
```

## 114 — method: calling a non-pub method with ::

```stdout
```
```stderr
error: 'Room::depth' needs a receiver
at test.ura:11:22
   |
11 |     io::out($"{Room::depth()}\n")
   |                      ^^^^^
help: call it on a value, or declare it 'pub fn' to make it static
aborting due to 1 error
```
```status
1
```

## 115 — method: :: on a type that does not exist

```stdout
```
```stderr
error: unknown module or type 'Nope'
at test.ura:5:16
  |
5 |     io::out($"{Nope::new()}\n")
  |                ^^^^
help: declare it first, like: mod Nope:
aborting due to 1 error
```
```status
1
```

## 116 — operator: assigning a void result

```stdout
```
```stderr
error: expected 'Vec', found 'void'
at test.ura:12:15
   |
12 |     e Vec = a.show()
   |               ^^^^
aborting due to 1 error
```
```status
1
```

## 117 — operator: a binary operator with mismatched scalar types

```stdout
```
```stderr
error: can't apply '+' to 'i32' and 'i8[]'
at test.ura:7:18
  |
7 |     io::out($"{n + s}\n")
  |                  ^
aborting due to 1 error
```
```status
1
```

## 118 — operator: bitwise operator overloads, and one returning a scalar

```stdout
and 8  or 14  xor 6
shl 48  shr 3
dot 23
```
```stderr
```
```status
0
```

## 119 — operator: bitwise and shift overloads taking a ref parameter

```stdout
a & b:  8
a | b:  14
a ^ b:  6
a << 2: 48
a >> 1: 6
```
```stderr
```
```status
0
```

## 120 — struct: a pub variable is static and shared by every value

```stdout
6
```
```stderr
```
```status
0
```

## 121 — struct: instance method called via :: instead of .

```stdout
```
```stderr
error: 'Counter::bump' needs a receiver
at test.ura:13:14
   |
13 |     Counter::bump()
   |              ^^^^
help: call it on a value, or declare it 'pub fn' to make it static
aborting due to 1 error
```
```status
1
```

## 122 — operator: adding two structs without an operator + overload

```stdout
```
```stderr
error: 'Vec' has no operator '+' that takes 'Vec'
at test.ura:11:15
   |
11 |     c Vec = a + b
   |               ^
help: add it, like: operator + (left &Vec, right &Vec) Vec:
aborting due to 1 error
```
```status
1
```

## 123 — crazy: builder: a method returns a ref to self, chained

```stdout
```
```stderr
```
```status
6
```

## 124 — struct: a value if picks a struct literal from the place type

```stdout
3 4
```
```stderr
```
```status
0
```

## 125 — struct: a nested value if picks a struct literal from the place type

```stdout
3 4 2
```
```stderr
```
```status
0
```

## 126 — struct: a struct declared inside a loop body

```stdout
ok
```
```stderr
```
```status
0
```

## 127 — ownership: a method called before its definition still copies a by-value String

```stdout
hi one
hi two
kept one
```
```stderr
```
```status
0
```

## 128 — heap: calloc gives one zeroed struct, a ref points at it

```stdout
0 0
7
```
```stderr
```
```status
0
```

## 129 — heap: a function fills a heap struct and returns a ref to it

```stdout
9
```
```stderr
```
```status
0
```

## 130 — ref: a field read chained directly on a ref-returning call

```stdout
42
```
```stderr
```
```status
0
```

## 131 — struct: an Array of structs with name and floor

```stdout
```
```stderr
error: 'push' expects 1 arguments, found 2
at test.ura:9:7
  |
9 |     h.push({name: "attic", floor: 9}, {name: "", floor: 2})
  |       ^^^^
aborting due to 1 error
```
```status
1
```

## 132 — heap: operator clean frees the nodes a tree owns

```stdout
1 2 3
freed
```
```stderr
```
```status
0
```

## 133 — ref: ref return create a node on the heap

```stdout
42
```
```stderr
```
```status
0
```

## 134 — struct: read and write through a & attribute, call a method on it

```stdout
3 4
9
worth 5
worth 7
```
```stderr
```
```status
0
```

## 135 — unnamed struct: a fn returns {name String, age i32} and {name, age} unpacks it

```stdout
abc 123
```
```stderr
```
```status
0
```

## 136 — unnamed struct: unpack writes names that already exist

```stdout
abc 123
```
```stderr
```
```status
0
```

## 137 — unnamed struct: a local and a parameter use {x i32, y i32}

```stdout
3 4 7
```
```stderr
```
```status
0
```

## 138 — struct: unpack a named struct with {name, age}

```stdout
xyz 9
```
```stderr
```
```status
0
```

## 139 — unnamed struct error: unpack asks for a field the type does not have

```stdout
```
```stderr
error: '{name String, age i32}' has no attribute 'nope'
at test.ura:5:8
  |
5 | {name, nope} = foo()
  |        ^^^^
aborting due to 1 error
```
```status
1
```

## 140 — struct: a pub variable is set before top-level code reads it

```stdout
384
```
```stderr
```
```status
0
```

## 141 — struct: two structs and a plain variable can share a pub name

```stdout
7 1 2
```
```stderr
```
```status
0
```

## 142 — clean: operator clean may return Status, and a failed Status does not stop the program

```stdout
open
closed
failed
```
```stderr
```
```status
0
```

## 143 — unnamed struct: two date overloads pick the form whose fields match

```stdout
2026-1-23
2026-1-23
```
```stderr
```
```status
0
```

## 144 — unnamed struct: date takes text or {y, m, d}

```stdout
23/1/26
26-1-23
```
```stderr
```
```status
0
```

## 145 — unnamed struct: method overloads pick llama path or ollama host

```stdout
model.gguf
127.0.0.1 11434 q:latest
```
```stderr
```
```status
0
```

## 146 — unnamed struct: field types pick i32 or String

```stdout
int
ada
```
```stderr
```
```status
0
```

## 147 — type alias: Table = Orm::Table is the short name

```stdout
3
```
```stderr
```
```status
0
```

## 148 — type alias: two Table types stay on Orm::Table and csv::Table

```stdout
4
5
```
```stderr
```
```status
0
```

