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
- 097 — method: wrong argument count to a method
- 104 — struct: a struct declared inside a loop body
- 117 — struct: bind, read and write through a 'ref?' field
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

