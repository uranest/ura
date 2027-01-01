# language out

## 001 — enum: auto values start at 0 and count up

```stdout
0 1 2
```
```stderr
```
```status
0
```

## 002 — enum: variants on one line, comma-separated

```stdout
012
```
```stderr
```
```status
0
```

## 003 — enum: an explicit value resets the running counter

```stdout
1234
```
```stderr
```
```status
0
```

## 004 — enum: an enum-typed variable compared to a variant

```stdout
green
```
```stderr
```
```status
0
```

## 005 — enum: an enum used as a struct field type

```stdout
1 30
```
```stderr
```
```status
0
```

## 006 — enum: a variant used before the enum is declared

```stdout
0
```
```stderr
```
```status
0
```

## 007 — enum: an enum must declare at least one variant

```stdout
```
```stderr
error: enum 'Nothing' has no variants
at test.ura:2:1
  |
2 | enum Nothing:
  | ^^^^
help: add some: enum Nothing: A, B
aborting due to 1 error
```
```status
1
```

## 008 — enum: a variant name cannot be declared twice

```stdout
```
```stderr
error: 'RED' is already declared
at test.ura:3:17
  |
3 |     RED, GREEN, RED
  |                 ^^^
aborting due to 1 error
```
```status
1
```

## 009 — enum: an explicit variant value must be an integer

```stdout
```
```stderr
error: the value of 'A' must be an integer
at test.ura:3:9
  |
3 |     A = hello
  |         ^^^^^
aborting due to 1 error
```
```status
1
```

## 010 — enum: an unknown variant

```stdout
```
```stderr
error: enum 'C' has no variant 'Z'
at test.ura:5:14
  |
5 |     c C = C::Z
  |              ^
help: declare it first, like: enum C: Z
aborting due to 1 error
```
```status
1
```

## 011 — enum: a variant of another enum is a different type

```stdout
```
```stderr
error: expected 'D', found 'C'
at test.ura:6:14
  |
6 |     d D = C::A
  |              ^
aborting due to 1 error
```
```status
1
```

## 012 — enum: a variant is not an i32 without a cast

```stdout
```
```stderr
error: expected 'i32', found 'C'
at test.ura:5:16
  |
5 |     n i32 = C::B
  |                ^
aborting due to 1 error
```
```status
1
```

## 013 — match: over an enum inside a function

```stdout
1 -1
```
```stderr
```
```status
0
```

## 014 — match: a single-value case matches

```stdout
one
```
```stderr
```
```status
0
```

## 015 — match: a case with several values

```stdout
small
```
```stderr
```
```status
0
```

## 016 — match: default runs when nothing matches

```stdout
fallback
```
```stderr
```
```status
0
```

## 017 — match: break leaves the match early

```stdout
before
```
```stderr
```
```status
0
```

## 018 — match: break exits the match, not the enclosing loop

```stdout
1
2
3
```
```stderr
```
```status
0
```

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```stdout
1
3
```
```stderr
```
```status
0
```

## 020 — match: a case needs at least one value

```stdout
```
```stderr
error: expected a value after 'case'
at test.ura:5:9
  |
5 |         case:
  |         ^^^^
help: write the value, like: case 1:
aborting due to 1 error
```
```status
1
```

## 021 — match: case value type must match the subject

```stdout
```
```stderr
error: expected 'i32', found 'i8[]'
at test.ura:5:14
  |
5 |         case "x":
  |              ^^^
aborting due to 1 error
```
```status
1
```

## 022 — match: a case with no enclosing match

```stdout
```
```stderr
error: 'case' without a matching 'match'
at test.ura:3:5
  |
3 |     case 1:
  |     ^^^^
help: put it inside a match, like: match a:
aborting due to 1 error
```
```status
1
```

## 023 — match: a default with no enclosing match

```stdout
```
```stderr
error: 'default' without a matching 'match'
at test.ura:3:5
  |
3 |     default:
  |     ^^^^^^^
help: put it inside a match, like: match a:
aborting due to 1 error
```
```status
1
```

## 024 — match: default must be the last branch

```stdout
```
```stderr
error: 'default' must be the last branch
at test.ura:5:9
  |
5 |         default:
  |         ^^^^^^^
help: move it below the cases
aborting due to 1 error
```
```status
1
```

## 025 — match: the subject must be an integer or an enum

```stdout
```
```stderr
error: can't match on 'f64'
at test.ura:5:11
  |
5 |     match a:
  |           ^
help: match works on integers, enums, specs, and structs with operator ==
aborting due to 1 error
```
```status
1
```

## 026 — match: the subject is evaluated once

```stdout
next
two
```
```stderr
```
```status
0
```

## 027 — operator: + on two structs through &T params

```stdout
11 22
```
```stderr
```
```status
0
```

