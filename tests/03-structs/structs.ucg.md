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
    declare cleaned i32
    cleaned = 0 i32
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
            t9 = load cleaned
            t10 = add t9, 1 i32
            cleaned = t10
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
    t29 = load cleaned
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
    t4 = load t3
    t5 = ref t3
    r = t5
    t6 = load r
    t6 = 100 i32
    t7 = attr x, 0 i32
    t8 = load t7
    t9 = attr x, 1 i32
    t10 = load t9
    t11 = add t8, t10
    return t11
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
fn main() i32:
    return 0 i32
end
```

## 066 — struct: overloaded method

```ucg
struct User(a i32)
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

## 076 — struct: a struct value {x: 10, y: 11}: missing attributes are zero, nested, returned

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i32)
struct Rect(min Point, max Point)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn origin() Point:
    declare attr Point
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t1 = 0 i32
    t2 = load attr
    return t2
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare p Point
    declare attr Point
    t2 = attr attr, 0 i32
    t2 = 10 i32
    t3 = attr attr, 1 i32
    t3 = 11 i32
    t4 = load attr
    p = t4
    declare q Point
    declare attr Point
    t5 = attr attr, 0 i32
    t5 = 3 i32
    t6 = load attr
    q = t6
    declare r Rect
    declare attr Rect
    declare attr Point
    t7 = attr attr, 0 i32
    t7 = 1 i32
    t8 = attr attr, 1 i32
    t8 = 2 i32
    t9 = load attr
    t10 = attr attr, 0 i32
    t10 = t9
    declare attr Point
    t11 = attr attr, 0 i32
    t11 = 5 i32
    t12 = attr attr, 1 i32
    t12 = 7 i32
    t13 = load attr
    t14 = attr attr, 1 i32
    t14 = t13
    t15 = load attr
    r = t15
    declare o Point
    t16 = call origin()
    o = t16
    t17 = attr p, 0 i32
    t18 = load t17
    t19 = attr p, 1 i32
    t20 = load t19
    t21 = add t18, t20
    t22 = attr q, 0 i32
    t23 = load t22
    t24 = add t21, t23
    t25 = attr q, 1 i32
    t26 = load t25
    t27 = add t24, t26
    t28 = attr r, 0 i32
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = add t27, t30
    t32 = attr r, 0 i32
    t33 = attr t32, 1 i32
    t34 = load t33
    t35 = add t31, t34
    t36 = attr r, 1 i32
    t37 = attr t36, 0 i32
    t38 = load t37
    t39 = add t35, t38
    t40 = attr r, 1 i32
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t39, t42
    t44 = attr o, 0 i32
    t45 = load t44
    t46 = add t43, t45
    t47 = ref os.argv
    call operator.clean(t47)
    return t46
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 077 — struct: a struct value with an unknown attribute

```ucg
```

## 078 — struct: a struct value given to an i32

```ucg
```

## 079 — struct: a struct value with = and :, passed to a fn, assigned again

```ucg
struct Point(x i32, y i32)
struct Rect(min Point, max Point)
fn origin() Point:
    declare attr Point
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t1 = 0 i32
    t2 = load attr
    return t2
end
fn sum(p Point) i32:
    t0 = attr p, 0 i32
    t1 = load t0
    t2 = attr p, 1 i32
    t3 = load t2
    t4 = add t1, t3
    return t4
end
fn main() i32:
    declare p Point
    declare attr Point
    t0 = attr attr, 0 i32
    t0 = 10 i32
    t1 = attr attr, 1 i32
    t1 = 11 i32
    t2 = load attr
    p = t2
    declare q Point
    declare attr Point
    t3 = attr attr, 0 i32
    t3 = 3 i32
    t4 = load attr
    q = t4
    declare r Rect
    declare attr Rect
    declare attr Point
    t5 = attr attr, 0 i32
    t5 = 1 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    t8 = attr attr, 0 i32
    t8 = t7
    declare attr Point
    t9 = attr attr, 0 i32
    t9 = 5 i32
    t10 = attr attr, 1 i32
    t10 = 7 i32
    t11 = load attr
    t12 = attr attr, 1 i32
    t12 = t11
    t13 = load attr
    r = t13
    declare o Point
    t14 = call origin()
    o = t14
    declare s i32
    declare attr Point
    t15 = attr attr, 0 i32
    t15 = 100 i32
    t16 = attr attr, 1 i32
    t16 = 200 i32
    t17 = load attr
    t18 = call sum(t17)
    s = t18
    declare attr Point
    t19 = attr attr, 1 i32
    t19 = 4 i32
    t20 = load attr
    q = t20
    t21 = attr p, 0 i32
    t22 = load t21
    t23 = attr p, 1 i32
    t24 = load t23
    t25 = add t22, t24
    t26 = attr q, 0 i32
    t27 = load t26
    t28 = add t25, t27
    t29 = attr q, 1 i32
    t30 = load t29
    t31 = add t28, t30
    t32 = attr r, 0 i32
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = add t31, t34
    t36 = attr r, 0 i32
    t37 = attr t36, 1 i32
    t38 = load t37
    t39 = add t35, t38
    t40 = attr r, 1 i32
    t41 = attr t40, 0 i32
    t42 = load t41
    t43 = add t39, t42
    t44 = attr r, 1 i32
    t45 = attr t44, 1 i32
    t46 = load t45
    t47 = add t43, t46
    t48 = attr o, 0 i32
    t49 = load t48
    t50 = add t47, t49
    t51 = load s
    t52 = add t50, t51
    t53 = sub t52, 300 i32
    return t53
end
```

## 080 — struct: a struct value with no ':' or '='

```ucg
```

## 081 — struct: struct values with operator clean: reassign cleans the old one, a param is cleaned

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "clean %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn show(t Tag) void:
    t0 = array "show %d\n"
    t1 = attr t, 0 i32
    t2 = load t1
    t3 = call printf(t0, t2)
    t4 = ref t
    call operator.clean(t4)
    return
end
fn create(n i32) Tag:
    declare attr Tag
    t0 = load n
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = load attr
    return t2
end
fn main() i32:
    declare a Tag
    declare attr Tag
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = load attr
    a = t1
    declare attr Tag
    t2 = attr attr, 0 i32
    t2 = 2 i32
    t3 = load attr
    t4 = ref a
    call operator.clean(t4)
    a = t3
    declare attr Tag
    t5 = attr attr, 0 i32
    t5 = 3 i32
    t6 = load attr
    call show(t6)
    declare b Tag
    t7 = call create(4 i32)
    b = t7
    t8 = array "end\n"
    t9 = call printf(t8)
    t10 = ref b
    call operator.clean(t10)
    t11 = ref a
    call operator.clean(t11)
    return 0 i32
end
```

## 082 — struct: struct values that own malloc memory, nested and returned, no leak

```ucg
struct Buf(data i8[], size i32)
struct Pair(left Buf, right Buf)
proto malloc(size u64) i8[]
proto free(p i8[]) void
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Buf) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    return
end
fn make(n i32) Buf:
    declare attr Buf
    t0 = load n
    t1 = cast t0 to u64
    t2 = call malloc(t1)
    t3 = attr attr, 0 i32
    t3 = t2
    t4 = load n
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = load attr
    return t6
end
fn main() i32:
    declare a Buf
    declare attr Buf
    t0 = call malloc(8 u64)
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 8 i32
    t3 = load attr
    a = t3
    declare attr Buf
    t4 = call malloc(16 u64)
    t5 = attr attr, 0 i32
    t5 = t4
    t6 = attr attr, 1 i32
    t6 = 16 i32
    t7 = load attr
    t8 = ref a
    call operator.clean(t8)
    a = t7
    declare p Pair
    declare attr Pair
    declare attr Buf
    t9 = call malloc(4 u64)
    t10 = attr attr, 0 i32
    t10 = t9
    t11 = attr attr, 1 i32
    t11 = 4 i32
    t12 = load attr
    t13 = attr attr, 0 i32
    t13 = t12
    t14 = call make(2 i32)
    t15 = attr attr, 1 i32
    t15 = t14
    t16 = load attr
    p = t16
    declare total i32
    t17 = attr a, 1 i32
    t18 = load t17
    t19 = attr p, 0 i32
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = add t18, t21
    t23 = attr p, 1 i32
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t22, t25
    total = t26
    t27 = array "%d\n"
    t28 = load total
    t29 = call printf(t27, t28)
    t30 = attr p, 1 i32
    t31 = ref t30
    call operator.clean(t31)
    t32 = attr p, 0 i32
    t33 = ref t32
    call operator.clean(t33)
    t34 = ref a
    call operator.clean(t34)
    return 0 i32
