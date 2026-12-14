# m05

## index

- 011 — mod: a module function is called with ::
- 012 — mod: nested modules: a::b::f()
- 014 — mod: a module may be referenced before it is declared
- 015 — mod: a module function calls a sibling unqualified
- 016 — mod: a struct declared in a module, used as mod::Type

---

## 011 — mod: a module function is called with ::

```ura
// stdout: 1
// expect: 0
proto printf(fmt i8[], ...) i32
mod lib:
    fn foo() i32:
        return 1

fn main() i32:
    printf("%d\n", lib::foo())
    return 0
```

---

## 012 — mod: nested modules: a::b::f()

```ura
// stdout: 42
// expect: 0
proto printf(fmt i8[], ...) i32
mod a:
    mod b:
        fn f() i32:
            return 42

fn main() i32:
    printf("%d\n", a::b::f())
    return 0
```

---

## 014 — mod: a module may be referenced before it is declared

```ura
// stdout: 7
// expect: 0
proto printf(fmt i8[], ...) i32
fn main() i32:
    printf("%d\n", later::hi())
    return 0

mod later:
    fn hi() i32:
        return 7
```

---

## 015 — mod: a module function calls a sibling unqualified

```ura
// stdout: 6
// expect: 0
proto printf(fmt i8[], ...) i32
mod m:
    fn helper() i32:
        return 5
    fn use_it() i32:
        return helper() + 1

fn main() i32:
    printf("%d\n", m::use_it())
    return 0
```

---

## 016 — mod: a struct declared in a module, used as mod::Type

```ura
// stdout: 9
// expect: 0
proto printf(fmt i8[], ...) i32
mod g:
    struct Point:
        x i32

fn main() i32:
    p g::Point
    p.x = 9
    printf("%d\n", p.x)
    return 0
```