## 028 — operator: a chain of + uses the result as a temporary

```stdout
22 44
```
```stderr
```
```status
0
```

## 029 — operator: == and != return bool

```stdout
equal
different
```
```stderr
```
```status
0
```

## 030 — operator: += changes the left struct

```stdout
21 42
```
```stderr
```
```status
0
```

## 031 — operator: the right operand may be another type

```stdout
15 20
```
```stderr
```
```status
0
```

## 032 — operator: overloads are picked by the right operand type

```stdout
11 22 | 101 102
```
```stderr
```
```status
0
```

## 033 — operator: < and >= on structs

```stdout
less
```
```stderr
```
```status
0
```

## 034 — operator: used on ref parameters

```stdout
33
```
```stderr
```
```status
0
```

## 035 — operator: a struct without the operator is an error

```stdout
```
```stderr
error: 'Vec' has no operator '+' that takes 'Vec'
at test.ura:10:15
   |
10 |     c Vec = a + b
   |               ^
help: add it, like: operator + (left &Vec, right &Vec) Vec:
aborting due to 1 error
```
```status
1
```

## 036 — operator: the right operand type must match

```stdout
```
```stderr
error: 'Vec' has no operator '+' that takes 'i32'
at test.ura:15:15
   |
15 |     c Vec = a + 1
   |               ^
help: add it, like: operator + (left &Vec, right &i32) Vec:
aborting due to 1 error
```
```status
1
```

## 037 — operator: an operator inside a struct is an error

```stdout
```
```stderr
error: 'operator' must be declared outside the struct
at test.ura:3:5
  |
3 |     operator + (left &Vec, right &Vec) Vec:
  |     ^^^^^^^^
help: move it out, like: operator + (left &Vec, right &Vec) Vec:
aborting due to 1 error
```
```status
1
```

## 038 — operator: missing the operator symbol

```stdout
```
```stderr
error: expected an operator after 'operator'
at test.ura:4:1
  |
4 | operator (left &Vec) Vec:
  | ^^^^^^^^
help: write one, like: operator + (left &Vec, right &Vec) Vec:
aborting due to 1 error
```
```status
1
```

## 039 — operator: += needs its own operator

```stdout
```
```stderr
error: 'Vec' has no operator '+=' that takes 'Vec'
at test.ura:13:7
   |
13 |     a += b
   |       ^^
help: add it, like: operator += (left &Vec, right &Vec):
aborting due to 1 error
```
```status
1
```

## 040 — for: over a struct that has operator in

```stdout
0 1 2 3 4 
```
```stderr
```
```status
0
```

## 041 — for: over the result of a call

```stdout
3 4 5 
```
```stderr
```
```status
0
```

## 042 — for: break and continue

```stdout
0 1 3 4 
```
```stderr
```
```status
0
```

## 043 — for: nested loops

```stdout
00 01 02 10 11 12 
```
```stderr
```
```status
0
```

## 044 — for: the loop variable takes the type of the operator's x

```stdout
6000000000
```
```stderr
```
```status
0
```

## 045 — for: a non-iterable value is an error

```stdout
```
```stderr
error: can't loop over 'i32'
at test.ura:22:14
   |
22 |     for a in n:
   |              ^
help: add it, like: operator in (value &i32, i &i32, x &i32) bool:
aborting due to 1 error
```
```status
1
```

## 046 — for: a name is needed after for

```stdout
```
```stderr
error: expected a name after 'for'
at test.ura:21:9
   |
21 |     for in new(0, 3):
   |         ^^
help: use for x in new(0, 3):
aborting due to 1 error
```
```status
1
```

## 047 — for: in is needed after the name

```stdout
```
```stderr
error: expected 'in' after the loop name
at test.ura:21:11
   |
21 |     for a new(0, 3):
   |           ^^^
help: use for a in new(0, 3):
aborting due to 1 error
```
```status
1
```

## 048 — for: a struct without operator in is an error

```stdout
```
```stderr
error: can't loop over 'Range'
at test.ura:15:14
   |
15 |     for a in r:
   |              ^
help: add it, like: operator in (value &Range, i &i32, x &i32) bool:
aborting due to 1 error
```
```status
1
```

## 049 — for: operator in needs i and x as refs

```stdout
```
```stderr
error: can't loop over 'Range'
at test.ura:18:14
   |
18 |     for a in r:
   |              ^
help: add it, like: operator in (value &Range, i &i32, x &i32) bool:
aborting due to 1 error
```
```status
1
```

## 050 — operator: an undeclared right operand reports one error

```stdout
```
```stderr
error: undeclared variable 'zz'
at test.ura:18:19
   |
18 |     c Range = r + zz
   |                   ^^
help: declare it first, like: zz i32 = 0
aborting due to 1 error
```
```status
1
```

