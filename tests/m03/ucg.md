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

## 001 — global scope: no main: the file is the program

```ucg
struct Finder(data i32[], size i32)
global f Finder
fn Finder.index_of(self &Finder, v i32) i32:
    declare i i32
    i = 0 i32
    while:
    then 1 u1:
        if:
            t0 = load i
            t1 = load self
            t2 = attr t1, 1 i32
            t3 = load t2
            t4 = eq t0, t3
        then t4:
            break
        end
        if:
            t5 = load self
            t6 = attr t5, 0 i32
            t7 = load t6
            t8 = load i
            t9 = access t7, t8
            t10 = load t9
            t11 = load v
            t12 = eq t10, t11
        then t12:
            t13 = load i
            return t13
        end
        t14 = load i
        t15 = add t14, 1 i32
        i = t15
    end
    return -1 i32
end
fn main() i32:
    t0 = attr f, 0 i32
    t1 = array [4 i32, 8 i32, 15 i32, 16 i32, 23 i32, 42 i32]
    t0 = t1
    t2 = attr f, 1 i32
    t2 = 6 i32
    t3 = ref f
    t4 = call Finder.index_of(t3, 23 i32)
    t5 = mul t4, 10 i32
    t6 = ref f
    t7 = call Finder.index_of(t6, 4 i32)
    t8 = add t5, t7
    t9 = ref f
    t10 = call Finder.index_of(t9, 99 i32)
    t11 = add t10, 1 i32
    t12 = mul t11, 100 i32
    t13 = add t8, t12
    return t13
end
```

## 016 — method: a method reads self

```ucg
struct User(a i32)
fn User.get(self &User) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 4 i32
    t1 = ref u
    t2 = call User.get(t1)
    return t2
end
```

## 017 — method: a method writes self

```ucg
struct User(a i32)
fn User.set(self &User, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load n
    t1 = t2
    return
end
fn main() i32:
    declare u User
    t0 = ref u
    call User.set(t0, 9 i32)
    t1 = attr u, 0 i32
    t2 = load t1
    return t2
end
```

## 018 — method: a method reads and writes self

```ucg
struct User(a i32)
fn User.bump(self &User) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = add t2, 1 i32
    t1 = t3
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    return t6
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 5 i32
    t1 = ref u
    t2 = call User.bump(t1)
    t3 = ref u
    t4 = call User.bump(t3)
    return t4
end
```

## 019 — method: a method with arguments

```ucg
struct User(a i32)
fn User.add(self &User, n i32) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = add t2, t3
    return t4
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 5 i32
    t1 = ref u
    t2 = call User.add(t1, 3 i32)
    return t2
end
```

## 020 — method: a method calls another method

```ucg
struct User(a i32)
fn User.get(self &User) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn User.twice(self &User) i32:
    t0 = load self
    t1 = ref t0
    t2 = call User.get(t1)
    t3 = mul t2, 2 i32
    return t3
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 6 i32
    t1 = ref u
    t2 = call User.twice(t1)
    return t2
end
```

## 021 — method: a method returns a bool

```ucg
struct User(age i32)
fn User.adult(self &User) u1:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = ge t2, 18 i32
    return t3
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 20 i32
    if:
        t1 = ref u
        t2 = call User.adult(t1)
    then t2:
        return 1 i32
    end
    return 0 i32
end
```

## 022 — method: a method in a loop

```ucg
struct Counter(n i32)
proto printf(fmt i8[], ...) i32
fn Counter.tick(self &Counter) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = add t2, 1 i32
    t1 = t3
    return
end
fn main() i32:
    declare c Counter
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = ref c
        call Counter.tick(t2)
        t3 = load i
        t4 = add t3, 1 i32
        i = t4
    end
    t5 = array "%d\n"
    t6 = attr c, 0 i32
    t7 = load t6
    t8 = call printf(t5, t7)
    t9 = attr c, 0 i32
    t10 = load t9
    return t10
end
```

## 023 — method: two structs, one method name

```ucg
struct A(v i32)
struct B(v i32)
fn A.get(self &A) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn B.get(self &B) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = mul t2, 10 i32
    return t3
end
fn main() i32:
    declare a A
    declare b B
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr b, 0 i32
    t1 = 2 i32
    t2 = ref a
    t3 = call A.get(t2)
    t4 = ref b
    t5 = call B.get(t4)
    t6 = add t3, t5
    return t6
end
```

## 024 — method: a method on a nested attribute

```ucg
struct Point(x i32)
struct Rect(a Point, b Point)
fn Point.get(self &Point) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn main() i32:
    declare r Rect
    t0 = attr r, 1 i32
    t1 = attr t0, 0 i32
    t1 = 7 i32
    t2 = attr r, 1 i32
    t3 = ref t2
    t4 = call Point.get(t3)
    return t4
end
```

## 025 — method: overloaded method

```ucg
struct User(a i32)
fn User.set(self &User, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load n
    t1 = t2
    return
end
fn User.set(self &User) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t1 = 1 i32
    return
end
fn main() i32:
    declare u User
    t0 = ref u
    call User.set(t0)
    declare first i32
    t1 = attr u, 0 i32
    t2 = load t1
    first = t2
    t3 = ref u
    call User.set(t3, 5 i32)
    t4 = load first
    t5 = attr u, 0 i32
    t6 = load t5
    t7 = add t4, t6
    return t7
end
```

## 026 — method: a method on a ref receiver

```ucg
struct User(a i32)
fn User.get(self &User) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn via(p &User) i32:
    t0 = load p
    t1 = ref t0
    t2 = call User.get(t1)
    return t2
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 4 i32
    t1 = ref u
    t2 = call via(t1)
    return t2
end
```

## 027 — method: a method through a ref changes the caller

```ucg
struct User(a i32)
fn User.set(self &User, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load n
    t1 = t2
    return
end
fn reset(p &User) void:
    t0 = load p
    t1 = ref t0
    call User.set(t1, 11 i32)
    return
end
fn main() i32:
    declare u User
    t0 = attr u, 0 i32
    t0 = 3 i32
    t1 = ref u
    call reset(t1)
    t2 = attr u, 0 i32
    t3 = load t2
    return t3
end
```

