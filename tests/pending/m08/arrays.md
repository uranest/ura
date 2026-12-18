# m08

## index

- 034 — operator: a heap-owning struct: create, deep-copy operator = and drop
- 035 — operator: a growable string struct: nullable buffer, grow, join and drop
- 036 — operator: a struct owning heap buffers: deep-copy operator = and drop
- 040 — ref: a ref-returning call passed straight into a ref parameter

---

## 034 — operator: a heap-owning struct: create, deep-copy operator = and drop

```ura
// stdout: b1: hello
// stdout: b2: world
// expect: 0
use "@/core"

struct Buffer:
    value char[]

    pub fn create() Buffer:
        b Buffer
        b.value = new<char>(64)
        return b

operator clean(value &Buffer):
    free<char>(value.value)

operator = (left &Buffer, s char[]) void:
    cstd::strcpy(left.value, s)

operator = (left &Buffer, b &Buffer) void:
    free<char>(left.value)
    left.value = new<char>(64)
    cstd::strcpy(left.value, b.value)

fn main() i32:
    b1 Buffer = Buffer::create()
    b1 = "hello"

    b2 Buffer = Buffer::create()
    b2 = b1

    cstd::strcpy(b2.value, "world")

    io::out($"b1: {b1.value}\n")
    io::out($"b2: {b2.value}\n")
    return 0
```

---

## 035 — operator: a growable string struct: nullable buffer, grow, join and drop

```ura
// stdout: s0:    1x2345 (6)
// stdout: s1:    6x789 (5)
// stdout: s0+s1: 1x23456x789 (11)
// expect: 0
use "@/core"

struct String2:
    value char[]
    count i32
    size  i32

    pub fn create() String2:
        s String2
        s.size  = 10
        s.value = new<char>(10)
        return s

    fn grow(want i32):
        if self.size >= want: return
        if self.size == 0: self.size = 10
        while self.size < want:
            self.size *= 2
        bigger char[] = new<char>(self.size)
        if self.count > 0: cstd::strcpy(bigger, self.value)
        free<char>(self.value)
        self.value = bigger

    fn assign(str char[]):
        len i32 = cstd::strlen(str) as i32
        self.grow(len + 1)
        cstd::bzero(self.value, self.size as i64)
        cstd::strcpy(self.value, str)
        self.count = len

    fn join(str char[]):
        len i32 = cstd::strlen(str) as i32
        self.grow(self.count + len + 1)
        cstd::strcat(self.value, str)
        self.count += len

operator clean(value &String2):
    free<char>(value.value)

operator = (left &String2, str char[]) void:
    left.assign(str)

operator = (left &String2, v &String2) void:
    left.assign(v.value)

fn add(v &String2, w &String2) String2:
    res String2 = String2::create()
    res = v
    res.join(w.value)
    return res

fn main() i32:
    s0 String2 = String2::create()
    s0 = "1x2345"

    s1 String2 = String2::create()
    s1 = "6x789"

    s2 String2 = String2::create()
    s2 = add(&s0, &s1)

    io::out($"s0:    {s0.value} ({s0.count})\n")
    io::out($"s1:    {s1.value} ({s1.count})\n")
    io::out($"s0+s1: {s2.value} ({s2.count})\n")
    return 0
```

---

## 036 — operator: a struct owning heap buffers: deep-copy operator = and drop

```ura
// stdout: The Bold Aldric enters!
// stdout: The Grim Borin enters!
// stdout: The Grim Borin enters!
// stdout: The Quick Cass enters!
// expect: 0
use "@/core"

struct Hero:
    name  char[]
    title char[]

    pub fn create() Hero:
        h Hero
        h.name  = new<char>(32)
        h.title = new<char>(32)
        return h

    fn setup(name char[], title char[]):
        cstd::strcpy(self.name,  name)
        cstd::strcpy(self.title, title)

    fn announce():
        io::out($"{self.title} {self.name} enters!\n")

operator = (left &Hero, other &Hero) void:
    free<char>(left.name)
    free<char>(left.title)
    left.name  = new<char>(32)
    left.title = new<char>(32)
    cstd::strcpy(left.name,  other.name)
    cstd::strcpy(left.title, other.title)

operator clean(value &Hero):
    free<char>(value.name)
    free<char>(value.title)

fn main() i32:
    hero Hero = Hero::create()
    hero.setup("Aldric", "The Bold")
    hero.announce()

    other Hero = Hero::create()
    other.setup("Borin", "The Grim")
    hero = other
    hero.announce()

    // the copy owns its own buffers, so mutating the source leaves it alone
    other.setup("Cass", "The Quick")
    hero.announce()
    other.announce()
    return 0
```

---

## 040 — ref: a ref-returning call passed straight into a ref parameter

```ura
// stdout: 5
// expect: 0
use "@/core"
struct Node:
    v i32
    next &Node

struct Lst:
    head &Node

fn make(v i32, h Node[]) &Node:
    h[0].v = v
    return &h[0]

fn sethead(lst &Lst, node &Node):
    lst.head = &node

fn main() i32:
    h Node[] = new<Node>(1)
    lst Lst
    sethead(&lst, make(5, h))
    io::out($"{lst.head.v}\n")
    return 0
```

---