## 051 — clean: locals are cleaned at the end of the block, in reverse

```stdout
body
drop 2
drop 1
```
```stderr
```
```status
0
```

## 052 — clean: return unwinds every scope and keeps the returned local

```stdout
drop 10
drop 1
early 7
g 99
drop 99
```
```stderr
```
```status
0
```

## 053 — clean: continue and break clean the loop body locals

```stdout
loop 1
drop 20
drop 21
drop 22
end
```
```stderr
```
```status
0
```

## 054 — clean: a call result that is not stored is cleaned at once

```stdout
drop 5
after
```
```stderr
```
```status
0
```

## 055 — clean: temporaries of operators die at the end of the statement

```stdout
show 3
drop 3
--
show 4
drop 4
drop 3
end
drop 2
drop 1
```
```stderr
```
```status
0
```

## 056 — clean: attributes are cleaned after the struct, in reverse

```stdout
drop pair 7
drop tag 2
drop tag 1
```
```stderr
```
```status
0
```

## 057 — clean: a struct without operator clean calls nothing

```stdout
3
```
```stderr
```
```status
0
```

## 058 — clean: locals of a match branch

```stdout
case
drop 2
end
```
```stderr
```
```status
0
```

## 059 — clean: locals of a for body, and the iterated temporary after the loop

```stdout
drop 100
drop 101
drop 102
drop 4
end
```
```stderr
```
```status
0
```

## 060 — clean: operator clean takes one &Struct

```stdout
```
```stderr
error: 'operator clean' takes one &Struct and returns nothing or Status
at test.ura:6:1
  |
6 | operator clean (value &Tag, other &Tag):
  | ^^^^^^^^
help: write it like: operator clean (value &Vec):
aborting due to 1 error
```
```status
1
```

## 061 — copy: operator = builds a declared struct from another

```stdout
decl 5 99
```
```stderr
```
```status
0
```

## 062 — copy: operator = is used on reassignment

```stdout
assign 5 99
```
```stderr
```
```status
0
```

## 063 — copy: operator = from another type, on declaration and assignment

```stdout
4 8
7 14
```
```stderr
```
```status
0
```

## 064 — copy: a call result is moved, not copied

```stdout
b 1
drop 1
```
```stderr
```
```status
0
```

## 065 — copy: a by-value argument is copied and cleaned by the callee

```stdout
copy 1
take 1001
drop 1001
after 1001
take 2
drop 2
end 2
drop 1
```
```stderr
```
```status
0
```

## 066 — copy: a struct with clean and no operator = can't be copied

```stdout
```
```stderr
error: 'Buffer' can't be copied: it has operator clean and no operator =
at test.ura:11:16
   |
11 |     b Buffer = a
   |                ^
help: define operator = (left &Buffer, right &Buffer), or take it as &Buffer
aborting due to 1 error
```
```status
1
```

## 067 — copy: a struct with clean and no operator = can't be passed by value

```stdout
```
```stderr
error: 'Buffer' can't be copied: it has operator clean and no operator =
at test.ura:14:17
   |
14 |     return take(a)
   |                 ^
help: define operator = (left &Buffer, right &Buffer), or take it as &Buffer
aborting due to 1 error
```
```status
1
```

## 068 — copy: returning an attribute copies it

```stdout
copy 5
got 1005
drop 1005
drop 5
```
```stderr
```
```status
0
```

## 069 — copy: a plain struct is copied bit by bit

```stdout
3 4
```
```stderr
```
```status
0
```

## 070 — static: a pub fn has no self, is called with ::, and statics compose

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

## 071 — static: calling a non-pub method with ::

```stdout
```
```stderr
error: 'Room::depth' needs a receiver
at test.ura:10:26
   |
10 |     printf("%d\n", Room::depth())
   |                          ^^^^^
help: call it on a value, or declare it 'pub fn' to make it static
aborting due to 1 error
```
```status
1
```

## 072 — static: :: on a name that does not exist

```stdout
```
```stderr
error: unknown module or type 'Nope'
at test.ura:4:20
  |
4 |     printf("%d\n", Nope::new())
  |                    ^^^^
help: declare it first, like: mod Nope:
aborting due to 1 error
```
```status
1
```

## 073 — static: :: on a struct needs a call

```stdout
```
```stderr
error: 'Room' has no pub variable or call 'floor'
at test.ura:7:26
  |
7 |     printf("%d\n", Room::floor)
  |                          ^^^^^
help: call a pub fn, like: Room::new()
aborting due to 1 error
```
```status
1
```

## 074 — static: a pub variable is one value, shared and read with ::

```stdout
10
```
```stderr
```
```status
0
```

## 075 — static: an instance method called with :: instead of .

