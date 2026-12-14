# m03

## index

- 061 — name error: a struct declared twice
- 065 — structs: missing name
- 067 — structs: expression inside a struct
- 068 — structs: attribute without a type
- 069 — structs: attribute declared twice
- 070 — structs: no attributes
- 071 — structs: contains itself by value
- 074 — structs: method with wrong arguments
- 077 — structs: method called on the type
- 086 — struct: linked list
- 087 — program: linked list walked through ref attributes
- 088 — method: a method reads self
- 089 — method: a method mutates through self, and the caller sees it
- 090 — method: a method with a return value
- 091 — method: a method calling a sibling method declared below it
- 092 — method: two structs may declare the same method name
- 094 — method: a method on a nested struct field
- 097 — method: wrong argument count to a method
- 098 — method: chaining a field access onto a call
- 099 — struct: declare a struct and a local: named type, alloca, zero-init
- 100 — struct: a field whose type is another struct
- 101 — struct: forward reference: a field type declared later in the file
- 102 — struct: a struct declared inside a function body
- 103 — struct: a struct declared inside an if block
- 104 — struct: a struct declared inside a loop body
- 105 — struct: an array-of-struct field is a fat pointer to the named type
- 106 — struct: a struct nested inside another struct's body
- 107 — struct: self reference through an array stays finite
- 108 — struct: an unused struct emits no type: LLVM drops unreferenced named types
- 109 — struct: the same struct name in three nested scopes: innermost wins
- 110 — struct: read and write a field
- 111 — struct: nested field access through a struct field
- 115 — struct: 'stack' and 'heap' are ordinary identifiers
- 116 — struct: a 'ref?' field may refer to its own struct
- 117 — struct: bind, read and write through a 'ref?' field
- 118 — struct: struct assignment copies by value
- 119 — struct: a struct as a by-value parameter
- 120 — struct: a 'ref' struct parameter mutates the caller's struct
- 121 — struct: returning a struct: the create() constructor convention
- 122 — struct: a field declared twice
- 123 — struct: a field whose type does not exist
- 124 — struct: a struct that contains itself by value
- 125 — struct: two structs that contain each other by value
- 126 — struct: a variable of a type that was never declared
- 127 — struct: reading a field the struct does not have
- 128 — struct: reading a field from a scalar
- 131 — struct: a struct declared twice in the same scope
- 132 — struct: a method and a field chain called on a ref? field
- 133 — struct: struct redefinition
- 141 — struct: a struct value {x: 10, y: 11}: missing attributes are zero, nested, returned
- 142 — struct: a struct value with an unknown attribute
- 143 — struct: a struct value given to an i32

---

## 061 — name error: a struct declared twice

```ura
// error: struct 'User' is already declared, on line 2
use "@/core"
struct User:
    a i32

struct User:
    b i32

fn main() i32:
    return 0
```

---

## 065 — structs: missing name

```ura
use "@/core"
struct :
    a i32

fn main() i32:
    return 0
```

---

## 067 — structs: expression inside a struct

```ura
use "@/core"
struct User:
    a i32
    1 + 2

fn main() i32:
    return 0
```

---

## 068 — structs: attribute without a type

```ura
use "@/core"
struct User:
    a

fn main() i32:
    return 0
```

---

## 069 — structs: attribute declared twice

```ura
use "@/core"
struct User:
    a i32
    a i32

fn main() i32:
    return 0
```

---

## 070 — structs: no attributes

```ura
use "@/core"
struct E:

fn main() i32:
    return 0
```

---

## 071 — structs: contains itself by value

```ura
use "@/core"
struct N:
    next N

fn main() i32:
    return 0
```

---

## 074 — structs: method with wrong arguments

```ura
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

## 077 — structs: method called on the type

```ura
use "@/core"
struct User:
    a i32

    fn get() i32:
        return self.a

fn main() i32:
    return User.get()
```

---

## 086 — struct: linked list

```ura
use "@/core"
struct Node:
   value i32
   next &Node

fn create(value i32) Node:
   res Node
   res.value = value
   res.next = null
   return res

fn main() i32:
   a Node = create(1)
   b Node = create(2)

   a.next = &b

   p &Node = &a
   sum i32 = 0
   while &p != null:
      sum += p.value
      p = &p.next

   // output("sum: ", sum, "\n")
```

---

## 087 — program: linked list walked through ref attributes

```ura
use "@/core"
struct Node:
    value i32
    next &Node

fn main() i32:
    c Node
    c.value = 3
    c.next = null
    b Node
    b.value = 2
    b.next = &c
    a Node
    a.value = 1
    a.next = &b
    sum i32 = 0
    p &Node = &a
    while &p != null:
        sum += p.value
        p = &p.next
    return sum + a.next.next.value * 10
```

---

## 088 — method: a method reads self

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

## 089 — method: a method mutates through self, and the caller sees it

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

## 090 — method: a method with a return value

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

## 091 — method: a method calling a sibling method declared below it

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

## 092 — method: two structs may declare the same method name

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

## 094 — method: a method on a nested struct field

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

## 097 — method: wrong argument count to a method

```ura
// error: Wrong number of arguments to 'climb'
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

## 098 — method: chaining a field access onto a call

```ura
// stdout: static 7
// stdout: plain  3
// expect: 0
use "@/core"

struct Room:
    floor i32

    pub fn create(f i32) Room:
        r Room
        r.floor = f
        return r

fn make(f i32) Room:
    r Room
    r.floor = f
    return r

fn main() i32:
    io::out($"static {Room::create(7).floor}\n")
    io::out($"plain  {make(3).floor}\n")
    return 0
```