end
```

## 083 — output: output and errput print every scalar type in one call

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare hp i32
    hp = 100 i32
    declare speed f32
    speed = 1.5 f32
    declare alive u1
    alive = 1 u1
    declare grade i8
    grade = 83 i8
    t2 = array "hp: "
    t3 = load hp
    t4 = array " speed: "
    t5 = load speed
    t6 = cast t5 to f64
    t7 = array " alive: "
    t8 = load alive
    t9 = array " grade: "
    t10 = load grade
    t11 = cast t10 to i32
    t12 = array " 100%\n"
    t13 = format "%s%d%s%f%s%s%s%c%s", t2, t3, t4, t6, t7, t8, t9, t11, t12
    call io.out(t13)
    free t13
    t14 = array "bad value: "
    t15 = array "\n"
    t16 = format "%s%d%s", t14, 7 i32, t15
    call io.err(t16)
    free t16
    t17 = ref os.argv
    call operator.clean(t17)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 084 — $ strings: \{ and \} are literal braces

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare x i32
    x = 5 i32
    t2 = array "set { x: "
    t3 = load x
    t4 = array " }\n"
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array "{}\n"
    call io.out(t6)
    t7 = ref os.argv
    call operator.clean(t7)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 085 — operator $: a struct formats itself inside {}

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i32)
struct Line(a Point, b Point)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator$(value &String) i8[]:
    if:
        t0 = load value
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = array ""
        return t4
    end
    t5 = load value
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = cast t7 to i8[]
    return t8
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator$(left &Point) String:
    t0 = array "("
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array ", "
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = array ")"
    t9 = format "%s%d%s%d%s", t0, t3, t4, t7, t8
    declare copy String
    t10 = ref copy
    call operator=(t10, t9)
    t11 = load copy
    free t9
    return t11
end
fn operator$(left &Line) String:
    t0 = array ""
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = ref t2
    t4 = call operator$(t3)
    declare operator$.value String
    operator$.value = t4
    t5 = ref operator$.value
    t6 = call operator$(t5)
    t7 = array " -> "
    t8 = load left
    t9 = attr t8, 1 i32
    t10 = ref t9
    t11 = call operator$(t10)
    declare operator$.value String
    operator$.value = t11
    t12 = ref operator$.value
    t13 = call operator$(t12)
    t14 = array ""
    t15 = format "%s%s%s%s%s", t0, t6, t7, t13, t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    free t15
    t18 = ref operator$.value
    t19 = cast t18 to &Array<char>
    call operator.clean(t19)
    t20 = ref operator$.value
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    return t17
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare p Point
    t2 = attr p, 0 i32
    t2 = 1 i32
    t3 = attr p, 1 i32
    t3 = 2 i32
    t4 = array "p = "
    t5 = ref p
    t6 = call operator$(t5)
    declare operator$.value String
    operator$.value = t6
    t7 = ref operator$.value
    t8 = call operator$(t7)
    t9 = array "\n"
    t10 = format "%s%s%s", t4, t8, t9
    call io.out(t10)
    free t10
    t11 = ref operator$.value
    t12 = cast t11 to &Array<char>
    call operator.clean(t12)
    declare l Line
    t13 = attr l, 0 i32
    t14 = load p
    t13 = t14
    t15 = attr l, 1 i32
    t16 = attr t15, 0 i32
    t16 = 3 i32
    t17 = attr l, 1 i32
    t18 = attr t17, 1 i32
    t18 = 4 i32
    t19 = array "line = "
    t20 = ref l
    t21 = call operator$(t20)
    declare operator$.value String
    operator$.value = t21
    t22 = ref operator$.value
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s", t19, t23, t24
    call io.out(t25)
    free t25
    t26 = ref operator$.value
    t27 = cast t26 to &Array<char>
    call operator.clean(t27)
    declare i i32
    i = 0 i32
    while:
        t28 = load i
        t29 = lt t28, 2 i32
    then t29:
        declare q Point
        t30 = attr q, 0 i32
        t31 = load i
        t30 = t31
        t32 = attr q, 1 i32
        t33 = load i
        t32 = t33
        t34 = array ""
        t35 = load i
        t36 = array " "
        t37 = ref q
        t38 = call operator$(t37)
        declare operator$.value String
        operator$.value = t38
        t39 = ref operator$.value
        t40 = call operator$(t39)
        t41 = array "\n"
        t42 = format "%s%d%s%s%s", t34, t35, t36, t40, t41
        call io.out(t42)
        free t42
        t43 = ref operator$.value
        t44 = cast t43 to &Array<char>
        call operator.clean(t44)
        t45 = load i
        t46 = add t45, 1 i32
        i = t46
    end
    t47 = ref os.argv
    call operator.clean(t47)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 086 — method: a pub fn is static: no self, called with ::

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Room(floor i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Room.create(f i32) Room:
    declare r Room
    t0 = attr r, 0 i32
    t1 = load f
    t0 = t1
    t2 = load r
    return t2
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare r Room
    t2 = call Room.create(7 i32)
    r = t2
    t3 = array "floor = "
    t4 = attr r, 0 i32
    t5 = load t4
    t6 = array "\n"
    t7 = format "%s%d%s", t3, t5, t6
    call io.out(t7)
    free t7
    t8 = ref os.argv
    call operator.clean(t8)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 087 — method: two structs declare the same pub fn, and statics compose

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Room(floor i32)
struct Tower(height i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Room.create(f i32) Room:
    declare r Room
    t0 = attr r, 0 i32
    t1 = load f
    t0 = t1
    t2 = load r
    return t2
end
fn Room.zero() Room:
    t0 = call Room.create(0 i32)
    return t0
end
fn Room.level(f i32) i32:
    t0 = load f
    t1 = mul t0, 10 i32
    return t1
end
fn Room.depth(self &Room) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn Tower.create(h i32) Tower:
    declare t Tower
    t0 = attr t, 0 i32
    t1 = load h
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Room
    t2 = call Room.create(3 i32)
    a = t2
    declare b Tower
    t3 = call Tower.create(9 i32)
    b = t3
    t4 = array "room "
    t5 = attr a, 0 i32
    t6 = load t5
    t7 = array " tower "
    t8 = attr b, 0 i32
    t9 = load t8
    t10 = array "\n"
    t11 = format "%s%d%s%d%s", t4, t6, t7, t9, t10
    call io.out(t11)
    free t11
    t12 = array "zero "
    t13 = call Room.zero()
    declare zero.value Room
    zero.value = t13
    t14 = attr zero.value, 0 i32
    t15 = load t14
    t16 = array "\n"
    t17 = format "%s%d%s", t12, t15, t16
    call io.out(t17)
    free t17
    t18 = array "level "
    t19 = call Room.level(4 i32)
    t20 = array "\n"
    t21 = format "%s%d%s", t18, t19, t20
    call io.out(t21)
    free t21
    t22 = array "method "
    t23 = call Room.create(5 i32)
    declare create.value Room
    create.value = t23
    t24 = ref create.value
    t25 = call Room.depth(t24)
    t26 = array "\n"
    t27 = format "%s%d%s", t22, t25, t26
    call io.out(t27)
    free t27
    declare n i32
    t28 = call Room.create(2 i32)
    declare create.value Room
    create.value = t28
    t29 = ref create.value
    t30 = call Room.depth(t29)
    t31 = call Tower.create(1 i32)
    declare create.value Tower
    create.value = t31
    t32 = attr create.value, 0 i32
    t33 = load t32
    t34 = add t30, t33
    n = t34
    t35 = array "mixed "
    t36 = load n
    t37 = array "\n"
    t38 = format "%s%d%s", t35, t36, t37
    call io.out(t38)
    free t38
    t39 = ref os.argv
    call operator.clean(t39)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 088 — operator: operator + on two structs

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32, y i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Vec.create(a i32, b i32) Vec:
    declare v Vec
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = attr v, 1 i32
    t3 = load b
    t2 = t3
    t4 = load v
    return t4
end
fn operator+(left &Vec, other Vec) Vec:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = add t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = add t8, t10
    t12 = call Vec.create(t5, t11)
    return t12
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = call Vec.create(1 i32, 2 i32)
    a = t2
    declare b Vec
    t3 = call Vec.create(10 i32, 20 i32)
    b = t3
    declare c Vec
    t4 = ref a
    t5 = load b
    t6 = call operator+(t4, t5)
    c = t6
    t7 = array ""
    t8 = attr c, 0 i32
    t9 = load t8
    t10 = array " "
    t11 = attr c, 1 i32
    t12 = load t11
    t13 = array "\n"
    t14 = format "%s%d%s%d%s", t7, t9, t10, t12, t13
    call io.out(t14)
    free t14
    t15 = ref os.argv
    call operator.clean(t15)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 089 — operator: two overloads of + with different right-hand types

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Vec.create(a i32) Vec:
    declare v Vec
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = load v
    return t2
end
fn operator+(left &Vec, other Vec) Vec:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = add t2, t4
    t6 = call Vec.create(t5)
    return t6
end
fn operator+(left &Vec, n i32) Vec:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = add t2, t3
    t5 = call Vec.create(t4)
    return t5
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = call Vec.create(1 i32)
    a = t2
    declare b Vec
    t3 = call Vec.create(10 i32)
    b = t3
    t4 = array ""
    t5 = ref a
    t6 = load b
    t7 = call operator+(t5, t6)
    declare operator+.value Vec
    operator+.value = t7
    t8 = attr operator+.value, 0 i32
    t9 = load t8
    t10 = array " "
    t11 = ref a
    t12 = call operator+(t11, 5 i32)
    declare operator+.value Vec
    operator+.value = t12
    t13 = attr operator+.value, 0 i32
    t14 = load t13
    t15 = array "\n"
    t16 = format "%s%d%s%d%s", t4, t9, t10, t14, t15
    call io.out(t16)
    free t16
    t17 = ref os.argv
    call operator.clean(t17)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 090 — operator: operator == returning bool

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Vec.create(a i32) Vec:
    declare v Vec
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = load v
    return t2
end
fn operator==(left &Vec, other Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = eq t2, t4
    return t5
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = call Vec.create(3 i32)
    a = t2
    declare b Vec
    t3 = call Vec.create(3 i32)
    b = t3
    declare c Vec
    t4 = call Vec.create(9 i32)
    c = t4
    t5 = array ""
    t6 = ref a
    t7 = load b
    t8 = call operator==(t6, t7)
    t9 = array " "
    t10 = ref a
    t11 = load c
    t12 = call operator==(t10, t11)
    t13 = array "\n"
    t14 = format "%s%s%s%s%s", t5, t8, t9, t12, t13
    call io.out(t14)
    free t14
    t15 = ref os.argv
    call operator.clean(t15)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 091 — operator: indexing an array literal directly

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = array ""
    t3 = array [10 i32, 20 i32, 30 i32]
    t4 = access t3, 1 i32
    t5 = load t4
    t6 = array "\n"
    t7 = format "%s%d%s", t2, t5, t6
    call io.out(t7)
    free t7
    t8 = ref os.argv
    call operator.clean(t8)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 092 — operator: operators and a method on the same struct

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32, y i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Vec.create(a i32, b i32) Vec:
    declare v Vec
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = attr v, 1 i32
    t3 = load b
    t2 = t3
    t4 = load v
    return t4
end
fn Vec.show(self &Vec) void:
    t0 = array "("
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array ", "
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = array ")\n"
    t9 = format "%s%d%s%d%s", t0, t3, t4, t7, t8
    call io.out(t9)
    free t9
    return
end
fn operator+(left &Vec, other Vec) Vec:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = add t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = add t8, t10
    t12 = call Vec.create(t5, t11)
    return t12
end
fn operator==(left &Vec, other Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = eq t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = eq t8, t10
    t12 = and t5, t11
    return t12
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = call Vec.create(1 i32, 2 i32)
    a = t2
    declare b Vec
    t3 = call Vec.create(10 i32, 20 i32)
    b = t3
    declare c Vec
    t4 = ref a
    t5 = load b
    t6 = call operator+(t4, t5)
    c = t6
    t7 = ref c
    call Vec.show(t7)
    t8 = array "a == a  "
    t9 = ref a
    t10 = load a
    t11 = call operator==(t9, t10)
    t12 = array "\n"
    t13 = format "%s%s%s", t8, t11, t12
    call io.out(t13)
    free t13
    t14 = array "a == b  "
    t15 = ref a
    t16 = load b
    t17 = call operator==(t15, t16)
    t18 = array "\n"
    t19 = format "%s%s%s", t14, t17, t18
    call io.out(t19)
    free t19
    t20 = ref a
    t21 = load b
    t22 = call operator+(t20, t21)
    declare operator+.value Vec
    operator+.value = t22
    t23 = ref operator+.value
    call Vec.show(t23)
    t24 = ref os.argv
    call operator.clean(t24)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 093 — ownership: operator = taking the other side by value

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = ref os.argv
    call operator.clean(t2)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 094 — operator: operator = copies on declaration and on reassignment

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32, tag i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator=(left &Vec, other &Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load other
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t6 = 99 i32
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = attr a, 0 i32
    t2 = 5 i32
    declare b Vec
    t3 = ref a
    declare copy Vec
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    b = t5
    t6 = array "decl   "
    t7 = attr b, 0 i32
    t8 = load t7
    t9 = array " "
    t10 = attr b, 1 i32
    t11 = load t10
    t12 = array "\n"
    t13 = format "%s%d%s%d%s", t6, t8, t9, t11, t12
    call io.out(t13)
    free t13
    declare c Vec
    t14 = ref a
    declare copy Vec
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    c = t16
    t17 = array "assign "
    t18 = attr c, 0 i32
    t19 = load t18
    t20 = array " "
    t21 = attr c, 1 i32
    t22 = load t21
    t23 = array "\n"
    t24 = format "%s%d%s%d%s", t17, t19, t20, t22, t23
    call io.out(t24)
    free t24
    t25 = ref os.argv
    call operator.clean(t25)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 095 — operator: compound assignment operators

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator+=(left &Vec, other Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = attr other, 0 i32
    t6 = load t5
    t7 = add t4, t6
    t1 = t7
    return
end
fn operator-=(left &Vec, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = sub t4, t5
    t1 = t6
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = attr a, 0 i32
    t2 = 10 i32
    declare b Vec
    t3 = attr b, 0 i32
    t3 = 4 i32
    t4 = ref a
    t5 = load b
    call operator+=(t4, t5)
    t6 = array "after += "
    t7 = attr a, 0 i32
    t8 = load t7
    t9 = array "\n"
    t10 = format "%s%d%s", t6, t8, t9
    call io.out(t10)
    free t10
    t11 = ref a
    call operator-=(t11, 3 i32)
    t12 = array "after -= "
    t13 = attr a, 0 i32
    t14 = load t13
    t15 = array "\n"
    t16 = format "%s%d%s", t12, t14, t15
    call io.out(t16)
    free t16
    t17 = ref os.argv
    call operator.clean(t17)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 096 — operator: every operator on one struct, and = from an i32 overload

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32, y i32, tag i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Vec.create(a i32, b i32) Vec:
    declare v Vec
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = attr v, 1 i32
    t3 = load b
    t2 = t3
    t4 = load v
    return t4
end
fn Vec.show(self &Vec) void:
    t0 = array "("
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array ", "
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = array ") tag "
    t9 = load self
    t10 = attr t9, 2 i32
    t11 = load t10
    t12 = array "\n"
    t13 = format "%s%d%s%d%s%d%s", t0, t3, t4, t7, t8, t11, t12
    call io.out(t13)
    free t13
    return
end
fn operator+(left &Vec, other Vec) Vec:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = add t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = add t8, t10
    t12 = call Vec.create(t5, t11)
    return t12
end
fn operator+(left &Vec, n i32) Vec:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = add t2, t3
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = load n
    t9 = add t7, t8
    t10 = call Vec.create(t4, t9)
    return t10
end
fn operator==(left &Vec, other Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = eq t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = eq t8, t10
    t12 = and t5, t11
    return t12
end
fn operator=(left &Vec, other &Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load other
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load other
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t11 = 99 i32
    return
end
fn operator+=(left &Vec, other Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = attr other, 0 i32
    t6 = load t5
    t7 = add t4, t6
    t1 = t7
    t8 = load left
    t9 = attr t8, 1 i32
    t10 = load left
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = attr other, 1 i32
    t14 = load t13
    t15 = add t12, t14
    t9 = t15
    return
end
fn operator-=(left &Vec, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = sub t4, t5
    t1 = t6
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load n
    t13 = sub t11, t12
    t8 = t13
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = call Vec.create(1 i32, 2 i32)
    a = t2
    declare b Vec
    t3 = call Vec.create(10 i32, 20 i32)
    b = t3
    declare c Vec
    t4 = ref a
    t5 = ref b
    declare copy Vec
    t6 = ref copy
    call operator=(t6, t5)
    t7 = load copy
    t8 = call operator+(t4, t7)
    c = t8
    t9 = ref c
    call Vec.show(t9)
    declare d Vec
    t10 = ref a
    t11 = call operator+(t10, 5 i32)
    d = t11
    t12 = ref d
    call Vec.show(t12)
    t13 = array "a == a  "
    t14 = ref a
    t15 = ref a
    declare copy Vec
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = call operator==(t14, t17)
    t19 = array "\n"
    t20 = format "%s%s%s", t13, t18, t19
    call io.out(t20)
    free t20
    t21 = array "a == b  "
    t22 = ref a
    t23 = ref b
    declare copy Vec
    t24 = ref copy
    call operator=(t24, t23)
    t25 = load copy
    t26 = call operator==(t22, t25)
    t27 = array "\n"
    t28 = format "%s%s%s", t21, t26, t27
    call io.out(t28)
    free t28
    t29 = ref a
    t30 = ref b
    declare copy Vec
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = call operator+(t29, t32)
    declare operator+.value Vec
    operator+.value = t33
    t34 = ref operator+.value
    call Vec.show(t34)
    declare e Vec
    t35 = ref a
    declare copy Vec
    t36 = ref copy
    call operator=(t36, t35)
    t37 = load copy
    e = t37
    t38 = ref e
    call Vec.show(t38)
    declare f Vec
    t39 = ref a
    declare copy Vec
    t40 = ref copy
    call operator=(t40, t39)
    t41 = load copy
    f = t41
    t42 = ref f
    call Vec.show(t42)
    declare g Vec
    t43 = call Vec.create(10 i32, 10 i32)
    g = t43
    t44 = ref g
    t45 = ref b
    declare copy Vec
    t46 = ref copy
    call operator=(t46, t45)
    t47 = load copy
    call operator+=(t44, t47)
    t48 = ref g
    call Vec.show(t48)
    t49 = ref g
    call operator-=(t49, 3 i32)
    t50 = ref g
    call Vec.show(t50)
    t51 = ref os.argv
    call operator.clean(t51)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 097 — operator: every overloadable operator on one struct

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec2(x i32, y i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Vec2.create(a i32, b i32) Vec2:
    declare v Vec2
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = attr v, 1 i32
    t3 = load b
    t2 = t3
    t4 = load v
    return t4
end
fn Vec2.taxicab(self &Vec2) i32:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = call Vec2.abs(t1, t4)
    t6 = load self
    t7 = ref t6
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load t9
    t11 = call Vec2.abs(t7, t10)
    t12 = add t5, t11
    return t12
end
fn Vec2.abs(self &Vec2, n i32) i32:
    if:
        t0 = load n
        t1 = lt t0, 0 i32
    then t1:
        t2 = load n
        t3 = sub 0 i32, t2
        return t3
    end
    t4 = load n
    return t4
end
fn Vec2.show(self &Vec2, label i8[]) void:
    t0 = array ""
    t1 = load label
    t2 = array "("
    t3 = load self
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = array ", "
    t7 = load self
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = array ")\n"
    t11 = format "%s%s%s%d%s%d%s", t0, t1, t2, t5, t6, t9, t10
    call io.out(t11)
    free t11
    return
end
fn operator+(left &Vec2, other Vec2) Vec2:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = add t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = add t8, t10
    t12 = call Vec2.create(t5, t11)
    return t12
end
fn operator-(left &Vec2, other Vec2) Vec2:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = sub t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = sub t8, t10
    t12 = call Vec2.create(t5, t11)
    return t12
end
fn operator*(left &Vec2, n i32) Vec2:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = mul t2, t3
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = load n
    t9 = mul t7, t8
    t10 = call Vec2.create(t4, t9)
    return t10
end
fn operator/(left &Vec2, n i32) Vec2:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = div t2, t3
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = load n
    t9 = div t7, t8
    t10 = call Vec2.create(t4, t9)
    return t10
end
fn operator%(left &Vec2, n i32) Vec2:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = mod t2, t3
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = load n
    t9 = mod t7, t8
    t10 = call Vec2.create(t4, t9)
    return t10
end
fn operator==(left &Vec2, other Vec2) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = eq t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = eq t8, t10
    t12 = and t5, t11
    return t12
end
fn operator!=(left &Vec2, other Vec2) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = nq t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = nq t8, t10
    t12 = or t5, t11
    return t12
end
fn operator<(left &Vec2, other Vec2) u1:
    t0 = load left
    t1 = ref t0
    t2 = call Vec2.taxicab(t1)
    t3 = ref other
    t4 = call Vec2.taxicab(t3)
    t5 = lt t2, t4
    return t5
end
fn operator>(left &Vec2, other Vec2) u1:
    t0 = load left
    t1 = ref t0
    t2 = call Vec2.taxicab(t1)
    t3 = ref other
    t4 = call Vec2.taxicab(t3)
    t5 = gt t2, t4
    return t5
end
fn operator<=(left &Vec2, other Vec2) u1:
    t0 = load left
    t1 = ref t0
    t2 = call Vec2.taxicab(t1)
    t3 = ref other
    t4 = call Vec2.taxicab(t3)
    t5 = le t2, t4
    return t5
end
fn operator>=(left &Vec2, other Vec2) u1:
    t0 = load left
    t1 = ref t0
    t2 = call Vec2.taxicab(t1)
    t3 = ref other
    t4 = call Vec2.taxicab(t3)
    t5 = ge t2, t4
    return t5
end
fn operator=(left &Vec2, other &Vec2) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load other
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load other
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    return
end
fn operator+=(left &Vec2, other Vec2) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = attr other, 0 i32
    t6 = load t5
    t7 = add t4, t6
    t1 = t7
    t8 = load left
    t9 = attr t8, 1 i32
    t10 = load left
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = attr other, 1 i32
    t14 = load t13
    t15 = add t12, t14
    t9 = t15
    return
end
fn operator-=(left &Vec2, other Vec2) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = attr other, 0 i32
    t6 = load t5
    t7 = sub t4, t6
    t1 = t7
    t8 = load left
    t9 = attr t8, 1 i32
    t10 = load left
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = attr other, 1 i32
    t14 = load t13
    t15 = sub t12, t14
    t9 = t15
    return
end
fn operator*=(left &Vec2, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = mul t4, t5
    t1 = t6
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load n
    t13 = mul t11, t12
    t8 = t13
    return
end
fn operator/=(left &Vec2, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = div t4, t5
    t1 = t6
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load n
    t13 = div t11, t12
    t8 = t13
    return
end
fn operator%=(left &Vec2, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = mod t4, t5
    t1 = t6
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load n
    t13 = mod t11, t12
    t8 = t13
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec2
    t2 = call Vec2.create(9 i32, 12 i32)
    a = t2
    declare b Vec2
    t3 = call Vec2.create(2 i32, 3 i32)
    b = t3
    t4 = ref a
    t5 = ref b
    declare copy Vec2
    t6 = ref copy
    call operator=(t6, t5)
    t7 = load copy
    t8 = call operator+(t4, t7)
    declare operator+.value Vec2
    operator+.value = t8
    t9 = ref operator+.value
    t10 = array "a + b   "
    call Vec2.show(t9, t10)
    t11 = ref a
    t12 = ref b
    declare copy Vec2
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = call operator-(t11, t14)
    declare operator-.value Vec2
    operator-.value = t15
    t16 = ref operator-.value
    t17 = array "a - b   "
    call Vec2.show(t16, t17)
    t18 = ref a
    t19 = call operator*(t18, 3 i32)
    declare operator*.value Vec2
    operator*.value = t19
    t20 = ref operator*.value
    t21 = array "a * 3   "
    call Vec2.show(t20, t21)
    t22 = ref a
    t23 = call operator/(t22, 2 i32)
    declare operator/.value Vec2
    operator/.value = t23
    t24 = ref operator/.value
    t25 = array "a / 2   "
    call Vec2.show(t24, t25)
    t26 = ref a
    t27 = call operator%(t26, 4 i32)
    declare operator%.value Vec2
    operator%.value = t27
    t28 = ref operator%.value
    t29 = array "a mod 4 "
    call Vec2.show(t28, t29)
    t30 = array "== "
    t31 = ref a
    t32 = ref b
    declare copy Vec2
    t33 = ref copy
    call operator=(t33, t32)
    t34 = load copy
    t35 = call operator==(t31, t34)
    t36 = array "  != "
    t37 = ref a
    t38 = ref b
    declare copy Vec2
    t39 = ref copy
    call operator=(t39, t38)
    t40 = load copy
    t41 = call operator!=(t37, t40)
    t42 = array "\n"
    t43 = format "%s%s%s%s%s", t30, t35, t36, t41, t42
    call io.out(t43)
    free t43
    t44 = array "<  "
    t45 = ref a
    t46 = ref b
    declare copy Vec2
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    t49 = call operator<(t45, t48)
    t50 = array "  >  "
    t51 = ref a
    t52 = ref b
    declare copy Vec2
    t53 = ref copy
    call operator=(t53, t52)
    t54 = load copy
    t55 = call operator>(t51, t54)
    t56 = array "\n"
    t57 = format "%s%s%s%s%s", t44, t49, t50, t55, t56
    call io.out(t57)
    free t57
    t58 = array "<= "
    t59 = ref a
    t60 = ref b
    declare copy Vec2
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = call operator<=(t59, t62)
    t64 = array "  >= "
    t65 = ref a
    t66 = ref b
    declare copy Vec2
    t67 = ref copy
    call operator=(t67, t66)
    t68 = load copy
    t69 = call operator>=(t65, t68)
    t70 = array "\n"
    t71 = format "%s%s%s%s%s", t58, t63, t64, t69, t70
    call io.out(t71)
    free t71
    declare c Vec2
    t72 = call Vec2.create(0 i32, 0 i32)
    c = t72
    t73 = ref a
    declare copy Vec2
    t74 = ref copy
    call operator=(t74, t73)
    t75 = load copy
    c = t75
    t76 = ref c
    t77 = array "c = a    "
    call Vec2.show(t76, t77)
    t78 = ref c
    t79 = ref b
    declare copy Vec2
    t80 = ref copy
    call operator=(t80, t79)
    t81 = load copy
    call operator+=(t78, t81)
    t82 = ref c
    t83 = array "c += b   "
    call Vec2.show(t82, t83)
    t84 = ref c
    t85 = ref b
    declare copy Vec2
    t86 = ref copy
    call operator=(t86, t85)
    t87 = load copy
    call operator-=(t84, t87)
    t88 = ref c
    t89 = array "c -= b   "
    call Vec2.show(t88, t89)
    t90 = ref c
    call operator*=(t90, 2 i32)
    t91 = ref c
    t92 = array "c *= 2   "
    call Vec2.show(t91, t92)
    t93 = ref c
    call operator/=(t93, 3 i32)
    t94 = ref c
    t95 = array "c /= 3   "
    call Vec2.show(t94, t95)
    t96 = ref c
    call operator%=(t96, 5 i32)
    t97 = ref c
    t98 = array "c %= 5   "
    call Vec2.show(t97, t98)
    if:
        t99 = ref a
        t100 = ref b
        declare copy Vec2
        t101 = ref copy
        call operator=(t101, t100)
        t102 = load copy
        t103 = call operator>(t99, t102)
    then t103:
        t104 = array "a is longer\n"
        call io.out(t104)
    end
    declare n i32
    n = 0 i32
    declare d Vec2
    t105 = call Vec2.create(1 i32, 1 i32)
    d = t105
    while:
        t106 = ref d
        t107 = ref a
        declare copy Vec2
        t108 = ref copy
        call operator=(t108, t107)
        t109 = load copy
        t110 = call operator<(t106, t109)
    then t110:
        t111 = ref d
        t112 = ref b
        declare copy Vec2
        t113 = ref copy
        call operator=(t113, t112)
        t114 = load copy
        call operator+=(t111, t114)
        t115 = load n
        t116 = add t115, 1 i32
        n = t116
    end
    t117 = array "steps to pass a: "
    t118 = load n
    t119 = array "\n"
    t120 = format "%s%d%s", t117, t118, t119
    call io.out(t120)
    free t120
    t121 = ref os.argv
    call operator.clean(t121)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 098 — operator: compound bitwise assignment overloads

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Flags(bits i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator&=(left &Flags, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = and t4, t5
    t1 = t6
    return
end
fn operator|=(left &Flags, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = or t4, t5
    t1 = t6
    return
end
fn operator^=(left &Flags, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = xor t4, t5
    t1 = t6
    return
end
fn operator<<=(left &Flags, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = shl t4, t5
    t1 = t6
    return
end
fn operator>>=(left &Flags, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load n
    t6 = shr t4, t5
    t1 = t6
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare f Flags
    t2 = attr f, 0 i32
    t2 = 12 i32
    t3 = ref f
    call operator&=(t3, 10 i32)
    t4 = array ""
    t5 = attr f, 0 i32
    t6 = load t5
    t7 = array " "
    t8 = format "%s%d%s", t4, t6, t7
    call io.out(t8)
    free t8
    t9 = ref f
    call operator|=(t9, 3 i32)
    t10 = array ""
    t11 = attr f, 0 i32
    t12 = load t11
    t13 = array " "
    t14 = format "%s%d%s", t10, t12, t13
    call io.out(t14)
    free t14
    t15 = ref f
    call operator^=(t15, 5 i32)
    t16 = array ""
    t17 = attr f, 0 i32
    t18 = load t17
    t19 = array " "
    t20 = format "%s%d%s", t16, t18, t19
    call io.out(t20)
    free t20
    t21 = ref f
    call operator<<=(t21, 2 i32)
    t22 = array ""
    t23 = attr f, 0 i32
    t24 = load t23
    t25 = array " "
    t26 = format "%s%d%s", t22, t24, t25
    call io.out(t26)
    free t26
    t27 = ref f
    call operator>>=(t27, 1 i32)
    t28 = array ""
    t29 = attr f, 0 i32
    t30 = load t29
    t31 = array "\n"
    t32 = format "%s%d%s", t28, t30, t31
    call io.out(t32)
    free t32
    t33 = ref os.argv
    call operator.clean(t33)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 099 — operator: operator drop declares a destructor named Vec.drop

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator.clean(value &Vec) void:
    t0 = array "dropping "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare v Vec
    t2 = attr v, 0 i32
    t2 = 7 i32
    t3 = array "done\n"
    call io.out(t3)
    t4 = ref v
    call operator.clean(t4)
    t5 = ref os.argv
    call operator.clean(t5)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 100 — operator: operator drop beside operator = does not warn

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Vec(x i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator.clean(value &Vec) void:
    t0 = array "drop "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Vec
    t2 = attr a, 0 i32
    t2 = 5 i32
    t3 = array "done\n"
    call io.out(t3)
    t4 = ref a
    call operator.clean(t4)
    t5 = ref os.argv
    call operator.clean(t5)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 101 — operator: a destructor fires on break and on continue

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Tag(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Tag.create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn operator.clean(value &Tag) void:
    t0 = array "drop "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = lt t2, 3 i32
    then t3:
        declare b Tag
        t4 = load i
        t5 = add 100 i32, t4
        t6 = call Tag.create(t5)
        b = t6
        if:
            t7 = load i
            t8 = eq t7, 1 i32
        then t8:
            t9 = ref b
            call operator.clean(t9)
            break
        end
        t10 = load i
        t11 = add t10, 1 i32
        i = t11
        t12 = ref b
        call operator.clean(t12)
    end
    t13 = array "after break\n"
    call io.out(t13)
    declare k i32
    k = 0 i32
    while:
        t14 = load k
        t15 = lt t14, 2 i32
    then t15:
        declare c Tag
        t16 = load k
        t17 = add 200 i32, t16
        t18 = call Tag.create(t17)
        c = t18
        t19 = load k
        t20 = add t19, 1 i32
        k = t20
        t21 = ref c
        call operator.clean(t21)
        continue
    end
    t22 = array "after continue\n"
    call io.out(t22)
    t23 = ref os.argv
    call operator.clean(t23)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 102 — operator: drop on fall-through: an if block, each iteration, reverse order

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Tag(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Tag.create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn operator.clean(value &Tag) void:
    t0 = array "drop "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    if:
        t2 = lt 1 i32, 2 i32
    then t2:
        declare x Tag
        t3 = call Tag.create(1 i32)
        x = t3
        t4 = array "inside\n"
        call io.out(t4)
        t5 = ref x
        call operator.clean(t5)
    end
    t6 = array "after if\n"
    call io.out(t6)
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 3 i32
    then t8:
        declare y Tag
        t9 = load i
        t10 = add 10 i32, t9
        t11 = call Tag.create(t10)
        y = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
        t14 = ref y
        call operator.clean(t14)
    end
    t15 = array "after loop\n"
    call io.out(t15)
    declare p Tag
    t16 = call Tag.create(7 i32)
    p = t16
    declare q Tag
    t17 = call Tag.create(8 i32)
    q = t17
    t18 = array "end of main\n"
    call io.out(t18)
    t19 = ref q
    call operator.clean(t19)
    t20 = ref p
    call operator.clean(t20)
    t21 = ref os.argv
    call operator.clean(t21)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 103 — operator: a struct drops the structs it owns, at any depth, but not what it borrows

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Res(id i32)
struct L3(res Res)
struct L2(inner L3)
struct Owner(mid L2, also Res, borrowed &Res)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Res.create(n i32) Res:
    declare r Res
    t0 = attr r, 0 i32
    t1 = load n
    t0 = t1
    t2 = load r
    return t2
end
fn operator.clean(value &Res) void:
    if:
        t0 = load value
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = nq t2, 0 i32
    then t3:
        t4 = array "drop "
        t5 = load value
        t6 = attr t5, 0 i32
        t7 = load t6
        t8 = array "\n"
        t9 = format "%s%d%s", t4, t7, t8
        call io.out(t9)
        free t9
    end
    return
end
fn Owner.create() Owner:
    declare o Owner
    t0 = attr o, 0 i32
    t1 = attr t0, 0 i32
    t2 = attr t1, 0 i32
    t3 = call Res.create(3 i32)
    t4 = attr o, 0 i32
    t5 = attr t4, 0 i32
    t6 = attr t5, 0 i32
    t7 = ref t6
    call operator.clean(t7)
    t2 = t3
    t8 = attr o, 1 i32
    t9 = call Res.create(1 i32)
    t10 = attr o, 1 i32
    t11 = ref t10
    call operator.clean(t11)
    t8 = t9
    t12 = load o
    return t12
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare lent Res
    t2 = call Res.create(9 i32)
    lent = t2
    declare o Owner
    t3 = call Owner.create()
    o = t3
    t4 = attr o, 2 i32
    t5 = ref lent
    t4 = t5
    t6 = array "built\n"
    call io.out(t6)
    t7 = attr o, 1 i32
    t8 = ref t7
    call operator.clean(t8)
    t9 = attr o, 0 i32
    t10 = attr t9, 0 i32
    t11 = attr t10, 0 i32
    t12 = ref t11
    call operator.clean(t12)
    t13 = ref lent
    call operator.clean(t13)
    t14 = ref os.argv
    call operator.clean(t14)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 104 — variable: a global struct is initialised and dropped like a local

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Counter(hits i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
global tally Counter
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Counter.create(n i32) Counter:
    declare c Counter
    t0 = attr c, 0 i32
    t1 = load n
    t0 = t1
    t2 = load c
    return t2
end
fn Counter.bump(self &Counter) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = add t2, 1 i32
    t1 = t3
    return
end
fn operator.clean(value &Counter) void:
    t0 = array "DROP at "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn touch() void:
    t0 = ref tally
    call Counter.bump(t0)
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = call Counter.create(10 i32)
    tally = t2
    t3 = array "start "
    t4 = attr tally, 0 i32
    t5 = load t4
    t6 = array "\n"
    t7 = format "%s%d%s", t3, t5, t6
    call io.out(t7)
    free t7
    call touch()
    call touch()
    t8 = array "after "
    t9 = attr tally, 0 i32
    t10 = load t9
    t11 = array "\n"
    t12 = format "%s%d%s", t8, t10, t11
    call io.out(t12)
    free t12
    t13 = ref tally
    call operator.clean(t13)
    t14 = ref os.argv
    call operator.clean(t14)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 105 — variable: a global is dropped on an early return too

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Res(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
global a Res
global b Res
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Res.create(n i32) Res:
    declare r Res
    t0 = attr r, 0 i32
    t1 = load n
    t0 = t1
    t2 = load r
    return t2
end
fn operator.clean(value &Res) void:
    t0 = array "DROP "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = call Res.create(1 i32)
    a = t2
    t3 = call Res.create(2 i32)
    b = t3
    t4 = array "body\n"
    call io.out(t4)
    if:
        t5 = lt 1 i32, 2 i32
    then t5:
        t6 = array "early\n"
        call io.out(t6)
        t7 = ref b
        call operator.clean(t7)
        t8 = ref a
        call operator.clean(t8)
        t9 = ref os.argv
        call operator.clean(t9)
        return 0 i32
    end
    t10 = array "unreachable\n"
    call io.out(t10)
    t11 = ref b
    call operator.clean(t11)
    t12 = ref a
    call operator.clean(t12)
    t13 = ref os.argv
    call operator.clean(t13)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 106 — operator: return unwinds every scope, and keeps the returned local

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Tag(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Tag.create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn operator.clean(value &Tag) void:
    t0 = array "drop "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn early() i32:
    declare a Tag
    t0 = call Tag.create(1 i32)
    a = t0
    if:
        t1 = lt 1 i32, 2 i32
    then t1:
        declare b Tag
        t2 = call Tag.create(10 i32)
        b = t2
        t3 = ref b
        call operator.clean(t3)
        t4 = ref a
        call operator.clean(t4)
        return 7 i32
    end
    t5 = ref a
    call operator.clean(t5)
    return 0 i32
end
fn giveback() Tag:
    declare t Tag
    t0 = call Tag.create(99 i32)
    t = t0
    t1 = load t
    return t1
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare r i32
    t2 = call early()
    r = t2
    t3 = array "early "
    t4 = load r
    t5 = array "\n"
    t6 = format "%s%d%s", t3, t4, t5
    call io.out(t6)
    free t6
    declare g Tag
    t7 = call giveback()
    g = t7
    t8 = array "g.id "
    t9 = attr g, 0 i32
    t10 = load t9
    t11 = array "\n"
    t12 = format "%s%d%s", t8, t10, t11
    call io.out(t12)
    free t12
    t13 = ref g
    call operator.clean(t13)
    t14 = ref os.argv
    call operator.clean(t14)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 107 — operator: a temporary is destroyed at the end of its statement

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Plain(x i32)
struct R(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Plain.create(n i32) Plain:
    declare p Plain
    t0 = attr p, 0 i32
    t1 = load n
    t0 = t1
    t2 = load p
    return t2
end
fn R.create(n i32) R:
    declare r R
    t0 = attr r, 0 i32
    t1 = load n
    t0 = t1
    t2 = load r
    return t2
end
fn R.show(self &R) void:
    t0 = array "show "
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn operator=(left &R, other &R) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load other
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn operator+(left &R, other R) R:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = add t2, t4
    t6 = call R.create(t5)
    t7 = ref other
    call operator.clean(t7)
    return t6
end
fn operator.clean(value &R) void:
    t0 = array "DROP "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn via_return(a R, b R) i32:
    t0 = ref a
    t1 = ref b
    declare copy R
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    t4 = call operator+(t0, t3)
    declare operator+.value R
    operator+.value = t4
    t5 = attr operator+.value, 0 i32
    t6 = load t5
    t7 = ref operator+.value
    call operator.clean(t7)
    t8 = ref b
    call operator.clean(t8)
    t9 = ref a
    call operator.clean(t9)
    return t6
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a R
    t2 = call R.create(1 i32)
    a = t2
    declare b R
    t3 = call R.create(2 i32)
    b = t3
    t4 = ref a
    t5 = ref b
    declare copy R
    t6 = ref copy
    call operator=(t6, t5)
    t7 = load copy
    t8 = call operator+(t4, t7)
    declare operator+.value R
    operator+.value = t8
    t9 = ref operator+.value
    call R.show(t9)
    t10 = ref operator+.value
    call operator.clean(t10)
    t11 = array "--\n"
    call io.out(t11)
    t12 = array ""
    t13 = ref a
    t14 = ref b
    declare copy R
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call operator+(t13, t16)
    declare operator+.value R
    operator+.value = t17
    t18 = attr operator+.value, 0 i32
    t19 = load t18
    t20 = array "\n"
    t21 = format "%s%d%s", t12, t19, t20
    call io.out(t21)
    free t21
    t22 = ref operator+.value
    call operator.clean(t22)
    t23 = array "--\n"
    call io.out(t23)
    t24 = ref a
    t25 = ref b
    declare copy R
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = call operator+(t24, t27)
    declare operator+.value R
    operator+.value = t28
    t29 = ref operator+.value
    t30 = ref a
    declare copy R
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = call operator+(t29, t32)
    declare operator+.value R
    operator+.value = t33
    t34 = ref operator+.value
    call R.show(t34)
    t35 = ref operator+.value
    call operator.clean(t35)
    t36 = ref operator+.value
    call operator.clean(t36)
    t37 = array "--\n"
    call io.out(t37)
    declare i i32
    i = 0 i32
    while:
        t38 = load i
        t39 = lt t38, 2 i32
    then t39:
        t40 = ref a
        t41 = ref b
        declare copy R
        t42 = ref copy
        call operator=(t42, t41)
        t43 = load copy
        t44 = call operator+(t40, t43)
        declare operator+.value R
        operator+.value = t44
        t45 = ref operator+.value
        call R.show(t45)
        t46 = ref operator+.value
        call operator.clean(t46)
        t47 = load i
        t48 = add t47, 1 i32
        i = t48
    end
    t49 = array "--\n"
    call io.out(t49)
    t50 = array ""
    t51 = ref a
    declare copy R
    t52 = ref copy
    call operator=(t52, t51)
    t53 = load copy
    t54 = ref b
    declare copy R
    t55 = ref copy
    call operator=(t55, t54)
    t56 = load copy
    t57 = call via_return(t53, t56)
    t58 = array "\n"
    t59 = format "%s%d%s", t50, t57, t58
    call io.out(t59)
    free t59
    t60 = array "--\n"
    call io.out(t60)
    t61 = array ""
    t62 = call R.create(9 i32)
    declare create.value R
    create.value = t62
    t63 = attr create.value, 0 i32
    t64 = load t63
    t65 = array "\n"
    t66 = format "%s%d%s", t61, t64, t65
    call io.out(t66)
    free t66
    t67 = ref create.value
    call operator.clean(t67)
    t68 = array "--\n"
    call io.out(t68)
    t69 = array ""
    t70 = call Plain.create(7 i32)
    declare create.value Plain
    create.value = t70
    t71 = attr create.value, 0 i32
    t72 = load t71
    t73 = array "\n"
    t74 = format "%s%d%s", t69, t72, t73
    call io.out(t74)
    free t74
    t75 = array "end\n"
    call io.out(t75)
    t76 = ref b
    call operator.clean(t76)
    t77 = ref a
    call operator.clean(t77)
    t78 = ref os.argv
    call operator.clean(t78)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 108 — operator: copying a struct with drop needs operator =

```ucg
```

## 109 — operator: passing a struct with drop by value

```ucg
```

## 110 — struct: a plain fn drop() is a normal method, only operator drop runs by itself

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Plain(id i32)
struct Owned(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Plain.clean(self &Plain) void:
    t0 = array "plain drop "
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn operator.clean(value &Owned) void:
    t0 = array "owned drop "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare p Plain
    t2 = attr p, 0 i32
    t2 = 1 i32
    declare o Owned
    t3 = attr o, 0 i32
    t3 = 2 i32
    t4 = ref p
    call Plain.clean(t4)
    t5 = ref o
    call operator.clean(t5)
    t6 = ref os.argv
    call operator.clean(t6)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 111 — operator: drop runs at the end of blocks, on continue, and not on a returned local

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Noisy(id i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
struct Array<i32>(data i32[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator.clean(value &Noisy) void:
    t0 = array "drop "
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn make(id i32) Noisy:
    declare n Noisy
    t0 = attr n, 0 i32
    t1 = load id
    t0 = t1
    t2 = load n
    return t2
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Noisy
    t2 = call make(1 i32)
    a = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 3 i32
    then t4:
        declare b Noisy
        t5 = attr b, 0 i32
        t6 = load i
        t7 = add 10 i32, t6
        t5 = t7
        t8 = load i
        t9 = add t8, 1 i32
        i = t9
        if:
            t10 = load i
            t11 = eq t10, 2 i32
        then t11:
            t12 = ref b
            call operator.clean(t12)
            continue
        end
        t13 = array "loop "
        t14 = load i
        t15 = array "\n"
        t16 = format "%s%d%s", t13, t14, t15
        call io.out(t16)
        free t16
        t17 = ref b
        call operator.clean(t17)
    end
    if:
        t18 = attr a, 0 i32
        t19 = load t18
        t20 = eq t19, 1 i32
    then t20:
        declare c Noisy
        t21 = attr c, 0 i32
        t21 = 5 i32
        t22 = ref c
        call operator.clean(t22)
    end
    declare x Array<i32>
    t23 = ref x
    call Array<i32>.push(t23, 4 i32)
    declare y Array<i32>
    t24 = ref x
    declare copy Array<i32>
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    y = t26
    t27 = ref y
    call Array<i32>.push(t27, 5 i32)
    t28 = array ""
    t29 = attr x, 1 i32
    t30 = load t29
    t31 = array " "
    t32 = attr y, 1 i32
    t33 = load t32
    t34 = array " "
    t35 = ref y
    t36 = call operator[](t35, 1 i32)
    t37 = load t36
    t38 = load t36
    t39 = array "\n"
    t40 = format "%s%d%s%d%s%d%s", t28, t30, t31, t33, t34, t38, t39
    call io.out(t40)
    free t40
    t41 = ref y
    call operator.clean(t41)
    t42 = ref x
    call operator.clean(t42)
    t43 = ref a
    call operator.clean(t43)
    t44 = ref os.argv
    call operator.clean(t44)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<i32>.push(self &Array<i32>, value i32) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<i32>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = load value
    t20 = t21
    t22 = load self
    t23 = attr t22, 1 i32
    t24 = load t23
    t25 = add t24, 1 i32
    t23 = t25
    return
end
fn Array<i32>.reserve(self &Array<i32>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<i32>.alloc(t5)
    declare alloc.value Mem<i32>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<i32>.ok
        declare grown &i32[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<i32>.copy(t18, t21, t24)
            declare copy.value Mem<i32>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<i32>.ok
                declare p &i32[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<i32>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<i32>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<i32>.clear(self &Array<i32>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator=(left &Array<i32>, right &Array<i32>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<i32>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        t12 = load left
        t13 = ref t12
        t14 = load right
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = load left
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = access t16, t19
        t21 = load t20
        call Array<i32>.push(t13, t21)
    end
    return
end
fn operator[](list &Array<i32>, index i32) &i32:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<i32>) void:
    t0 = load list
    t1 = ref t0
    call Array<i32>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<i32>.alloc(count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i32>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i32>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i32
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<i32>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i32>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i32>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i32>.ok
    t20 = load raw
    t21 = cast t20 to i32[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<i32>.copy(dst i32[], src i32[], count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<i32>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i32>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i32
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<i32>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i32>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<i32>.release(data i32[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 112 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Text(data i8[], size i32, capacity i32, label i8[], words i32)
struct Title(data i8[], size i32, capacity i32, label i8[], words i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Text.push(self &Text, value i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Text.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = load value
    t20 = t21
    t22 = load self
    t23 = attr t22, 1 i32
    t24 = load t23
    t25 = add t24, 1 i32
    t23 = t25
    return
end
fn Text.reserve(self &Text, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Text.name(self &Text) i8[]:
    t0 = load self
    t1 = attr t0, 3 i32
    t2 = load t1
    return t2
end
fn Text.shout(self &Text) Text:
    declare res Text
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load self
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = lt t0, t3
    then t4:
        declare c i8
        t5 = load self
        t6 = ref t5
        t7 = cast t6 to &Array<char>
        t8 = load i
        t9 = call operator[](t7, t8)
        t10 = load t9
        t11 = load t9
        c = t11
        if:
            t12 = load c
            t13 = ge t12, 97 i8
            t14 = load c
            t15 = le t14, 122 i8
            t16 = and t13, t15
        then t16:
            t17 = load c
            t18 = cast t17 to i32
            t19 = sub t18, 32 i32
            t20 = cast t19 to i8
            c = t20
        end
        t21 = ref res
        t22 = load c
        call Text.push(t21, t22)
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    t25 = load res
    return t25
end
fn Title.push(self &Title, value i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Title.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = load value
    t20 = t21
    t22 = load self
    t23 = attr t22, 1 i32
    t24 = load t23
    t25 = add t24, 1 i32
    t23 = t25
    return
end
fn Title.reserve(self &Title, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Title.first(self &Title) i8:
    t0 = load self
    t1 = ref t0
    t2 = cast t1 to &Array<char>
    t3 = call operator[](t2, 0 i32)
    t4 = load t3
    t5 = load t3
    return t5
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare t Text
    t2 = attr t, 3 i32
    t3 = array "greeting"
    t2 = t3
    t4 = ref t
    call Text.push(t4, 104 i8)
    t5 = ref t
    call Text.push(t5, 105 i8)
    t6 = ref t
    call Text.push(t6, 32 i8)
    t7 = ref t
    call Text.push(t7, 117 i8)
    declare loud Text
    t8 = ref t
    t9 = call Text.shout(t8)
    loud = t9
    declare title Title
    t10 = ref title
    call Title.push(t10, 122 i8)
    t11 = array ""
    t12 = attr t, 1 i32
    t13 = load t12
    t14 = array " "
    t15 = attr t, 4 i32
    t16 = load t15
    t17 = array " "
    t18 = ref loud
    t19 = cast t18 to &Array<char>
    t20 = call operator[](t19, 0 i32)
    t21 = load t20
    t22 = load t20
    t23 = cast t22 to i32
    t24 = array ""
    t25 = ref loud
    t26 = cast t25 to &Array<char>
    t27 = call operator[](t26, 1 i32)
    t28 = load t27
    t29 = load t27
    t30 = cast t29 to i32
    t31 = array ""
    t32 = ref loud
    t33 = cast t32 to &Array<char>
    t34 = call operator[](t33, 3 i32)
    t35 = load t34
    t36 = load t34
    t37 = cast t36 to i32
    t38 = array " "
    t39 = ref t
    t40 = call Text.name(t39)
    t41 = array " "
    t42 = ref title
    t43 = call Title.first(t42)
    t44 = cast t43 to i32
    t45 = array " "
    t46 = array "Text"
    t47 = array "\n"
    t48 = format "%s%d%s%d%s%c%s%c%s%c%s%s%s%c%s%s%s", t11, t13, t14, t16, t17, t23, t24, t30, t31, t37, t38, t40, t41, t44, t45, t46, t47
    call io.out(t48)
    free t48
    t49 = ref title
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = ref loud
    t52 = cast t51 to &Array<char>
    call operator.clean(t52)
    t53 = ref t
    t54 = cast t53 to &Array<char>
    call operator.clean(t54)
    t55 = ref os.argv
    call operator.clean(t55)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator[](list &Array<char>, index i32) &i8:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 113 — ownership: nested arrays, an Array attribute, reassignment, drop(x), returning an attribute copies

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<i32>(data i32[], size i32, capacity i32)
struct Bag(items Array<i32>, label i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
struct Array<Array<i32>>(data Array<i32>[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
struct Mem<Array<i32>>.ok(ptr Array<i32>[])
struct Mem<Array<i32>>.err()
spec Mem<Array<i32>>(Mem<Array<i32>>.ok, Mem<Array<i32>>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Bag.first_items(self &Bag) Array<i32>:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare copy Array<i32>
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    return t4
end
fn make(n i32) Array<i32>:
    declare a Array<i32>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load n
        t2 = lt t0, t1
    then t2:
        t3 = ref a
        t4 = load i
        call Array<i32>.push(t3, t4)
        t5 = load i
        t6 = add t5, 1 i32
        i = t6
    end
    t7 = load a
    return t7
end
fn total(a Array<i32>) i32:
    declare sum i32
    sum = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = attr a, 1 i32
        t2 = load t1
        t3 = lt t0, t2
    then t3:
        t4 = ref a
        t5 = load i
        t6 = call operator[](t4, t5)
        t7 = load t6
        t8 = load t6
        t9 = load sum
        t10 = add t9, t8
        sum = t10
        t11 = load i
        t12 = add t11, 1 i32
        i = t12
    end
    t13 = load sum
    t14 = ref a
    call operator.clean(t14)
    return t13
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare grid Array<Array<i32>>
    declare row Array<i32>
    t2 = call make(3 i32)
    row = t2
    t3 = ref grid
    t4 = ref row
    declare copy Array<i32>
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    call Array<Array<i32>>.push(t3, t6)
    t7 = ref grid
    t8 = call make(2 i32)
    call Array<Array<i32>>.push(t7, t8)
    t9 = ref grid
    t10 = call operator[](t9, 0 i32)
    t11 = load t10
    t12 = ref t10
    call Array<i32>.push(t12, 9 i32)
    declare copy Array<i32>
    t13 = ref grid
    t14 = call operator[](t13, 0 i32)
    t15 = load t14
    t16 = ref t14
    declare copy Array<i32>
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    copy = t18
    t19 = ref copy
    call Array<i32>.push(t19, 5 i32)
    t20 = array ""
    t21 = attr grid, 1 i32
    t22 = load t21
    t23 = array " "
    t24 = ref grid
    t25 = call operator[](t24, 0 i32)
    t26 = load t25
    t27 = attr t25, 1 i32
    t28 = load t27
    t29 = array " "
    t30 = ref grid
    t31 = call operator[](t30, 1 i32)
    t32 = load t31
    t33 = attr t31, 1 i32
    t34 = load t33
    t35 = array " "
    t36 = attr copy, 1 i32
    t37 = load t36
    t38 = array " "
    t39 = attr row, 1 i32
    t40 = load t39
    t41 = array "\n"
    t42 = format "%s%d%s%d%s%d%s%d%s%d%s", t20, t22, t23, t28, t29, t34, t35, t37, t38, t40, t41
    call io.out(t42)
    free t42
    declare bag Bag
    t43 = attr bag, 0 i32
    t44 = call make(4 i32)
    t45 = attr bag, 0 i32
    t46 = ref t45
    call operator.clean(t46)
    t43 = t44
    t47 = attr bag, 0 i32
    t48 = call make(2 i32)
    t49 = attr bag, 0 i32
    t50 = ref t49
    call operator.clean(t50)
    t47 = t48
    declare items Array<i32>
    t51 = ref bag
    t52 = call Bag.first_items(t51)
    items = t52
    t53 = ref items
    call Array<i32>.push(t53, 7 i32)
    t54 = array ""
    t55 = attr bag, 0 i32
    t56 = attr t55, 1 i32
    t57 = load t56
    t58 = array " "
    t59 = attr items, 1 i32
    t60 = load t59
    t61 = array " "
    t62 = ref items
    declare copy Array<i32>
    t63 = ref copy
    call operator=(t63, t62)
    t64 = load copy
    t65 = call total(t64)
    t66 = array " "
    t67 = ref grid
    t68 = call operator[](t67, 0 i32)
    t69 = load t68
    t70 = ref t68
    declare copy Array<i32>
    t71 = ref copy
    call operator=(t71, t70)
    t72 = load copy
    t73 = call total(t72)
    t74 = array "\n"
    t75 = format "%s%d%s%d%s%d%s%d%s", t54, t57, t58, t60, t61, t65, t66, t73, t74
    call io.out(t75)
    free t75
    declare popped Array<i32>
    t76 = ref grid
    t77 = call Array<Array<i32>>.back(t76)
    popped = t77
    t78 = ref grid
    t79 = call Array<Array<i32>>.pop(t78)
    declare pop.value Array<i32>
    pop.value = t79
    t80 = ref pop.value
    call operator.clean(t80)
    t81 = ref row
    call operator.clean(t81)
    row = 0 Array<i32>
    t82 = array ""
    t83 = attr popped, 1 i32
    t84 = load t83
    t85 = array " "
    t86 = attr row, 1 i32
    t87 = load t86
    t88 = array " "
    t89 = attr grid, 1 i32
    t90 = load t89
    t91 = array "\n"
    t92 = format "%s%d%s%d%s%d%s", t82, t84, t85, t87, t88, t90, t91
    call io.out(t92)
    free t92
    t93 = ref popped
    call operator.clean(t93)
    t94 = ref items
    call operator.clean(t94)
    t95 = attr bag, 0 i32
    t96 = ref t95
    call operator.clean(t96)
    t97 = ref copy
    call operator.clean(t97)
    t98 = ref row
    call operator.clean(t98)
    t99 = ref grid
    call operator.clean(t99)
    t100 = ref os.argv
    call operator.clean(t100)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<i32>.push(self &Array<i32>, value i32) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<i32>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = load value
    t20 = t21
    t22 = load self
    t23 = attr t22, 1 i32
    t24 = load t23
    t25 = add t24, 1 i32
    t23 = t25
    return
end
fn Array<i32>.reserve(self &Array<i32>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<i32>.alloc(t5)
    declare alloc.value Mem<i32>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<i32>.ok
        declare grown &i32[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<i32>.copy(t18, t21, t24)
            declare copy.value Mem<i32>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<i32>.ok
                declare p &i32[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<i32>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<i32>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<i32>.clear(self &Array<i32>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator=(left &Array<i32>, right &Array<i32>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<i32>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        t12 = load left
        t13 = ref t12
        t14 = load right
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = load left
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = access t16, t19
        t21 = load t20
        call Array<i32>.push(t13, t21)
    end
    return
end
fn operator[](list &Array<i32>, index i32) &i32:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<i32>) void:
    t0 = load list
    t1 = ref t0
    call Array<i32>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<Array<i32>>.push(self &Array<Array<i32>>, value Array<i32>) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<Array<i32>>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<i32>
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    call operator.clean(t28)
    return
end
fn Array<Array<i32>>.reserve(self &Array<Array<i32>>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<Array<i32>>.alloc(t5)
    declare alloc.value Mem<Array<i32>>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<Array<i32>>.ok
        declare grown &Array<i32>[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<Array<i32>>.copy(t18, t21, t24)
            declare copy.value Mem<Array<i32>>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<Array<i32>>.ok
                declare p &Array<i32>[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<Array<i32>>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<Array<i32>>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<Array<i32>>.remove(self &Array<Array<i32>>, index i32) void:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = ge t2, t5
        t7 = or t1, t6
    then t7:
        return
    end
    declare i i32
    t8 = load index
    i = t8
    while:
        t9 = load i
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = sub t12, 1 i32
        t14 = lt t9, t13
    then t14:
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = load t16
        t18 = load i
        t19 = access t17, t18
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = add t23, 1 i32
        t25 = access t22, t24
        t26 = ref t25
        declare copy Array<i32>
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        t19 = t28
        t29 = load i
        t30 = add t29, 1 i32
        i = t30
    end
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    t34 = sub t33, 1 i32
    t32 = t34
    t35 = load self
    t36 = attr t35, 0 i32
    t37 = load t36
    t38 = load self
    t39 = attr t38, 1 i32
    t40 = load t39
    t41 = access t37, t40
    t42 = ref t41
    call operator.clean(t42)
    t41 = 0 Array<i32>
    return
end
fn Array<Array<i32>>.pop(self &Array<Array<i32>>, index i32) Array<i32>:
    declare value Array<i32>
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = ge t2, t5
        t7 = or t1, t6
    then t7:
        t8 = load value
        return t8
    end
    t9 = load self
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = load index
    t13 = access t11, t12
    t14 = ref t13
    declare copy Array<i32>
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = ref value
    call operator.clean(t17)
    value = t16
    t18 = load self
    t19 = ref t18
    t20 = load index
    call Array<Array<i32>>.remove(t19, t20)
    t21 = load value
    return t21
end
fn Array<Array<i32>>.pop(self &Array<Array<i32>>) Array<i32>:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<Array<i32>>.pop(t1, t5)
    return t6
end
fn Array<Array<i32>>.clear(self &Array<Array<i32>>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        call operator.clean(t15)
        t14 = 0 Array<i32>
    end
    return
end
fn Array<Array<i32>>.back(self &Array<Array<i32>>) Array<i32>:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    declare copy Array<i32>
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    return t10
end
fn operator[](list &Array<Array<i32>>, index i32) &Array<i32>:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Array<i32>>) void:
    t0 = load list
    t1 = ref t0
    call Array<Array<i32>>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<i32>.alloc(count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i32>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i32>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i32
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<i32>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i32>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i32>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i32>.ok
    t20 = load raw
    t21 = cast t20 to i32[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<i32>.copy(dst i32[], src i32[], count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<i32>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i32>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i32
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<i32>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i32>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<i32>.release(data i32[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<Array<i32>>.alloc(count i32) Mem<Array<i32>>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Array<i32>>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Array<i32>>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<i32>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Array<i32>>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Array<i32>>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Array<i32>>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Array<i32>>.ok
    t20 = load raw
    t21 = cast t20 to Array<i32>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<Array<i32>>.copy(dst Array<i32>[], src Array<i32>[], count i32) Mem<Array<i32>>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Array<i32>>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Array<i32>>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<i32>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Array<i32>>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Array<i32>>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<Array<i32>>.release(data Array<i32>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 114 — method: calling a non-pub method with ::

```ucg
```

## 115 — method: :: on a type that does not exist

```ucg
```

## 116 — operator: assigning a void result

```ucg
```

## 117 — operator: a binary operator with mismatched scalar types

```ucg
```

## 118 — operator: bitwise operator overloads, and one returning a scalar

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Flags(bits i32)
struct Vec2(x i32, y i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Flags.create(n i32) Flags:
    declare f Flags
    t0 = attr f, 0 i32
    t1 = load n
    t0 = t1
    t2 = load f
    return t2
end
fn operator&(left &Flags, other Flags) Flags:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = and t2, t4
    t6 = call Flags.create(t5)
    return t6
end
fn operator|(left &Flags, other Flags) Flags:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = or t2, t4
    t6 = call Flags.create(t5)
    return t6
end
fn operator^(left &Flags, other Flags) Flags:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = xor t2, t4
    t6 = call Flags.create(t5)
    return t6
end
fn operator<<(left &Flags, n i32) Flags:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = shl t2, t3
    t5 = call Flags.create(t4)
    return t5
end
fn operator>>(left &Flags, n i32) Flags:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load n
    t4 = shr t2, t3
    t5 = call Flags.create(t4)
    return t5
end
fn Vec2.create(a i32, b i32) Vec2:
    declare v Vec2
    t0 = attr v, 0 i32
    t1 = load a
    t0 = t1
    t2 = attr v, 1 i32
    t3 = load b
    t2 = t3
    t4 = load v
    return t4
end
fn operator*(left &Vec2, other Vec2) i32:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = attr other, 0 i32
    t4 = load t3
    t5 = mul t2, t4
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = attr other, 1 i32
    t10 = load t9
    t11 = mul t8, t10
    t12 = add t5, t11
    return t12
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Flags
    t2 = call Flags.create(12 i32)
    a = t2
    declare b Flags
    t3 = call Flags.create(10 i32)
    b = t3
    t4 = array "and "
    t5 = ref a
    t6 = load b
    t7 = call operator&(t5, t6)
    declare operator&.value Flags
    operator&.value = t7
    t8 = attr operator&.value, 0 i32
    t9 = load t8
    t10 = array "  or "
    t11 = ref a
    t12 = load b
    t13 = call operator|(t11, t12)
    declare operator|.value Flags
    operator|.value = t13
    t14 = attr operator|.value, 0 i32
    t15 = load t14
    t16 = array ""
    t17 = format "%s%d%s%d%s", t4, t9, t10, t15, t16
    call io.out(t17)
    free t17
    t18 = array "  xor "
    t19 = ref a
    t20 = load b
    t21 = call operator^(t19, t20)
    declare operator^.value Flags
    operator^.value = t21
    t22 = attr operator^.value, 0 i32
    t23 = load t22
    t24 = array "\n"
    t25 = format "%s%d%s", t18, t23, t24
    call io.out(t25)
    free t25
    t26 = array "shl "
    t27 = ref a
    t28 = call operator<<(t27, 2 i32)
    declare operator<<.value Flags
    operator<<.value = t28
    t29 = attr operator<<.value, 0 i32
    t30 = load t29
    t31 = array "  shr "
    t32 = ref a
    t33 = call operator>>(t32, 2 i32)
    declare operator>>.value Flags
    operator>>.value = t33
    t34 = attr operator>>.value, 0 i32
    t35 = load t34
    t36 = array "\n"
    t37 = format "%s%d%s%d%s", t26, t30, t31, t35, t36
    call io.out(t37)
    free t37
    declare p Vec2
    t38 = call Vec2.create(2 i32, 3 i32)
    p = t38
    declare q Vec2
    t39 = call Vec2.create(4 i32, 5 i32)
    q = t39
    t40 = array "dot "
    t41 = ref p
    t42 = load q
    t43 = call operator*(t41, t42)
    t44 = array "\n"
    t45 = format "%s%d%s", t40, t43, t44
    call io.out(t45)
    free t45
    t46 = ref os.argv
    call operator.clean(t46)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 119 — operator: bitwise and shift overloads taking a ref parameter

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Flags(bits i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn operator=(left &Flags, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load n
    t1 = t2
    return
end
fn operator&(left &Flags, f &Flags) Flags:
    declare res Flags
    t0 = attr res, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load f
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = and t3, t6
    t0 = t7
    t8 = load res
    return t8
end
fn operator|(left &Flags, f &Flags) Flags:
    declare res Flags
    t0 = attr res, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load f
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = or t3, t6
    t0 = t7
    t8 = load res
    return t8
end
fn operator^(left &Flags, f &Flags) Flags:
    declare res Flags
    t0 = attr res, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load f
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = xor t3, t6
    t0 = t7
    t8 = load res
    return t8
end
fn operator<<(left &Flags, n i32) Flags:
    declare res Flags
    t0 = attr res, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load n
    t5 = shl t3, t4
    t0 = t5
    t6 = load res
    return t6
end
fn operator>>(left &Flags, n i32) Flags:
    declare res Flags
    t0 = attr res, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load n
    t5 = shr t3, t4
    t0 = t5
    t6 = load res
    return t6
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Flags
    declare copy Flags
    t2 = ref copy
    call operator=(t2, 12 i32)
    t3 = load copy
    a = t3
    declare b Flags
    declare copy Flags
    t4 = ref copy
    call operator=(t4, 10 i32)
    t5 = load copy
    b = t5
    declare band Flags
    t6 = ref a
    t7 = ref b
    t8 = call operator&(t6, t7)
    band = t8
    t9 = array "a & b:  "
    t10 = attr band, 0 i32
    t11 = load t10
    t12 = array "\n"
    t13 = format "%s%d%s", t9, t11, t12
    call io.out(t13)
    free t13
    declare bor Flags
    t14 = ref a
    t15 = ref b
    t16 = call operator|(t14, t15)
    bor = t16
    t17 = array "a | b:  "
    t18 = attr bor, 0 i32
    t19 = load t18
    t20 = array "\n"
    t21 = format "%s%d%s", t17, t19, t20
    call io.out(t21)
    free t21
    declare bxor Flags
    t22 = ref a
    t23 = ref b
    t24 = call operator^(t22, t23)
    bxor = t24
    t25 = array "a ^ b:  "
    t26 = attr bxor, 0 i32
    t27 = load t26
    t28 = array "\n"
    t29 = format "%s%d%s", t25, t27, t28
    call io.out(t29)
    free t29
    declare lsh Flags
    t30 = ref a
    t31 = call operator<<(t30, 2 i32)
    lsh = t31
    t32 = array "a << 2: "
    t33 = attr lsh, 0 i32
    t34 = load t33
    t35 = array "\n"
    t36 = format "%s%d%s", t32, t34, t35
    call io.out(t36)
    free t36
    declare rsh Flags
    t37 = ref a
    t38 = call operator>>(t37, 1 i32)
    rsh = t38
    t39 = array "a >> 1: "
    t40 = attr rsh, 0 i32
    t41 = load t40
    t42 = array "\n"
    t43 = format "%s%d%s", t39, t41, t42
    call io.out(t43)
    free t43
    t44 = ref os.argv
    call operator.clean(t44)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 120 — struct: pub inside struct must be followed by fn

```ucg
```

## 121 — struct: instance method called via :: instead of .

```ucg
```

## 122 — operator: adding two structs without an operator + overload

```ucg
```

## 123 — crazy: builder: a method returns a ref to self, chained

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Builder(total i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Builder.add(self &Builder, v i32) &Builder:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load v
    t3 = load t1
    t4 = add t3, t2
    t1 = t4
    t5 = load self
    t6 = ref t5
    return t6
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare b Builder
    t2 = ref b
    t3 = call Builder.add(t2, 1 i32)
    t4 = load t3
    t5 = ref t3
    t6 = call Builder.add(t5, 2 i32)
    t7 = load t6
    t8 = ref t6
    t9 = call Builder.add(t8, 3 i32)
    t10 = load t9
    t11 = attr b, 0 i32
    t12 = load t11
    t13 = ref os.argv
    call operator.clean(t13)
    return t12
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 124 — struct: a value if picks a struct literal from the place type

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare p Point
    declare if.2298 Point
    if:
    then 1 u1:
        declare attr Point
        t2 = attr attr, 0 i32
        t2 = 3 i32
        t3 = attr attr, 1 i32
        t3 = 4 i32
        t4 = load attr
        if.2298 = t4
    else:
        declare attr Point
        t5 = attr attr, 0 i32
        t5 = 5 i32
        t6 = attr attr, 1 i32
        t6 = 6 i32
        t7 = load attr
        if.2298 = t7
    end
    t8 = load if.2298
    p = t8
    t9 = array ""
    t10 = attr p, 0 i32
    t11 = load t10
    t12 = array " "
    t13 = attr p, 1 i32
    t14 = load t13
    t15 = array "\n"
    t16 = format "%s%d%s%d%s", t9, t11, t12, t14, t15
    call io.out(t16)
    free t16
    t17 = ref os.argv
    call operator.clean(t17)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 125 — struct: a nested value if picks a struct literal from the place type

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare p Point
    declare if.2298 Point
    if:
    then 1 u1:
        declare if.2301 Point
        if:
        then 0 u1:
            declare attr Point
            t2 = attr attr, 0 i32
            t2 = 1 i32
            t3 = attr attr, 1 i32
            t3 = 2 i32
            t4 = load attr
            if.2301 = t4
        else:
            declare attr Point
            t5 = attr attr, 0 i32
            t5 = 3 i32
            t6 = attr attr, 1 i32
            t6 = 4 i32
            t7 = load attr
            if.2301 = t7
        end
        t8 = load if.2301
        if.2298 = t8
    else:
        declare attr Point
        t9 = attr attr, 0 i32
        t9 = 5 i32
        t10 = attr attr, 1 i32
        t10 = 6 i32
        t11 = load attr
        if.2298 = t11
    end
    t12 = load if.2298
    p = t12
    declare n i32
    declare if.2334 i32
    if:
    then 1 u1:
        declare if.2337 i32
        if:
        then 0 u1:
            if.2337 = 1 i32
        else:
            if.2337 = 2 i32
        end
        t13 = load if.2337
        if.2334 = t13
    else:
        if.2334 = 3 i32
    end
    t14 = load if.2334
    n = t14
    t15 = array ""
    t16 = attr p, 0 i32
    t17 = load t16
    t18 = array " "
    t19 = attr p, 1 i32
    t20 = load t19
    t21 = array " "
    t22 = load n
    t23 = array "\n"
    t24 = format "%s%d%s%d%s%d%s", t15, t17, t18, t20, t21, t22, t23
    call io.out(t24)
    free t24
    t25 = ref os.argv
    call operator.clean(t25)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 126 — struct: a struct declared inside a loop body

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Range.create(start i32, stop i32) Range:
    declare r Range
    declare attr Range
    t0 = load start
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = load stop
    t3 = attr attr, 1 i32
    t3 = t2
    t4 = attr attr, 2 i32
    t4 = 1 i32
    t5 = load attr
    r = t5
    if:
        t6 = load stop
        t7 = load start
        t8 = lt t6, t7
    then t8:
        t9 = attr r, 2 i32
        t9 = -1 i32
    end
    t10 = load r
    return t10
end
fn operator.in(r &Range, i &i32, n &i32) u1:
    declare at i32
    t0 = load r
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load i
    t4 = load t3
    t5 = load r
    t6 = attr t5, 2 i32
    t7 = load t6
    t8 = mul t4, t7
    t9 = add t2, t8
    at = t9
    if:
        t10 = load r
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = gt t12, 0 i32
        t14 = load at
        t15 = load r
        t16 = attr t15, 1 i32
        t17 = load t16
        t18 = ge t14, t17
        t19 = and t13, t18
    then t19:
        return 0 u1
    end
    if:
        t20 = load r
        t21 = attr t20, 2 i32
        t22 = load t21
        t23 = lt t22, 0 i32
        t24 = load at
        t25 = load r
        t26 = attr t25, 1 i32
        t27 = load t26
        t28 = le t24, t27
        t29 = and t23, t28
    then t29:
        return 0 u1
    end
    t30 = load n
    t31 = load at
    t30 = t31
    t32 = load i
    t33 = load t32
    t34 = add t33, 1 i32
    t32 = t34
    return 1 u1
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = call Range.create(0 i32, 2 i32)
    declare create.value Range
    create.value = t2
    t3 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t4 = ref i.index
        t5 = ref i
        t6 = call operator.in(t3, t4, t5)
    then t6:
        struct Tick(n i32)
        declare t Tick
    end
    t7 = array "ok\n"
    call io.out(t7)
    t8 = ref os.argv
    call operator.clean(t8)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 127 — ownership: a method called before its definition still copies a by-value String

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Greeter(count i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator$(value &String) i8[]:
    if:
        t0 = load value
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = array ""
        return t4
    end
    t5 = load value
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = cast t7 to i8[]
    return t8
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Greeter.run(self &Greeter, name String) void:
    t0 = load self
    t1 = ref t0
    t2 = ref name
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    call Greeter.greet(t1, t4)
    declare two String
    t5 = array "two"
    declare copy String
    t6 = ref copy
    call operator=(t6, t5)
    t7 = load copy
    two = t7
    t8 = load self
    t9 = ref t8
    t10 = ref two
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    call Greeter.greet(t9, t12)
    t13 = array "kept "
    t14 = ref name
    t15 = call operator$(t14)
    t16 = array "\n"
    t17 = format "%s%s%s", t13, t15, t16
    call io.out(t17)
    free t17
    t18 = ref two
    t19 = cast t18 to &Array<char>
    call operator.clean(t19)
    t20 = ref name
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    return
end
fn Greeter.greet(self &Greeter, name String) void:
    t0 = array "hi "
    t1 = ref name
    t2 = call operator$(t1)
    t3 = array "\n"
    t4 = format "%s%s%s", t0, t2, t3
    call io.out(t4)
    free t4
    t5 = ref name
    t6 = cast t5 to &Array<char>
    call operator.clean(t6)
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare g Greeter
    declare one String
    t2 = array "one"
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    one = t4
    t5 = ref g
    t6 = ref one
    declare copy String
    t7 = ref copy
    call operator=(t7, t6)
    t8 = load copy
    call Greeter.run(t5, t8)
    t9 = ref one
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref os.argv
    call operator.clean(t11)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 128 — heap: calloc gives one zeroed struct, a ref points at it

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct P(a i32, b i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare ps P[]
    t2 = cast 1 i32 to u64
    t3 = sizeof P
    t4 = call calloc(t2, t3)
    t5 = cast t4 to P[]
    ps = t5
    declare p &P
    t6 = load ps
    t7 = access t6, 0 i32
    t8 = ref t7
    p = t8
    t9 = array ""
    t10 = load p
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = array " "
    t14 = load p
    t15 = attr t14, 1 i32
    t16 = load t15
    t17 = array "\n"
    t18 = format "%s%d%s%d%s", t9, t12, t13, t16, t17
    call io.out(t18)
    free t18
    t19 = load p
    t20 = attr t19, 0 i32
    t20 = 7 i32
    t21 = array ""
    t22 = load p
    t23 = attr t22, 0 i32
    t24 = load t23
    t25 = array "\n"
    t26 = format "%s%d%s", t21, t24, t25
    call io.out(t26)
    free t26
    t27 = load ps
    t28 = cast t27 to i8[]
    call free(t28)
    t29 = ref os.argv
    call operator.clean(t29)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 129 — heap: a function fills a heap struct and returns a ref to it

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct P(v i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn make(x i32, ps P[]) &P:
    t0 = load ps
    t1 = access t0, 0 i32
    t2 = attr t1, 0 i32
    t3 = load x
    t2 = t3
    t4 = load ps
    t5 = access t4, 0 i32
    t6 = ref t5
    return t6
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare ps P[]
    t2 = cast 1 i32 to u64
    t3 = sizeof P
    t4 = call calloc(t2, t3)
    t5 = cast t4 to P[]
    ps = t5
    declare q &P
    t6 = load ps
    t7 = call make(9 i32, t6)
    t8 = load t7
    t9 = ref t7
    q = t9
    t10 = array ""
    t11 = load q
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = array "\n"
    t15 = format "%s%d%s", t10, t13, t14
    call io.out(t15)
    free t15
    t16 = load ps
    t17 = cast t16 to i8[]
    call free(t17)
    t18 = ref os.argv
    call operator.clean(t18)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 130 — ref: a field read chained directly on a ref-returning call

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Node(value i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn make(v i32, heap Node[]) &Node:
    t0 = load heap
    t1 = access t0, 0 i32
    t2 = attr t1, 0 i32
    t3 = load v
    t2 = t3
    t4 = load heap
    t5 = access t4, 0 i32
    t6 = ref t5
    return t6
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare h Node[]
    t2 = cast 1 i32 to u64
    t3 = sizeof Node
    t4 = call calloc(t2, t3)
    t5 = cast t4 to Node[]
    h = t5
    t6 = array ""
    t7 = load h
    t8 = call make(42 i32, t7)
    t9 = load t8
    t10 = attr t8, 0 i32
    t11 = load t10
    t12 = array "\n"
    t13 = format "%s%d%s", t6, t11, t12
    call io.out(t13)
    free t13
    t14 = load h
    t15 = cast t14 to i8[]
    call free(t15)
    t16 = ref os.argv
    call operator.clean(t16)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 131 — struct: an Array of structs with name and floor

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Room(name i8[], floor i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
struct Array<Room>(data Room[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<Room>.ok(ptr Room[])
struct Mem<Room>.err()
spec Mem<Room>(Mem<Room>.ok, Mem<Room>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare h Array<Room>
    t2 = ref h
    declare attr Room
    t3 = array "attic"
    t4 = attr attr, 0 i32
    t4 = t3
    t5 = attr attr, 1 i32
    t5 = 9 i32
    t6 = load attr
    call Array<Room>.push(t2, t6)
    t7 = ref h
    declare attr Room
    t8 = array ""
    t9 = attr attr, 0 i32
    t9 = t8
    t10 = attr attr, 1 i32
    t10 = 2 i32
    t11 = load attr
    call Array<Room>.push(t7, t11)
    t12 = array ""
    t13 = ref h
    t14 = call operator[](t13, 0 i32)
    t15 = load t14
    t16 = attr t14, 0 i32
    t17 = load t16
    t18 = array "@"
    t19 = ref h
    t20 = call operator[](t19, 0 i32)
    t21 = load t20
    t22 = attr t20, 1 i32
    t23 = load t22
    t24 = array " "
    t25 = ref h
    t26 = call operator[](t25, 1 i32)
    t27 = load t26
    t28 = attr t26, 1 i32
    t29 = load t28
    t30 = array "\n"
    t31 = format "%s%s%s%d%s%d%s", t12, t17, t18, t23, t24, t29, t30
    call io.out(t31)
    free t31
    t32 = ref h
    call operator.clean(t32)
    t33 = ref os.argv
    call operator.clean(t33)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<Room>.push(self &Array<Room>, value Room) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<Room>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = load value
    t20 = t21
    t22 = load self
    t23 = attr t22, 1 i32
    t24 = load t23
    t25 = add t24, 1 i32
    t23 = t25
    return
end
fn Array<Room>.reserve(self &Array<Room>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<Room>.alloc(t5)
    declare alloc.value Mem<Room>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<Room>.ok
        declare grown &Room[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<Room>.copy(t18, t21, t24)
            declare copy.value Mem<Room>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<Room>.ok
                declare p &Room[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<Room>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<Room>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<Room>.clear(self &Array<Room>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator[](list &Array<Room>, index i32) &Room:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Room>) void:
    t0 = load list
    t1 = ref t0
    call Array<Room>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<Room>.alloc(count i32) Mem<Room>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Room>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Room>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Room
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Room>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Room>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Room>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Room>.ok
    t20 = load raw
    t21 = cast t20 to Room[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<Room>.copy(dst Room[], src Room[], count i32) Mem<Room>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Room>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Room>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Room
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Room>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Room>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<Room>.release(data Room[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 132 — heap: operator clean frees the nodes a tree owns

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Node(value i32, left i32, right i32)
struct Tree(nodes Node[])
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Tree.create() Tree:
    declare t Tree
    t0 = attr t, 0 i32
    t1 = cast 3 i32 to u64
    t2 = sizeof Node
    t3 = call calloc(t1, t2)
    t4 = cast t3 to Node[]
    t0 = t4
    t5 = load t
    return t5
end
fn operator.clean(value &Tree) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
    call free(t3)
    t4 = array "freed\n"
    call io.out(t4)
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare tree Tree
    t2 = call Tree.create()
    tree = t2
    t3 = attr tree, 0 i32
    t4 = load t3
    t5 = access t4, 0 i32
    t6 = attr t5, 0 i32
    t6 = 1 i32
    t7 = attr tree, 0 i32
    t8 = load t7
    t9 = access t8, 1 i32
    t10 = attr t9, 0 i32
    t10 = 2 i32
    t11 = attr tree, 0 i32
    t12 = load t11
    t13 = access t12, 2 i32
    t14 = attr t13, 0 i32
    t14 = 3 i32
    t15 = attr tree, 0 i32
    t16 = load t15
    t17 = access t16, 0 i32
    t18 = attr t17, 1 i32
    t18 = 1 i32
    t19 = attr tree, 0 i32
    t20 = load t19
    t21 = access t20, 0 i32
    t22 = attr t21, 2 i32
    t22 = 2 i32
    t23 = array ""
    t24 = attr tree, 0 i32
    t25 = load t24
    t26 = access t25, 0 i32
    t27 = attr t26, 0 i32
    t28 = load t27
    t29 = array " "
    t30 = attr tree, 0 i32
    t31 = load t30
    t32 = access t31, 1 i32
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = array " "
    t36 = attr tree, 0 i32
    t37 = load t36
    t38 = access t37, 2 i32
    t39 = attr t38, 0 i32
    t40 = load t39
    t41 = array "\n"
    t42 = format "%s%d%s%d%s%d%s", t23, t28, t29, t34, t35, t40, t41
    call io.out(t42)
    free t42
    t43 = ref tree
    call operator.clean(t43)
    t44 = ref os.argv
    call operator.clean(t44)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 133 — ref: ref return create a node on the heap

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Node(value i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn make(v i32, heap Node[]) &Node:
    t0 = load heap
    t1 = access t0, 0 i32
    t2 = attr t1, 0 i32
    t3 = load v
    t2 = t3
    t4 = load heap
    t5 = access t4, 0 i32
    t6 = ref t5
    return t6
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare h Node[]
    t2 = cast 1 i32 to u64
    t3 = sizeof Node
    t4 = call calloc(t2, t3)
    t5 = cast t4 to Node[]
    h = t5
    declare a &Node
    t6 = load h
    t7 = call make(42 i32, t6)
    t8 = load t7
    t9 = ref t7
    a = t9
    t10 = array ""
    t11 = load a
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = array "\n"
    t15 = format "%s%d%s", t10, t13, t14
    call io.out(t15)
    free t15
    t16 = load h
    t17 = cast t16 to i8[]
    call free(t17)
    t18 = ref os.argv
    call operator.clean(t18)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 134 — struct: read and write through a & attribute, call a method on it

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i32)
struct Box(at &Point)
struct Item(worth i32, next &Item)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<char>.alloc(t5)
    declare alloc.value Mem<char>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<char>.ok
        declare grown &i8[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<char>.copy(t18, t21, t24)
            declare copy.value Mem<char>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<char>.ok
                declare p &i8[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<char>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<char>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn String.clear(self &String) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn String.create(text i8[]) String:
    declare result String
    t0 = load text
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    result = t2
    t3 = load result
    return t3
end
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = add t2, 2 i32
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        t10 = load self
        t11 = attr t10, 2 i32
        t12 = load t11
        t13 = mul t12, 2 i32
        t14 = add t13, 2 i32
        call String.reserve(t9, t14)
    end
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = load self
    t19 = attr t18, 1 i32
    t20 = load t19
    t21 = access t17, t20
    t22 = load letter
    t21 = t22
    t23 = load self
    t24 = attr t23, 1 i32
    t25 = load t24
    t26 = add t25, 1 i32
    t24 = t26
    return
end
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare count i32
    t2 = load right
    t3 = call strlen(t2)
    t4 = cast t3 to i32
    count = t4
    declare i i32
    i = 0 i32
    while:
        t5 = load i
        t6 = load count
        t7 = lt t5, t6
    then t7:
        t8 = load left
        t9 = ref t8
        t10 = load right
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i8
        call String.push(t9, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
    then t6:
        t7 = load left
        t8 = ref t7
        t9 = load right
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        call String.push(t8, t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    return
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load ura.argc
        t2 = lt t0, t1
    then t2:
        t3 = ref res
        t4 = load ura.argv
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call String.create(t7)
        call Array<String>.push(t3, t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load res
    return t11
end
fn Item.show(self &Item) void:
    t0 = array "worth "
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare p Point
    t2 = attr p, 0 i32
    t2 = 3 i32
    t3 = attr p, 1 i32
    t3 = 4 i32
    declare b Box
    t4 = attr b, 0 i32
    t5 = ref p
    t4 = t5
    t6 = array ""
    t7 = attr b, 0 i32
    t8 = load t7
    t9 = attr t8, 0 i32
    t10 = load t9
    t11 = array " "
    t12 = attr b, 0 i32
    t13 = load t12
    t14 = attr t13, 1 i32
    t15 = load t14
    t16 = array "\n"
    t17 = format "%s%d%s%d%s", t6, t10, t11, t15, t16
    call io.out(t17)
    free t17
    t18 = attr b, 0 i32
    t19 = load t18
    t20 = attr t19, 0 i32
    t20 = 9 i32
    t21 = array ""
    t22 = attr p, 0 i32
    t23 = load t22
    t24 = array "\n"
    t25 = format "%s%d%s", t21, t23, t24
    call io.out(t25)
    free t25
    declare head Item
    declare mid Item
    t26 = attr head, 0 i32
    t26 = 5 i32
    t27 = attr mid, 0 i32
    t27 = 7 i32
    t28 = attr head, 1 i32
    t29 = ref mid
    t28 = t29
    t30 = ref head
    call Item.show(t30)
    t31 = attr head, 1 i32
    t32 = load t31
    call Item.show(t32)
    t33 = ref os.argv
    call operator.clean(t33)
    return 0 i32
end
fn Array<char>.clear(self &Array<char>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
    end
    return
end
fn operator.clean(list &Array<char>) void:
    t0 = load list
    t1 = ref t0
    call Array<char>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Array<String>.push(self &Array<String>, value String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = mul t11, 2 i32
        t13 = add t12, 2 i32
        call Array<String>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = ref value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    return
end
fn Array<String>.reserve(self &Array<String>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load capacity
    t6 = call Heap<String>.alloc(t5)
    declare alloc.value Mem<String>
    alloc.value = t6
    t7 = attr alloc.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<String>.ok
        declare grown &String[]
        t12 = attr t11, 0 i32
        grown = t12
        if:
            t13 = load self
            t14 = attr t13, 1 i32
            t15 = load t14
            t16 = gt t15, 0 i32
        then t16:
            t17 = load grown
            t18 = load t17
            t19 = load self
            t20 = attr t19, 0 i32
            t21 = load t20
            t22 = load self
            t23 = attr t22, 1 i32
            t24 = load t23
            t25 = call Heap<String>.copy(t18, t21, t24)
            declare copy.value Mem<String>
            copy.value = t25
            t26 = attr copy.value, 0 i32
            t27 = load t26
            if:
                t28 = eq t27, 0 i32
            then t28:
                t29 = attr copy.value, 1 i32
                t30 = cast t29 to &Mem<String>.ok
                declare p &String[]
                t31 = attr t30, 0 i32
                p = t31
            elif:
                t32 = eq t27, 1 i32
            then t32:
                t33 = load grown
                t34 = load t33
                call Heap<String>.release(t34)
                return
            end
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        call Heap<String>.release(t37)
        t38 = load self
        t39 = attr t38, 0 i32
        t40 = load grown
        t41 = load t40
        t39 = t41
        t42 = load self
        t43 = attr t42, 2 i32
        t44 = load capacity
        t43 = t44
    elif:
        t45 = eq t8, 1 i32
    then t45:
        return
    end
    return
end
fn Array<String>.clear(self &Array<String>) void:
    while:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = sub t6, 1 i32
        t5 = t7
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = access t10, t13
        t15 = ref t14
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t14 = 0 String
    end
    return
end
fn operator.clean(list &Array<String>) void:
    t0 = load list
    t1 = ref t0
    call Array<String>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
fn Heap<char>.alloc(count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<char>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<char>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<char>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<char>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<char>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<char>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<char>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<char>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<char>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<char>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Heap<String>.alloc(count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<String>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<String>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof String
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<String>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<String>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<String>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<String>.ok
    t20 = load raw
    t21 = cast t20 to String[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Heap<String>.copy(dst String[], src String[], count i32) Mem<String>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<String>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<String>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof String
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<String>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<String>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Heap<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

