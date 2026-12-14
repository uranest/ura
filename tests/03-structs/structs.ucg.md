# structs ucg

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
        t7 = attr c, 0 i32
        t8 = load t7
        t9 = load t6
        t10 = add t9, t8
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

## 028 — crazy: a method called three times through a ref

```ucg
struct Pair(a i32, b i32)
fn Pair.swap(self &Pair) void:
    declare t i32
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t = t2
    t3 = load self
    t4 = attr t3, 0 i32
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t4 = t7
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load t
    t9 = t10
    return
end
fn thrice(p &Pair) void:
    t0 = load p
    t1 = ref t0
    call Pair.swap(t1)
    t2 = load p
    t3 = ref t2
    call Pair.swap(t3)
    t4 = load p
    t5 = ref t4
    call Pair.swap(t5)
    return
end
fn main() i32:
    declare x Pair
    t0 = attr x, 0 i32
    t0 = 1 i32
    t1 = attr x, 1 i32
    t1 = 2 i32
    t2 = ref x
    call thrice(t2)
    t3 = attr x, 0 i32
    t4 = load t3
    t5 = mul t4, 10 i32
    t6 = attr x, 1 i32
    t7 = load t6
    t8 = add t5, t7
    return t8
end
```

## 029 — crazy: methods of a nested struct, called through self

```ucg
struct Point(x i32, y i32)
struct Rect(a Point, b Point)
fn Point.move(self &Point, dx i32, dy i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load dx
    t3 = load t1
    t4 = add t3, t2
    t1 = t4
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load dy
    t8 = load t6
    t9 = add t8, t7
    t6 = t9
    return
end
fn Rect.shift(self &Rect, d i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    t3 = load d
    t4 = load d
    call Point.move(t2, t3, t4)
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = ref t6
    t8 = load d
    t9 = load d
    call Point.move(t7, t8, t9)
    return
end
fn Rect.area(self &Rect) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = sub t3, t7
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load self
    t14 = attr t13, 0 i32
    t15 = attr t14, 1 i32
    t16 = load t15
    t17 = sub t12, t16
    t18 = mul t8, t17
    return t18
end
fn main() i32:
    declare r Rect
    t0 = attr r, 1 i32
    t1 = ref t0
    call Point.move(t1, 4 i32, 5 i32)
    t2 = ref r
    call Rect.shift(t2, 10 i32)
    t3 = ref r
    t4 = call Rect.area(t3)
    t5 = attr r, 0 i32
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = add t4, t7
    return t8
end
```

## 030 — crazy: bubble sort: a struct with an array, methods calling methods

```ucg
struct List(items i32[], size i32)
proto printf(fmt i8[], ...) i32
fn List.swap(self &List, i i32, j i32) void:
    declare t i32
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load i
    t4 = access t2, t3
    t5 = load t4
    t = t5
    t6 = load self
    t7 = attr t6, 0 i32
    t8 = load t7
    t9 = load i
    t10 = access t8, t9
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load j
    t15 = access t13, t14
    t16 = load t15
    t10 = t16
    t17 = load self
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = load j
    t21 = access t19, t20
    t22 = load t
    t21 = t22
    return
end
fn List.sort(self &List) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load self
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = lt t0, t3
    then t4:
        declare j i32
        j = 0 i32
        while:
            t5 = load j
            t6 = load self
            t7 = attr t6, 1 i32
            t8 = load t7
            t9 = sub t8, 1 i32
            t10 = load i
            t11 = sub t9, t10
            t12 = lt t5, t11
        then t12:
            if:
                t13 = load self
                t14 = attr t13, 0 i32
                t15 = load t14
                t16 = load j
                t17 = access t15, t16
                t18 = load t17
                t19 = load self
                t20 = attr t19, 0 i32
                t21 = load t20
                t22 = load j
                t23 = add t22, 1 i32
                t24 = access t21, t23
                t25 = load t24
                t26 = gt t18, t25
            then t26:
                t27 = load self
                t28 = ref t27
                t29 = load j
                t30 = load j
                t31 = add t30, 1 i32
                call List.swap(t28, t29, t31)
            end
            t32 = load j
            t33 = add t32, 1 i32
            j = t33
        end
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    return
end
fn List.show(self &List) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load self
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = lt t0, t3
    then t4:
        if:
            t5 = load i
            t6 = gt t5, 0 i32
        then t6:
            t7 = array " "
            t8 = call printf(t7)
        end
        t9 = array "%d"
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        t16 = call printf(t9, t15)
        t17 = load i
        t18 = add t17, 1 i32
        i = t18
    end
    t19 = array "\n"
    t20 = call printf(t19)
    return
end
fn main() i32:
    declare l List
    t0 = attr l, 0 i32
    t1 = array [5 i32, 3 i32, 9 i32, 1 i32, 4 i32]
    t0 = t1
    t2 = attr l, 1 i32
    t2 = 5 i32
    t3 = ref l
    call List.sort(t3)
    t4 = ref l
    call List.show(t4)
    t5 = attr l, 0 i32
    t6 = load t5
    t7 = access t6, 0 i32
    t8 = load t7
    t9 = mul t8, 10 i32
    t10 = attr l, 0 i32
    t11 = load t10
    t12 = access t11, 4 i32
    t13 = load t12
    t14 = add t9, t13
    return t14
end
```

