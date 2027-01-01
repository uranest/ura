# lang/structs

## index

- 001 — global scope: no main: the file is the program
- 002 — struct: declare: attributes start at zero
- 003 — struct: write an attribute, read it back
- 004 — struct: attributes don't overlap
- 005 — struct: compound assignment on an attribute
- 006 — struct: two variables of one struct are separate
- 007 — struct: attributes of different types
- 008 — struct: nested struct: r.b.x
- 009 — struct: attributes in a loop
- 010 — struct: array attribute
- 011 — struct: print attributes
- 012 — struct: a function returns a struct
- 013 — struct: a ref variable to a struct
- 014 — struct: write through a ref parameter
- 015 — struct: read through a ref parameter
- 016 — method: a method reads self
- 017 — method: a method writes self
- 018 — method: a method reads and writes self
- 019 — method: a method with arguments
- 020 — method: a method calls another method
- 021 — method: a method returns a bool
- 022 — method: a method in a loop
- 023 — method: two structs, one method name
- 024 — method: a method on a nested attribute
- 025 — method: overloaded method
- 026 — method: a method on a ref receiver
- 027 — method: a method through a ref changes the caller
- 028 — crazy: a method called three times through a ref
- 029 — crazy: methods of a nested struct, called through self
- 030 — crazy: bubble sort: a struct with an array, methods calling methods
- 031 — crazy: bank account: methods, a ref parameter, an array of bills
- 032 — crazy: an array of structs is a copy
- 033 — crazy: vectors: struct parameters, struct returns, chained calls
- 034 — crazy: a recursive method that counts its calls
- 035 — crazy: a method takes a ref to its own struct type
- 036 — crazy: stack: push squares, pop until empty
- 037 — crazy: ring-buffer queue: full, wrap around, drain
- 038 — crazy: assigning a struct copies it
- 039 — crazy: a struct parameter is a copy
- 040 — crazy: a method on an array element
- 041 — crazy: a struct holding an array of structs
- 042 — crazy: a function returns a ref into a struct, the caller binds it
- 043 — crazy: fibonacci as a pair: recursion returning a struct, .a on a call
- 044 — crazy: method calls nested as arguments
- 045 — crazy: sort structs in an array by an attribute
- 046 — crazy: ping pong: two structs that name each other, before either is declared
- 047 — crazy: while True with break and return inside a method
- 048 — crazy: script: a global stack evaluates postfix 3 4 + 2 *
- 049 — crazy: structs used before declared, a struct local to a function
- 050 — crazy: 2x2 matrix product with methods and ref parameters
- 051 — name error: unknown attribute
- 052 — name error: unknown method
- 053 — name error: self outside a method
- 054 — structs: missing colon
- 055 — structs: unknown attribute
- 056 — structs: unknown method
- 057 — structs: bare attribute inside a method
- 058 — structs: bare method call inside a method
- 059 — structs: self outside a method
- 060 — expressions: add a struct and a number
- 061 — expressions: compare structs
- 062 — types: struct into another struct
- 063 — struct: init a struct
- 064 — struct: modify struct attribute
- 065 — struct: method reads and writes self
- 066 — struct: overloaded method
- 067 — method: calling a method the struct does not have
- 068 — method: calling a method on a non-struct
- 069 — struct: a struct declared in a block is not visible outside it
- 070 — struct: accessing an undefined field
- 071 — struct: calling undefined method on struct
- 072 — struct: a struct as a parameter and as a return value
- 073 — struct: assigning a struct copies it
- 074 — struct: a struct declared inside a function
- 075 — struct: a nested struct as a parameter and a copy
- 076 — struct: a struct value {x: 10, y: 11}: missing attributes are zero, nested, returned
- 077 — struct: a struct value with an unknown attribute
- 078 — struct: a struct value given to an i32
- 079 — struct: a struct value with = and :, passed to a fn, assigned again
- 080 — struct: a struct value with no ':' or '='
- 081 — struct: struct values with operator clean: reassign cleans the old one, a param is cleaned
- 082 — struct: struct values that own malloc memory, nested and returned, no leak
- 083 — output: output and errput print every scalar type in one call
- 084 — $ strings: \{ and \} are literal braces
- 085 — operator $: a struct formats itself inside {}
- 086 — method: a pub fn is static: no self, called with ::
- 087 — method: two structs declare the same pub fn, and statics compose
- 088 — operator: operator + on two structs
- 089 — operator: two overloads of + with different right-hand types
- 090 — operator: operator == returning bool
- 091 — operator: indexing an array literal directly
- 092 — operator: operators and a method on the same struct
- 093 — ownership: operator = taking the other side by value
- 094 — operator: operator = copies on declaration and on reassignment
- 095 — operator: compound assignment operators
- 096 — operator: every operator on one struct, and = from an i32 overload
- 097 — operator: every overloadable operator on one struct
- 098 — operator: compound bitwise assignment overloads
- 099 — operator: operator drop declares a destructor named Vec.drop
- 100 — operator: operator drop beside operator = does not warn
- 101 — operator: a destructor fires on break and on continue
- 102 — operator: drop on fall-through: an if block, each iteration, reverse order
- 103 — operator: a struct drops the structs it owns, at any depth, but not what it borrows
- 104 — variable: a global struct is initialised and dropped like a local
- 105 — variable: a global is dropped on an early return too
- 106 — operator: return unwinds every scope, and keeps the returned local
- 107 — operator: a temporary is destroyed at the end of its statement
- 108 — operator: copying a struct with drop needs operator =
- 109 — operator: passing a struct with drop by value
- 110 — struct: a plain fn drop() is a normal method, only operator drop runs by itself
- 111 — operator: drop runs at the end of blocks, on continue, and not on a returned local
- 112 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win
- 113 — ownership: nested arrays, an Array attribute, reassignment, drop(x), returning an attribute copies
- 114 — method: calling a non-pub method with ::
- 115 — method: :: on a type that does not exist
- 116 — operator: assigning a void result
- 117 — operator: a binary operator with mismatched scalar types
- 118 — operator: bitwise operator overloads, and one returning a scalar
- 119 — operator: bitwise and shift overloads taking a ref parameter
- 120 — struct: a pub variable is static and shared by every value
- 121 — struct: instance method called via :: instead of .
- 122 — operator: adding two structs without an operator + overload
- 123 — crazy: builder: a method returns a ref to self, chained
- 124 — struct: a value if picks a struct literal from the place type
- 125 — struct: a nested value if picks a struct literal from the place type
- 126 — struct: a struct declared inside a loop body
- 127 — ownership: a method called before its definition still copies a by-value String
- 128 — heap: calloc gives one zeroed struct, a ref points at it
- 129 — heap: a function fills a heap struct and returns a ref to it
- 130 — ref: a field read chained directly on a ref-returning call
- 131 — struct: an Array of structs with name and floor
- 132 — heap: operator clean frees the nodes a tree owns
- 133 — ref: ref return create a node on the heap
- 134 — struct: read and write through a & attribute, call a method on it
- 135 — unnamed struct: a fn returns {name String, age i32} and {name, age} unpacks it
- 136 — unnamed struct: unpack writes names that already exist
- 137 — unnamed struct: a local and a parameter use {x i32, y i32}
- 138 — struct: unpack a named struct with {name, age}
- 139 — unnamed struct error: unpack asks for a field the type does not have
- 140 — struct: a pub variable is set before top-level code reads it
- 141 — struct: two structs and a plain variable can share a pub name
- 142 — clean: operator clean may return Status, and a failed Status does not stop the program
- 143 — unnamed struct: two date overloads pick the form whose fields match
- 144 — unnamed struct: date takes text or {y, m, d}
- 145 — unnamed struct: method overloads pick llama path or ollama host
- 146 — unnamed struct: field types pick i32 or String
- 147 — type alias: Table = Orm::Table is the short name
- 148 — type alias: two Table types stay on Orm::Table and csv::Table

---

## 001 — global scope: no main: the file is the program

```ura
// expect: 40   (23 at 4 * 10, 4 at 0, 99 missing: 0)
struct Finder:
    data i32[]
    size i32

    fn index_of(v i32) i32:
        i i32 = 0
        while True:
            if i == self.size: break
            if self.data[i] == v: return i
            i += 1
        return -1

f Finder
f.data = [4, 8, 15, 16, 23, 42]
f.size = 6
return f.index_of(23) * 10 + f.index_of(4) + (f.index_of(99) + 1) * 100
```

---

## 002 — struct: declare: attributes start at zero

```ura
// expect: 0
struct User:
    a i32
    b i32

fn main() i32:
    u User
    return u.a + u.b
```

---

## 003 — struct: write an attribute, read it back

```ura
// expect: 7
struct User:
    a i32
    b i32

fn main() i32:
    u User
    u.b = 7
    return u.b
```

---

## 004 — struct: attributes don't overlap

```ura
// expect: 34
struct User:
    a i32
    b i32

fn main() i32:
    u User
    u.a = 3
    u.b = 4
    return u.a * 10 + u.b
```

---

## 005 — struct: compound assignment on an attribute

```ura
// expect: 21   ((5 + 2) * 3)
struct User:
    a i32

fn main() i32:
    u User
    u.a = 5
    u.a += 2
    u.a *= 3
    return u.a
```

---

## 006 — struct: two variables of one struct are separate

```ura
// expect: 12
struct User:
    a i32

fn main() i32:
    u User
    v User
    u.a = 1
    v.a = 2
    return u.a * 10 + v.a
```

---

## 007 — struct: attributes of different types

```ura
// expect: 4
struct Item:
    id i32
    used bool
    tag char

fn main() i32:
    it Item
    it.id = 4
    it.used = True
    it.tag = 'x'
    if it.used and it.tag == 'x':
        return it.id
    return 0
```

---

## 008 — struct: nested struct: r.b.x

