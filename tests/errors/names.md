# errors/names

## index

- 042 — method: a method reads self
- 043 — method: a method mutates through self, and the caller sees it
- 044 — method: a method with a return value
- 045 — method: a method calling a sibling method declared below it
- 046 — method: two structs may declare the same method name
- 047 — method: a method on a nested struct field
- 048 — method: chaining a field access onto a call
- 049 — struct: declare a struct and a local: named type, alloca, zero-init
- 050 — struct: a field whose type is another struct
- 051 — struct: forward reference: a field type declared later in the file
- 052 — struct: a struct declared inside a function body
- 053 — struct: a struct declared inside an if block
- 054 — struct: an array-of-struct field is a fat pointer to the named type
- 055 — struct: a struct nested inside another struct's body
- 056 — struct: self reference through an array stays finite
- 057 — struct: an unused struct emits no type: LLVM drops unreferenced named types
- 058 — struct: the same struct name in three nested scopes: innermost wins
- 059 — struct: read and write a field
- 060 — struct: nested field access through a struct field
- 061 — struct: 'stack' and 'heap' are ordinary identifiers
- 062 — struct: a 'ref?' field may refer to its own struct
- 063 — struct: struct assignment copies by value
- 064 — struct: a struct as a by-value parameter
- 065 — struct: a 'ref' struct parameter mutates the caller's struct
- 066 — struct: returning a struct: the new() constructor convention
- 084 — name error: a struct declared twice
- 085 — method: wrong argument count to a method
- 086 — struct: a field declared twice
- 087 — struct: a struct that contains itself by value
- 088 — struct: two structs that contain each other by value
- 089 — struct: reading a field the struct does not have
- 090 — struct: reading a field from a scalar
- 091 — struct: a struct declared twice in the same scope
- 106 — structs: missing name
- 107 — structs: expression inside a struct
- 108 — structs: attribute without a type
- 109 — structs: no attributes
- 110 — structs: contains itself by value
- 111 — structs: method with wrong arguments
- 115 — structs: attribute declared twice
- 117 — struct: struct redefinition
- 128 — ref: &T where T[] goes, or T[] where &T goes, needs as
- 129 — as: a struct can't be cast, operator = converts it
- 130 — ref: a value function cannot return a reference
- 131 — cast: a struct cannot be cast to or from a scalar
- 132 — cast: casting a scalar to a struct
- 133 — nullable: comparing a never-null value to null is rejected
- 134 — nullable: a char[] (C string) can be null, an i32 can't
- 135 — struct: a program struct can't reuse a core name
- 136 — name: a spec can't reuse a core struct name
- 137 — name: an enum can't reuse a core struct name
- 138 — ura: ura::argc is public
- 139 — @run: needs a worker pool
- 140 — @end: orphan @end is rejected
- 141 — unnamed struct: a call that fits two overloads is ambiguous
- 142 — type alias: Table from two aliases is a clash

---

## 042 — method: a method reads self

```ura
// stdout: room hall on floor 2
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

    fn describe():
        io::out($"room {self.name} on floor {self.floor}\n")

fn main() i32:
    r Room
    r.name  = "hall"
    r.floor = 2
    r.describe()
    return 0
```

---

## 043 — method: a method mutates through self, and the caller sees it

```ura
// stdout: floor = 5
// expect: 0
use "@/core"

struct Room:
    floor i32

    fn climb(n i32):
        self.floor = self.floor + n

fn main() i32:
    r Room
    r.floor = 2
    r.climb(3)
    io::out($"floor = {r.floor}\n")
    return 0
```

---

## 044 — method: a method with a return value

```ura
// stdout: depth = 40
// expect: 0
use "@/core"

struct Room:
    floor i32

    fn depth() i32:
        return self.floor * 10

fn main() i32:
    r Room
    r.floor = 4
    io::out($"depth = {r.depth()}\n")
    return 0
```

---

## 045 — method: a method calling a sibling method declared below it

```ura
// stdout: floor 10
// expect: 0
use "@/core"

struct Room:
    floor i32

    fn show():
        io::out($"floor {self.twice()}\n")

    fn twice() i32:
        return self.floor * 2

fn main() i32:
    r Room
    r.floor = 5
    r.show()
    return 0
```

---

## 046 — method: two structs may declare the same method name