## 031 — crazy: bank account: methods, a ref parameter, an array of bills

```ucg
struct Account(balance i32, ops i32)
proto printf(fmt i8[], ...) i32
fn Account.deposit(self &Account, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load n
    t3 = load t1
    t4 = add t3, t2
    t1 = t4
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = add t7, 1 i32
    t6 = t8
    return
end
fn Account.withdraw(self &Account, n i32) u1:
    if:
        t0 = load n
        t1 = load self
        t2 = attr t1, 0 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        return 0 u1
    end
    t5 = load self
    t6 = attr t5, 0 i32
    t7 = load n
    t8 = load t6
    t9 = sub t8, t7
    t6 = t9
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = add t12, 1 i32
    t11 = t13
    return 1 u1
end
fn pay_all(acc &Account, bills i32[], count i32) i32:
    declare failed i32
    failed = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load count
        t2 = lt t0, t1
    then t2:
        if:
            t3 = load acc
            t4 = ref t3
            t5 = load bills
            t6 = load i
            t7 = access t5, t6
            t8 = load t7
            t9 = call Account.withdraw(t4, t8)
            t10 = eq t9, 0 u1
        then t10:
            t11 = load failed
            t12 = add t11, 1 i32
            failed = t12
        end
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
    t15 = load failed
    return t15
end
fn main() i32:
    declare a Account
    t0 = ref a
    call Account.deposit(t0, 100 i32)
    declare bills i32[]
    t1 = array [30 i32, 50 i32, 40 i32, 10 i32]
    bills = t1
    declare failed i32
    t2 = ref a
    t3 = load bills
    t4 = call pay_all(t2, t3, 4 i32)
    failed = t4
    t5 = array "balance %d, ops %d, failed %d\n"
    t6 = attr a, 0 i32
    t7 = load t6
    t8 = attr a, 1 i32
    t9 = load t8
    t10 = load failed
    t11 = call printf(t5, t7, t9, t10)
    t12 = attr a, 0 i32
    t13 = load t12
    return t13
end
```

## 032 — crazy: an array of structs is a copy

```ucg
struct Point(x i32, y i32)
fn main() i32:
    declare p Point
    declare q Point
    t0 = attr p, 0 i32
    t0 = 1 i32
    t1 = attr q, 0 i32
    t1 = 2 i32
    declare ps Point[]
    t2 = load p
    t3 = load q
    t4 = array [t2, t3]
    ps = t4
    t5 = load ps
    t6 = access t5, 1 i32
    t7 = attr t6, 0 i32
    t7 = 7 i32
    t8 = load ps
    t9 = access t8, 0 i32
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = load ps
    t13 = access t12, 1 i32
    t14 = attr t13, 0 i32
    t15 = load t14
    t16 = add t11, t15
    t17 = attr q, 0 i32
    t18 = load t17
    t19 = add t16, t18
    return t19
end
```

## 033 — crazy: vectors: struct parameters, struct returns, chained calls

```ucg
struct Vec(x i32, y i32)
fn Vec.add(self &Vec, o Vec) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = attr o, 0 i32
    t5 = load t4
    t6 = add t3, t5
    t0 = t6
    t7 = attr r, 1 i32
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load t9
    t11 = attr o, 1 i32
    t12 = load t11
    t13 = add t10, t12
    t7 = t13
    t14 = load r
    return t14
end
fn Vec.dot(self &Vec, o Vec) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr o, 0 i32
    t4 = load t3
    t5 = mul t2, t4
    t6 = load self
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr o, 1 i32
    t10 = load t9
    t11 = mul t8, t10
    t12 = add t5, t11
    return t12
end
fn make(x i32, y i32) Vec:
    declare v Vec
    t0 = attr v, 0 i32
    t1 = load x
    t0 = t1
    t2 = attr v, 1 i32
    t3 = load y
    t2 = t3
    t4 = load v
    return t4
end
fn main() i32:
    declare a Vec
    t0 = call make(1 i32, 2 i32)
    a = t0
    declare b Vec
    t1 = call make(3 i32, 4 i32)
    b = t1
    declare c Vec
    t2 = ref a
    t3 = load b
    t4 = call Vec.add(t2, t3)
    declare add.value Vec
    add.value = t4
    t5 = ref add.value
    t6 = load b
    t7 = call Vec.add(t5, t6)
    c = t7
    t8 = ref c
    t9 = load a
    t10 = call Vec.dot(t8, t9)
    return t10
end
```