```ura
// expect: 6   (5 - 1 + 2)
struct Point:
    x i32
    y i32

struct Rect:
    a Point
    b Point

fn main() i32:
    r Rect
    r.a.x = 1
    r.b.x = 5
    r.b.y = 2
    return r.b.x - r.a.x + r.b.y
```

---

## 009 — struct: attributes in a loop

```ura
// expect: 10   (1 + 2 + 3 + 4)
struct Counter:
    n i32
    total i32

fn main() i32:
    c Counter
    while c.n < 4:
        c.n += 1
        c.total += c.n
    return c.total
```

---

## 010 — struct: array attribute

```ura
// expect: 12
struct Row:
    cells i32[]

fn main() i32:
    r Row
    r.cells = [1, 2, 3]
    r.cells[0] = 9
    return r.cells[0] + r.cells[2]
```

---

## 011 — struct: print attributes

```ura
// stdout: ura 42
// expect: 0
proto printf(fmt i8[], ...) i32

struct User:
    id i32
    name i8[]

fn main() i32:
    u User
    u.id = 42
    u.name = "ura"
    printf("%s %d\n", u.name, u.id)
    return 0
```

---

## 012 — struct: a function returns a struct

```ura
// expect: 5
struct User:
    a i32

fn make(a i32) User:
    u User
    u.a = a
    return u

fn main() i32:
    u User = make(5)
    return u.a
```

---

## 013 — struct: a ref variable to a struct

```ura
// expect: 8
struct User:
    a i32

fn main() i32:
    u User
    p &User = &u
    p.a = 8
    return u.a
```

---

## 014 — struct: write through a ref parameter

```ura
// expect: 3
struct User:
    a i32

fn set(p &User):
    p.a = 3

fn main() i32:
    u User
    set(&u)
    return u.a
```

---

## 015 — struct: read through a ref parameter

```ura
// expect: 7
struct User:
    a i32
    b i32

fn total(p &User) i32:
    return p.a + p.b

fn main() i32:
    u User
    u.a = 2
    u.b = 5
    return total(&u)
```

---

## 016 — method: a method reads self

```ura
// expect: 4
struct User:
    a i32

    fn get() i32:
        return self.a

fn main() i32:
    u User
    u.a = 4
    return u.get()
```

---

## 017 — method: a method writes self

```ura
// expect: 9
struct User:
    a i32

    fn set(n i32):
        self.a = n

fn main() i32:
    u User
    u.set(9)
    return u.a
```

---

## 018 — method: a method reads and writes self

```ura
// expect: 7
struct User:
    a i32

    fn bump() i32:
        self.a += 1
        return self.a

fn main() i32:
    u User
    u.a = 5
    u.bump()
    return u.bump()
```

---

## 019 — method: a method with arguments

```ura
// expect: 8
struct User:
    a i32

    fn add(n i32) i32:
        return self.a + n

fn main() i32:
    u User
    u.a = 5
    return u.add(3)
```

---

## 020 — method: a method calls another method

```ura
// expect: 12
struct User:
    a i32

    fn get() i32:
        return self.a

    fn twice() i32:
        return self.get() * 2

fn main() i32:
    u User
    u.a = 6
    return u.twice()
```

---

## 021 — method: a method returns a bool

```ura
// expect: 1
struct User:
    age i32

    fn adult() bool:
        return self.age >= 18

fn main() i32:
    u User
    u.age = 20
    if u.adult():
        return 1
    return 0
```

---

## 022 — method: a method in a loop

```ura
// stdout: 3
// expect: 3
proto printf(fmt i8[], ...) i32

struct Counter:
    n i32

    fn tick():
        self.n += 1

fn main() i32:
    c Counter
    i i32 = 0
    while i < 3:
        c.tick()
        i += 1
    printf("%d\n", c.n)
    return c.n
```

---

## 023 — method: two structs, one method name

```ura
// expect: 21   (1 + 2 * 10)
struct A:
    v i32

    fn get() i32:
        return self.v

struct B:
    v i32

    fn get() i32:
        return self.v * 10

fn main() i32:
    a A
    b B
    a.v = 1
    b.v = 2
    return a.get() + b.get()
```

---

## 024 — method: a method on a nested attribute

```ura
// expect: 7
struct Point:
    x i32

    fn get() i32:
        return self.x

struct Rect:
    a Point
    b Point

fn main() i32:
    r Rect
    r.b.x = 7
    return r.b.get()
```

---

## 025 — method: overloaded method

```ura
// expect: 6   (1 + 5)
struct User:
    a i32

    fn set(n i32):
        self.a = n

    fn set():
        self.a = 1

fn main() i32:
    u User
    u.set()
    first i32 = u.a
    u.set(5)
    return first + u.a
```

---

## 026 — method: a method on a ref receiver

```ura
// expect: 4
struct User:
    a i32

    fn get() i32:
        return self.a

fn via(p &User) i32:
    return p.get()

fn main() i32:
    u User
    u.a = 4
    return via(&u)
```

---

## 027 — method: a method through a ref changes the caller

```ura
// expect: 11
struct User:
    a i32

    fn set(n i32):
        self.a = n

fn reset(p &User):
    p.set(11)

fn main() i32:
    u User
    u.a = 3
    reset(&u)
    return u.a
```

---

## 028 — crazy: a method called three times through a ref

```ura
// expect: 21
struct Pair:
    a i32
    b i32

    fn swap():
        t i32 = self.a
        self.a = self.b
        self.b = t

fn thrice(p &Pair):
    p.swap()
    p.swap()
    p.swap()

fn main() i32:
    x Pair
    x.a = 1
    x.b = 2
    thrice(&x)
    return x.a * 10 + x.b
```

---

## 029 — crazy: methods of a nested struct, called through self

```ura
// expect: 30   (area 4 * 5, plus a.x 10)
struct Point:
    x i32
    y i32

    fn move(dx i32, dy i32):
        self.x += dx
        self.y += dy

struct Rect:
    a Point
    b Point

    fn shift(d i32):
        self.a.move(d, d)
        self.b.move(d, d)

    fn area() i32:
        return (self.b.x - self.a.x) * (self.b.y - self.a.y)

fn main() i32:
    r Rect
    r.b.move(4, 5)
    r.shift(10)
    return r.area() + r.a.x
```

---

## 030 — crazy: bubble sort: a struct with an array, methods calling methods

```ura
// stdout: 1 3 4 5 9
// expect: 19
proto printf(fmt i8[], ...) i32

struct List:
    items i32[]
    size i32

    fn swap(i i32, j i32):
        t i32 = self.items[i]
        self.items[i] = self.items[j]
        self.items[j] = t

    fn sort():
        i i32 = 0
        while i < self.size:
            j i32 = 0
            while j < self.size - 1 - i:
                if self.items[j] > self.items[j + 1]:
                    self.swap(j, j + 1)
                j += 1
            i += 1

    fn show():
        i i32 = 0
        while i < self.size:
            if i > 0: printf(" ")
            printf("%d", self.items[i])
            i += 1
        printf("\n")

fn main() i32:
    l List
    l.items = [5, 3, 9, 1, 4]
    l.size = 5
    l.sort()
    l.show()
    return l.items[0] * 10 + l.items[4]
```

---

## 031 — crazy: bank account: methods, a ref parameter, an array of bills

```ura
// stdout: balance 10, ops 4, failed 1
// expect: 10
proto printf(fmt i8[], ...) i32

struct Account:
    balance i32
    ops i32

    fn deposit(n i32):
        self.balance += n
        self.ops += 1

    fn withdraw(n i32) bool:
        if n > self.balance:
            return False
        self.balance -= n
        self.ops += 1
        return True

fn pay_all(acc &Account, bills i32[], count i32) i32:
    failed i32 = 0
    i i32 = 0
    while i < count:
        if acc.withdraw(bills[i]) == False:
            failed += 1
        i += 1
    return failed

fn main() i32:
    a Account
    a.deposit(100)
    bills i32[] = [30, 50, 40, 10]
    failed i32 = pay_all(&a, bills, 4)
    printf("balance %d, ops %d, failed %d\n", a.balance, a.ops, failed)
    return a.balance
```

---

## 032 — crazy: an array of structs is a copy

```ura
// expect: 10   (1 + 7 + 2: q itself stays 2)
struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    q Point
    p.x = 1
    q.x = 2
    ps Point[] = [p, q]
    ps[1].x = 7
    return ps[0].x + ps[1].x + q.x
```

---

## 033 — crazy: vectors: struct parameters, struct returns, chained calls

```ura
// expect: 27   (c = (7, 10), c . a = 7 + 20)
struct Vec:
    x i32
    y i32

    fn add(o Vec) Vec:
        r Vec
        r.x = self.x + o.x
        r.y = self.y + o.y
        return r

    fn dot(o Vec) i32:
        return self.x * o.x + self.y * o.y

fn make(x i32, y i32) Vec:
    v Vec
    v.x = x
    v.y = y
    return v

fn main() i32:
    a Vec = make(1, 2)
    b Vec = make(3, 4)
    c Vec = a.add(b).add(b)
    return c.dot(a)
```

---

## 034 — crazy: a recursive method that counts its calls

```ura
// expect: 125   (5! = 120, plus 5 calls)
struct Math:
    calls i32

    fn fact(n i32) i32:
        self.calls += 1
        if n <= 1: return 1
        return n * self.fact(n - 1)

fn main() i32:
    m Math
    r i32 = m.fact(5)
    return r + m.calls
```

---

## 035 — crazy: a method takes a ref to its own struct type

```ura
// expect: 100   (a = 10, b = 0)
struct Counter:
    n i32

    fn absorb(other &Counter):
        self.n += other.n
        other.n = 0

fn main() i32:
    a Counter
    b Counter
    a.n = 4
    b.n = 6
    a.absorb(&b)
    a.absorb(&b)
    return a.n * 10 + b.n
```