```stdout
```
```stderr
error: 'Counter::bump' needs a receiver
at test.ura:12:14
   |
12 |     Counter::bump()
   |              ^^^^
help: call it on a value, or declare it 'pub fn' to make it static
aborting due to 1 error
```
```status
1
```

## 076 — static: a pub fn called with . instead of ::

```stdout
```
```stderr
error: 'new' is a 'pub fn', so it is static
at test.ura:14:7
   |
14 |     m.new()
   |       ^^^
help: call it with ::, like: Maker::new()
aborting due to 1 error
```
```status
1
```

## 077 — static: pub may only be used inside a struct

```stdout
```
```stderr
error: 'pub' is only for methods inside a struct
at test.ura:3:5
  |
3 | pub fn helper():
  |     ^^
help: move it into a struct, or remove 'pub'
aborting due to 1 error
```
```status
1
```

## 078 — clean: globals and mod globals are cleaned when main ends

```stdout
run
drop 9
drop 2
drop 1
drop 3
```
```stderr
```
```status
0
```

## 079 — clean: globals are cleaned on an early return from main

```stdout
stop 7
drop 7
early
drop 1
drop 2
```
```stderr
```
```status
1
```

## 080 — clean: globals are cleaned when main falls off its end

```stdout
end
drop 5
```
```stderr
```
```status
0
```

## 081 — string: a String on malloc, copied, passed by ref and returned

```stdout
ura Ura 3
hello ura
hello
```
```stderr
```
```status
0
```

## 082 — clean: the old value is cleaned when a variable is reassigned

```stdout
drop 1
end
drop 2
```
```stderr
```
```status
0
```

## 083 — operator $: a struct turns into text, through another struct too

```stdout
again
a point
again and a point
5
```
```stderr
```
```status
0
```

## 084 — operator $: a struct without it prints its attributes, a returned literal stays alive

```stdout
Point{x: 1, y: 2}
User{name: abc, grade: A, active: True, scores: [..], home: &Point}
Node{value: 5, next: &Node}
Box{tag: my tag, id: 7}
make runs once
Line{start: Point{x: 0, y: 0}, end_at: Point{x: 3, y: 4}}
```
```stderr
```
```status
0
```

## 085 — operator $: two that call each other never end

```stdout
```
```stderr
error: operator $ of 'Point' comes back to itself
at test.ura:20:20
   |
20 |     printf("%s\n", $p)
   |                    ^
help: make one of them return something else
aborting due to 1 error
```
```status
1
```

## 086 — format string: built-in types, char as a letter, structs through operator $

```stdout
char A, i8 65, bool True False
float 1.500000, u64 18000000000000000000, {brace}
point (3, 4), math 7, text ura
```
```stderr
```
```status
0
```

## 087 — operator []: returns an address, so an item is read and written through it

```stdout
5 8 5
```
```stderr
```
```status
0
```

## 088 — operator []: a struct without it can't be indexed

```stdout
```
```stderr
error: 'Bag' has no operator '[]' that takes 'i32'
at test.ura:7:8
  |
7 |     bag[0] = 1
  |        ^
help: write it like: operator [] (list &Bag, i i32) &i32:
aborting due to 1 error
```
```status
1
```

## 089 — operator []: it must return an address

```stdout
```
```stderr
error: operator [] of 'Bag' must take &Bag and return '&'
at test.ura:12:23
   |
12 |     printf("%d\n", bag[0])
   |                       ^
help: write it like: operator [] (list &Bag, i i32) &i32:
aborting due to 1 error
```
```status
1
```

## 090 — template: operators on Array<T> inside the template, and a cast between arrays

```stdout
100 1 2 3 4 5 6 7 8 9 
size 10, room 12
```
```stderr
```
```status
0
```

## 091 — clean(x): cleans one value now and clears it, does nothing for plain types

```stdout
drop 1
dropped
drop 0
```
```stderr
```
```status
0
```

## 092 — clean(x): needs a variable, an attribute or an item

```stdout
```
```stderr
error: clean takes a variable, an attribute or an item
at test.ura:3:5
  |
3 |     clean(1)
  |     ^^^^^
help: write it like: clean(list.data[i])
aborting due to 1 error
```
```status
1
```

## 093 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```stdout
greeting 0 2
title 2 2
hi i
```
```stderr
```
```status
0
```

## 094 — struct: from a struct that doesn't exist

```stdout
```
```stderr
error: no struct named 'Nothing' to take from
at test.ura:1:17
  |
1 | struct Box from Nothing:
  |                 ^^^^^^^
aborting due to 1 error
```
```status
1
```

## 095 — struct: can't inherit itself

```stdout
```
```stderr
error: 'Box' can't inherit itself
at test.ura:1:17
  |
1 | struct Box from Box:
  |                 ^^^