## 034 — crazy: a recursive method that counts its calls

```ucg
struct Math(calls i32)
fn Math.fact(self &Math, n i32) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = add t2, 1 i32
    t1 = t3
    if:
        t4 = load n
        t5 = le t4, 1 i32
    then t5:
        return 1 i32
    end
    t6 = load n
    t7 = load self
    t8 = ref t7
    t9 = load n
    t10 = sub t9, 1 i32
    t11 = call Math.fact(t8, t10)
    t12 = mul t6, t11
    return t12
end
fn main() i32:
    declare m Math
    declare r i32
    t0 = ref m
    t1 = call Math.fact(t0, 5 i32)
    r = t1
    t2 = load r
    t3 = attr m, 0 i32
    t4 = load t3
    t5 = add t2, t4
    return t5
end
```

## 035 — crazy: a method takes a ref to its own struct type

```ucg
struct Counter(n i32)
fn Counter.absorb(self &Counter, other &Counter) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load other
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load t1
    t6 = add t5, t4
    t1 = t6
    t7 = load other
    t8 = attr t7, 0 i32
    t8 = 0 i32
    return
end
fn main() i32:
    declare a Counter
    declare b Counter
    t0 = attr a, 0 i32
    t0 = 4 i32
    t1 = attr b, 0 i32
    t1 = 6 i32
    t2 = ref a
    t3 = ref b
    call Counter.absorb(t2, t3)
    t4 = ref a
    t5 = ref b
    call Counter.absorb(t4, t5)
    t6 = attr a, 0 i32
    t7 = load t6
    t8 = mul t7, 10 i32
    t9 = attr b, 0 i32
    t10 = load t9
    t11 = add t8, t10
    return t11
end
```

## 036 — crazy: stack: push squares, pop until empty

```ucg
struct Stack(items i32[], top i32)
fn Stack.push(self &Stack, v i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = access t2, t5
    t7 = load v
    t6 = t7
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load t9
    t11 = add t10, 1 i32
    t9 = t11
    return
end
fn Stack.pop(self &Stack) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = sub t2, 1 i32
    t1 = t3
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = load self
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = access t6, t9
    t11 = load t10
    return t11
end
fn Stack.empty(self &Stack) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn main() i32:
    declare s Stack
    t0 = attr s, 0 i32
    t1 = array [0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32]
    t0 = t1
    declare i i32
    i = 1 i32
    while:
        t2 = load i
        t3 = le t2, 5 i32
    then t3:
        t4 = ref s
        t5 = load i
        t6 = load i
        t7 = mul t5, t6
        call Stack.push(t4, t7)
        t8 = load i
        t9 = add t8, 1 i32
        i = t9
    end
    declare total i32
    total = 0 i32
    while:
        t10 = ref s
        t11 = call Stack.empty(t10)
        t12 = not t11
    then t12:
        t13 = load total
        t14 = mul t13, 2 i32
        t15 = ref s
        t16 = call Stack.pop(t15)
        t17 = mod t16, 10 i32
        t18 = add t14, t17
        total = t18
    end
    t19 = load total
    return t19
end
```

## 037 — crazy: ring-buffer queue: full, wrap around, drain