---

## 036 — crazy: stack: push squares, pop until empty

```ura
// expect: 173   (pops 25 16 9 4 1, last digits folded: ((((5*2+6)*2+9)*2+4)*2+1)
struct Stack:
    items i32[]
    top i32

    fn push(v i32):
        self.items[self.top] = v
        self.top += 1

    fn pop() i32:
        self.top -= 1
        return self.items[self.top]

    fn empty() bool:
        return self.top == 0

fn main() i32:
    s Stack
    s.items = [0, 0, 0, 0, 0, 0, 0, 0]
    i i32 = 1
    while i <= 5:
        s.push(i * i)
        i += 1
    total i32 = 0
    while not s.empty():
        total = total * 2 + s.pop() % 10
    return total
```

---

## 037 — crazy: ring-buffer queue: full, wrap around, drain

```ura
// expect: 242   (first 1 * 100, sum 2 + 3 + 9 = 14 * 10, 2 cleaned)
struct Queue:
    items i32[]
    head i32
    tail i32
    size i32
    cap i32

    fn put(v i32) bool:
        if self.size == self.cap: return False
        self.items[self.tail] = v
        self.tail = (self.tail + 1) % self.cap
        self.size += 1
        return True

    fn take() i32:
        v i32 = self.items[self.head]
        self.head = (self.head + 1) % self.cap
        self.size -= 1
        return v

fn main() i32:
    q Queue
    q.items = [0, 0, 0]
    q.cap = 3
    cleaned i32 = 0
    i i32 = 1
    while i <= 5:
        if !q.put(i): cleaned += 1
        i += 1
    first i32 = q.take()
    q.put(9)
    sum i32 = 0
    while q.size > 0:
        sum += q.take()
    return first * 100 + sum * 10 + cleaned
```

---

## 038 — crazy: assigning a struct copies it

```ura
// expect: 63   (1 + 20 + 10 + 2 + 10 + 20)
struct Point:
    x i32
    y i32

fn main() i32:
    a Point
    a.x = 1
    a.y = 2
    b Point = a
    b.x = 10
    c Point
    c = b
    c.y = 20
    return a.x + a.y * 10 + b.x + b.y + c.x + c.y
```

---

## 039 — crazy: a struct parameter is a copy

```ura
// expect: 61
struct Point:
    x i32

fn bump(p Point) i32:
    p.x += 5
    return p.x

fn main() i32:
    a Point
    a.x = 1
    r i32 = bump(a)
    return r * 10 + a.x
```

---

## 040 — crazy: a method on an array element

```ura
// expect: 45   (4 * 10 + 5)
struct Counter:
    n i32

    fn add(k i32):
        self.n += k

fn main() i32:
    a Counter
    b Counter
    cs Counter[] = [a, b]
    i i32 = 0
    while i < 2:
        cs[i].add(i + 3)
        cs[i].add(1)
        i += 1
    return cs[0].n * 10 + cs[1].n
```

---

## 041 — crazy: a struct holding an array of structs

```ura
// expect: 12   (9 - (-3))
struct Point:
    x i32
    y i32

struct Shape:
    points Point[]
    count i32

    fn width() i32:
        lo i32 = self.points[0].x
        hi i32 = lo
        i i32 = 1
        while i < self.count:
            x i32 = self.points[i].x
            if x < lo: lo = x
            if x > hi: hi = x
            i += 1
        return hi - lo

fn main() i32:
    a Point
    b Point
    c Point
    a.x = 4
    b.x = -3
    c.x = 9
    s Shape
    s.points = [a, b, c]
    s.count = 3
    return s.width()
```

---

## 042 — crazy: a function returns a ref into a struct, the caller binds it

```ura
// expect: 103   (r binds to x.b: 3 + 100)
struct Pair:
    a i32
    b i32

fn bigger(p &Pair) &i32:
    if p.a > p.b: return &p.a
    return &p.b

fn main() i32:
    x Pair
    x.a = 3
    x.b = 7
    r &i32 = bigger(&x)
    r = 100
    return x.a + x.b
```

---

## 043 — crazy: fibonacci as a pair: recursion returning a struct, .a on a call

```ura
// expect: 55
struct Pair:
    a i32
    b i32

fn fib(n i32) Pair:
    r Pair
    if n == 0:
        r.a = 0
        r.b = 1
        return r
    p Pair = fib(n - 1)
    r.a = p.b
    r.b = p.a + p.b
    return r

fn main() i32:
    return fib(10).a
```

---

## 044 — crazy: method calls nested as arguments

```ura
// expect: 160   (a 15 * 10, b 10)
struct Acc:
    v i32

    fn get() i32:
        return self.v

    fn add(k i32) i32:
        self.v += k
        return self.v

fn main() i32:
    a Acc
    b Acc
    b.v = 5
    a.add(b.add(a.add(b.get())))
    return a.v * 10 + b.v
```

---

## 045 — crazy: sort structs in an array by an attribute

```ura
// stdout: abc
// expect: 123
proto printf(fmt i8[], ...) i32

struct Item:
    key i32
    tag char

fn main() i32:
    a Item
    b Item
    c Item
    a.key = 3
    a.tag = 'c'
    b.key = 1
    b.tag = 'a'
    c.key = 2
    c.tag = 'b'
    items Item[] = [a, b, c]
    i i32 = 0
    while i < 3:
        j i32 = i + 1
        while j < 3:
            if items[j].key < items[i].key:
                t Item = items[i]
                items[i] = items[j]
                items[j] = t
            j += 1
        i += 1
    printf("%c%c%c\n", items[0].tag, items[1].tag, items[2].tag)
    return items[0].key * 100 + items[1].key * 10 + items[2].key
```

---

## 046 — crazy: ping pong: two structs that name each other, before either is declared

```ura
// expect: 33
struct Ping:
    hits i32

    fn hit(o &Pong, n i32):
        self.hits += 1
        if n > 0: o.hit(&self, n - 1)

struct Pong:
    hits i32

    fn hit(o &Ping, n i32):
        self.hits += 1
        if n > 0: o.hit(&self, n - 1)

fn main() i32:
    a Ping
    b Pong
    a.hit(&b, 5)
    return a.hits * 10 + b.hits
```

---

## 047 — crazy: while True with break and return inside a method

```ura
// expect: 40   (23 at 4 * 10, 4 at 0, 99 missing: 0)
struct Finder:
    data i32[]
    size i32

    fn index_of(v i32) i32:
        i i32 = 0
        while True:
            if i == self.size: break
            if self.data[i] == v: return i
            i += 1
        return -1

fn main() i32:
    f Finder
    f.data = [4, 8, 15, 16, 23, 42]
    f.size = 6
    return f.index_of(23) * 10 + f.index_of(4) + (f.index_of(99) + 1) * 100
```

---

## 048 — crazy: script: a global stack evaluates postfix 3 4 + 2 *

```ura
// expect: 14
struct Stack:
    items i32[]
    top i32

stack Stack
stack.items = [0, 0, 0, 0, 0, 0, 0, 0]

fn push(v i32):
    stack.items[stack.top] = v
    stack.top += 1

fn pop() i32:
    stack.top -= 1
    return stack.items[stack.top]

push(3)
push(4)
push(pop() + pop())
push(2)
push(pop() * pop())
return pop()
```

---

## 049 — crazy: structs used before declared, a struct local to a function

```ura
// expect: 203   (area 5 * 4 = 20 * 10, plus 3)
origin Point
origin.x = 2

fn area(r &Rect) i32:
    return (r.b.x - r.a.x) * (r.b.y - r.a.y)

fn make() i32:
    struct Local:
        v i32
    l Local
    l.v = 3
    return l.v

struct Rect:
    a Point
    b Point

struct Point:
    x i32
    y i32

r Rect
r.a = origin
r.b.x = 7
r.b.y = 4
return area(&r) * 10 + make()
```

---

## 050 — crazy: 2x2 matrix product with methods and ref parameters

```ura
// expect: 134   (19 + 22 + 43 + 50)
struct Mat:
    v i32[]

    fn at(r i32, c i32) i32:
        return self.v[r * 2 + c]

    fn mul(o &Mat, out &Mat):
        r i32 = 0
        while r < 2:
            c i32 = 0
            while c < 2:
                s i32 = 0
                k i32 = 0
                while k < 2:
                    s += self.at(r, k) * o.at(k, c)
                    k += 1
                out.v[r * 2 + c] = s
                c += 1
            r += 1

a Mat
b Mat
c Mat
a.v = [1, 2, 3, 4]
b.v = [5, 6, 7, 8]
c.v = [0, 0, 0, 0]
a.mul(&b, &c)
return c.v[0] + c.v[1] + c.v[2] + c.v[3]
```

---

## 051 — name error: unknown attribute

```ura
// error: User has no attribute 'age'
// help: User has: name, id
struct User:
    name i8[]
    id i32

fn main() i32:
    u User
    return u.age
```

---

## 052 — name error: unknown method

```ura
// error: User has no method 'run'
// help: User has: get
struct User:
    a i32

    fn get() i32:
        return self.a

fn main() i32:
    u User
    return u.run()
```

---

## 053 — name error: self outside a method

```ura
// error: 'self' only exists inside a method
fn get() i32:
    return self.a

fn main() i32:
    return 0
```

---

## 054 — structs: missing colon

```ura
struct User
    a i32

fn main() i32:
    return 0
```

---

## 055 — structs: unknown attribute

```ura
struct User:
    a i32

fn main() i32:
    u User
    return u.zz
```

---

## 056 — structs: unknown method

```ura
struct User:
    a i32

fn main() i32:
    u User
    return u.zz()
```

---

## 057 — structs: bare attribute inside a method

```ura
struct User:
    value i32

    fn get() i32:
        return value

fn main() i32:
    return 0
```

