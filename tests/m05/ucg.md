# m05 ucg

## 011 — mod: a module function is called with ::

```ucg
proto printf(fmt i8[], ...) i32
fn lib.foo() i32:
    return 1 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call lib.foo()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 012 — mod: nested modules: a::b::f()

```ucg
proto printf(fmt i8[], ...) i32
fn a.b.f() i32:
    return 42 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call a.b.f()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 014 — mod: a module may be referenced before it is declared

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d\n"
    t1 = call later.hi()
    t2 = call printf(t0, t1)
    return 0 i32
end
fn later.hi() i32:
    return 7 i32
end
```

## 015 — mod: a module function calls a sibling unqualified

```ucg
proto printf(fmt i8[], ...) i32
fn m.helper() i32:
    return 5 i32
end
fn m.use_it() i32:
    t0 = call m.helper()
    t1 = add t0, 1 i32
    return t1
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call m.use_it()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 016 — mod: a struct declared in a module, used as mod::Type

```ucg
struct Point(x i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare p Point
    t0 = attr p, 0 i32
    t0 = 9 i32
    t1 = array "%d\n"
    t2 = attr p, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    return 0 i32
end
```

