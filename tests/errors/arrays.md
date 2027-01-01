# errors/arrays

## index

- 001 — lexer: an index with nothing in it
- 002 — struct: destructor must return nothing or Status
- 003 — call: a & param needs &x
- 004 — array: array size is not an integer
- 005 — array: indexed and plain items can't mix in one literal
- 006 — array: indexed literal index type has no operator []=
- 007 — array: indexed literal value type has no operator []=
- 008 — array: indexed literal on a raw array
- 009 — map: indexed literal key type has no operator []=
- 010 — set: indexed literal needs operator []=

---

## 001 — lexer: an index with nothing in it

```ura
// error: Unexpected token

fn main() i32:
    arr i32[] = new<i32>(3)
    x i32 = arr[]
    return 0
```

---

## 002 — struct: destructor must return nothing or Status

```ura
// error: Destructor 'clean' returns void; clean the return type

struct Box:
    value i32


operator clean(value &Box) i32:
    return 0

fn main() i32:
    b Box
    b.value = 1
    return 0
```

---

## 003 — call: a & param needs &x

```ura
fn foo(v &i32):
    v = 1

fn main() i32:
    a i32 = 0
    foo(a)
    return a
```

---

## 004 — array: array size is not an integer

```ura
// error: can't index 'i32'
use "@/core"
fn main() i32:
    a i32[] = i32[1.5]
    return 0
```

---

## 005 — array: indexed and plain items can't mix in one literal

```ura
// error: indexed and plain items can't mix in one literal
use "@/core"

fn main() i32:
    nums Array<i32> = [
        10,
        [1] = 20
    ]
    return 0
```

---

## 006 — array: indexed literal index type has no operator []=

```ura
// error: 'Array<i32>' has no operator '[]=' for this index and value
use "@/core"

fn main() i32:
    nums Array<i32> = [
        ["x"] = 1
    ]
    return 0
```

---

## 007 — array: indexed literal value type has no operator []=

```ura
// error: 'Array<i32>' has no operator '[]=' for this index and value
use "@/core"

fn main() i32:
    nums Array<i32> = [
        [0] = "no"
    ]
    return 0
```

---

## 008 — array: indexed literal on a raw array

```ura
// error: indexed items need a type with operator '[]='
fn main() i32:
    nums i32[] = [
        [0] = 1
    ]
    return 0
```

---

## 009 — map: indexed literal key type has no operator []=

```ura
// error: 'Map<String,i32>' has no operator '[]=' for this index and value
use "@/core"

fn main() i32:
    ports Map<String, i32> = [
        [1] = 80
    ]
    return 0
```

---

## 010 — set: indexed literal needs operator []=

```ura
// error: 'Set<i32>' has no operator '[]=' for this index and value
use "@/core"

fn main() i32:
    seen Set<i32> = [
        [0] = 1
    ]
    return 0
```