---

## 058 — structs: bare method call inside a method

```ura
struct User:
    value i32

    fn get() i32:
        return self.value

    fn twice() i32:
        return get() * 2

fn main() i32:
    return 0
```

---

## 059 — structs: self outside a method

```ura
fn main() i32:
    return self.a
```

---

## 060 — expressions: add a struct and a number

```ura
struct User:
    a i32

fn main() i32:
    u User
    return u + 1
```

---

## 061 — expressions: compare structs

```ura
struct User:
    a i32

fn main() i32:
    u User
    v User
    if u == v:
        return 1
    return 0
```

---

## 062 — types: struct into another struct

```ura
struct User:
    a i32

struct Addr:
    b i32

fn main() i32:
    v Addr
    u User = v
    return 0
```

---

## 063 — struct: init a struct

```ura
struct User:
   a i32
   b i32

fn main() i32:
   c i32
   u User
```

---

## 064 — struct: modify struct attribute

```ura
struct User:
   a i32
   b i32

fn main() i32:
   c i32
   u User
   u.b = 10
```

---

## 065 — struct: method reads and writes self

```ura
struct User:
   a i32

   fn method() i32:
      self.a = 10
      return self.a

fn main() i32:
   return 0
```

---

## 066 — struct: overloaded method

```ura
struct User:
   a i32

   fn set(n i32):
      self.a = n

   fn set():
      self.a = 1

fn main() i32:
   u User
   u.set()
   return u.a
```

---

## 067 — method: calling a method the struct does not have

```ura
// error: Struct Room has no method 'nope'; check the spelling or declare it in the struct

struct Room:
    floor i32

fn main() i32:
    r Room
    r.nope()
    return 0
```

---

## 068 — method: calling a method on a non-struct

```ura
// error: Cannot call '.nope()' on i32; only a struct has methods

fn main() i32:
    x i32 = 3
    x.nope()
    return 0
```

---

## 069 — struct: a struct declared in a block is not visible outside it

```ura
// error: Unknown type 'Inner'

fn main() i32:
    n i32 = 1
    if n == 1:
        struct Inner:
            x i32

    i Inner
    return 0
```

---

## 070 — struct: accessing an undefined field

```ura
// error: Struct Point has no field 'z'; check the spelling or declare it in the struct

struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    p.x = 1
    p.z = 5
    return 0
```

---

## 071 — struct: calling undefined method on struct

```ura
// error: Struct Point has no method 'normalize'; check the spelling or declare it in the struct

struct Point:
    x i32
    y i32

fn main() i32:
    p Point
    p.x = 1
    p.normalize()
    return 0
```

---

## 072 — struct: a struct as a parameter and as a return value

```ura
// expect: 21   (3 + 4 + 14)
struct Point:
    x i32
    y i32

fn sum(p Point) i32:
    return p.x + p.y

fn scale(p Point, k i32) Point:
    p.x *= k
    p.y *= k
    return p

fn main() i32:
    a Point
    a.x = 3
    a.y = 4
    b Point = scale(a, 2)
    return sum(a) + sum(b)
```

---

## 073 — struct: assigning a struct copies it

```ura
// expect: 15   (a stays 1 + 2, b is 5 + 7)
struct Point:
    x i32
    y i32

fn main() i32:
    a Point
    a.x = 1
    a.y = 2
    b Point
    b = a
    b.x = 5
    b.y += 5
    return a.x + a.y + b.x + b.y
```

---

## 074 — struct: a struct declared inside a function

```ura
// expect: 9
fn main() i32:
    struct Pair:
        a i32
        b i32
    p Pair
    p.a = 4
    p.b = 5
    return p.a + p.b
```

---

## 075 — struct: a nested struct as a parameter and a copy

```ura
// expect: 10   (width 4 + height 6)
struct Point:
    x i32
    y i32

struct Rect:
    min Point
    max Point

fn size(r Rect) i32:
    return (r.max.x - r.min.x) + (r.max.y - r.min.y)

fn main() i32:
    r Rect
    r.min.x = 1
    r.min.y = 2
    r.max.x = 5
    r.max.y = 8
    c Rect = r
    return size(c)
```

---

## 076 — struct: a struct value {x: 10, y: 11}: missing attributes are zero, nested, returned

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

## 077 — struct: a struct value with an unknown attribute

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

## 078 — struct: a struct value given to an i32

```ura
// error: expected 'i32', found a struct value
use "@/core"
fn main() i32:
    n i32 = {x: 1}
    return n
```

---

## 079 — struct: a struct value with = and :, passed to a fn, assigned again

```ura
struct Point:
    x i32
    y i32

struct Rect:
    min Point
    max Point

fn origin() Point:
    return {x: 0, y: 0}

fn sum(p Point) i32:
    return p.x + p.y

fn main() i32:
    p Point = {x: 10, y: 11}
    q Point = {x = 3}
    r Rect = {
        min = {x = 1, y: 2},
        max: {x: 5, y: 7},
    }
    o Point = origin()
    s i32 = sum({x: 100, y: 200})
    q = {y: 4}
    return p.x + p.y + q.x + q.y + r.min.x + r.min.y + r.max.x + r.max.y + o.x + s - 300
```

---

## 080 — struct: a struct value with no ':' or '='

```ura
struct P:
    x i32

fn main() i32:
    p P = {x 1}
    return p.x
```

---

## 081 — struct: struct values with operator clean: reassign cleans the old one, a param is cleaned

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator clean (value &Tag):
    printf("clean %d\n", value.id)

fn show(t Tag):
    printf("show %d\n", t.id)

fn new(n i32) Tag:
    return {id: n}

fn main() i32:
    a Tag = {id: 1}
    a = {id: 2}
    show({id: 3})
    b Tag = new(4)
    printf("end\n")
    return 0
```

---

## 082 — struct: struct values that own malloc memory, nested and returned, no leak

```ura
proto malloc(size u64) i8[]
proto free(p i8[])
proto printf(fmt i8[], ...) i32

struct Buf:
    data i8[]
    size i32

operator clean (value &Buf):
    free(value.data)

struct Pair:
    left Buf
    right Buf

fn make(n i32) Buf:
    return {data: malloc(n as u64), size: n}

fn main() i32:
    a Buf = {data: malloc(8), size: 8}
    a = {data: malloc(16), size: 16}
    p Pair = {
        left: {data: malloc(4), size: 4},
        right = make(2),
    }
    total i32 = a.size + p.left.size + p.right.size
    printf("%d\n", total)
    return 0
```

---

## 083 — output: output and errput print every scalar type in one call

```ura
// stdout: hp: 100 speed: 1.500000 alive: True grade: S 100%
// stderr: bad value: 7
// expect: 0
use "@/core"
fn main() i32:
    hp i32 = 100
    speed f32 = 1.5
    alive bool = True
    grade char = 'S'
    io::out($"hp: {hp} speed: {speed} alive: {alive} grade: {grade} 100%\n")
    io::err($"bad value: {7}\n")
    return 0
```

---

## 084 — $ strings: \{ and \} are literal braces

```ura
// stdout: set { x: 5 }
// stdout: {}
// expect: 0
use "@/core"
fn main() i32:
    x i32 = 5
    io::out($"set \{ x: {x} \}\n")
    io::out("\{\}\n")
    return 0
```

---

## 085 — operator $: a struct formats itself inside {}

```ura
// stdout: p = (1, 2)
// stdout: line = (1, 2) -> (3, 4)
// stdout: 0 (0, 0)
// stdout: 1 (1, 1)
// expect: 0
use "@/core"
struct Point:
    x i32
    y i32

operator $(left &Point) String:
    return $"({left.x}, {left.y})"

struct Line:
    a Point
    b Point

operator $(left &Line) String:
    return $"{left.a} -> {left.b}"

fn main() i32:
    p Point
    p.x = 1
    p.y = 2
    io::out($"p = {p}\n")
    l Line
    l.a = p
    l.b.x = 3
    l.b.y = 4
    io::out($"line = {l}\n")
    i i32 = 0
    while i < 2:
        q Point
        q.x = i
        q.y = i
        io::out($"{i} {q}\n")
        i += 1
    return 0
```

---

## 086 — method: a pub fn is static: no self, called with ::

```ura
// stdout: floor = 7
// expect: 0
use "@/core"

struct Room:
    floor i32

    pub fn new(f i32) Room:
        r Room
        r.floor = f
        return r

fn main() i32:
    r Room = Room::new(7)
    io::out($"floor = {r.floor}\n")
    return 0
```

---

## 087 — method: two structs declare the same pub fn, and statics compose

```ura
// stdout: room 3 tower 9
// stdout: zero 0
// stdout: level 40
// stdout: method 5
// stdout: mixed 3
// expect: 0
use "@/core"

struct Room:
    floor i32

    pub fn new(f i32) Room:
        r Room
        r.floor = f
        return r

    pub fn zero() Room:
        return Room::new(0)

    pub fn level(f i32) i32:
        return f * 10

    fn depth() i32:
        return self.floor

struct Tower:
    height i32

    pub fn new(h i32) Tower:
        t Tower
        t.height = h
        return t

fn main() i32:
    a Room  = Room::new(3)
    b Tower = Tower::new(9)
    io::out($"room {a.floor} tower {b.height}\n")
    io::out($"zero {Room::zero().floor}\n")
    io::out($"level {Room::level(4)}\n")
    io::out($"method {Room::new(5).depth()}\n")
    n i32 = Room::new(2).depth() + Tower::new(1).height
    io::out($"mixed {n}\n")
    return 0
```

---

## 088 — operator: operator + on two structs

```ura
// stdout: 11 22
// expect: 0
use "@/core"

struct Vec:
    x i32
    y i32

    pub fn new(a i32, b i32) Vec:
        v Vec
        v.x = a
        v.y = b
        return v