aborting due to 1 error
```
```status
1
```

## 096 — struct: two structs that take from each other

```stdout
```
```stderr
error: 'B' can't inherit itself through 'A'
at test.ura:4:15
  |
4 | struct B from A:
  |               ^
aborting due to 1 error
```
```status
1
```

## 097 — struct: dropping a child also cleans its parents, child first

```stdout
clean Base 1
clean Kid 8
clean Base 7
```
```stderr
```
```status
0
```

## 098 — enum: match over an enum inside a function

```stdout
1 -1
```
```stderr
```
```status
0
```

## 099 — loop: for without a loop variable

```stdout
```
```stderr
error: expected a name after 'for'
at test.ura:4:9
  |
4 |     for in Range::new(0, 5):
  |         ^^
help: use for x in Range::new(0, 5):
aborting due to 1 error
```
```status
1
```

## 100 — loop: for over a non-iterable

```stdout
```
```stderr
error: can't loop over 'i32'
at test.ura:5:14
  |
5 |     for i in x:
  |              ^
help: add it, like: operator in (value &i32, i &i32, x &i32) bool:
aborting due to 1 error
```
```status
1
```

## 101 — spec: build each case, pass and return one, sizeof is tag + room

```stdout
```
```stderr
```
```status
12
```

## 102 — spec: a spec inside a spec, room sized and aligned by the biggest case

```stdout
```
```stderr
```
```status
32
```

## 103 — spec: a case with data built without its values

```stdout
```
```stderr
error: 'circle' holds 1 value, found 0
at test.ura:7:22
  |
7 |     a Shape = Shape::circle()
  |                      ^^^^^^
help: write them all, like: Shape::circle(...)
aborting due to 1 error
```
```status
1
```

## 104 — spec: a case that does not exist

```stdout
```
```stderr
error: 'Shape' has no case 'square'
at test.ura:7:22
  |
7 |     a Shape = Shape::square(1.0)
  |                      ^^^^^^
help: add it: spec Shape: square()
aborting due to 1 error
```
```status
1
```

## 105 — spec: a case built with too few values

```stdout
```
```stderr
error: 'rect' holds 2 values, found 1
at test.ura:7:22
  |
7 |     a Shape = Shape::rect(1.0)
  |                      ^^^^
help: write them all, like: Shape::rect(...)
aborting due to 1 error
```
```status
1
```

## 106 — spec: match names the data of each case, area of three shapes

```stdout
12.560000 12.000000 0.000000
```
```stderr
```
```status
0
```

## 107 — spec: a name writes into the value, match on a call, default, cases with no names

```stdout
grown 3.000000
rect 3.000000 2.000000
```
```stderr
```
```status
13
```

## 108 — spec: a match may leave cases out, they do nothing

```stdout
```
```stderr
```
```status
0
```

## 109 — spec: a match on a case that does not exist

```stdout
```
```stderr
error: 'Shape' has no case 'square'
at test.ura:9:14
  |
9 |         case square():
  |              ^^^^^^
help: add it: spec Shape: square()
aborting due to 1 error
```
```status
1
```

## 110 — spec: a match case with too few names

```stdout
```
```stderr
error: 'rect' holds 2 values, found 1
at test.ura:9:14
  |
9 |         case rect(w):
  |              ^^^^
help: write them all, like: Shape::rect(...)
aborting due to 1 error
```
```status
1
```

## 111 — spec: a match case with a value where a name goes

```stdout
```
```stderr
error: expected a name for the value
at test.ura:9:21
  |
9 |         case circle(5):
  |                     ^
help: like: case circle(x):
aborting due to 1 error
```
```status
1
```

## 112 — spec: a find that returns some(at) or none instead of a null

```stdout
found 30 at 2
99 is not there
```
```stderr
```
```status
0
```

## 113 — spec: a parse that returns ok(value) or error(text), the error passed up by hand

```stdout
42 + 8 = 50
error: '4x' is not a number
total 50
```
```stderr
```
```status
0
```

## 114 — spec: two cases with names in one branch

```stdout
```
```stderr
error: a case with names must be alone in its branch
at test.ura:9:14
  |
9 |         case circle(r), rect(w, h):
  |              ^^^^^^
help: give it its own branch: case circle(...):
error: a case with names must be alone in its branch
at test.ura:9:25
  |
9 |         case circle(r), rect(w, h):
  |                         ^^^^
help: give it its own branch: case rect(...):
aborting due to 2 errors
```
```status
1
```

## 115 — spec: an Error with a String message in a case, cleaned when the value goes

```stdout
'42' -> age 42
'' -> error 1: empty
'4x' -> error 2: not a number
'200' -> error 3: too old
```
```stderr
```
```status
0
```

## 116 — spec: reassign cleans the old case, a spec inside a spec, temporaries in a match

```stdout
```
```stderr
```
```status
107
```

## 117 — spec: copying a spec whose case needs a clean

```stdout
```
```stderr
error: 'Age' can't be copied: a case holds something that needs a clean
at test.ura:12:13
   |
