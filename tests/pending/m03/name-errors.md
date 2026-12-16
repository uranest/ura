# m03

## index

- 077 — structs: method called on the type
- 086 — struct: linked list
- 087 — program: linked list walked through ref attributes
- 104 — struct: a struct declared inside a loop body
- 117 — struct: bind, read and write through a 'ref?' field
- 123 — struct: a field whose type does not exist
- 126 — struct: a variable of a type that was never declared
- 132 — struct: a method and a field chain called on a ref? field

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

## 126 — struct: a variable of a type that was never declared

```ura
// error: Unknown type 'Player'
use "@/core"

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