operator +(left &Vec, other Vec) Vec:
    return Vec::new(left.x + other.x, left.y + other.y)

fn main() i32:
    a Vec = Vec::new(1, 2)
    b Vec = Vec::new(10, 20)
    c Vec = a + b
    io::out($"{c.x} {c.y}\n")
    return 0
```

---

## 089 — operator: two overloads of + with different right-hand types

```ura
// stdout: 11 6
// expect: 0
use "@/core"

struct Vec:
    x i32

    pub fn new(a i32) Vec:
        v Vec
        v.x = a
        return v

operator +(left &Vec, other Vec) Vec:
    return Vec::new(left.x + other.x)

operator +(left &Vec, n i32) Vec:
    return Vec::new(left.x + n)

fn main() i32:
    a Vec = Vec::new(1)
    b Vec = Vec::new(10)
    io::out($"{(a + b).x} {(a + 5).x}\n")
    return 0
```

---

## 090 — operator: operator == returning bool

```ura
// stdout: True False
// expect: 0
use "@/core"

struct Vec:
    x i32

    pub fn new(a i32) Vec:
        v Vec
        v.x = a
        return v

operator ==(left &Vec, other Vec) bool:
    return left.x == other.x

fn main() i32:
    a Vec = Vec::new(3)
    b Vec = Vec::new(3)
    c Vec = Vec::new(9)
    io::out($"{a == b} {a == c}\n")
    return 0
```

---

## 091 — operator: indexing an array literal directly

```ura
// stdout: 20
// expect: 0
use "@/core"

fn main() i32:
    io::out($"{[10, 20, 30][1]}\n")
    return 0
```

---

## 092 — operator: operators and a method on the same struct

```ura
// stdout: (11, 22)
// stdout: a == a  True
// stdout: a == b  False
// stdout: (11, 22)
// expect: 0
use "@/core"

struct Vec:
    x i32
    y i32

    pub fn new(a i32, b i32) Vec:
        v Vec
        v.x = a
        v.y = b
        return v

    fn show():
        io::out($"({self.x}, {self.y})\n")

operator +(left &Vec, other Vec) Vec:
    return Vec::new(left.x + other.x, left.y + other.y)

operator ==(left &Vec, other Vec) bool:
    return left.x == other.x and left.y == other.y

fn main() i32:
    a Vec = Vec::new(1, 2)
    b Vec = Vec::new(10, 20)

    c Vec = a + b
    c.show()

    // the same variable on both sides
    io::out($"a == a  {a == a}\n")
    io::out($"a == b  {a == b}\n")

    // an operator result used directly as a receiver
    (a + b).show()
    return 0
```

---

## 093 — ownership: operator = taking the other side by value

```ura
use "@/core"
struct Vec:
    x i32


operator =(left &Vec, other Vec):
    left.x = other.x

fn main() i32:
    return 0
```

---

## 094 — operator: operator = copies on declaration and on reassignment

```ura
// stdout: decl   5 99
// stdout: assign 5 99
// expect: 0
use "@/core"

struct Vec:
    x i32
    tag i32

operator =(left &Vec, other &Vec) void:
    left.x   = other.x
    left.tag = 99

fn main() i32:
    a Vec
    a.x = 5

    // declaration: copies through operator =, tag becomes 99
    b Vec = a
    io::out($"decl   {b.x} {b.tag}\n")

    // reassignment: calls operator =, tag becomes 99
    c Vec
    c = a
    io::out($"assign {c.x} {c.tag}\n")
    return 0
```

---

## 095 — operator: compound assignment operators

```ura
// stdout: after += 14
// stdout: after -= 11
// expect: 0
use "@/core"

struct Vec:
    x i32

operator +=(left &Vec, other Vec) void:
    left.x = left.x + other.x

operator -=(left &Vec, n i32) void:
    left.x = left.x - n

fn main() i32:
    a Vec
    a.x = 10
    b Vec
    b.x = 4

    a += b
    io::out($"after += {a.x}\n")

    a -= 3
    io::out($"after -= {a.x}\n")
    return 0
```

---

## 096 — operator: every operator on one struct, and = from an i32 overload

```ura
// stdout: (11, 22) tag 0
// stdout: (6, 7) tag 0
// stdout: a == a  True
// stdout: a == b  False
// stdout: (11, 22) tag 0
// stdout: (1, 2) tag 99
// stdout: (1, 2) tag 99
// stdout: (20, 30) tag 0
// stdout: (17, 27) tag 0
// expect: 0
use "@/core"

struct Vec:
    x i32
    y i32
    tag i32

    pub fn new(a i32, b i32) Vec:
        v Vec
        v.x = a
        v.y = b
        return v

    fn show():
        io::out($"({self.x}, {self.y}) tag {self.tag}\n")

operator +(left &Vec, other Vec) Vec:
    return Vec::new(left.x + other.x, left.y + other.y)

operator +(left &Vec, n i32) Vec:
    return Vec::new(left.x + n, left.y + n)

operator ==(left &Vec, other Vec) bool:
    return left.x == other.x and left.y == other.y

operator =(left &Vec, other &Vec) void:
    left.x   = other.x
    left.y   = other.y
    left.tag = 99

operator +=(left &Vec, other Vec) void:
    left.x = left.x + other.x
    left.y = left.y + other.y

operator -=(left &Vec, n i32) void:
    left.x = left.x - n
    left.y = left.y - n

fn main() i32:
    a Vec = Vec::new(1, 2)
    b Vec = Vec::new(10, 20)

    c Vec = a + b
    c.show()

    // the i32 overload's result as a declaration initialiser
    d Vec = a + 5
    d.show()

    io::out($"a == a  {a == a}\n")
    io::out($"a == b  {a == b}\n")

    (a + b).show()

    // a declaration copies through operator =, tag becomes 99
    e Vec = a
    e.show()

    // reassignment does call operator =, so tag becomes 99
    f Vec
    f = a
    f.show()

    g Vec = Vec::new(10, 10)
    g += b
    g.show()
    g -= 3
    g.show()
    return 0
```

---

## 097 — operator: every overloadable operator on one struct

```ura
// stdout: a + b   (11, 15)
// stdout: a - b   (7, 9)
// stdout: a * 3   (27, 36)
// stdout: a / 2   (4, 6)
// stdout: a mod 4 (1, 0)
// stdout: == False  != True
// stdout: <  False  >  True
// stdout: <= False  >= True
// stdout: c = a    (9, 12)
// stdout: c += b   (11, 15)
// stdout: c -= b   (9, 12)
// stdout: c *= 2   (18, 24)
// stdout: c /= 3   (6, 8)
// stdout: c %= 5   (1, 3)
// stdout: a is longer
// stdout: steps to pass a: 4
// expect: 0
use "@/core"

struct Vec2:
    x i32
    y i32

    pub fn new(a i32, b i32) Vec2:
        v Vec2
        v.x = a
        v.y = b
        return v

    fn taxicab() i32:
        return self.abs(self.x) + self.abs(self.y)

    fn abs(n i32) i32:
        if n < 0:
            return 0 - n
        return n

    fn show(label char[]):
        io::out($"{label}({self.x}, {self.y})\n")

operator +(left &Vec2, other Vec2) Vec2:
    return Vec2::new(left.x + other.x, left.y + other.y)

operator -(left &Vec2, other Vec2) Vec2:
    return Vec2::new(left.x - other.x, left.y - other.y)

operator *(left &Vec2, n i32) Vec2:
    return Vec2::new(left.x * n, left.y * n)

operator /(left &Vec2, n i32) Vec2:
    return Vec2::new(left.x / n, left.y / n)

operator %(left &Vec2, n i32) Vec2:
    return Vec2::new(left.x % n, left.y % n)

operator ==(left &Vec2, other Vec2) bool:
    return left.x == other.x and left.y == other.y

operator !=(left &Vec2, other Vec2) bool:
    return left.x != other.x or left.y != other.y

operator <(left &Vec2, other Vec2) bool:
    return left.taxicab() < other.taxicab()

operator >(left &Vec2, other Vec2) bool:
    return left.taxicab() > other.taxicab()

operator <=(left &Vec2, other Vec2) bool:
    return left.taxicab() <= other.taxicab()

operator >=(left &Vec2, other Vec2) bool:
    return left.taxicab() >= other.taxicab()

operator =(left &Vec2, other &Vec2) void:
    left.x = other.x
    left.y = other.y

operator +=(left &Vec2, other Vec2) void:
    left.x = left.x + other.x
    left.y = left.y + other.y

operator -=(left &Vec2, other Vec2) void:
    left.x = left.x - other.x
    left.y = left.y - other.y

operator *=(left &Vec2, n i32) void:
    left.x = left.x * n
    left.y = left.y * n

operator /=(left &Vec2, n i32) void:
    left.x = left.x / n
    left.y = left.y / n

operator %=(left &Vec2, n i32) void:
    left.x = left.x % n
    left.y = left.y % n

fn main() i32:
    a Vec2 = Vec2::new(9, 12)
    b Vec2 = Vec2::new(2, 3)

    (a + b).show("a + b   ")
    (a - b).show("a - b   ")
    (a * 3).show("a * 3   ")
    (a / 2).show("a / 2   ")
    (a % 4).show("a mod 4 ")

    io::out($"== {a == b}  != {a != b}\n")
    io::out($"<  {a < b}  >  {a > b}\n")
    io::out($"<= {a <= b}  >= {a >= b}\n")

    c Vec2 = Vec2::new(0, 0)
    c = a
    c.show("c = a    ")
    c += b
    c.show("c += b   ")
    c -= b
    c.show("c -= b   ")
    c *= 2
    c.show("c *= 2   ")
    c /= 3
    c.show("c /= 3   ")
    c %= 5
    c.show("c %= 5   ")

    // an overloaded comparison driving a branch and a loop
    if a > b:
        io::out("a is longer\n")
    n i32 = 0
    d Vec2 = Vec2::new(1, 1)
    while d < a:
        d += b
        n += 1
    io::out($"steps to pass a: {n}\n")
    return 0