```ucg
struct Queue(items i32[], head i32, tail i32, size i32, cap i32)
fn Queue.put(self &Queue, v i32) u1:
    if:
        t0 = load self
        t1 = attr t0, 3 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 4 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return 0 u1
    end
    t7 = load self
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load self
    t11 = attr t10, 2 i32
    t12 = load t11
    t13 = access t9, t12
    t14 = load v
    t13 = t14
    t15 = load self
    t16 = attr t15, 2 i32
    t17 = load self
    t18 = attr t17, 2 i32
    t19 = load t18
    t20 = add t19, 1 i32
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = load t22
    t24 = mod t20, t23
    t16 = t24
    t25 = load self
    t26 = attr t25, 3 i32
    t27 = load t26
    t28 = add t27, 1 i32
    t26 = t28
    return 1 u1
end
fn Queue.take(self &Queue) i32:
    declare v i32
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = access t2, t5
    t7 = load t6
    v = t7
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = add t12, 1 i32
    t14 = load self
    t15 = attr t14, 4 i32
    t16 = load t15
    t17 = mod t13, t16
    t9 = t17
    t18 = load self
    t19 = attr t18, 3 i32
    t20 = load t19
    t21 = sub t20, 1 i32
    t19 = t21
    t22 = load v
    return t22
end
fn main() i32:
    declare q Queue
    t0 = attr q, 0 i32
    t1 = array [0 i32, 0 i32, 0 i32]
    t0 = t1
    t2 = attr q, 4 i32
    t2 = 3 i32
    declare dropped i32
    dropped = 0 i32
    declare i i32
    i = 1 i32
    while:
        t3 = load i
        t4 = le t3, 5 i32
    then t4:
        if:
            t5 = ref q
            t6 = load i
            t7 = call Queue.put(t5, t6)
            t8 = not t7
        then t8:
            t9 = load dropped
            t10 = add t9, 1 i32
            dropped = t10
        end
        t11 = load i
        t12 = add t11, 1 i32
        i = t12
    end
    declare first i32
    t13 = ref q
    t14 = call Queue.take(t13)
    first = t14
    t15 = ref q
    t16 = call Queue.put(t15, 9 i32)
    declare sum i32
    sum = 0 i32
    while:
        t17 = attr q, 3 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref q
        t21 = call Queue.take(t20)
        t22 = load sum
        t23 = add t22, t21
        sum = t23
    end
    t24 = load first
    t25 = mul t24, 100 i32
    t26 = load sum
    t27 = mul t26, 10 i32
    t28 = add t25, t27
    t29 = load dropped
    t30 = add t28, t29
    return t30
end
```

## 038 — crazy: assigning a struct copies it

```ucg
struct Point(x i32, y i32)
fn main() i32:
    declare a Point
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Point
    t2 = load a
    b = t2
    t3 = attr b, 0 i32
    t3 = 10 i32
    declare c Point
    t4 = load b
    c = t4
    t5 = attr c, 1 i32
    t5 = 20 i32
    t6 = attr a, 0 i32
    t7 = load t6
    t8 = attr a, 1 i32
    t9 = load t8
    t10 = mul t9, 10 i32
    t11 = add t7, t10
    t12 = attr b, 0 i32
    t13 = load t12
    t14 = add t11, t13
    t15 = attr b, 1 i32
    t16 = load t15
    t17 = add t14, t16
    t18 = attr c, 0 i32
    t19 = load t18
    t20 = add t17, t19
    t21 = attr c, 1 i32
    t22 = load t21
    t23 = add t20, t22
    return t23
end
```

## 039 — crazy: a struct parameter is a copy

```ucg
struct Point(x i32)
fn bump(p Point) i32:
    t0 = attr p, 0 i32
    t1 = load t0
    t2 = add t1, 5 i32
    t0 = t2
    t3 = attr p, 0 i32
    t4 = load t3
    return t4
end
fn main() i32:
    declare a Point
    t0 = attr a, 0 i32
    t0 = 1 i32
    declare r i32
    t1 = load a
    t2 = call bump(t1)
    r = t2
    t3 = load r
    t4 = mul t3, 10 i32
    t5 = attr a, 0 i32
    t6 = load t5
    t7 = add t4, t6
    return t7
end
```

## 040 — crazy: a method on an array element

```ucg
struct Counter(n i32)
fn Counter.add(self &Counter, k i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load k
    t3 = load t1
    t4 = add t3, t2
    t1 = t4
    return
end
fn main() i32:
    declare a Counter
    declare b Counter
    declare cs Counter[]
    t0 = load a
    t1 = load b
    t2 = array [t0, t1]
    cs = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 2 i32
    then t4:
        t5 = load cs
        t6 = load i
        t7 = access t5, t6
        t8 = ref t7
        t9 = load i
        t10 = add t9, 3 i32
        call Counter.add(t8, t10)
        t11 = load cs
        t12 = load i
        t13 = access t11, t12
        t14 = ref t13
        call Counter.add(t14, 1 i32)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    t17 = load cs
    t18 = access t17, 0 i32
    t19 = attr t18, 0 i32
    t20 = load t19
    t21 = mul t20, 10 i32
    t22 = load cs
    t23 = access t22, 1 i32
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = add t21, t25
    return t26
end
```

## 041 — crazy: a struct holding an array of structs

