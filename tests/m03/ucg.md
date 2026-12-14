# m03 ucg

## 002 — struct: declare: attributes start at zero

```ucg
struct User(a i32, b i32)
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t1 = load t0
    t2 = attr u, 1 i32
    t3 = load t2
    t4 = add t1, t3
    return t4
end
```

## 003 — struct: write an attribute, read it back

```ucg
struct User(a i32, b i32)
fn main() i32:
    declare u User
    t0 = attr u, 1 i32
    t0 = 7 i32
    t1 = attr u, 1 i32
    t2 = load t1
    return t2
end
```

## 004 — struct: attributes don't overlap

```ucg
struct User(a i32, b i32)
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 3 i32
    t1 = attr u, 1 i32
    t1 = 4 i32
    t2 = attr u, 0 i32
    t3 = load t2
    t4 = mul t3, 10 i32
    t5 = attr u, 1 i32
    t6 = load t5
    t7 = add t4, t6
    return t7
end
```

## 005 — struct: compound assignment on an attribute

```ucg
struct User(a i32)
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 5 i32
    t1 = attr u, 0 i32
    t2 = load t1
    t3 = add t2, 2 i32
    t1 = t3
    t4 = attr u, 0 i32
    t5 = load t4
    t6 = mul t5, 3 i32
    t4 = t6
    t7 = attr u, 0 i32
    t8 = load t7
    return t8
end
```

## 006 — struct: two variables of one struct are separate

```ucg
struct User(a i32)
fn main() i32:
    declare u User
    declare v User
    t0 = attr u, 0 i32
    t0 = 1 i32
    t1 = attr v, 0 i32
    t1 = 2 i32
    t2 = attr u, 0 i32
    t3 = load t2
    t4 = mul t3, 10 i32
    t5 = attr v, 0 i32
    t6 = load t5
    t7 = add t4, t6
    return t7
end
```

## 007 — struct: attributes of different types

```ucg
struct Item(id i32, used u1, tag i8)
fn main() i32:
    declare it Item
    t0 = attr it, 0 i32
    t0 = 4 i32
    t1 = attr it, 1 i32
    t1 = 1 u1
    t2 = attr it, 2 i32
    t2 = 120 i8
    if:
        t3 = attr it, 1 i32
        t4 = load t3
        t5 = attr it, 2 i32
        t6 = load t5
        t7 = eq t6, 120 i8
        t8 = and t4, t7
    then t8:
        t9 = attr it, 0 i32
        t10 = load t9
        return t10
    end
    return 0 i32
end
```

## 008 — struct: nested struct: r.b.x

```ucg
struct Point(x i32, y i32)
struct Rect(a Point, b Point)
fn main() i32:
    declare r Rect
    t0 = attr r, 0 i32
    t1 = attr t0, 0 i32
    t1 = 1 i32
    t2 = attr r, 1 i32
    t3 = attr t2, 0 i32
    t3 = 5 i32
    t4 = attr r, 1 i32
    t5 = attr t4, 1 i32
    t5 = 2 i32
    t6 = attr r, 1 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    t9 = attr r, 0 i32
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = sub t8, t11
    t13 = attr r, 1 i32
    t14 = attr t13, 1 i32
    t15 = load t14
    t16 = add t12, t15
    return t16
end
```

## 009 — struct: attributes in a loop

```ucg
struct Counter(n i32, total i32)
fn main() i32:
    declare c Counter
    while:
        t0 = attr c, 0 i32
        t1 = load t0
        t2 = lt t1, 4 i32
    then t2:
        t3 = attr c, 0 i32
        t4 = load t3
        t5 = add t4, 1 i32
        t3 = t5
        t6 = attr c, 1 i32
        t7 = load t6
        t8 = attr c, 0 i32
        t9 = load t8
        t10 = add t7, t9
        t6 = t10
    end
    t11 = attr c, 1 i32
    t12 = load t11
    return t12
end
```

## 010 — struct: array attribute

```ucg
struct Row(cells i32[])
fn main() i32:
    declare r Row
    t0 = attr r, 0 i32
    t1 = array [1 i32, 2 i32, 3 i32]
    t0 = t1
    t2 = attr r, 0 i32
    t3 = load t2
    t4 = access t3, 0 i32
    t4 = 9 i32
    t5 = attr r, 0 i32
    t6 = load t5
    t7 = access t6, 0 i32
    t8 = load t7
    t9 = attr r, 0 i32
    t10 = load t9
    t11 = access t10, 2 i32
    t12 = load t11
    t13 = add t8, t12
    return t13
end
```

## 011 — struct: print attributes

```ucg
struct User(id i32, name i8[])
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 42 i32
    t1 = attr u, 1 i32
    t2 = array "ura"
    t1 = t2
    t3 = array "%s %d\n"
    t4 = attr u, 1 i32
    t5 = load t4
    t6 = attr u, 0 i32
    t7 = load t6
    t8 = call printf(t3, t5, t7)
    return 0 i32
end
```

## 012 — struct: a function returns a struct

```ucg
struct User(a i32)
fn make(a i32) User:
    declare u User
    t0 = attr u, 0 i32
    t1 = load a
    t0 = t1
    t2 = load u
    return t2
end
fn main() i32:
    declare u User
    t0 = call make(5 i32)
    u = t0
    t1 = attr u, 0 i32
    t2 = load t1
    return t2
end
```

## 013 — struct: a ref variable to a struct

```ucg
struct User(a i32)
fn main() i32:
    declare u User
    declare p &User
    t0 = ref u
    p = t0
    t1 = load p
    t2 = attr t1, 0 i32
    t2 = 8 i32
    t3 = attr u, 0 i32
    t4 = load t3
    return t4
end
```

## 014 — struct: write through a ref parameter

```ucg
struct User(a i32)
fn set(p &User) void:
    t0 = load p
    t1 = attr t0, 0 i32
    t1 = 3 i32
    return
end
fn main() i32:
    declare u User
    t0 = ref u
    call set(t0)
    t1 = attr u, 0 i32
    t2 = load t1
    return t2
end
```

## 015 — struct: read through a ref parameter

```ucg
struct User(a i32, b i32)
fn total(p &User) i32:
    t0 = load p
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load p
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = add t2, t5
    return t6
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 2 i32
    t1 = attr u, 1 i32
    t1 = 5 i32
    t2 = ref u
    t3 = call total(t2)
    return t3
end
```

