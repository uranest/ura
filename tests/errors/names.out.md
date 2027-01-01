# names out

## 042 — method: a method reads self

```stdout
room hall on floor 2
```
```stderr
```
```status
0
```

## 043 — method: a method mutates through self, and the caller sees it

```stdout
floor = 5
```
```stderr
```
```status
0
```

## 044 — method: a method with a return value

```stdout
depth = 40
```
```stderr
```
```status
0
```

## 045 — method: a method calling a sibling method declared below it

```stdout
floor 10
```
```stderr
```
```status
0
```

## 046 — method: two structs may declare the same method name

```stdout
room on floor 1
tower of height 9
```
```stderr
```
```status
0
```

## 047 — method: a method on a nested struct field

```stdout
entry depth 3
```
```stderr
```
```status
0
```

## 048 — method: chaining a field access onto a call

```stdout
static 7
plain  3
```
```stderr
```
```status
0
```

## 049 — struct: declare a struct and a local: named type, alloca, zero-init

```stdout
ok
```
```stderr
```
```status
0
```

## 050 — struct: a field whose type is another struct

```stdout
ok
```
```stderr
```
```status
0
```

## 051 — struct: forward reference: a field type declared later in the file

```stdout
ok
```
```stderr
```
```status
0
```

## 052 — struct: a struct declared inside a function body

```stdout
ok
```
```stderr
```
```status
0
```

## 053 — struct: a struct declared inside an if block

```stdout
ok
```
```stderr
```
```status
0
```

## 054 — struct: an array-of-struct field is a fat pointer to the named type

```stdout
ok
```
```stderr
```
```status
0
```

## 055 — struct: a struct nested inside another struct's body

```stdout
ok
```
```stderr
```
```status
0
```

## 056 — struct: self reference through an array stays finite

```stdout
ok
```
```stderr
```
```status
0
```

## 057 — struct: an unused struct emits no type: LLVM drops unreferenced named types

```stdout
ok
```
```stderr
```
```status
0
```

## 058 — struct: the same struct name in three nested scopes: innermost wins

```stdout
ok
```
```stderr
```
```status
0
```

## 059 — struct: read and write a field

```stdout
armory on floor 3
floor now 13
```
```stderr
```
```status
0
```

## 060 — struct: nested field access through a struct field

```stdout
keep entry gate floor 1
```
```stderr
```
```status
0
```

## 061 — struct: 'stack' and 'heap' are ordinary identifiers

```stdout
5 7
```
```stderr
```
```status
0
```

## 062 — struct: a 'ref?' field may refer to its own struct

```stdout
1
```
```stderr
```
```status
0
```

## 063 — struct: struct assignment copies by value

```stdout
hall 9 / hall 2
```
```stderr
```
```status
0
```

## 064 — struct: a struct as a by-value parameter

```stdout
room hall@2
```
```stderr
```
```status
0
```

## 065 — struct: a 'ref' struct parameter mutates the caller's struct

```stdout
after 3
```
```stderr
```
```status
0
```

## 066 — struct: returning a struct: the new() constructor convention

```stdout
made 4
```
```stderr
```
```status
0
```

## 084 — name error: a struct declared twice

```stdout
```
```stderr
error: struct 'User' is already declared, on line 3
at test.ura:6:1
  |
6 | struct User:
  | ^^^^^^
aborting due to 1 error
```
```status
1
```

## 085 — method: wrong argument count to a method

```stdout
```
```stderr
error: 'climb' expects 1 arguments, found 0
at test.ura:12:7
   |
12 |     r.climb()
   |       ^^^^^
aborting due to 1 error
```
```status
1
```

## 086 — struct: a field declared twice

```stdout
```
```stderr
error: 'hp' is already declared, on line 6
at test.ura:7:5
  |
7 |     hp   i32
  |     ^^
aborting due to 1 error
```
```status
1
```

## 087 — struct: a struct that contains itself by value

```stdout
```
```stderr
error: struct 'Node' can't contain itself
at test.ura:4:1
  |
4 | struct Node:
  | ^^^^^^
help: hold an array or a ref instead, so the size stays finite
aborting due to 1 error
```
```status
1
```

## 088 — struct: two structs that contain each other by value

```stdout
```
```stderr
error: struct 'A' can't contain itself
at test.ura:4:1
  |
4 | struct A:
  | ^^^^^^
help: hold an array or a ref instead, so the size stays finite
error: struct 'B' can't contain itself
at test.ura:7:1
  |
7 | struct B:
  | ^^^^^^
help: hold an array or a ref instead, so the size stays finite
aborting due to 2 errors
```
```status
1
```

