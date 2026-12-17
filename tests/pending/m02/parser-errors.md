# m02

## index

- 079 — program: null compared to null
- 089 — array: array size is not an integer
- 111 — ref: a ref declared without a value starts as null
- 117 — ref: a nested function may not capture an enclosing local
- 118 — ref: linked list: build with ref, walk it with cur = ref cur.next
- 119 — ref: a ref parameter rebinds a struct's ref field in place (add-front)
- 120 — ref: ref? compared to null with == and !=, bound and unbound
- 121 — ref: chained rebind removes the head: lst.head = ref lst.head.next

---

## 079 — program: null compared to null

```ura
use "@/core"
fn main() i32:
    if null == null:
        return 7
    return 0
```

---

## 089 — array: array size is not an integer

```ura
// error: Array size must be an integer
use "@/core"
fn main() i32:
    a i32[] = i32[1.5]
    return 0
```

---

## 111 — ref: a ref declared without a value starts as null

```ura
// stdout: null
// stdout: bound 4
// stdout: null again
// expect: 0
use "@/core"

fn main() i32:
    r &i32
    if r == null:
        io::out("null\n")
    n i32 = 4
    r = &n
    if r != null:
        io::out($"bound {r}\n")
    r = null
    if isZero(r):
        io::out("null again\n")
    return 0
```

---

## 117 — ref: a nested function may not capture an enclosing local

```ura
// error: Cannot use 'r' from an enclosing function - pass it as a parameter
use "@/core"

fn main() i32:
    x i32 = 5
    r &i32 = &x
    fn inner() i32:
        return r
    return inner()
```

---

## 118 — ref: linked list: build with ref, walk it with cur = ref cur.next

```ura
// stdout: sum=60
// expect: 0
use "@/core"
struct Node:
    value i32
    next &Node

fn main() i32:
    a Node
    a.value = 10
    b Node
    b.value = 20
    c Node
    c.value = 30
    a.next = &b
    b.next = &c
    cur &Node = &a
    sum i32 = 0
    while cur != null:
        sum += cur.value
        cur = &cur.next
    io::out($"sum={sum}\n")
    return 0
```

---

## 119 — ref: a ref parameter rebinds a struct's ref field in place (add-front)

```ura
// stdout: 2 1
// expect: 0
use "@/core"
struct Node:
    content i32
    next &Node

struct Lst:
    head &Node

fn push(lst &Lst, node &Node):
    node.next = &lst.head
    lst.head  = &node

fn main() i32:
    lst Lst
    a Node
    a.content = 1
    b Node
    b.content = 2
    push(&lst, &a)
    push(&lst, &b)
    cur &Node = &lst.head
    while cur != null:
        io::out($"{cur.content} ")
        cur = &cur.next
    io::out("\n")
    return 0
```

---

## 120 — ref: ref? compared to null with == and !=, bound and unbound

```ura
// stdout: False True True
// expect: 0
use "@/core"
struct N:
    v i32
    nx &N

fn main() i32:
    a N
    a.v = 1
    p &N = &a
    q &N = null
    io::out($"{p == null} {p != null} {q == null}\n")
    return 0
```

---

## 121 — ref: chained rebind removes the head: lst.head = ref lst.head.next

```ura
// stdout: 2
// expect: 0
use "@/core"
struct Node:
    v i32
    next &Node

struct Lst:
    head &Node

fn main() i32:
    a Node
    a.v = 1
    b Node
    b.v = 2
    a.next = &b
    lst Lst
    lst.head = &a
    lst.head = &lst.head.next
    io::out($"{lst.head.v}\n")
    return 0
```