```ura
// stdout: room on floor 1
// stdout: tower of height 9
// expect: 0
use "@/core"

struct Room:
    floor i32

    fn describe():
        io::out($"room on floor {self.floor}\n")

struct Tower:
    height i32

    fn describe():
        io::out($"tower of height {self.height}\n")

fn main() i32:
    r Room
    r.floor = 1
    t Tower
    t.height = 9
    r.describe()
    t.describe()
    return 0
```

---

## 047 — method: a method on a nested struct field

```ura
// stdout: entry depth 3
// expect: 0
use "@/core"

struct Room:
    floor i32

    fn depth() i32:
        return self.floor

struct Dungeon:
    entry Room

fn main() i32:
    d Dungeon
    d.entry.floor = 3
    io::out($"entry depth {d.entry.depth()}\n")
    return 0
```

---

## 048 — method: chaining a field access onto a call

```ura
// stdout: static 7
// stdout: plain  3
// expect: 0
use "@/core"

struct Room:
    floor i32

    pub fn new(f i32) Room:
        r Room
        r.floor = f
        return r

fn make(f i32) Room:
    r Room
    r.floor = f
    return r

fn main() i32:
    io::out($"static {Room::new(7).floor}\n")
    io::out($"plain  {make(3).floor}\n")
    return 0
```

---

## 049 — struct: declare a struct and a local: named type, alloca, zero-init

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Player:
    name char[]
    hp   i32
    mp   i32

fn main() i32:
    p Player
    io::out("ok\n")
    return 0
```

---

## 050 — struct: a field whose type is another struct

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

struct Dungeon:
    name  char[]
    entry Room

fn main() i32:
    d Dungeon
    io::out("ok\n")
    return 0
```

---

## 051 — struct: forward reference: a field type declared later in the file

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Dungeon:
    name  char[]
    entry Room

struct Room:
    name  char[]
    floor i32

fn main() i32:
    d Dungeon
    io::out("ok\n")
    return 0
```

---

## 052 — struct: a struct declared inside a function body

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    struct Local:
        x i32
        y i32

    l Local
    io::out("ok\n")
    return 0
```

---

## 053 — struct: a struct declared inside an if block

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    n i32 = 1
    if n == 1:
        struct Inner:
            x i32

        i Inner
        io::out("ok\n")
    return 0
```

---

## 054 — struct: an array-of-struct field is a fat pointer to the named type

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Room:
    floor i32

struct Tree:
    label char[]
    kids  Room[]

fn main() i32:
    t Tree
    io::out("ok\n")
    return 0
```

---

## 055 — struct: a struct nested inside another struct's body

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Outer:
    name char[]
    struct Config:
        debug bool

    hp i32

fn main() i32:
    o Outer
    io::out("ok\n")
    return 0
```

---

## 056 — struct: self reference through an array stays finite

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Tree:
    label char[]
    kids  Tree[]

fn main() i32:
    t Tree
    io::out("ok\n")
    return 0
```

---

## 057 — struct: an unused struct emits no type: LLVM drops unreferenced named types

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Unused:
    x i32
    y i32

fn main() i32:
    io::out("ok\n")
    return 0
```

---

## 058 — struct: the same struct name in three nested scopes: innermost wins

```ura
// stdout: ok
// expect: 0
use "@/core"

struct Local:
    a char
    b char

fn main() i32:
    l0 Local

    struct Local:
        x i32
        y i32

    n i32 = 1
    if n == 1:
        struct Local:
            z char[]

        l3 Local

    l Local
    io::out("ok\n")
    return 0
```

---

## 059 — struct: read and write a field

```ura
// stdout: armory on floor 3
// stdout: floor now 13
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

fn main() i32:
    p Room
    p.name  = "armory"
    p.floor = 3
    io::out($"{p.name} on floor {p.floor}\n")
    p.floor = p.floor + 10
    io::out($"floor now {p.floor}\n")
    return 0
```

---

## 060 — struct: nested field access through a struct field

```ura
// stdout: keep entry gate floor 1
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

struct Dungeon:
    name  char[]
    entry Room

fn main() i32:
    d Dungeon
    d.name = "keep"
    d.entry.name  = "gate"
    d.entry.floor = 1
    io::out($"{d.name} entry {d.entry.name} floor {d.entry.floor}\n")
    return 0
```

---

## 061 — struct: 'stack' and 'heap' are ordinary identifiers

```ura
// stdout: 5 7
// expect: 0
use "@/core"

fn main() i32:
    stack i32 = 5
    heap  i32 = 7
    io::out($"{stack} {heap}\n")
    return 0