12 |     b Age = a
   |             ^
help: move it (return it, or pass it straight on), or take it as &Age
aborting due to 1 error
```
```status
1
```

## 118 — spec: a case written without ()

```stdout
```
```stderr
error: expected '(' after the case name
at test.ura:3:5
  |
3 |     empty
  |     ^^^^^
help: use empty()
aborting due to 1 error
```
```status
1
```

## 119 — spec: a case built without ()

```stdout
```
```stderr
error: 'empty' is a case, write it with ()
at test.ura:6:22
  |
6 |     a Shape = Shape::empty
  |                      ^^^^^
help: Shape::empty()
aborting due to 1 error
```
```status
1
```

## 120 — spec: a return inside a match case leaves the function

```stdout
ret = 5
```
```stderr
```
```status
0
```

## 121 — spec: a return inside a match inside a loop stops the loop

```stdout
1
2
stop at 3
```
```stderr
```
```status
0
```

## 122 — spec: an error that reaches main is printed and main returns 1

```stdout
```
```stderr
no file
```
```status
1
```

## 123 — spec: one spec holds several kinds of error, match takes the one stored

```stdout
code 42
after
```
```stderr
```
```status
0
```

## 124 — spec: a case without a matching match is an error

```stdout
```
```stderr
error: 'case' without a matching 'match'
at test.ura:4:5
  |
4 |     case ok(value):
  |     ^^^^
help: put it inside a match, like: match a:
aborting due to 1 error
```
```status
1
```

## 125 — spec: code after a return does not run, the caller matches the error

```stdout
caught: x
```
```stderr
```
```status
0
```

## 126 — spec: a case in a match written without ()

```stdout
```
```stderr
error: 'ok' is a case, write it with ()
at test.ura:8:14
  |
8 |         case ok:
  |              ^^
