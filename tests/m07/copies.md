# m07

## index

- 061 — copy: operator = builds a declared struct from another
- 062 — copy: operator = is used on reassignment
- 063 — copy: operator = from another type, on declaration and assignment
- 064 — copy: a call result is moved, not copied
- 065 — copy: a by-value argument is copied and dropped by the callee
- 066 — copy: a struct with drop and no operator = can't be copied
- 067 — copy: a struct with drop and no operator = can't be passed by value
- 068 — copy: returning an attribute copies it
- 069 — copy: a plain struct is copied bit by bit

---

## 061 — copy: operator = builds a declared struct from another

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    tag i32

operator = (left &Vec, right &Vec):
    left.x = right.x
    left.tag = 99

fn main() i32:
    a Vec
    a.x = 5
    b Vec = a
    printf("decl %d %d\n", b.x, b.tag)
    return 0
```

---

## 062 — copy: operator = is used on reassignment

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    tag i32

operator = (left &Vec, right &Vec):
    left.x = right.x
    left.tag = 99

fn main() i32:
    a Vec
    a.x = 5
    c Vec
    c = a
    printf("assign %d %d\n", c.x, c.tag)
    return 0
```

---

## 063 — copy: operator = from another type, on declaration and assignment

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32
    y i32

operator = (left &Vec, n i32):
    left.x = n
    left.y = n * 2

fn main() i32:
    v Vec = 4
    printf("%d %d\n", v.x, v.y)
    v = 7
    printf("%d %d\n", v.x, v.y)
    return 0
```

---

## 064 — copy: a call result is moved, not copied

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator = (left &Tag, right &Tag):
    left.id = right.id + 1000
    printf("copy %d\n", right.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn main() i32:
    b Tag = create(1)
    printf("b %d\n", b.id)
    return 0
```

---

## 065 — copy: a by-value argument is copied and dropped by the callee

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator = (left &Tag, right &Tag):
    left.id = right.id + 1000
    printf("copy %d\n", right.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

fn take(t Tag) i32:
    printf("take %d\n", t.id)
    return t.id

fn main() i32:
    a Tag = create(1)
    n i32 = take(a)
    printf("after %d\n", n)
    m i32 = take(create(2))
    printf("end %d\n", m)
    return 0
```

---

## 066 — copy: a struct with drop and no operator = can't be copied

```ura
proto printf(fmt i8[], ...) i32

struct Buffer:
    size i32

operator drop (value &Buffer):
    printf("drop\n")

fn main() i32:
    a Buffer
    b Buffer = a
    return 0
```

---

## 067 — copy: a struct with drop and no operator = can't be passed by value

```ura
proto printf(fmt i8[], ...) i32

struct Buffer:
    size i32

operator drop (value &Buffer):
    printf("drop\n")

fn take(b Buffer) i32:
    return b.size

fn main() i32:
    a Buffer
    return take(a)
```

---

## 068 — copy: returning an attribute copies it

```ura
proto printf(fmt i8[], ...) i32

struct Tag:
    id i32

operator = (left &Tag, right &Tag):
    left.id = right.id + 1000
    printf("copy %d\n", right.id)

operator drop (value &Tag):
    printf("drop %d\n", value.id)

fn create(n i32) Tag:
    t Tag
    t.id = n
    return t

struct Holder:
    inner Tag

fn inner(h &Holder) Tag:
    return h.inner

fn main() i32:
    h Holder
    h.inner.id = 5
    t Tag = inner(&h)
    printf("got %d\n", t.id)
    return 0
```

---

## 069 — copy: a plain struct is copied bit by bit

```ura
proto printf(fmt i8[], ...) i32

struct Vec:
    x i32

fn main() i32:
    a Vec
    a.x = 3
    b Vec = a
    b.x = 4
    printf("%d %d\n", a.x, b.x)
    return 0
```