## 089 — struct: reading a field the struct does not have

```stdout
```
```stderr
error: 'Player' has no attribute 'nope'
at test.ura:10:18
   |
10 |     io::out($"{p.nope}")
   |                  ^^^^
aborting due to 1 error
```
```status
1
```

## 090 — struct: reading a field from a scalar

```stdout
```
```stderr
error: 'i32' has no attributes
at test.ura:6:17
  |
6 |     io::out($"{x.foo}")
  |                 ^
aborting due to 1 error
```
```status
1
```

## 091 — struct: a struct declared twice in the same scope

```stdout
```
```stderr
error: struct 'Player' is already declared, on line 4
at test.ura:7:1
  |
7 | struct Player:
  | ^^^^^^
aborting due to 1 error
```
```status
1
```

## 106 — structs: missing name

```stdout
```
```stderr
error: expected a struct name after 'struct'
at test.ura:3:1
  |
3 | struct :
  | ^^^^^^
help: use struct Name:
aborting due to 1 error
```
```status
1
```

## 107 — structs: expression inside a struct

```stdout
```
```stderr
error: a struct holds only attributes and methods
at test.ura:5:7
  |
5 |     1 + 2
  |       ^
aborting due to 1 error
```
```status
1
```

## 108 — structs: attribute without a type

```stdout
```
```stderr
error: attribute 'a' needs a type
at test.ura:4:5
  |
4 |     a
  |     ^
aborting due to 1 error
```
```status
1
```

## 109 — structs: no attributes

```stdout
```
```stderr
error: struct 'E' has no attributes
at test.ura:3:1
  |
3 | struct E:
  | ^^^^^^
help: add one, like: x i32
aborting due to 1 error
```
```status
1
```

## 110 — structs: contains itself by value

```stdout
```
```stderr
error: struct 'N' can't contain itself
at test.ura:3:1
  |
3 | struct N:
  | ^^^^^^
help: hold an array or a ref instead, so the size stays finite
aborting due to 1 error
```
```status
1
```

## 111 — structs: method with wrong arguments

```stdout
```
```stderr
error: 'add' expects 1 arguments, found 2
at test.ura:11:14
   |
11 |     return u.add(1, 2)
   |              ^^^
aborting due to 1 error
```
```status
1
```

## 115 — structs: attribute declared twice

```stdout
```
```stderr
error: 'a' is already declared, on line 4
at test.ura:5:5
  |
5 |     a i32
  |     ^
aborting due to 1 error
```
```status
1
```

## 117 — struct: struct redefinition

```stdout
```
```stderr
error: struct 'Point' is already declared, on line 4
at test.ura:8:1
  |
8 | struct Point:
  | ^^^^^^
aborting due to 1 error
```
```status
1
```

## 128 — ref: &T where T[] goes, or T[] where &T goes, needs as

```stdout
```
```stderr
error: expected 'i8[]', found '&i8'
at test.ura:12:19
   |
12 |     while read(0, &c, 1) == 1 and c != '\n':
   |                   ^
help: write it: &c as i8[]
error: expected '&i32', found 'i32[]'
at test.ura:16:22
   |
16 |     io::out($"{first(numbers)}\n")
   |                      ^^^^^^^
help: write it: numbers as &i32
aborting due to 2 errors
```
```status
1
```

## 129 — as: a struct can't be cast, operator = converts it

```stdout
```
```stderr
error: can't cast 'Point' to 'i8[]'
at test.ura:8:18
  |
8 |     raw i8[] = p as i8[]
  |                  ^^
help: define operator =(left &i8[], right &Point), then assign it
aborting due to 1 error
```
```status
1
```

## 130 — ref: a value function cannot return a reference

```stdout
```
```stderr
error: expected 'i32', found '&i32'
at test.ura:5:12
  |
5 |     return &x
  |            ^
aborting due to 1 error
```
```status
1
```

## 131 — cast: a struct cannot be cast to or from a scalar

```stdout
```
```stderr
error: can't cast 'Point' to 'i32'
at test.ura:10:15
   |
10 |     n i32 = p as i32
   |               ^^
help: define operator =(left &i32, right &Point), then assign it
aborting due to 1 error
```
```status
1
```

## 132 — cast: casting a scalar to a struct

```stdout
```
```stderr
error: can't cast 'i32' to 'Point'
at test.ura:9:17
  |
9 |     p Point = 5 as Point
  |                 ^^
help: define operator =(left &Point, right &i32), then assign it
aborting due to 1 error
```
```status
1
```

## 133 — nullable: comparing a never-null value to null is rejected