```ucg
struct Point(x i32, y i32)
struct Shape(points Point[], count i32)
fn Shape.width(self &Shape) i32:
    declare lo i32
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    lo = t5
    declare hi i32
    t6 = load lo
    hi = t6
    declare i i32
    i = 1 i32
    while:
        t7 = load i
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare x i32
        t12 = load self
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = load i
        t16 = access t14, t15
        t17 = attr t16, 0 i32
        t18 = load t17
        x = t18
        if:
            t19 = load x
            t20 = load lo
            t21 = lt t19, t20
        then t21:
            t22 = load x
            lo = t22
        end
        if:
            t23 = load x
            t24 = load hi
            t25 = gt t23, t24
        then t25:
            t26 = load x
            hi = t26
        end
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load hi
    t30 = load lo
    t31 = sub t29, t30
    return t31
end
fn main() i32:
    declare a Point
    declare b Point
    declare c Point
    t0 = attr a, 0 i32
    t0 = 4 i32
    t1 = attr b, 0 i32
    t1 = -3 i32
    t2 = attr c, 0 i32
    t2 = 9 i32
    declare s Shape
    t3 = attr s, 0 i32
    t4 = load a
    t5 = load b
    t6 = load c
    t7 = array [t4, t5, t6]
    t3 = t7
    t8 = attr s, 1 i32
    t8 = 3 i32
    t9 = ref s
    t10 = call Shape.width(t9)
    return t10
end
```

## 042 — crazy: a function returns a ref into a struct, the caller binds it

```ucg
struct Pair(a i32, b i32)
fn bigger(p &Pair) &i32:
    if:
        t0 = load p
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load p
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = gt t2, t5
    then t6:
        t7 = load p
        t8 = attr t7, 0 i32
        t9 = ref t8
        return t9
    end
    t10 = load p
    t11 = attr t10, 1 i32
    t12 = ref t11
    return t12
end
fn main() i32:
    declare x Pair
    t0 = attr x, 0 i32
    t0 = 3 i32
    t1 = attr x, 1 i32
    t1 = 7 i32
    declare r &i32
    t2 = ref x
    t3 = call bigger(t2)
    r = t3
    t4 = load r
    t4 = 100 i32
    t5 = attr x, 0 i32
    t6 = load t5
    t7 = attr x, 1 i32
    t8 = load t7
    t9 = add t6, t8
    return t9
end
```

## 043 — crazy: fibonacci as a pair: recursion returning a struct, .a on a call

```ucg
struct Pair(a i32, b i32)
fn fib(n i32) Pair:
    declare r Pair
    if:
        t0 = load n
        t1 = eq t0, 0 i32
    then t1:
        t2 = attr r, 0 i32
        t2 = 0 i32
        t3 = attr r, 1 i32
        t3 = 1 i32
        t4 = load r
        return t4
    end
    declare p Pair
    t5 = load n
    t6 = sub t5, 1 i32
    t7 = call fib(t6)
    p = t7
    t8 = attr r, 0 i32
    t9 = attr p, 1 i32
    t10 = load t9
    t8 = t10
    t11 = attr r, 1 i32
    t12 = attr p, 0 i32
    t13 = load t12
    t14 = attr p, 1 i32
    t15 = load t14
    t16 = add t13, t15
    t11 = t16
    t17 = load r
    return t17
end
fn main() i32:
    t0 = call fib(10 i32)
    declare fib.value Pair
    fib.value = t0
    t1 = attr fib.value, 0 i32
    t2 = load t1
    return t2
end
```

## 044 — crazy: method calls nested as arguments

```ucg
struct Acc(v i32)
fn Acc.get(self &Acc) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn Acc.add(self &Acc, k i32) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load k
    t3 = load t1
    t4 = add t3, t2
    t1 = t4
    t5 = load self
    t6 = attr t5, 0 i32
    t7 = load t6
    return t7
end
fn main() i32:
    declare a Acc
    declare b Acc
    t0 = attr b, 0 i32
    t0 = 5 i32
    t1 = ref a
    t2 = ref b
    t3 = ref a
    t4 = ref b
    t5 = call Acc.get(t4)
    t6 = call Acc.add(t3, t5)
    t7 = call Acc.add(t2, t6)
    t8 = call Acc.add(t1, t7)
    t9 = attr a, 0 i32
    t10 = load t9
    t11 = mul t10, 10 i32
    t12 = attr b, 0 i32
    t13 = load t12
    t14 = add t11, t13
    return t14
end
```

## 045 — crazy: sort structs in an array by an attribute