```

---

## 098 — operator: compound bitwise assignment overloads

```ura
// stdout: 8 11 14 56 28
// expect: 0
use "@/core"

struct Flags:
    bits i32

operator &=(left &Flags, n i32) void:
    left.bits = left.bits & n

operator |=(left &Flags, n i32) void:
    left.bits = left.bits | n

operator ^=(left &Flags, n i32) void:
    left.bits = left.bits ^ n

operator <<=(left &Flags, n i32) void:
    left.bits = left.bits << n

operator >>=(left &Flags, n i32) void:
    left.bits = left.bits >> n

fn main() i32:
    f Flags
    f.bits = 12
    f &= 10
    io::out($"{f.bits} ")
    f |= 3
    io::out($"{f.bits} ")
    f ^= 5
    io::out($"{f.bits} ")
    f <<= 2
    io::out($"{f.bits} ")
    f >>= 1
    io::out($"{f.bits}\n")
    return 0
```

---

## 099 — operator: operator drop declares a destructor named Vec.drop

```ura
// stdout: done
// stdout: dropping 7
// expect: 0
use "@/core"

struct Vec:
    x i32

operator clean(value &Vec):
    io::out($"dropping {value.x}\n")

fn main() i32:
    v Vec
    v.x = 7
    io::out("done\n")
    return 0
```

---

## 100 — operator: operator drop beside operator = does not warn

```ura
// stdout: done
// stdout: drop 5
// expect: 0
use "@/core"

struct Vec:
    x i32

operator =(left &Vec, other &Vec) void:
    left.x = other.x

operator clean(value &Vec):
    io::out($"drop {value.x}\n")

fn main() i32:
    a Vec
    a.x = 5
    io::out("done\n")
    return 0
```

---

## 101 — operator: a destructor fires on break and on continue

```ura
// stdout: drop 100
// stdout: drop 101
// stdout: after break
// stdout: drop 200
// stdout: drop 201
// stdout: after continue
// expect: 0
use "@/core"

struct Tag:
    id i32

    pub fn new(n i32) Tag:
        t Tag
        t.id = n
        return t

operator =(left &Tag, other &Tag) void:
    left.id = other.id

operator clean(value &Tag):
    io::out($"drop {value.id}\n")

fn main() i32:
    i i32 = 0
    while i < 3:
        b Tag = Tag::new(100 + i)
        if i == 1:
            break
        i = i + 1
    io::out("after break\n")

    k i32 = 0
    while k < 2:
        c Tag = Tag::new(200 + k)
        k = k + 1
        continue
    io::out("after continue\n")
    return 0
```

---

## 102 — operator: drop on fall-through: an if block, each iteration, reverse order

```ura
// stdout: inside
// stdout: drop 1
// stdout: after if
// stdout: drop 10
// stdout: drop 11
// stdout: drop 12
// stdout: after loop
// stdout: end of main
// stdout: drop 8
// stdout: drop 7
// expect: 0
use "@/core"

struct Tag:
    id i32

    pub fn new(n i32) Tag:
        t Tag
        t.id = n
        return t

operator =(left &Tag, other &Tag) void:
    left.id = other.id

operator clean(value &Tag):
    io::out($"drop {value.id}\n")

fn main() i32:
    if 1 < 2:
        x Tag = Tag::new(1)
        io::out("inside\n")
    io::out("after if\n")

    i i32 = 0
    while i < 3:
        y Tag = Tag::new(10 + i)
        i += 1
    io::out("after loop\n")

    p Tag = Tag::new(7)
    q Tag = Tag::new(8)
    io::out("end of main\n")
    return 0
```

---

## 103 — operator: a struct drops the structs it owns, at any depth, but not what it borrows

```ura
// stdout: built
// stdout: drop 1
// stdout: drop 3
// stdout: drop 9
// expect: 0
use "@/core"

struct Res:
    id i32

    pub fn new(n i32) Res:
        r Res
        r.id = n
        return r

operator =(left &Res, other &Res) void:
    left.id = other.id

operator clean(value &Res):
    if value.id != 0:
        io::out($"drop {value.id}\n")

struct L3:
    res Res
struct L2:
    inner L3

// Owner declares no destructor of its own — everything below still drops
struct Owner:
    mid  L2
    also Res
    borrowed &Res

    pub fn new() Owner:
        o Owner
        o.mid.inner.res = Res::new(3)
        o.also          = Res::new(1)
        return o

fn main() i32:
    lent Res = Res::new(9)
    o Owner = Owner::new()
    o.borrowed = &lent
    io::out("built\n")
    return 0
```

---

## 104 — variable: a global struct is initialised and dropped like a local

```ura
// stdout: start 10
// stdout: after 12
// stdout: DROP at 12
// expect: 0
use "@/core"

struct Counter:
    hits i32

    pub fn new(n i32) Counter:
        c Counter
        c.hits = n
        return c

    fn bump():
        self.hits += 1

operator =(left &Counter, other &Counter) void:
    left.hits = other.hits

operator clean(value &Counter):
    io::out($"DROP at {value.hits}\n")

tally Counter = Counter::new(10)

fn touch():
    tally.bump()

fn main() i32:
    io::out($"start {tally.hits}\n")
    touch()
    touch()
    io::out($"after {tally.hits}\n")
    return 0
```

---

## 105 — variable: a global is dropped on an early return too

```ura
// stdout: body
// stdout: early
// stdout: DROP 2
// stdout: DROP 1
// expect: 0
use "@/core"

struct Res:
    id i32

    pub fn new(n i32) Res:
        r Res
        r.id = n
        return r

operator =(left &Res, other &Res) void:
    left.id = other.id

operator clean(value &Res):
    io::out($"DROP {value.id}\n")

a Res = Res::new(1)
b Res = Res::new(2)

fn main() i32:
    io::out("body\n")
    if 1 < 2:
        io::out("early\n")
        return 0
    io::out("unreachable\n")
    return 0
```

---

## 106 — operator: return unwinds every scope, and keeps the returned local

```ura
// stdout: drop 10
// stdout: drop 1
// stdout: early 7
// stdout: g.id 99
// stdout: drop 99
// expect: 0
use "@/core"

struct Tag:
    id i32

    pub fn new(n i32) Tag:
        t Tag
        t.id = n
        return t

operator =(left &Tag, other &Tag) void:
    left.id = other.id

operator clean(value &Tag):
    io::out($"drop {value.id}\n")

fn early() i32:
    a Tag = Tag::new(1)
    if 1 < 2:
        b Tag = Tag::new(10)
        return 7
    return 0

fn giveback() Tag:
    t Tag = Tag::new(99)
    return t

fn main() i32:
    r i32 = early()
    io::out($"early {r}\n")
    g Tag = giveback()
    io::out($"g.id {g.id}\n")
    return 0
```

---

## 107 — operator: a temporary is destroyed at the end of its statement

```ura
// stdout: DROP 2
// stdout: show 3
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: 3
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: DROP 1
// stdout: show 4
// stdout: DROP 4
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: show 3
// stdout: DROP 3
// stdout: DROP 2
// stdout: show 3
// stdout: DROP 3
// stdout: --
// stdout: DROP 2
// stdout: DROP 3
// stdout: DROP 2
// stdout: DROP 1
// stdout: 3
// stdout: --
// stdout: 9
// stdout: DROP 9
// stdout: --
// stdout: 7
// stdout: end
// stdout: DROP 2
// stdout: DROP 1
// expect: 0
use "@/core"

struct Plain:
    x i32

    pub fn new(n i32) Plain:
        p Plain
        p.x = n
        return p

struct R:
    id i32

    pub fn new(n i32) R:
        r R
        r.id = n
        return r

    fn show():
        io::out($"show {self.id}\n")

operator =(left &R, other &R) void:
    left.id = other.id

operator +(left &R, other R) R:
    return R::new(left.id + other.id)

operator clean(value &R):
    io::out($"DROP {value.id}\n")

fn via_return(a R, b R) i32:
    return (a + b).id

fn main() i32:
    a R = R::new(1)
    b R = R::new(2)
    (a + b).show()
    io::out("--\n")
    io::out($"{(a + b).id}\n")
    io::out("--\n")
    // a chain makes two temporaries; both die, in reverse
    (a + b + a).show()
    io::out("--\n")
    i i32 = 0
    while i < 2:
        (a + b).show()
        i += 1
    io::out("--\n")
    // dropped before the ret, not after it
    io::out($"{via_return(a, b)}\n")
    io::out("--\n")
    io::out($"{R::new(9).id}\n")
    io::out("--\n")
    // a struct with no destructor is never recorded as a temporary
    io::out($"{Plain::new(7).x}\n")
    io::out("end\n")
    return 0
```

---

## 108 — operator: copying a struct with drop needs operator =

```ura
use "@/core"
struct Buffer:
    size i32

operator clean(value &Buffer):
    io::out("drop\n")

fn main() i32:
    a Buffer
    b Buffer = a
    return 0
```

---

## 109 — operator: passing a struct with drop by value

```ura
use "@/core"
struct Buffer:
    size i32

operator clean(value &Buffer):
    io::out("drop\n")

fn take(b Buffer) i32:
    return b.size

fn main() i32:
    a Buffer
    return take(a)
```

---

## 110 — struct: a plain fn drop() is a normal method, only operator drop runs by itself

```ura
use "@/core"
struct Plain:
    id i32

    fn clean():
        io::out($"plain drop {self.id}\n")

struct Owned:
    id i32

operator clean(value &Owned):
    io::out($"owned drop {value.id}\n")

fn main() i32:
    p Plain
    p.id = 1
    o Owned
    o.id = 2
    p.clean()
    return 0
