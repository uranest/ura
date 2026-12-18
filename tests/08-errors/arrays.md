# 08-errors

## index

- 001 — lexer: an index with nothing in it
- 002 — struct: destructor must return void
- 003 — call: a & param needs &x
- 004 — array: array size is not an integer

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

## 002 — struct: destructor must return void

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