```ucg
struct Item(key i32, tag i8)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a Item
    declare b Item
    declare c Item
    t0 = attr a, 0 i32
    t0 = 3 i32
    t1 = attr a, 1 i32
    t1 = 99 i8
    t2 = attr b, 0 i32
    t2 = 1 i32
    t3 = attr b, 1 i32
    t3 = 97 i8
    t4 = attr c, 0 i32
    t4 = 2 i32
    t5 = attr c, 1 i32
    t5 = 98 i8
    declare items Item[]
    t6 = load a
    t7 = load b
    t8 = load c
    t9 = array [t6, t7, t8]
    items = t9
    declare i i32
    i = 0 i32
    while:
        t10 = load i
        t11 = lt t10, 3 i32
    then t11:
        declare j i32
        t12 = load i
        t13 = add t12, 1 i32
        j = t13
        while:
            t14 = load j
            t15 = lt t14, 3 i32
        then t15:
            if:
                t16 = load items
                t17 = load j
                t18 = access t16, t17
                t19 = attr t18, 0 i32
                t20 = load t19
                t21 = load items
                t22 = load i
                t23 = access t21, t22
                t24 = attr t23, 0 i32
                t25 = load t24
                t26 = lt t20, t25
            then t26:
                declare t Item
                t27 = load items
                t28 = load i
                t29 = access t27, t28
                t30 = load t29
                t = t30
                t31 = load items
                t32 = load i
                t33 = access t31, t32
                t34 = load items
                t35 = load j
                t36 = access t34, t35
                t37 = load t36
                t33 = t37
                t38 = load items
                t39 = load j
                t40 = access t38, t39
                t41 = load t
                t40 = t41
            end
            t42 = load j
            t43 = add t42, 1 i32
            j = t43
        end
        t44 = load i
        t45 = add t44, 1 i32
        i = t45
    end
    t46 = array "%c%c%c\n"
    t47 = load items
    t48 = access t47, 0 i32
    t49 = attr t48, 1 i32
    t50 = load t49
    t51 = cast t50 to i32
    t52 = load items
    t53 = access t52, 1 i32
    t54 = attr t53, 1 i32
    t55 = load t54
    t56 = cast t55 to i32
    t57 = load items
    t58 = access t57, 2 i32
    t59 = attr t58, 1 i32
    t60 = load t59
    t61 = cast t60 to i32
    t62 = call printf(t46, t51, t56, t61)
    t63 = load items
    t64 = access t63, 0 i32
    t65 = attr t64, 0 i32
    t66 = load t65
    t67 = mul t66, 100 i32
    t68 = load items
    t69 = access t68, 1 i32
    t70 = attr t69, 0 i32
    t71 = load t70
    t72 = mul t71, 10 i32
    t73 = add t67, t72
    t74 = load items
    t75 = access t74, 2 i32
    t76 = attr t75, 0 i32
    t77 = load t76
    t78 = add t73, t77
    return t78
end
```

## 046 — crazy: ping pong: two structs that name each other, before either is declared

```ucg
struct Pong(hits i32)
struct Ping(hits i32)
fn Ping.hit(self &Ping, o &Pong, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = add t2, 1 i32
    t1 = t3
    if:
        t4 = load n
        t5 = gt t4, 0 i32
    then t5:
        t6 = load o
        t7 = ref t6
        t8 = load self
        t9 = ref t8
        t10 = load n
        t11 = sub t10, 1 i32
        call Pong.hit(t7, t9, t11)
    end
    return
end
fn Pong.hit(self &Pong, o &Ping, n i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = add t2, 1 i32
    t1 = t3
    if:
        t4 = load n
        t5 = gt t4, 0 i32
    then t5:
        t6 = load o
        t7 = ref t6
        t8 = load self
        t9 = ref t8
        t10 = load n
        t11 = sub t10, 1 i32
        call Ping.hit(t7, t9, t11)
    end
    return
end
fn main() i32:
    declare a Ping
    declare b Pong
    t0 = ref a
    t1 = ref b
    call Ping.hit(t0, t1, 5 i32)
    t2 = attr a, 0 i32
    t3 = load t2
    t4 = mul t3, 10 i32
    t5 = attr b, 0 i32
    t6 = load t5
    t7 = add t4, t6
    return t7
end
```

## 047 — crazy: while True with break and return inside a method

```ucg
struct Finder(data i32[], size i32)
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
    declare f Finder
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

## 048 — crazy: script: a global stack evaluates postfix 3 4 + 2 *

```ucg
struct Stack(items i32[], top i32)
global stack Stack
fn push(v i32) void:
    t0 = attr stack, 0 i32
    t1 = load t0
    t2 = attr stack, 1 i32
    t3 = load t2
    t4 = access t1, t3
    t5 = load v
    t4 = t5
    t6 = attr stack, 1 i32
    t7 = load t6
    t8 = add t7, 1 i32
    t6 = t8
    return
end
fn pop() i32:
    t0 = attr stack, 1 i32
    t1 = load t0
    t2 = sub t1, 1 i32
    t0 = t2
    t3 = attr stack, 0 i32
    t4 = load t3
    t5 = attr stack, 1 i32
    t6 = load t5
    t7 = access t4, t6
    t8 = load t7
    return t8
