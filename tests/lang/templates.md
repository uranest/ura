# lang/templates

## index

- 001 — template: struct with a type parameter
- 002 — template: method that takes the type parameter
- 003 — template: two type parameters
- 004 — template: two instances of the same template
- 005 — template: a template inside itself
- 006 — template: proto inside a template keeps its symbol
- 007 — template: function called with type arguments
- 009 — templates: too many type arguments
- 010 — templates: used without type arguments
- 011 — templates: parameter is not a name
- 012 — templates: body holds something else
- 013 — templates: missing colon
- 014 — template: declared inside a function
- 015 — templates: used outside the scope it is declared in
- 016 — template: Maybe<T> is some(value) or none()
- 017 — template: Promise<T> is pending, ok(value) or fail(String)
- 018 — template: Vec of T filled with Array push
- 019 — heap: Raw alloc copy release returns Mem ok or err
- 020 — template: Raw of i8[] rows, sizeof through T
- 021 — template: method on a struct uses self

---

## 001 — template: struct with a type parameter

```ura
template<T>:
    struct Box:
        value T

fn main() i32:
    b Box<i32>
    b.value = 7
    return b.value
```

---

## 002 — template: method that takes the type parameter

```ura
template<T>:
    struct Box:
        value T
        fn set(v T):
            self.value = v

fn main() i32:
    b Box<i32>
    b.set(20)
    return b.value
```

---

## 003 — template: two type parameters

```ura
template<K, V>:
    struct Pair:
        key K
        value V

fn main() i32:
    p Pair<i8, i32>
    p.key = 'z'
    p.value = 5
    return p.value
```

---

## 004 — template: two instances of the same template

```ura
template<T>:
    struct Box:
        value T

fn main() i32:
    a Box<i32>
    b Box<i8>
    a.value = 3
    b.value = 'a'
    return a.value
```

---

## 005 — template: a template inside itself

```ura
template<T>:
    struct Box:
        value T

fn main() i32:
    n Box<Box<i32>>
    n.value.value = 9
    return n.value.value
```

---

## 006 — template: proto inside a template keeps its symbol

```ura
template<T>:
    proto malloc(size u64) T[]
    proto free(ptr T[])

    struct Vec:
        arr T[]
        fn init():
            self.arr = malloc(40)

    operator clean (self &Vec<T>):
        free(self.arr)

fn main() i32:
    v Vec<i32>
    v.init()
    return 0
```

---

## 007 — template: function called with type arguments

```ura
template<T>:
    fn twice(v T) T:
        return v + v

fn main() i32:
    a i32 = twice<i32>(5)
    b i8 = twice<i8>(3)
    c i32 = 0
    if b == 6:
        c = 1
    return a + c
```

---

## 009 — templates: too many type arguments

```ura
template<T>:
   struct Box:
      value T

fn main() i32:
   b Box<i32, i8>
   return 0
```

---

## 010 — templates: used without type arguments

```ura
template<T>:
   struct Box:
      value T

fn main() i32:
   b Box
   return 0
```

---

## 011 — templates: parameter is not a name

```ura
template<3>:
   struct Box:
      value i32

fn main() i32:
   return 0
```

---

## 012 — templates: body holds something else

```ura
template<T>:
   value T

fn main() i32:
   return 0
```

---

## 013 — templates: missing colon

```ura
template<T>
   struct Box:
      value T

fn main() i32:
   return 0
```

---

## 014 — template: declared inside a function

```ura
fn main() i32:
    template<T>:
        struct Box:
            value T
    b Box<i32>
    b.value = 4
    return b.value
```

---

## 015 — templates: used outside the scope it is declared in

```ura
use "@/core"
fn f() i32:
    template<T>:
        struct Box:
            value T
    return 0

fn main() i32:
    b Box<i32>
    return 0
```

---

## 016 — template: Maybe<T> is some(value) or none()

```ura
// expect: 33
use "@/core"

fn count_none(a Maybe<i32>[], n i32) i32:
    c i32 = 0
    i i32 = 0
    while i < n:
        match a[i]:
            case none(): c += 1
            case some(n):
        i += 1
    return c

fn main() i32:
    a Maybe<i32>[] = [Maybe<i32>::none(), Maybe<i32>::some(5), Maybe<i32>::none(), Maybe<i32>::none(), Maybe<i32>::some(7)]
    s Maybe<i8>[] = [Maybe<i8>::some('a'), Maybe<i8>::some('b'), Maybe<i8>::none()]
    r i32 = count_none(a, 5) * 10
    match s[2]:
        case none(): r += 1
        case some(c):
    match s[0]:
        case some(c): r += 2
        case none():
    return r
```

---

## 017 — template: Promise<T> is pending, ok(value) or fail(String)

```ura
// expect: 42
use "@/core"

fn main() i32:
    r i32 = 0
    pending Promise<i32> = Promise<i32>::pending()
    ready Promise<i32> = Promise<i32>::ok(40)
    down Promise<i32> = Promise<i32>::fail("down")
    match pending:
        case pending(): r += 1
        case ok(value):
        case fail(text):
    match ready:
        case ok(value): r += value
        case pending():
        case fail(text):
    match down:
        case fail(text): r += 1
        case pending():
        case ok(value):
    return r
```

---

## 018 — template: Vec of T filled with Array push

```ura
// expect: 7
use "@/core"
template<T>:
    struct Vec:
        arr Array<T>
        fn init():
            i i32 = 0
            while i < 10:
                v T
                self.arr.push(v)
                i += 1
fn main() i32:
    x Vec<i32>
    x.init()
    x.arr[3] = 7
    return x.arr[3]
```

---

## 019 — heap: Raw alloc copy release returns Mem ok or err

```ura
// stdout: 10 20 30
// stdout: 0 7
// expect: 0
use "@/core"

struct P:
    x i32
    y i32

fn main() i32:
    a Mem<i32> = Raw<i32>::alloc(3)
    match a:
        case ok(ptr):
            ptr[0] = 10
            ptr[1] = 20
            ptr[2] = 30
            b Mem<i32> = Raw<i32>::alloc(3)
            match b:
                case ok(dst):
                    c Mem<i32> = Raw<i32>::copy(dst, ptr, 3)
                    match c:
                        case ok(out):
                            io::out($"{out[0]} {out[1]} {out[2]}\n")
                        case err():
                            io::out("copy err\n")
                    Raw<i32>::release(dst)
                case err():
                    io::out("b err\n")
            Raw<i32>::release(ptr)
        case err():
            io::out("a err\n")

    ps Mem<P> = Raw<P>::alloc(2)
    match ps:
        case ok(rows):
            rows[1].y = 7
            io::out($"{rows[0].x} {rows[1].y}\n")
            Raw<P>::release(rows)
        case err():
            io::out("p err\n")
    return 0
```

---

## 020 — template: Raw of i8[] rows, sizeof through T

```ura
// stdout: a b
// expect: 0
use "@/core"

fn main() i32:
    match Raw<i8[]>::alloc(2):
        case ok(rows):
            rows[0] = "a"
            rows[1] = "b"
            io::out($"{rows[0]} {rows[1]}\n")
            Raw<i8[]>::release(rows)
        case err():
            io::out("err\n")
    return 0
```

---

## 021 — template: method on a struct uses self

```ura
// expect: 42
struct Text:
    size i32
    template<T>:
        fn to() T:
            return self.size as T

fn main() i32:
    t Text
    t.size = 42
    return t.to<i32>()
```