```

---

## 111 — operator: drop runs at the end of blocks, on continue, and not on a returned local

```ura
use "@/core"
struct Noisy:
    id i32

operator clean(value &Noisy):
    io::out($"drop {value.id}\n")

fn make(id i32) Noisy:
    n Noisy
    n.id = id
    return n

fn main() i32:
    a Noisy = make(1)
    i i32 = 0
    while i < 3:
        b Noisy
        b.id = 10 + i
        i += 1
        if i == 2:
            continue
        io::out($"loop {i}\n")
    if a.id == 1:
        c Noisy
        c.id = 5
    x Array<i32>
    x.push(4)
    y Array<i32> = x
    y.push(5)
    io::out($"{x.size} {y.size} {y[1]}\n")
    return 0
```

---

## 112 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```ura
use "@/core"
struct Named:
    label i8[]

    fn name() i8[]:
        return self.label

struct Text from Array<char> and Named:
    words i32

    fn push_back(c char):
        if self.size == self.capacity:
            self.reserve(self.capacity * 2 + 4)
        self.data[self.size] = c
        self.size += 1
        if c == ' ':
            self.words += 1

    fn shout() Text:
        res Text
        i i32 = 0
        while i < self.size:
            c char = self[i]
            if c >= 'a' and c <= 'z':
                c = (c as i32 - 32) as char
            res.push(c)
            i += 1
        return res

struct Title from Text:
    fn first() char:
        return self[0]

fn main() i32:
    t Text
    t.label = "greeting"
    t.push('h', 'i', ' ', 'u')
    loud Text = t.shout()
    title Title
    title.push('z')
    io::out($"{t.size} {t.words} {loud[0]}{loud[1]}{loud[3]} {t.name()} {title.first()} {typeof(loud)}\n")
    return 0
```

---

## 113 — ownership: nested arrays, an Array attribute, reassignment, drop(x), returning an attribute copies

```ura
use "@/core"
struct Bag:
    items Array<i32>
    label i32

    fn first_items() Array<i32>:
        return self.items

fn make(n i32) Array<i32>:
    a Array<i32>
    i i32 = 0
    while i < n:
        a.push(i)
        i += 1
    return a

fn total(a Array<i32>) i32:
    sum i32 = 0
    i i32 = 0
    while i < a.size:
        sum += a[i]
        i += 1
    return sum

fn main() i32:
    grid Array<Array<i32>>
    row Array<i32> = make(3)
    grid.push(row, make(2))
    grid[0].push(9)
    copy Array<i32> = grid[0]
    copy.push(5)
    io::out($"{grid.size} {grid[0].size} {grid[1].size} {copy.size} {row.size}\n")
    bag Bag
    bag.items = make(4)
    bag.items = make(2)
    items Array<i32> = bag.first_items()
    items.push(7)
    io::out($"{bag.items.size} {items.size} {total(items)} {total(grid[0])}\n")
    popped Array<i32> = grid.back()
    grid.pop()
    clean(row)
    io::out($"{popped.size} {row.size} {grid.size}\n")
    return 0
```

---

## 114 — method: calling a non-pub method with ::

```ura
// error: 'Room::depth' needs a receiver
use "@/core"

struct Room:
    floor i32

    fn depth() i32:
        return self.floor

fn main() i32:
    io::out($"{Room::depth()}\n")
    return 0
```

---

## 115 — method: :: on a type that does not exist

```ura
// error: unknown module or type 'Nope'
use "@/core"

fn main() i32:
    io::out($"{Nope::new()}\n")
    return 0
```

---

## 116 — operator: assigning a void result

```ura
// error: expected 'Vec', found 'void'
use "@/core"

struct Vec:
    x i32

    fn show():
        io::out($"{self.x}\n")

fn main() i32:
    a Vec
    e Vec = a.show()
    return 0
```

---

## 117 — operator: a binary operator with mismatched scalar types

```ura
// error: can't apply '+' to 'i32' and 'i8[]'
use "@/core"

fn main() i32:
    n i32 = 1
    s char[] = "hi"
    io::out($"{n + s}\n")
    return 0
```

---

## 118 — operator: bitwise operator overloads, and one returning a scalar

```ura
// stdout: and 8  or 14  xor 6
// stdout: shl 48  shr 3
// stdout: dot 23
// expect: 0
use "@/core"

struct Flags:
    bits i32

    pub fn new(n i32) Flags:
        f Flags
        f.bits = n
        return f

operator &(left &Flags, other Flags) Flags:
    return Flags::new(left.bits & other.bits)

operator |(left &Flags, other Flags) Flags:
    return Flags::new(left.bits | other.bits)

operator ^(left &Flags, other Flags) Flags:
    return Flags::new(left.bits ^ other.bits)

operator <<(left &Flags, n i32) Flags:
    return Flags::new(left.bits << n)

operator >>(left &Flags, n i32) Flags:
    return Flags::new(left.bits >> n)

struct Vec2:
    x i32
    y i32

    pub fn new(a i32, b i32) Vec2:
        v Vec2
        v.x = a
        v.y = b
        return v

    // an overload may return something other than the struct

operator *(left &Vec2, other Vec2) i32:
    return left.x * other.x + left.y * other.y

fn main() i32:
    a Flags = Flags::new(12)
    b Flags = Flags::new(10)
    io::out($"and {(a & b).bits}  or {(a | b).bits}")
    io::out($"  xor {(a ^ b).bits}\n")
    io::out($"shl {(a << 2).bits}  shr {(a >> 2).bits}\n")

    p Vec2 = Vec2::new(2, 3)
    q Vec2 = Vec2::new(4, 5)
    io::out($"dot {p * q}\n")
    return 0
```

---

## 119 — operator: bitwise and shift overloads taking a ref parameter

```ura
// stdout: a & b:  8
// stdout: a | b:  14
// stdout: a ^ b:  6
// stdout: a << 2: 48
// stdout: a >> 1: 6
// expect: 0
use "@/core"

struct Flags:
    bits i32

operator = (left &Flags, n i32) void:
    left.bits = n

operator = (left &Flags, f &Flags) void:
    left.bits = f.bits

operator & (left &Flags, f &Flags) Flags:
    res Flags
    res.bits = left.bits & f.bits
    return res

operator | (left &Flags, f &Flags) Flags:
    res Flags
    res.bits = left.bits | f.bits
    return res

operator ^ (left &Flags, f &Flags) Flags:
    res Flags
    res.bits = left.bits ^ f.bits
    return res

operator << (left &Flags, n i32) Flags:
    res Flags
    res.bits = left.bits << n
    return res

operator >> (left &Flags, n i32) Flags:
    res Flags
    res.bits = left.bits >> n
    return res

fn main() i32:
    a Flags
    a = 12

    b Flags
    b = 10

    band Flags = a & b
    io::out($"a & b:  {band.bits}\n")

    bor Flags = a | b
    io::out($"a | b:  {bor.bits}\n")

    bxor Flags = a ^ b
    io::out($"a ^ b:  {bxor.bits}\n")

    lsh Flags = a << 2
    io::out($"a << 2: {lsh.bits}\n")

    rsh Flags = a >> 1
    io::out($"a >> 1: {rsh.bits}\n")
    return 0
```

---

## 120 — struct: a pub variable is static and shared by every value

```ura
// stdout: 6
// expect: 0
use "@/core"

struct Counter:
    n i32

    pub total i32 = 1

fn main() i32:
    a Counter
    b Counter
    a.n = 2
    b.n = 3
    Counter::total = Counter::total + a.n + b.n
    io::out($"{Counter::total}\n")
    return 0
```

---

## 121 — struct: instance method called via :: instead of .

```ura
// error: 'Counter::bump' needs a receiver
use "@/core"

struct Counter:
    n i32

    fn bump():
        self.n += 1

fn main() i32:
    c Counter
    c.n = 0
    Counter::bump()
    return 0
```

---

## 122 — operator: adding two structs without an operator + overload

```ura
// error: 'Vec' has no operator '+' that takes 'Vec'
use "@/core"

struct Vec:
    x i32
    y i32

fn main() i32:
    a Vec
    b Vec
    c Vec = a + b
    io::out($"{c.x}\n")
    return 0
```

---

## 123 — crazy: builder: a method returns a ref to self, chained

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

## 124 — struct: a value if picks a struct literal from the place type

```ura
// stdout: 3 4
// expect: 0
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point = if True: {x: 3, y: 4} else: {x: 5, y: 6}
    io::out($"{p.x} {p.y}\n")
    return 0
```

---

## 125 — struct: a nested value if picks a struct literal from the place type

```ura
// stdout: 3 4 2
// expect: 0
use "@/core"

struct Point:
    x i32
    y i32

fn main() i32:
    p Point = if True: if False: {x: 1, y: 2} else: {x: 3, y: 4} else: {x: 5, y: 6}
    n i32 = if True: if False: 1 else: 2 else: 3
    io::out($"{p.x} {p.y} {n}\n")
    return 0
```

---

## 126 — struct: a struct declared inside a loop body

```ura
// stdout: ok
// expect: 0
use "@/core"

fn main() i32:
    for i in Range::new(0, 2):
        struct Tick:
            n i32

        t Tick
    io::out("ok\n")
    return 0
```

---

## 127 — ownership: a method called before its definition still copies a by-value String

```ura
// stdout: hi one
// stdout: hi two
// stdout: kept one
// expect: 0
use "@/core"
struct Greeter:
    count i32

    fn run(name String):
        self.greet(name)
        two String = "two"
        self.greet(two)
        io::out($"kept {name}\n")

    fn greet(name String):
        io::out($"hi {name}\n")

fn main() i32:
    g Greeter
    one String = "one"
    g.run(one)
    return 0
