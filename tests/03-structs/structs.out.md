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