```

---

## 062 — struct: a 'ref?' field may refer to its own struct

```ura
// stdout: 1
// expect: 0
use "@/core"

struct Node:
    value i32
    next &Node

fn main() i32:
    a Node
    a.value = 1
    io::out($"{a.value}\n")
    return 0
```

---

## 063 — struct: struct assignment copies by value

```ura
// stdout: hall 9 / hall 2
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

fn main() i32:
    a Room
    a.name  = "hall"
    a.floor = 2
    b Room
    b = a
    b.floor = 9
    io::out($"{b.name} {b.floor} / {a.name} {a.floor}\n")
    return 0
```

---

## 064 — struct: a struct as a by-value parameter

```ura
// stdout: room hall@2
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

fn show(r Room):
    io::out($"room {r.name}@{r.floor}\n")

fn main() i32:
    a Room
    a.name  = "hall"
    a.floor = 2
    show(a)
    return 0
```

---

## 065 — struct: a 'ref' struct parameter mutates the caller's struct

```ura
// stdout: after 3
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

fn bump(r &Room):
    r.floor = r.floor + 1

fn main() i32:
    a Room
    a.floor = 2
    bump(&a)
    io::out($"after {a.floor}\n")
    return 0
```

---

## 066 — struct: returning a struct: the new() constructor convention

```ura
// stdout: made 4
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

fn new(f i32) Room:
    r Room
    r.name  = "made"
    r.floor = f
    return r

fn describe(r Room) char[]:
    return r.name

fn main() i32:
    a Room = new(4)
    io::out($"{describe(a)} {a.floor}\n")
    return 0
```

---

## 084 — name error: a struct declared twice

```ura
// error: struct 'User' is already declared, on line 3
use "@/core"
struct User:
    a i32

struct User:
    b i32

fn main() i32:
    return 0
```

---

## 085 — method: wrong argument count to a method

```ura
// error: 'climb' expects 1 arguments, found 0
use "@/core"

struct Room:
    floor i32

    fn climb(n i32):
        self.floor = self.floor + n

fn main() i32:
    r Room
    r.climb()
    return 0
```

---

## 086 — struct: a field declared twice

```ura
// error: 'hp' is already declared, on line 6
use "@/core"

struct Player:
    name char[]
    hp   i32
    hp   i32

fn main() i32:
    p Player
    return 0
```

---

## 087 — struct: a struct that contains itself by value

```ura
// error: struct 'Node' can't contain itself
use "@/core"

struct Node:
    value i32
    next  Node

fn main() i32:
    n Node
    return 0
```

---

## 088 — struct: two structs that contain each other by value

```ura
// error: struct 'A' can't contain itself
use "@/core"

struct A:
    b B

struct B:
    a A

fn main() i32:
    x A
    return 0
```

---

## 089 — struct: reading a field the struct does not have

```ura
// error: 'Player' has no attribute 'nope'
use "@/core"

struct Player:
    name char[]
    hp   i32

fn main() i32:
    p Player
    io::out($"{p.nope}")
    return 0
```

---

## 090 — struct: reading a field from a scalar

```ura
// error: 'i32' has no attributes
use "@/core"

fn main() i32:
    x i32 = 3
    io::out($"{x.foo}")
    return 0
```

---

## 091 — struct: a struct declared twice in the same scope

```ura
// error: struct 'Player' is already declared, on line 4
use "@/core"

struct Player:
    hp i32

struct Player:
    mp i32

fn main() i32:
    p Player
    return 0
```

---

## 106 — structs: missing name

```ura
// error: expected a struct name after 'struct'
use "@/core"
struct :
    a i32

fn main() i32:
    return 0
```

---

## 107 — structs: expression inside a struct

```ura
// error: a struct holds only attributes and methods
use "@/core"
struct User:
    a i32
    1 + 2

fn main() i32:
    return 0
```

---

## 108 — structs: attribute without a type

```ura
// error: attribute 'a' needs a type
use "@/core"
struct User:
    a

fn main() i32:
    return 0
```

---

## 109 — structs: no attributes

```ura
// error: struct 'E' has no attributes
use "@/core"
struct E:

fn main() i32:
    return 0
```

---

## 110 — structs: contains itself by value

```ura
// error: struct 'N' can't contain itself
use "@/core"
struct N:
    next N

fn main() i32:
    return 0
```

---

## 111 — structs: method with wrong arguments

```ura
// error: 'add' expects 1 arguments, found 2
use "@/core"
struct User:
    a i32

    fn add(n i32) i32:
        return self.a + n

