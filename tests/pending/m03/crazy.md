# m03

## index

- 034 — crazy: linked list: ref attributes, isNullable, rebinding a ref in a loop
- 039 — crazy: binary tree: recursion through ref attributes
- 040 — crazy: a linked list over array elements
- 041 — crazy: search a linked list, -1 when missing
- 044 — crazy: compound assignment through a ref attribute
- 046 — crazy: builder: a method returns a ref to self, chained
- 048 — crazy: tree walk with a ref out-parameter
- 052 — crazy: print a linked list backwards with recursion
- 059 — crazy: binary search tree: recursive methods through ref attributes

---

## 034 — crazy: linked list: ref attributes, isNullable, rebinding a ref in a loop

```ura
// expect: 36   (1 + 2 + 3, plus 3 * 10)
use "@/core"
struct Node:
    value i32
    next &Node

fn main() i32:
    c Node
    c.value = 3 // c.next is never set: it starts null
    b Node
    b.value = 2
    b.next = &c
    a Node
    a.value = 1
    a.next = &b
    sum i32 = 0
    p &Node = &a
    while not isZero(p):
        sum += p.value
        p = &p.next
    return sum + a.next.next.value * 10
```

---

## 039 — crazy: binary tree: recursion through ref attributes

```ura
// expect: 103   (sum 10 * 10, depth 3)
use "@/core"
struct Tree:
    value i32
    left &Tree
    right &Tree

fn sum(t &Tree) i32:
    if isZero(t): return 0
    return t.value + sum(&t.left) + sum(&t.right)

fn depth(t &Tree) i32:
    if isZero(t): return 0
    l i32 = depth(&t.left)
    r i32 = depth(&t.right)
    if l > r: return l + 1
    return r + 1

fn main() i32:
    a Tree
    b Tree
    c Tree
    d Tree
    a.value = 1
    b.value = 2
    c.value = 3
    d.value = 4
    a.left = &b
    a.right = &c
    b.left = &d
    return sum(&a) * 10 + depth(&a)
```

---

## 040 — crazy: a linked list over array elements

```ura
// expect: 33   (length 3, plus the third value 30)
use "@/core"
struct Node:
    value i32
    next &Node

fn length(n &Node) i32:
    if isZero(n): return 0
    return 1 + length(&n.next)

fn main() i32:
    a Node
    b Node
    c Node
    nodes Node[] = [a, b, c]
    i i32 = 0
    while i < 3:
        nodes[i].value = (i + 1) * 10
        if i < 2: nodes[i].next = &nodes[i + 1]
        i += 1
    return length(&nodes[0]) + nodes[0].next.next.value
```

---

## 041 — crazy: search a linked list, -1 when missing

```ura
// expect: 121   (13 at 2 * 10, 8 at 1, 99 missing: 100)
use "@/core"
struct Node:
    value i32
    next &Node

fn find(head &Node, v i32) i32:
    i i32 = 0
    p &Node = &head
    while !isZero(p):
        if p.value == v: return i
        p = &p.next
        i += 1
    return -1

fn main() i32:
    a Node
    b Node
    c Node
    a.value = 5
    b.value = 8
    c.value = 13
    a.next = &b
    b.next = &c
    r i32 = find(&a, 13) * 10 + find(&a, 8)
    if find(&a, 99) == -1: r += 100
    return r
```

---

## 044 — crazy: compound assignment through a ref attribute

```ura
// expect: 14   ((0 + 5) * 3 - 1)
use "@/core"
struct Node:
    value i32
    next &Node

fn main() i32:
    a Node
    b Node
    a.next = &b
    a.next.value += 5
    a.next.value *= 3
    b.value -= 1
    return b.value
```

---

## 046 — crazy: builder: a method returns a ref to self, chained

```ura
// expect: 6
use "@/core"
struct Builder:
    total i32

    fn add(v i32) &Builder:
        self.total += v
        return &self

fn main() i32:
    b Builder
    b.add(1).add(2).add(3)
    return b.total
```

---

## 048 — crazy: tree walk with a ref out-parameter

```ura
// expect: 183   (sum 18 * 10, 3 nodes)
use "@/core"
struct Tree:
    value i32
    left &Tree
    right &Tree

fn walk(t &Tree, count &i32) i32:
    if isZero(t): return 0
    count += 1
    return t.value + walk(&t.left, &count) + walk(&t.right, &count)

fn main() i32:
    a Tree
    b Tree
    c Tree
    a.value = 5
    b.value = 6
    c.value = 7
    a.left = &b
    b.right = &c
    n i32 = 0
    s i32 = walk(&a, &n)
    return s * 10 + n
```

---

## 052 — crazy: print a linked list backwards with recursion

```ura
// stdout: 321
// expect: 6
use "@/core"
proto printf(fmt i8[], ...) i32

struct Node:
    value i32
    next &Node

fn print_rev(n &Node):
    if isZero(n): return
    print_rev(&n.next)
    printf("%d", n.value)

fn main() i32:
    a Node
    b Node
    c Node
    a.value = 1
    b.value = 2
    c.value = 3
    a.next = &b
    b.next = &c
    print_rev(&a)
    printf("\n")
    return a.value + b.value + c.value
```

---

## 059 — crazy: binary search tree: recursive methods through ref attributes

```ura
// expect: 213   (sum 210, depth 3)
use "@/core"
struct Tree:
    value i32
    left &Tree
    right &Tree

    fn insert(t &Tree):
        if t.value < self.value:
            if isZero(self.left): self.left = &t
            else: self.left.insert(&t)
        else:
            if isZero(self.right): self.right = &t
            else: self.right.insert(&t)

    fn sum() i32:
        s i32 = self.value
        if not isZero(self.left): s += self.left.sum()
        if not isZero(self.right): s += self.right.sum()
        return s

    fn depth() i32:
        l i32 = 0
        r i32 = 0
        if not isZero(self.left): l = self.left.depth()
        if not isZero(self.right): r = self.right.depth()
        if l > r: return l + 1
        return r + 1

a Tree
b Tree
c Tree
d Tree
e Tree
a.value = 50
b.value = 30
c.value = 70
d.value = 20
e.value = 40
a.insert(&b)
a.insert(&c)
a.insert(&d)
a.insert(&e)
return a.sum() + a.depth()
```