help: case ok():
aborting due to 1 error
```
```status
1
```

## 127 — spec: an error handled in the same function

```stdout
caught: boom
```
```stderr
```
```status
0
```

## 128 — spec: an error passed up across two calls by hand

```stdout
caught: from deep
after
```
```stderr
```
```status
0
```

## 129 — spec: a function handles an error, then gives its caller a new one

```stdout
mid: first
main: second
```
```stderr
```
```status
0
```

## 130 — spec: a match inside a match, the inner one handles its error

```stdout
inner: inner
```
```stderr
```
```status
0
```

## 131 — loop: continue: skip wall tiles '#', count open spaces

```stdout
Open tiles: 6
```
```stderr
```
```status
0
```

## 132 — loop: loop (infinite) with break + continue

```stdout
1 2 4 5 
```
```stderr
```
```status
0
```

## 133 — loop: for over Range::new in both directions

```stdout
0 1 2 3 4 | 5 4 3 2 1 
```
```stderr
```
```status
0
```

## 134 — loop: Range::new with a step

```stdout
0 3 6 9 
10 7 4 1 
0 4 8 12 16 
0 
```
```stderr
```
```status
0
```

## 135 — loop: break and continue inside a for

```stdout
break:    0 1 2 3 
continue: 1 3 5 7 
nested:   00 01 10 11 20 21 
```
```stderr
```
```status
0
```

## 136 — loop: array-for iterates elements by value

```stdout
sum = 60
```
```stderr
```
```status
0
```

## 137 — loop: change array elements through an index

```stdout
2 4 6 8 
```
```stderr
```
```status
0
```

## 138 — loop: for over struct fields: an Array of rows and an Array of structs

```stdout
0 0 0 
0 0 9 
0 1 2 
0 10 20 
```
```stderr
```
```status
0
```

## 139 — mod: an enum inside a module, read as mod::Enum::VARIANT

```stdout
0 2
```
```stderr
```
```status
0
```

## 140 — mod: a pub static method on a struct inside a module

```stdout
3
```
```stderr
```
```status
0
```

## 141 — unic: utf-8 char literals, printed as utf-8

```stdout
a é 浦 🌊 🐚 🐙
233 28006 127754
```
```stderr
```
```status
0
```

## 142 — spec: none() is the empty slot in a list of numbers and letters

```stdout
```
```stderr
```
```status
33
```

## 143 — spec: skip none(), count some() odds and evens

```stdout
```
```stderr
```
```status
42
```

## 144 — format: values inside {} and ura::filename ura::line

```stdout
test.ura:8 hp 10 2.500000 True c
name: ura, 浦
```
```stderr
```
```status
0
```

## 145 — string: assign, size, push, pop and clear

```stdout
0 True
hello 5 False
hello! 6
hello 5
0 True
```
```stderr
```
```status
0
```

## 146 — crazy: linked list over Array with i32 next links

```stdout
sum=60
```
```stderr
```
```status
0
```

## 147 — enum: a variant as an array index and in arithmetic

```stdout
14 2
```
```stderr
```
```status
0
```

## 148 — crazy: binary tree recursion through i32 child links

```stdout
```
```stderr
```
```status
103
```

## 149 — crazy: search a linked list, -1 when missing

```stdout
```
```stderr
```
```status
121
```

## 150 — crazy: compound assignment through an i32 next link

```stdout
```
```stderr
```
```status
14
```

## 151 — crazy: method and field chain on Array items

```stdout
worth 5
worth 7
worth 9
chained field 9
```
```stderr
```
```status
0
```

## 152 — crazy: bind, read and write through an i32 next link

```stdout
20 3 20
```
```stderr
```
```status
0
```

## 153 — crazy: linked list walk returns sum plus last*10

```stdout
```
```stderr
```
```status
36
```

## 154 — crazy: push-front list with Array and i32 head

```stdout
2 1
```
```stderr
```
```status
0
```

## 155 — crazy: tree walk with a ref out-parameter

```stdout
```
```stderr
```
```status
183
```

## 156 — crazy: print a linked list backwards with recursion

```stdout
321
```
```stderr
```
```status
6
```

## 157 — crazy: binary search tree with i32 child links

```stdout
```
```stderr
```
```status
213
```

## 158 — crazy: a linked list built in an Array loop

```stdout
```
```stderr
```
```status
33
```

## 159 — string: empty, assign, size and at

```stdout
0 True
hello 5 False
h o 0 0
```
```stderr
```
```status
0
```

## 160 — string: reverse mutates in place

```stdout
olleh
```
```stderr
```
```status
0
```

## 161 — string: assign, push, pop, join and clear

```stdout
abc 3
hello world this is a longer string
0 True
XYZ 3
Z XY 2
0 0
hello world
0 True
```
```stderr
```
```status
0
```

## 162 — string: find, contains, startsWith and endsWith

```stdout
6
0
-1
0
10
True
False
True
False
True
True
False
True
-1
False
True
True
```
```stderr
```
```status
0
```

## 163 — string: transforms: upper, lower, substr, trim, replace, repeat, reverse

```stdout
HELLO WORLD
hello world
World
Hello
Hello World
0
hello
hello
0
qux bar qux baz
foo bar foo baz
foo bar foo baz
ababab
0
edcba
a
```
```stderr
```
```status
0
```

## 164 — string: operators: + += == != < > against String and against a literal

```stdout
hello world
hello there
hello world
testing
True
False
True
False
True
False
True
False
True
False
True
False
abc True
```
```stderr
```
```status
0
```

## 165 — string: to<i32>, compare and chained transformations

```stdout
12345
-99
0
-1
1
0
DLROW OLLEH
24
1000000
-2000000
```
```stderr
```
```status
0
```

## 166 — string: String::new empty literal int and at

```stdout
0 True
hello 5 False
0 True
42
-123
0
h o 0 0
hello
```
```stderr
```
```status
0
```

## 167 — string: trim find ops transforms to<i32> typeof

```stdout
[Hello World] 11
HELLO WORLD hello world dlroW olleH
6 True True True -1
Hello ura ell Hello uraHello ura
abc-abd! True True True 8
43 String
```
```stderr
```
```status
0
```

## 168 — string: compare with == and continue drops temps

```stdout
1120
test
```
```stderr
```
```status
0
```

## 169 — operator: heap Buffer deep-copy = and clean

```stdout
b1: hello
b2: world
```
```stderr
```
```status
0
```

## 170 — operator: growable String2 join and clean

```stdout
s0:    1x2345 (6)
s1:    6x789 (5)
s0+s1: 1x23456x789 (11)
```
```stderr
```
```status
0
```

## 171 — operator: Hero deep-copy = and clean

```stdout
The Bold Aldric enters!
The Grim Borin enters!
The Grim Borin enters!
The Quick Cass enters!
```
```stderr
```
```status
0
```

## 172 — infer: Maybe::case from place type

```stdout
a=5
b=none
7
```
```stderr
```
```status
0
```

## 173 — infer: a Maybe from RHS instance

```stdout
5
```
```stderr
```
```status
0
```

## 174 — arena: bump alloc keeps old pointers

```stdout
AB
C
```
```stderr
```
```status
0
```

## 175 — @heap: region closed by @end uses the arena

```stdout
1
```
```stderr
```
```status
0
```

## 176 — @run: Pool::thread().wait joins until each job finishes

```stdout
```
```stderr
error: this branch gives no value
at test.ura:9:17
  |
