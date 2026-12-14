# m07

## index

- 040 — for: over a struct that has operator in
- 041 — for: over the result of a call
- 042 — for: break and continue
- 043 — for: nested loops
- 044 — for: the loop variable takes the type of the operator's x
- 045 — for: a non-iterable value is an error
- 046 — for: a name is needed after for
- 047 — for: in is needed after the name
- 048 — for: a struct without operator in is an error
- 049 — for: operator in needs i and x as refs

---

## 040 — for: over a struct that has operator in

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    r Range = create(0, 5)
    for a in r:
        printf("%d ", a)
    printf("\n")
    return 0
```

---

## 041 — for: over the result of a call

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for a in create(3, 6):
        printf("%d ", a)
    printf("\n")
    return 0
```

---

## 042 — for: break and continue

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for a in create(0, 10):
        if a == 2:
            continue
        if a == 5:
            break
        printf("%d ", a)
    printf("\n")
    return 0
```

---

## 043 — for: nested loops

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for i in create(0, 2):
        for j in create(0, 3):
            printf("%d%d ", i, j)
    printf("\n")
    return 0
```

---

## 044 — for: the loop variable takes the type of the operator's x

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i64) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    big i64 = 0
    for a in create(0, 4):
        big = big + a * 1000000000
    printf("%ld\n", big)
    return 0
```

---

## 045 — for: a non-iterable value is an error

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    n i32 = 5
    for a in n:
        printf("%d ", a)
    return 0
```

---

## 046 — for: a name is needed after for

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for in create(0, 3):
        printf("x")
    return 0
```

---

## 047 — for: in is needed after the name

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x &i32) bool:
    if value.start + i >= value.end:
        return False
    x = value.start + i
    i = i + 1
    return True

fn main() i32:
    for a create(0, 3):
        printf("x")
    return 0
```

---

## 048 — for: a struct without operator in is an error

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

fn main() i32:
    r Range = create(0, 3)
    for a in r:
        printf("x")
    return 0
```

---

## 049 — for: operator in needs i and x as refs

```ura
proto printf(fmt i8[], ...) i32

struct Range:
    start i32
    end i32

fn create(start i32, end i32) Range:
    r Range
    r.start = start
    r.end = end
    return r

operator in (value &Range, i &i32, x i32) bool:
    return False

fn main() i32:
    r Range = create(0, 3)
    for a in r:
        printf("x")
    return 0
```