end
fn main() i32:
    t0 = attr stack, 0 i32
    t1 = array [0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32]
    t0 = t1
    call push(3 i32)
    call push(4 i32)
    t2 = call pop()
    t3 = call pop()
    t4 = add t2, t3
    call push(t4)
    call push(2 i32)
    t5 = call pop()
    t6 = call pop()
    t7 = mul t5, t6
    call push(t7)
    t8 = call pop()
    return t8
end
```

## 049 — crazy: structs used before declared, a struct local to a function

```ucg
struct Point(x i32, y i32)
struct Rect(a Point, b Point)
global origin Point
global r Rect
fn area(r &Rect) i32:
    t0 = load r
    t1 = attr t0, 1 i32
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load r
    t5 = attr t4, 0 i32
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = sub t3, t7
    t9 = load r
    t10 = attr t9, 1 i32
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load r
    t14 = attr t13, 0 i32
    t15 = attr t14, 1 i32
    t16 = load t15
    t17 = sub t12, t16
    t18 = mul t8, t17
    return t18
end
fn make() i32:
    struct Local(v i32)
    declare l Local
    t0 = attr l, 0 i32
    t0 = 3 i32
    t1 = attr l, 0 i32
    t2 = load t1
    return t2
end
fn main() i32:
    t0 = attr origin, 0 i32
    t0 = 2 i32
    t1 = attr r, 0 i32
    t2 = load origin
    t1 = t2
    t3 = attr r, 1 i32
    t4 = attr t3, 0 i32
    t4 = 7 i32
    t5 = attr r, 1 i32
    t6 = attr t5, 1 i32
    t6 = 4 i32
    t7 = ref r
    t8 = call area(t7)
    t9 = mul t8, 10 i32
    t10 = call make()
    t11 = add t9, t10
    return t11
end
```

## 050 — crazy: 2x2 matrix product with methods and ref parameters

```ucg
struct Mat(v i32[])
global a Mat
global b Mat
global c Mat
fn Mat.at(self &Mat, r i32, c i32) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load r
    t4 = mul t3, 2 i32
    t5 = load c
    t6 = add t4, t5
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Mat.mul(self &Mat, o &Mat, out &Mat) void:
    declare r i32
    r = 0 i32
    while:
        t0 = load r
        t1 = lt t0, 2 i32
    then t1:
        declare c i32
        c = 0 i32
        while:
            t2 = load c
            t3 = lt t2, 2 i32
        then t3:
            declare s i32
            s = 0 i32
            declare k i32
            k = 0 i32
            while:
                t4 = load k
                t5 = lt t4, 2 i32
            then t5:
                t6 = load self
                t7 = ref t6
                t8 = load r
                t9 = load k
                t10 = call Mat.at(t7, t8, t9)
                t11 = load o
                t12 = ref t11
                t13 = load k
                t14 = load c
                t15 = call Mat.at(t12, t13, t14)
                t16 = mul t10, t15
                t17 = load s
                t18 = add t17, t16
                s = t18
                t19 = load k
                t20 = add t19, 1 i32
                k = t20
            end
            t21 = load out
            t22 = attr t21, 0 i32
            t23 = load t22
            t24 = load r
            t25 = mul t24, 2 i32
            t26 = load c
            t27 = add t25, t26
            t28 = access t23, t27
            t29 = load s
            t28 = t29
            t30 = load c
            t31 = add t30, 1 i32
            c = t31
        end
        t32 = load r
        t33 = add t32, 1 i32
        r = t33
    end
    return
end
fn main() i32:
    t0 = attr a, 0 i32
    t1 = array [1 i32, 2 i32, 3 i32, 4 i32]
    t0 = t1
    t2 = attr b, 0 i32
    t3 = array [5 i32, 6 i32, 7 i32, 8 i32]
    t2 = t3
    t4 = attr c, 0 i32
    t5 = array [0 i32, 0 i32, 0 i32, 0 i32]
    t4 = t5
    t6 = ref a
    t7 = ref b
    t8 = ref c
    call Mat.mul(t6, t7, t8)
    t9 = attr c, 0 i32
    t10 = load t9
    t11 = access t10, 0 i32
    t12 = load t11
    t13 = attr c, 0 i32
    t14 = load t13
    t15 = access t14, 1 i32
    t16 = load t15
    t17 = add t12, t16
    t18 = attr c, 0 i32
    t19 = load t18
    t20 = access t19, 2 i32
    t21 = load t20
    t22 = add t17, t21
    t23 = attr c, 0 i32
    t24 = load t23
    t25 = access t24, 3 i32
    t26 = load t25
    t27 = add t22, t26
    return t27