```stdout
```
```stderr
error: undeclared variable 'null'
at test.ura:6:14
  |
6 |     if s1 != null:
  |              ^^^^
help: declare it first, like: null i32 = 0
aborting due to 1 error
```
```status
1
```

## 134 — nullable: a char[] (C string) can be null, an i32 can't

```stdout
```
```stderr
error: undeclared variable 'null'
at test.ura:5:16
  |
5 |     x char[] = null
  |                ^^^^
help: declare it first, like: null i32 = 0
error: undeclared variable 'null'
at test.ura:6:13
  |
6 |     if x == null:
  |             ^^^^
help: declare it first, like: null i32 = 0
error: undeclared variable 'null'
at test.ura:8:13
  |
8 |     n i32 = null
  |             ^^^^
help: declare it first, like: null i32 = 0
aborting due to 3 errors
```
```status
1
```

## 135 — struct: a program struct can't reuse a core name

```stdout
```
```stderr
error: struct 'String' is already declared, on line 1 of @/core/container/string/_.ura
at test.ura:3:1
  |
3 | struct String:
  | ^^^^^^
aborting due to 1 error
```
```status
1
```

## 136 — name: a spec can't reuse a core struct name

```stdout
```
```stderr
error: 'String' has no case 'new'
at /home/mhrima/.ura/deps/core@0.0.1/types/_.ura:26:29
   |
26 |     reason String = String::new(cstd::strerror(cstd::errno()))
   |                             ^^^
help: add it: spec String: new()
error: 'String' has no case 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/os/_.ura:7:30
  |
7 |             res.push(String::new(ura::argv[i]))
  |                              ^^^
help: add it: spec String: new()
error: 'String' has no case 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/process/env/_.ura:8:40
  |
8 |         return OptString::some(String::new(value))
  |                                        ^^^
help: add it: spec String: new()
error: 'String' has no case 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/process/env/_.ura:23:47
   |
23 |                      case none():     String::new("")
   |                                               ^^^
help: add it: spec String: new()
error: 'String' has no case 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/process/env/_.ura:29:38
   |
29 |                 case none(): String::new(".")
   |                                      ^^^
help: add it: spec String: new()
aborting due to 5 errors
```
```status
1
```

## 137 — name: an enum can't reuse a core struct name

```stdout
```
```stderr
error: enum 'String' has no variant 'new'
at /home/mhrima/.ura/deps/core@0.0.1/types/_.ura:26:29
   |
26 |     reason String = String::new(cstd::strerror(cstd::errno()))
   |                             ^^^
help: declare it first, like: enum String: new
error: enum 'String' has no variant 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/os/_.ura:7:30
  |
7 |             res.push(String::new(ura::argv[i]))
  |                              ^^^
help: declare it first, like: enum String: new
error: enum 'String' has no variant 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/process/env/_.ura:8:40
  |
8 |         return OptString::some(String::new(value))
  |                                        ^^^
help: declare it first, like: enum String: new
error: enum 'String' has no variant 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/process/env/_.ura:23:47
   |
23 |                      case none():     String::new("")
   |                                               ^^^
help: declare it first, like: enum String: new
error: enum 'String' has no variant 'new'
at /home/mhrima/.ura/deps/core@0.0.1/sys/process/env/_.ura:29:38
   |
29 |                 case none(): String::new(".")
   |                                      ^^^
help: declare it first, like: enum String: new
aborting due to 5 errors
```
```status
1
```

## 138 — ura: ura::argc is public

```stdout
1
```
```stderr
```
```status
0
```

## 139 — @run: needs a worker pool

```stdout
```
```stderr
error: @run takes a worker pool
at test.ura:4:10
  |
4 |     @run 1:
  |          ^
help: a value with submit
aborting due to 1 error
```
```status
1
```

## 140 — @end: orphan @end is rejected

```stdout
```
```stderr
error: orphan @end
at test.ura:3:5
  |
3 |     @end
  |     ^^^^
help: remove it, or open with @if / @heap / @run
aborting due to 1 error
```
```status
1
```

## 141 — unnamed struct: a call that fits two overloads is ambiguous

```stdout
```
```stderr
error: 'date' is ambiguous
at test.ura:11:13
   |
11 |     io::out(date({y: 1}).chars())
   |             ^^^^
help: use fields that fit only one form
aborting due to 1 error
```
```status
1
```

## 142 — type alias: Table from two aliases is a clash

```stdout
```
```stderr
error: 'Table' comes from both Orm::Table and csv::Table
at test.ura:16:7
   |
16 |     t Table
   |       ^^^^^
help: pick one, like: type Table = Orm::Table
aborting due to 1 error
```
```status
1
```