fn main() i32:
    u User
    return u.add(1, 2)
```

---

## 115 — structs: attribute declared twice

```ura
// error: 'a' is already declared, on line 4
use "@/core"
struct User:
    a i32
    a i32

fn main() i32:
    return 0
```

---

## 117 — struct: struct redefinition

```ura
// error: struct 'Point' is already declared, on line 4
use "@/core"

struct Point:
    x i32
    y i32

struct Point:
    a i32
    b i32

fn main() i32:
    io::out("hi\n")
    return 0
```

---

## 128 — ref: &T where T[] goes, or T[] where &T goes, needs as

```ura
// error: expected 'i8[]', found '&i8'
use "@/core"

proto read(fd i32, text i8[], count i64) i64

fn first(values &i32) i32:
    return values

fn main() i32:
    c char
    line String
    while read(0, &c, 1) == 1 and c != '\n':
        line.push(c)
    io::out($"{line}\n")
    numbers i32[] = [7, 8]
    io::out($"{first(numbers)}\n")
    return 0
```

---

## 129 — as: a struct can't be cast, operator = converts it

```ura
// error: can't cast 'Point' to 'i8[]'
use "@/core"
struct Point:
    x i32

fn main() i32:
    p Point
    raw i8[] = p as i8[]
    return 0
```

---

## 130 — ref: a value function cannot return a reference

```ura
// error: 'f' returns a value, not a reference; drop the `ref`
use "@/core"
fn f() i32:
    x i32 = 5
    return &x

fn main() i32:
    io::out($"{f()}\n")
    return 0
```

---

## 131 — cast: a struct cannot be cast to or from a scalar

```ura
// error: Cannot cast Point to i32
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    n i32 = p as i32
    io::out($"{n}\n")
    return 0
```

---

## 132 — cast: casting a scalar to a struct

```ura
// error: Cannot cast i32 to Point
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point = 5 as Point
    io::out($"{p.x}\n")
    return 0
```

---

## 133 — nullable: comparing a never-null value to null is rejected

```ura
// error: 's1' is never null, so this comparison is always the same
use "@/core"

fn main() i32:
    s1 String = String::new("hello")
    if s1 != null:
        io::out("never\n")
    return 0
```

---

## 134 — nullable: a char[] (C string) can be null, an i32 can't

```ura
// error: 'i32' can't be null
use "@/core"

fn main() i32:
    x char[] = null
    if x == null:
        io::out("x is null\n")
    n i32 = null
    return 0
```

---

## 135 — struct: a program struct can't reuse a core name

```ura
// error: struct 'String' is already declared, on line 2
use "@/core"
struct String:
    n i32

fn main() i32:
    return 0
```

---

## 136 — name: a spec can't reuse a core struct name

```ura
// error: 'String' is already declared, on line 2
use "@/core"
spec String:
    empty()

fn main() i32:
    return 0
```

---

## 137 — name: an enum can't reuse a core struct name

```ura
// error: 'String' is already declared, on line 2
use "@/core"
enum String:
    A, B

fn main() i32:
    return 0
```

---

## 138 — ura: ura::argc is public

```ura
// stdout: 1
// expect: 0
use "@/core"

fn main() i32:
    io::out($"{ura::argc}\n")
    return 0
```

---

## 139 — @run: needs a worker pool

```ura
// error: @run takes a worker pool
use "@/core"
fn main() i32:
    @run 1:
    io::out("x\n")
    @end
    return 0
```

---

## 140 — @end: orphan @end is rejected

```ura
// error: orphan @end
fn main() i32:
    @end
    return 0
```

---

## 141 — unnamed struct: a call that fits two overloads is ambiguous

```ura
// error: 'date' is ambiguous
use "@/core"

fn date(d {y i32, extra i32}) String:
    return "a"

fn date(d {y i32, other i32}) String:
    return "b"

fn main() i32:
    io::out(date({y: 1}).chars())
    io::out("\n")
    return 0
```

---

## 142 — type alias: Table from two aliases is a clash

```ura
// error: 'Table' comes from both Orm::Table and csv::Table
use "@/core"

mod Orm:
    struct Table:
        n i32

mod csv:
    struct Table:
        m i32

type Table = Orm::Table
type Table = csv::Table

fn main() i32:
    t Table
    t.n = 1
    io::out($"{t.n}\n")
    return 0
```