end
```

## 051 — name error: unknown attribute

```ucg
```

## 052 — name error: unknown method

```ucg
```

## 053 — name error: self outside a method

```ucg
```

## 054 — structs: missing colon

```ucg
```

## 055 — structs: unknown attribute

```ucg
```

## 056 — structs: unknown method

```ucg
```

## 057 — structs: bare attribute inside a method

```ucg
```

## 058 — structs: bare method call inside a method

```ucg
```

## 059 — structs: self outside a method

```ucg
```

## 060 — expressions: add a struct and a number

```ucg
```

## 061 — expressions: compare structs

```ucg
```

## 062 — types: struct into another struct

```ucg
```

## 063 — struct: init a struct

```ucg
struct User(a i32, b i32)
fn main() i32:
    declare c i32
    declare u User
    return 0 i32
end
```

## 064 — struct: modify struct attribute

```ucg
struct User(a i32, b i32)
fn main() i32:
    declare c i32
    declare u User
    t0 = attr u, 1 i32
    t0 = 10 i32
    return 0 i32
end
```

## 065 — struct: method reads and writes self

```ucg
struct User(a i32)
fn User.method(self &User) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t1 = 10 i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    return t4
end
fn main() i32:
    return 0 i32
end
```

## 066 — struct: overloaded method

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
    t1 = attr u, 0 i32
    t2 = load t1
    return t2
end
```

## 067 — method: calling a method the struct does not have

```ucg
```

## 068 — method: calling a method on a non-struct

```ucg
```

## 069 — struct: a struct declared in a block is not visible outside it

```ucg
```

## 070 — struct: accessing an undefined field

```ucg
```

## 071 — struct: calling undefined method on struct

```ucg
```

## 072 — struct: a struct as a parameter and as a return value

```ucg
struct Point(x i32, y i32)
fn sum(p Point) i32:
    t0 = attr p, 0 i32
    t1 = load t0
    t2 = attr p, 1 i32
    t3 = load t2
    t4 = add t1, t3
    return t4
end
fn scale(p Point, k i32) Point:
    t0 = attr p, 0 i32
    t1 = load k
    t2 = load t0
    t3 = mul t2, t1
    t0 = t3
    t4 = attr p, 1 i32
    t5 = load k
    t6 = load t4
    t7 = mul t6, t5
    t4 = t7
    t8 = load p
    return t8
end
fn main() i32:
    declare a Point
    t0 = attr a, 0 i32
    t0 = 3 i32
    t1 = attr a, 1 i32
    t1 = 4 i32
    declare b Point
    t2 = load a
    t3 = call scale(t2, 2 i32)
    b = t3
    t4 = load a
    t5 = call sum(t4)
    t6 = load b
    t7 = call sum(t6)
    t8 = add t5, t7
    return t8
end
```

## 073 — struct: assigning a struct copies it

```ucg
struct Point(x i32, y i32)
fn main() i32:
    declare a Point
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Point
    t2 = load a
    b = t2
    t3 = attr b, 0 i32
    t3 = 5 i32
    t4 = attr b, 1 i32
    t5 = load t4
    t6 = add t5, 5 i32
    t4 = t6
    t7 = attr a, 0 i32
    t8 = load t7
    t9 = attr a, 1 i32
    t10 = load t9
    t11 = add t8, t10
    t12 = attr b, 0 i32
    t13 = load t12
    t14 = add t11, t13
    t15 = attr b, 1 i32
    t16 = load t15
    t17 = add t14, t16
    return t17
end
```

## 074 — struct: a struct declared inside a function

```ucg
fn main() i32:
    struct Pair(a i32, b i32)
    declare p Pair
    t0 = attr p, 0 i32
    t0 = 4 i32
    t1 = attr p, 1 i32
    t1 = 5 i32
    t2 = attr p, 0 i32
    t3 = load t2
    t4 = attr p, 1 i32
    t5 = load t4
    t6 = add t3, t5
    return t6
end
```

## 075 — struct: a nested struct as a parameter and a copy

```ucg
struct Point(x i32, y i32)
struct Rect(min Point, max Point)
fn size(r Rect) i32:
    t0 = attr r, 1 i32
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr r, 0 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = sub t2, t5
    t7 = attr r, 1 i32
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = attr r, 0 i32
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = sub t9, t12
    t14 = add t6, t13
    return t14
end
fn main() i32:
    declare r Rect
    t0 = attr r, 0 i32
    t1 = attr t0, 0 i32
    t1 = 1 i32
    t2 = attr r, 0 i32
    t3 = attr t2, 1 i32
    t3 = 2 i32
    t4 = attr r, 1 i32
    t5 = attr t4, 0 i32
    t5 = 5 i32
    t6 = attr r, 1 i32
    t7 = attr t6, 1 i32
    t7 = 8 i32
    declare c Rect
    t8 = load r
    c = t8
    t9 = load c
    t10 = call size(t9)
    return t10
end
```

