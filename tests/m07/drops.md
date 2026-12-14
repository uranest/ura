# m07

## index

- 051 — drop: locals are dropped at the end of the block, in reverse
- 052 — drop: return unwinds every scope and keeps the returned local
- 053 — drop: continue and break drop the loop body locals
- 054 — drop: a call result that is not stored is dropped at once
- 055 — drop: temporaries of operators die at the end of the statement
- 056 — drop: attributes are dropped after the struct, in reverse
- 057 — drop: a struct without operator drop calls nothing
- 058 — drop: locals of a match branch
- 059 — drop: locals of a for body, and the iterated temporary after the loop
- 060 — drop: operator drop takes one &Struct

---

## 051 — drop: locals are dropped at the end of the block, in reverse

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    a Tag = create(1)
    b Tag = create(2)
    printf("body\n")
    return 0
```

---

## 052 — drop: return unwinds every scope and keeps the returned local

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn early() i32:
    a Tag = create(1)
    if 1 < 2:
        b Tag = create(10)
        return 7
    return 0

fn giveback() Tag:
    t Tag = create(99)
    return t

fn main() i32:
    r i32 = early()
    printf("early %d\n", r)
    g Tag = giveback()
    printf("g %d\n", g.id)
    return 0
```

---

## 053 — drop: continue and break drop the loop body locals

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    i i32 = 0
    while i < 3:
        h Tag = create(20 + i)
        i = i + 1
        if i == 2:
            continue
        if i == 3:
            break
        printf("loop %d\n", i)
    printf("end\n")
    return 0
```

---

## 054 — drop: a call result that is not stored is dropped at once

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    create(5)
    printf("after\n")
    return 0
```

---

## 055 — drop: temporaries of operators die at the end of the statement

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

operator + (left &Tag, right &Tag) Tag:
    return create(left.id + right.id)

fn main() i32:
    a Tag = create(1)
    b Tag = create(2)
    (a + b).show()
    printf("--\n")
    (a + b + a).show()
    printf("end\n")
    return 0
```

---

## 056 — drop: attributes are dropped after the struct, in reverse

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator drop (value &Tag):
    printf("drop tag %d\n", value.id)

struct Pair:
    first Tag
    second Tag
    n i32

operator drop (value &Pair):
    printf("drop pair %d\n", value.n)

fn main() i32:
    p Pair
    p.first.id = 1
    p.second.id = 2
    p.n = 7
    return 0
```

---

## 057 — drop: a struct without operator drop calls nothing

```ura
proto printf(fmt i8[], ...) i32

struct Plain:
    x i32

fn main() i32:
    p Plain
    p.x = 3
    printf("%d\n", p.x)
    return 0
```

---

## 058 — drop: locals of a match branch

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    n i32 = 2
    match n:
        case 2:
            a Tag = create(2)
            printf("case\n")
        default:
            b Tag = create(3)
    printf("end\n")
    return 0
```

---

## 059 — drop: locals of a for body, and the iterated temporary after the loop

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

    fn show():
        printf("show %d\n", self.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

operator in (value &Tag, i &i32, x &i32) bool:
    if i >= value.id:
        return False
    x = i
    i = i + 1
    return True

fn main() i32:
    for n in create(4):
        t Tag = create(n + 100)
        if n == 2:
            break
    printf("end\n")
    return 0
```

---

## 060 — drop: operator drop takes one &Struct

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator drop (value &Tag, other &Tag):
    printf("x\n")

fn main() i32:
    return 0
```