---

## 099 — struct: declare a struct and a local: named type, alloca, zero-init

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

## 100 — struct: a field whose type is another struct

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

## 101 — struct: forward reference: a field type declared later in the file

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

## 102 — struct: a struct declared inside a function body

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

## 103 — struct: a struct declared inside an if block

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

## 104 — struct: a struct declared inside a loop body

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    for i in Range::create(0, 2):
        struct Tick:
            n i32

        t Tick
    io::out("ok\n")
    return 0
```

---

## 105 — struct: an array-of-struct field is a fat pointer to the named type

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

## 106 — struct: a struct nested inside another struct's body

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

## 107 — struct: self reference through an array stays finite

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

## 108 — struct: an unused struct emits no type: LLVM drops unreferenced named types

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

## 109 — struct: the same struct name in three nested scopes: innermost wins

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

## 110 — struct: read and write a field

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

## 111 — struct: nested field access through a struct field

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

## 115 — struct: 'stack' and 'heap' are ordinary identifiers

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

## 116 — struct: a 'ref?' field may refer to its own struct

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

## 117 — struct: bind, read and write through a 'ref?' field

```ura
// stdout: 20 3 20
// expect: 0
use "@/core"

struct Node:
    value i32
    next &Node

fn main() i32:
    a Node
    b Node
    c Node
    a.value = 1
    b.value = 2
    c.value = 3
    a.next = &b
    b.next = &c
    a.next.value = 20
    io::out($"{a.next.value} {a.next.next.value} {b.value}\n")
    return 0
```

---

## 118 — struct: struct assignment copies by value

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

## 119 — struct: a struct as a by-value parameter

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

## 120 — struct: a 'ref' struct parameter mutates the caller's struct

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

## 121 — struct: returning a struct: the create() constructor convention

```ura
// stdout: made 4
// expect: 0
use "@/core"

struct Room:
    name  char[]
    floor i32

fn create(f i32) Room:
    r Room
    r.name  = "made"
    r.floor = f
    return r

fn describe(r Room) char[]:
    return r.name

fn main() i32:
    a Room = create(4)
    io::out($"{describe(a)} {a.floor}\n")
    return 0
```

---

## 122 — struct: a field declared twice

```ura
// error: Field 'hp' is already declared in this struct; rename it or remove the duplicate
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

## 123 — struct: a field whose type does not exist

```ura
// error: Unknown type 'Room'
use "@/core"

struct Dungeon:
    entry Room

fn main() i32:
    d Dungeon
    return 0
```

---

## 124 — struct: a struct that contains itself by value

```ura
// error: Struct Node cannot contain itself by value; use an array or a 'ref?' so the size stays finite
use "@/core"

struct Node:
    value i32
    next  Node

fn main() i32:
    n Node
    return 0
```

---

## 125 — struct: two structs that contain each other by value

```ura
// error: Struct A cannot contain itself by value; use an array or a 'ref?' so the size stays finite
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

## 126 — struct: a variable of a type that was never declared

```ura
// error: Unknown type 'Player'
use "@/core"

fn main() i32:
    p Player
    return 0
```

---

## 127 — struct: reading a field the struct does not have

```ura
// error: Struct Player has no field 'nope'; check the spelling or declare it in the struct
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

## 128 — struct: reading a field from a scalar

```ura
// error: Cannot read '.foo' from i32; only a struct has fields
use "@/core"

fn main() i32:
    x i32 = 3
    io::out($"{x.foo}")
    return 0
```

---

## 131 — struct: a struct declared twice in the same scope

```ura
// error: Redeclaration of struct 'Player'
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

## 132 — struct: a method and a field chain called on a ref? field

```ura
// stdout: worth 5
// stdout: worth 7
// stdout: worth 9
// stdout: chained field 9
// expect: 0
use "@/core"

struct Item:
    worth i32
    next &Item

    pub fn create(w i32) Item:
        it Item
        it.worth = w
        return it

    fn show():
        io::out($"worth {self.worth}\n")

fn main() i32:
    head Item = Item::create(5)
    mid  Item = Item::create(7)
    tail Item = Item::create(9)
    head.next = &mid
    mid.next  = &tail
    head.show()
    head.next.show()
    head.next.next.show()
    io::out($"chained field {head.next.next.worth}\n")
    return 0
```

---

## 133 — struct: struct redefinition

```ura
// error: Redeclaration of struct 'Point'
use "@/core"
use "@/posix"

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

## 141 — struct: a struct value {x: 10, y: 11}: missing attributes are zero, nested, returned

```ura
// expect: 39   (10 + 11 + 3 + 0 + 1 + 2 + 5 + 7)
use "@/core"
struct Point:
    x i32
    y i32

struct Rect:
    min Point
    max Point

fn origin() Point:
    return {x: 0, y: 0}

fn main() i32:
    p Point = {x: 10, y: 11}
    q Point = {x: 3}
    r Rect = {
        min: {x: 1, y: 2},
        max: {x: 5, y: 7},
    }
    o Point = origin()
    return p.x + p.y + q.x + q.y + r.min.x + r.min.y + r.max.x + r.max.y + o.x
```

---

## 142 — struct: a struct value with an unknown attribute

```ura
// error: 'Point' has no attribute 'z'
use "@/core"
struct Point:
    x i32
    y i32

fn main() i32:
    p Point = {x: 1, z: 2}
    return p.x
```

---

## 143 — struct: a struct value given to an i32

```ura
// error: expected 'i32', found a struct value
use "@/core"
fn main() i32:
    n i32 = {x: 1}
    return n
```