```

---

## 128 — heap: calloc gives one zeroed struct, a ref points at it

```ura
// stdout: 0 0
// stdout: 7
// expect: 0
use "@/core"
struct P:
    a i32
    b i32
fn main() i32:
    ps P[] = cstd::calloc(1 as u64, sizeof(P) as u64) as P[]
    p &P = &ps[0]
    io::out($"{p.a} {p.b}\n")
    p.a = 7
    io::out($"{p.a}\n")
    cstd::free(ps as i8[])
    return 0
```

---

## 129 — heap: a function fills a heap struct and returns a ref to it

```ura
// stdout: 9
// expect: 0
use "@/core"
struct P:
    v i32
fn make(x i32, ps P[]) &P:
    ps[0].v = x
    return &ps[0]
fn main() i32:
    ps P[] = cstd::calloc(1 as u64, sizeof(P) as u64) as P[]
    q &P = make(9, ps)
    io::out($"{q.v}\n")
    cstd::free(ps as i8[])
    return 0
```

---

## 130 — ref: a field read chained directly on a ref-returning call

```ura
// stdout: 42
// expect: 0
use "@/core"
struct Node:
    value i32
fn make(v i32, heap Node[]) &Node:
    heap[0].value = v
    return &heap[0]
fn main() i32:
    h Node[] = cstd::calloc(1 as u64, sizeof(Node) as u64) as Node[]
    io::out($"{make(42, h).value}\n")
    cstd::free(h as i8[])
    return 0
```

---

## 131 — struct: an Array of structs with name and floor

```ura
// stdout: attic@9 2
// expect: 0
use "@/core"
struct Room:
    name i8[]
    floor i32
fn main() i32:
    h Array<Room>
    h.push({name: "attic", floor: 9}, {name: "", floor: 2})
    io::out($"{h[0].name}@{h[0].floor} {h[1].floor}\n")
    return 0
```

---

## 132 — heap: operator clean frees the nodes a tree owns

```ura
// stdout: 1 2 3
// stdout: freed
// expect: 0
use "@/core"
struct Node:
    value i32
    left i32
    right i32
struct Tree:
    nodes Node[]
    pub fn new() Tree:
        t Tree
        t.nodes = cstd::calloc(3 as u64, sizeof(Node) as u64) as Node[]
        return t
operator clean(value &Tree):
    cstd::free(value.nodes as i8[])
    io::out("freed\n")
fn main() i32:
    tree Tree = Tree::new()
    tree.nodes[0].value = 1
    tree.nodes[1].value = 2
    tree.nodes[2].value = 3
    tree.nodes[0].left = 1
    tree.nodes[0].right = 2
    io::out($"{tree.nodes[0].value} {tree.nodes[1].value} {tree.nodes[2].value}\n")
    return 0
```

---

## 133 — ref: ref return create a node on the heap

```ura
// stdout: 42
// expect: 0
use "@/core"
struct Node:
    value i32
fn make(v i32, heap Node[]) &Node:
    heap[0].value = v
    return &heap[0]
fn main() i32:
    h Node[] = cstd::calloc(1 as u64, sizeof(Node) as u64) as Node[]
    a &Node = make(42, h)
    io::out($"{a.value}\n")
    cstd::free(h as i8[])
    return 0
```

---

## 134 — struct: read and write through a & attribute, call a method on it

```ura
// stdout: 3 4
// stdout: 9
// stdout: worth 5
// stdout: worth 7
// expect: 0
use "@/core"

struct Point:
    x i32
    y i32

struct Box:
    at &Point

struct Item:
    worth i32
    next &Item

    fn show():
        io::out($"worth {self.worth}\n")

fn main() i32:
    p Point
    p.x = 3
    p.y = 4
    b Box
    b.at = &p
    io::out($"{b.at.x} {b.at.y}\n")
    b.at.x = 9
    io::out($"{p.x}\n")

    head Item
    mid Item
    head.worth = 5
    mid.worth = 7
    head.next = &mid
    head.show()
    head.next.show()
    return 0
```

---

## 135 — unnamed struct: a fn returns {name String, age i32} and {name, age} unpacks it

```ura
// stdout: abc 123
// expect: 0
use "@/core"

fn foo() {name String, age i32}:
    return {name: "abc", age: 123}

fn main() i32:
    {name, age} = foo()
    io::out($"{name} {age}\n")
    return 0
```

---

## 136 — unnamed struct: unpack writes names that already exist

```ura
// stdout: abc 123
// expect: 0
use "@/core"

fn foo() {name String, age i32}:
    return {name: "abc", age: 123}

fn main() i32:
    name String = "old"
    age i32 = 0
    {name, age} = foo()
    io::out($"{name} {age}\n")
    return 0
```

---

## 137 — unnamed struct: a local and a parameter use {x i32, y i32}

```ura
// stdout: 3 4 7
// expect: 0
use "@/core"

fn take(p {x i32, y i32}) i32:
    return p.x + p.y

fn main() i32:
    p {x i32, y i32} = {x: 3, y: 4}
    io::out($"{p.x} {p.y} {take(p)}\n")
    return 0
```

---

## 138 — struct: unpack a named struct with {name, age}

```ura
// stdout: xyz 9
// expect: 0
use "@/core"

struct Person:
    name String
    age i32

fn named() Person:
    return {name: "xyz", age: 9}

fn main() i32:
    {name, age} = named()
    io::out($"{name} {age}\n")
    return 0
```

---

## 139 — unnamed struct error: unpack asks for a field the type does not have

```ura
// error: '{name String, age i32}' has no attribute 'nope'
use "@/core"
fn foo() {name String, age i32}:
    return {name: "abc", age: 123}
{name, nope} = foo()
```

---

## 140 — struct: a pub variable is set before top-level code reads it

```ura
// stdout: 384
// expect: 0
use "@/core"

struct Perm:
    n i32

    pub bits i32 = 384

io::out($"{Perm::bits}\n")
```

---

## 141 — struct: two structs and a plain variable can share a pub name

```ura
// stdout: 7 1 2
// expect: 0
use "@/core"

struct Left:
    n i32

    pub mode i32 = 1

    fn get() i32:
        return mode

struct Right:
    n i32

    pub mode i32 = 2

mode i32 = 7
left Left
io::out($"{mode} {left.get()} {Right::mode}\n")
```

---

## 142 — clean: operator clean may return Status, and a failed Status does not stop the program

```ura
// stdout: open
// stdout: closed
// stdout: failed
// expect: 0
use "@/core"

struct Note:
    live bool

operator clean (note &Note) Status:
    if not note.live:
        io::out("failed\n")
        return Status::fail("already shut\n")
    note.live = False
    io::out("closed\n")
    return Status::ok()

fn shut(live bool):
    note Note = {live: live}

fn main() i32:
    io::out("open\n")
    shut(True)
    shut(False)
    return 0
```

---

## 143 — unnamed struct: two date overloads pick the form whose fields match

```ura
// stdout: 2026-1-23
// stdout: 2026-1-23
// expect: 0
use "@/core"

fn date(d {y i32, m i32, d i32}) String:
    return $"2026-{d.m}-{d.d}"

fn date(d {year i32, month i32, day i32}) String:
    return $"2026-{d.month}-{d.day}"

fn main() i32:
    io::out(date({y: 26, m: 1, d: 23}).chars())
    io::out("\n")
    io::out(date({year: 26, month: 1, day: 23}).chars())
    io::out("\n")
    return 0
```

---

## 144 — unnamed struct: date takes text or {y, m, d}

```ura
// stdout: 23/1/26
// stdout: 26-1-23
// expect: 0
use "@/core"

fn date(text String) String:
    return text

fn date(d {y i32, m i32, d i32}) String:
    return $"{d.y}-{d.m}-{d.d}"

fn main() i32:
    io::out(date("23/1/26").chars())
    io::out("\n")
    io::out(date({y: 26, m: 1, d: 23}).chars())
    io::out("\n")
    return 0
```

---

## 145 — unnamed struct: method overloads pick llama path or ollama host

```ura
// stdout: model.gguf
// stdout: 127.0.0.1 11434 q:latest
// expect: 0
use "@/core"

struct Ai:
    n i32

    fn open(opts {path String}):
        io::out(opts.path.chars())
        io::out("\n")

    fn open(opts {host String, port i32, model String}):
        io::out(opts.host.chars())
        io::out(" ")
        io::out($"{opts.port}")
        io::out(" ")
        io::out(opts.model.chars())
        io::out("\n")

fn main() i32:
    mind Ai = {n: 1}
    mind.open({path: "model.gguf"})
    mind.open({host: "127.0.0.1", port: 11434, model: "q:latest"})
    return 0
```

---

## 146 — unnamed struct: field types pick i32 or String

```ura
// stdout: int
// stdout: ada
// expect: 0
use "@/core"

fn date(d {y i32}) String:
    return "int"

fn date(d {y String}) String:
    return d.y

fn main() i32:
    io::out(date({y: 26}).chars())
    io::out("\n")
    io::out(date({y: "ada"}).chars())
    io::out("\n")
    return 0
```

---

## 147 — type alias: Table = Orm::Table is the short name

```ura
// stdout: 3
// expect: 0
use "@/core"

mod Orm:
    struct Table:
        n i32

type Table = Orm::Table

fn main() i32:
    t Table
    t.n = 3
    io::out($"{t.n}\n")
    return 0
```

---

## 148 — type alias: two Table types stay on Orm::Table and csv::Table

```ura
// stdout: 4
// stdout: 5
// expect: 0
use "@/core"

mod Orm:
    struct Table:
        n i32

mod csv:
    struct Table:
        m i32

type Table = Orm::Table
type Sheet = csv::Table

fn main() i32:
    t Orm::Table
    t.n = 4
    io::out($"{t.n}\n")
    u csv::Table
    u.m = 5
    io::out($"{u.m}\n")
    return 0
```