9 |                 case fail(why): io::fatal(why)
  |                 ^^^^
aborting due to 1 error
```
```status
1
```

## 177 — @run: Pool::thread job with a capture, then wait

```stdout
```
```stderr
error: this branch gives no value
at test.ura:7:17
  |
7 |                 case fail(why): io::fatal(why)
  |                 ^^^^
aborting due to 1 error
```
```status
1
```

## 178 — Pool: thread and process report worker size

```stdout
```
```stderr
error: this branch gives no value
at test.ura:6:14
  |
6 |              case fail(why): io::fatal(why)
  |              ^^^^
error: this branch gives no value
at test.ura:9:14
  |
9 |              case fail(why): io::fatal(why)
  |              ^^^^
aborting due to 2 errors
```
```status
1
```

## 179 — fn value: pass and call through fn(i32) i32

```stdout
9
16
```
```stderr
```
```status
0
```

## 180 — type alias: Opt = Maybe<i32>, Strings from core

```stdout
a=5
b=none
hi
```
```stderr
```
```status
0
```

## 181 — handler: trailing app.get(path, req &Req) Res:

```stdout
200 hello
```
```stderr
```
```status
0
```

## 182 — match: a match used as a value

```stdout
7
```
```stderr
```
```status
0
```

## 183 — match: a value match case can return

```stdout
```
```stderr
```
```status
1
```

## 184 — match: a value match case can fatal

```stdout
```
```stderr
```
```status
1
```

## 185 — match: a value match copies a String field

```stdout
dprintf...
none
```
```stderr
```
```status
0
```

## 186 — @run: Pool::process().wait joins the child

```stdout
```
```stderr
error: this branch gives no value
at test.ura:6:17
  |
6 |                 case fail(why): io::fatal(why)
  |                 ^^^^
aborting due to 1 error
```
```status
1
```

## 187 — Pool: process() starts one worker

```stdout
```
```stderr
error: this branch gives no value
at test.ura:6:14
  |
6 |              case fail(why): io::fatal(why)
  |              ^^^^
aborting due to 1 error
```
```status
1
```

## 188 — Maybe: ? keeps a present i32 and falls back on none

```stdout
4
7
```
```stderr
```
```status
0
```

## 189 — Maybe: ? copies a String fallback

```stdout
.
home

```
```stderr
```
```status
0
```

## 190 — Maybe: ? keeps the same Maybe on the right

```stdout
3
```
```stderr
```
```status
0
```

## 191 — Maybe: a chain of ? ends in the item type

```stdout
5
2
```
```stderr
```
```status
0
```

## 192 — Maybe: ? skips the right side when the left is some

```stdout
1
```
```stderr
```
```status
0
```

## 193 — Maybe: ? works through a type alias

```stdout
2
```
```stderr
```
```status
0
```

## 194 — spec: ? uses the first case as the miss

```stdout
3
21
8
```
```stderr
```
```status
0
```

## 195 — Maybe: ? falls back to a struct literal

```stdout
0
4
text
```
```stderr
```
```status
0
```

## 196 — Maybe: ? reads an array item once

```stdout
4
7
```
```stderr
```
```status
0
```

## 197 — spec: operator + on two specs

```stdout
3 7
```
```stderr
```
```status
0
```

## 198 — spec: operator == and != on two specs

```stdout
equal
different
```
```stderr
```
```status
0
```

## 199 — spec: operator $ prints a spec

```stdout
1,2
```
```stderr
```
```status
0
```

## 200 — spec: operator [] reads and writes through the address

```stdout
5 8
```
```stderr
```
```status
0
```

## 201 — spec: operator += changes the left spec

```stdout
4 6
```
```stderr
```
```status
0
```

## 202 — spec: a spec without the operator is an error

```stdout
```
```stderr
error: 'Pair' has no operator '+' that takes 'Pair'
at test.ura:8:16
  |
8 |     c Pair = a + b
  |                ^
help: add it, like: operator + (left &Pair, right &Pair) Pair:
aborting due to 1 error
```
```status
1
```

## 203 — spec: an operator inside a spec is an error

```stdout
```
```stderr
error: 'operator' must be declared outside the spec
at test.ura:4:5
  |
4 |     operator == (left &Pair, right &Pair) bool:
  |     ^^^^^^^^
help: move it out, like: operator == (left &Pair, right &Pair) bool:
aborting due to 1 error
```
```status
1
```

## 204 — spec: a template spec can declare operator ==

```stdout
same
```
```stderr
```
```status
0
```

## 205 — spec: for over a spec that has operator in

```stdout
1
2
3
```
```stderr
```
```status
0
```

## 206 — spec: indexed literal uses operator []=

```stdout
10
```
```stderr
```
```status
0
```

