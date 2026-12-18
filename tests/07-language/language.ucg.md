# language ucg

## 001 — enum: auto values start at 0 and count up

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d %d %d\n"
    t1 = call printf(t0, 0 i32, 1 i32, 2 i32)
    return 0 i32
end
```

## 002 — enum: variants on one line, comma-separated

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d%d%d\n"
    t1 = call printf(t0, 0 i32, 1 i32, 2 i32)
    return 0 i32
end
```

## 003 — enum: an explicit value resets the running counter

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d%d%d%d\n"
    t1 = call printf(t0, 1 i32, 2 i32, 3 i32, 4 i32)
    return 0 i32
end
```

## 004 — enum: an enum-typed variable compared to a variant

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare c i32
    c = 1 i32
    if:
        t0 = load c
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "green\n"
        t3 = call printf(t2)
    else:
        t4 = array "other\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 005 — enum: an enum used as a struct field type

```ucg
struct Hero(kind i32, hp i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare h Hero
    t0 = attr h, 0 i32
    t0 = 1 i32
    t1 = attr h, 1 i32
    t1 = 30 i32
    t2 = array "%d %d\n"
    t3 = attr h, 0 i32
    t4 = load t3
    t5 = attr h, 1 i32
    t6 = load t5
    t7 = call printf(t2, t4, t6)
    return 0 i32
end
```

## 006 — enum: a variant used before the enum is declared

```ucg
proto printf(fmt i8[], ...) i32
fn first() i32:
    return 0 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call first()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 007 — enum: an enum must declare at least one variant

```ucg
```

## 008 — enum: a variant name cannot be declared twice

```ucg
```

## 009 — enum: an explicit variant value must be an integer

```ucg
```

## 010 — enum: an unknown variant

```ucg
```

## 011 — enum: a variant of another enum is a different type

```ucg
```

## 012 — enum: a variant is not an i32 without a cast

```ucg
```

## 013 — match: over an enum inside a function

```ucg
proto printf(fmt i8[], ...) i32
fn describe(s i32) i32:
    t0 = load s
    if:
        t1 = eq t0, 0 i32
    then t1:
        return 0 i32
    elif:
        t2 = eq t0, 1 i32
    then t2:
        return 1 i32
    else:
        return -1 i32
    end
    return -2 i32
end
fn main() i32:
    t0 = array "%d %d\n"
    t1 = call describe(1 i32)
    t2 = call describe(2 i32)
    t3 = call printf(t0, t1, t2)
    return 0 i32
end
```

## 014 — match: a single-value case matches

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "one\n"
        t3 = call printf(t2)
    else:
        t4 = array "other\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 015 — match: a case with several values

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 3 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
        t2 = eq t0, 2 i32
        t3 = or t1, t2
        t4 = eq t0, 3 i32
        t5 = or t3, t4
    then t5:
        t6 = array "small\n"
        t7 = call printf(t6)
    else:
        t8 = array "big\n"
        t9 = call printf(t8)
    end
    return 0 i32
end
```

## 016 — match: default runs when nothing matches

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 99 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "one\n"
        t3 = call printf(t2)
    else:
        t4 = array "fallback\n"
        t5 = call printf(t4)
    end
    return 0 i32
end
```

## 017 — match: break leaves the match early

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    t0 = load a
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "before\n"
        t3 = call printf(t2)
        break
    end
    return 0 i32
end
```

## 018 — match: break exits the match, not the enclosing loop

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
        t4 = load i
        if:
            t5 = eq t4, 2 i32
        then t5:
            break
        end
        t6 = array "%d\n"
        t7 = load i
        t8 = call printf(t6, t7)
    end
    return 0 i32
end
```

## 019 — match: continue applies to the loop, skipping the rest of the iteration

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
        t4 = load i
        if:
            t5 = eq t4, 2 i32
        then t5:
            continue
        end
        t6 = array "%d\n"
        t7 = load i
        t8 = call printf(t6, t7)
    end
    return 0 i32
end
```

## 020 — match: a case needs at least one value

```ucg
```

## 021 — match: case value type must match the subject

```ucg
```

## 022 — match: a case with no enclosing match

```ucg
```

## 023 — match: a default with no enclosing match

```ucg
```

## 024 — match: default must be the last branch

```ucg
```

## 025 — match: the subject must be an integer or an enum

```ucg
```

## 026 — match: the subject is evaluated once

```ucg
proto printf(fmt i8[], ...) i32
fn next() i32:
    t0 = array "next\n"
    t1 = call printf(t0)
    return 2 i32
end
fn main() i32:
    t0 = call next()
    if:
        t1 = eq t0, 1 i32
    then t1:
        t2 = array "one\n"
        t3 = call printf(t2)
    elif:
        t4 = eq t0, 2 i32
    then t4:
        t5 = array "two\n"
        t6 = call printf(t5)
    else:
        t7 = array "other\n"
        t8 = call printf(t7)
    end
    return 0 i32
end
```

## 027 — operator: + on two structs through &T params

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator+(left &Vec, right &Vec) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load right
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = add t3, t6
    t0 = t7
    t8 = attr r, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load right
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = add t11, t14
    t8 = t15
    t16 = load r
    return t16
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Vec
    t2 = attr b, 0 i32
    t2 = 10 i32
    t3 = attr b, 1 i32
    t3 = 20 i32
    declare c Vec
    t4 = ref a
    t5 = ref b
    t6 = call operator+(t4, t5)
    c = t6
    t7 = array "%d %d\n"
    t8 = attr c, 0 i32
    t9 = load t8
    t10 = attr c, 1 i32
    t11 = load t10
    t12 = call printf(t7, t9, t11)
    return 0 i32
end
```

## 028 — operator: a chain of + uses the result as a temporary

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator+(left &Vec, right &Vec) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load right
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = add t3, t6
    t0 = t7
    t8 = attr r, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load right
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = add t11, t14
    t8 = t15
    t16 = load r
    return t16
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Vec
    t2 = attr b, 0 i32
    t2 = 10 i32
    t3 = attr b, 1 i32
    t3 = 20 i32
    declare c Vec
    t4 = ref a
    t5 = ref b
    t6 = call operator+(t4, t5)
    declare operator+.value Vec
    operator+.value = t6
    t7 = ref operator+.value
    t8 = ref a
    t9 = call operator+(t7, t8)
    declare operator+.value Vec
    operator+.value = t9
    t10 = ref operator+.value
    t11 = ref b
    t12 = call operator+(t10, t11)
    c = t12
    t13 = array "%d %d\n"
    t14 = attr c, 0 i32
    t15 = load t14
    t16 = attr c, 1 i32
    t17 = load t16
    t18 = call printf(t13, t15, t17)
    return 0 i32
end
```

## 029 — operator: == and != return bool

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator==(left &Vec, right &Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = load right
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = eq t9, t12
    t14 = and t6, t13
    return t14
end
fn operator!=(left &Vec, right &Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = nq t2, t5
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = load right
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = nq t9, t12
    t14 = or t6, t13
    return t14
end
fn main() i32:
    declare a Vec
    declare b Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr b, 0 i32
    t1 = 1 i32
    if:
        t2 = ref a
        t3 = ref b
        t4 = call operator==(t2, t3)
    then t4:
        t5 = array "equal\n"
        t6 = call printf(t5)
    end
    t7 = attr b, 1 i32
    t7 = 5 i32
    if:
        t8 = ref a
        t9 = ref b
        t10 = call operator!=(t8, t9)
    then t10:
        t11 = array "different\n"
        t12 = call printf(t11)
    end
    return 0 i32
end
```

## 030 — operator: += changes the left struct

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator+=(left &Vec, right &Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load left
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = load right
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = add t4, t7
    t1 = t8
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load t12
    t14 = load right
    t15 = attr t14, 1 i32
    t16 = load t15
    t17 = add t13, t16
    t10 = t17
    return
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Vec
    t2 = attr b, 0 i32
    t2 = 10 i32
    t3 = attr b, 1 i32
    t3 = 20 i32
    t4 = ref a
    t5 = ref b
    call operator+=(t4, t5)
    t6 = ref a
    t7 = ref b
    call operator+=(t6, t7)
    t8 = array "%d %d\n"
    t9 = attr a, 0 i32
    t10 = load t9
    t11 = attr a, 1 i32
    t12 = load t11
    t13 = call printf(t8, t10, t12)
    return 0 i32
end
```

## 031 — operator: the right operand may be another type

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator*(left &Vec, n i32) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load n
    t5 = mul t3, t4
    t0 = t5
    t6 = attr r, 1 i32
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = load n
    t11 = mul t9, t10
    t6 = t11
    t12 = load r
    return t12
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 3 i32
    t1 = attr a, 1 i32
    t1 = 4 i32
    declare c Vec
    t2 = ref a
    t3 = call operator*(t2, 5 i32)
    c = t3
    t4 = array "%d %d\n"
    t5 = attr c, 0 i32
    t6 = load t5
    t7 = attr c, 1 i32
    t8 = load t7
    t9 = call printf(t4, t6, t8)
    return 0 i32
end
```

## 032 — operator: overloads are picked by the right operand type

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator+(left &Vec, right &Vec) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load right
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = add t3, t6
    t0 = t7
    t8 = attr r, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load right
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = add t11, t14
    t8 = t15
    t16 = load r
    return t16
end
fn operator+(left &Vec, n i32) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load n
    t5 = add t3, t4
    t0 = t5
    t6 = attr r, 1 i32
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = load n
    t11 = add t9, t10
    t6 = t11
    t12 = load r
    return t12
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Vec
    t2 = attr b, 0 i32
    t2 = 10 i32
    t3 = attr b, 1 i32
    t3 = 20 i32
    declare c Vec
    t4 = ref a
    t5 = ref b
    t6 = call operator+(t4, t5)
    c = t6
    declare d Vec
    t7 = ref a
    t8 = call operator+(t7, 100 i32)
    d = t8
    t9 = array "%d %d | %d %d\n"
    t10 = attr c, 0 i32
    t11 = load t10
    t12 = attr c, 1 i32
    t13 = load t12
    t14 = attr d, 0 i32
    t15 = load t14
    t16 = attr d, 1 i32
    t17 = load t16
    t18 = call printf(t9, t11, t13, t15, t17)
    return 0 i32
end
```

## 033 — operator: < and >= on structs

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator<(left &Vec, right &Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = lt t2, t5
    return t6
end
fn operator>=(left &Vec, right &Vec) u1:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = ge t2, t5
    return t6
end
fn main() i32:
    declare a Vec
    declare b Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr b, 0 i32
    t1 = 2 i32
    if:
        t2 = ref a
        t3 = ref b
        t4 = call operator<(t2, t3)
    then t4:
        t5 = array "less\n"
        t6 = call printf(t5)
    end
    if:
        t7 = ref a
        t8 = ref b
        t9 = call operator>=(t7, t8)
    then t9:
        t10 = array "not reached\n"
        t11 = call printf(t10)
    end
    return 0 i32
end
```

## 034 — operator: used on ref parameters

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator+(left &Vec, right &Vec) Vec:
    declare r Vec
    t0 = attr r, 0 i32
    t1 = load left
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = load right
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = add t3, t6
    t0 = t7
    t8 = attr r, 1 i32
    t9 = load left
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = load right
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = add t11, t14
    t8 = t15
    t16 = load r
    return t16
end
fn sum(a &Vec, b &Vec) i32:
    declare c Vec
    t0 = load a
    t1 = ref t0
    t2 = load b
    t3 = ref t2
    t4 = call operator+(t1, t3)
    c = t4
    t5 = attr c, 0 i32
    t6 = load t5
    t7 = attr c, 1 i32
    t8 = load t7
    t9 = add t6, t8
    return t9
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr a, 1 i32
    t1 = 2 i32
    declare b Vec
    t2 = attr b, 0 i32
    t2 = 10 i32
    t3 = attr b, 1 i32
    t3 = 20 i32
    t4 = array "%d\n"
    t5 = ref a
    t6 = ref b
    t7 = call sum(t5, t6)
    t8 = call printf(t4, t7)
    return 0 i32
end
```

## 035 — operator: a struct without the operator is an error

```ucg
```

## 036 — operator: the right operand type must match

```ucg
```

## 037 — operator: an operator inside a struct is an error

```ucg
```

## 038 — operator: missing the operator symbol

```ucg
```

## 039 — operator: += needs its own operator

```ucg
```

## 040 — for: over a struct that has operator in

```ucg
struct Range(start i32, end i32)
proto printf(fmt i8[], ...) i32
fn create(start i32, end i32) Range:
    declare r Range
    t0 = attr r, 0 i32
    t1 = load start
    t0 = t1
    t2 = attr r, 1 i32
    t3 = load end
    t2 = t3
    t4 = load r
    return t4
end
fn operator.in(value &Range, i &i32, x &i32) u1:
    if:
        t0 = load value
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load i
        t4 = load t3
        t5 = add t2, t4
        t6 = load value
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        return 0 u1
    end
    t10 = load x
    t11 = load value
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load i
    t15 = load t14
    t16 = add t13, t15
    t10 = t16
    t17 = load i
    t18 = load i
    t19 = load t18
    t20 = add t19, 1 i32
    t17 = t20
    return 1 u1
end
fn main() i32:
    declare r Range
    t0 = call create(0 i32, 5 i32)
    r = t0
    t1 = ref r
    declare a.index i32
    a.index = 0 i32
    declare a i32
    while:
        t2 = ref a.index
        t3 = ref a
        t4 = call operator.in(t1, t2, t3)
    then t4:
        t5 = array "%d "
        t6 = load a
        t7 = call printf(t5, t6)
    end
    t8 = array "\n"
    t9 = call printf(t8)
    return 0 i32
end
```

## 041 — for: over the result of a call

```ucg
struct Range(start i32, end i32)
proto printf(fmt i8[], ...) i32
fn create(start i32, end i32) Range:
    declare r Range
    t0 = attr r, 0 i32
    t1 = load start
    t0 = t1
    t2 = attr r, 1 i32
    t3 = load end
    t2 = t3
    t4 = load r
    return t4
end
fn operator.in(value &Range, i &i32, x &i32) u1:
    if:
        t0 = load value
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load i
        t4 = load t3
        t5 = add t2, t4
        t6 = load value
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        return 0 u1
    end
    t10 = load x
    t11 = load value
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load i
    t15 = load t14
    t16 = add t13, t15
    t10 = t16
    t17 = load i
    t18 = load i
    t19 = load t18
    t20 = add t19, 1 i32
    t17 = t20
    return 1 u1
end
fn main() i32:
    t0 = call create(3 i32, 6 i32)
    declare create.value Range
    create.value = t0
    t1 = ref create.value
    declare a.index i32
    a.index = 0 i32
    declare a i32
    while:
        t2 = ref a.index
        t3 = ref a
        t4 = call operator.in(t1, t2, t3)
    then t4:
        t5 = array "%d "
        t6 = load a
        t7 = call printf(t5, t6)
    end
    t8 = array "\n"
    t9 = call printf(t8)
    return 0 i32
end
```

## 042 — for: break and continue

```ucg
struct Range(start i32, end i32)
proto printf(fmt i8[], ...) i32
fn create(start i32, end i32) Range:
    declare r Range
    t0 = attr r, 0 i32
    t1 = load start
    t0 = t1
    t2 = attr r, 1 i32
    t3 = load end
    t2 = t3
    t4 = load r
    return t4
end
fn operator.in(value &Range, i &i32, x &i32) u1:
    if:
        t0 = load value
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load i
        t4 = load t3
        t5 = add t2, t4
        t6 = load value
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        return 0 u1
    end
    t10 = load x
    t11 = load value
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load i
    t15 = load t14
    t16 = add t13, t15
    t10 = t16
    t17 = load i
    t18 = load i
    t19 = load t18
    t20 = add t19, 1 i32
    t17 = t20
    return 1 u1
end
fn main() i32:
    t0 = call create(0 i32, 10 i32)
    declare create.value Range
    create.value = t0
    t1 = ref create.value
    declare a.index i32
    a.index = 0 i32
    declare a i32
    while:
        t2 = ref a.index
        t3 = ref a
        t4 = call operator.in(t1, t2, t3)
    then t4:
        if:
            t5 = load a
            t6 = eq t5, 2 i32
        then t6:
            continue
        end
        if:
            t7 = load a
            t8 = eq t7, 5 i32
        then t8:
            break
        end
        t9 = array "%d "
        t10 = load a
        t11 = call printf(t9, t10)
    end
    t12 = array "\n"
    t13 = call printf(t12)
    return 0 i32
end
```

## 043 — for: nested loops

```ucg
struct Range(start i32, end i32)
proto printf(fmt i8[], ...) i32
fn create(start i32, end i32) Range:
    declare r Range
    t0 = attr r, 0 i32
    t1 = load start
    t0 = t1
    t2 = attr r, 1 i32
    t3 = load end
    t2 = t3
    t4 = load r
    return t4
end
fn operator.in(value &Range, i &i32, x &i32) u1:
    if:
        t0 = load value
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load i
        t4 = load t3
        t5 = add t2, t4
        t6 = load value
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        return 0 u1
    end
    t10 = load x
    t11 = load value
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load i
    t15 = load t14
    t16 = add t13, t15
    t10 = t16
    t17 = load i
    t18 = load i
    t19 = load t18
    t20 = add t19, 1 i32
    t17 = t20
    return 1 u1
end
fn main() i32:
    t0 = call create(0 i32, 2 i32)
    declare create.value Range
    create.value = t0
    t1 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t2 = ref i.index
        t3 = ref i
        t4 = call operator.in(t1, t2, t3)
    then t4:
        t5 = call create(0 i32, 3 i32)
        declare create.value Range
        create.value = t5
        t6 = ref create.value
        declare j.index i32
        j.index = 0 i32
        declare j i32
        while:
            t7 = ref j.index
            t8 = ref j
            t9 = call operator.in(t6, t7, t8)
        then t9:
            t10 = array "%d%d "
            t11 = load i
            t12 = load j
            t13 = call printf(t10, t11, t12)
        end
    end
    t14 = array "\n"
    t15 = call printf(t14)
    return 0 i32
end
```

## 044 — for: the loop variable takes the type of the operator's x

```ucg
struct Range(start i32, end i32)
proto printf(fmt i8[], ...) i32
fn create(start i32, end i32) Range:
    declare r Range
    t0 = attr r, 0 i32
    t1 = load start
    t0 = t1
    t2 = attr r, 1 i32
    t3 = load end
    t2 = t3
    t4 = load r
    return t4
end
fn operator.in(value &Range, i &i32, x &i64) u1:
    if:
        t0 = load value
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load i
        t4 = load t3
        t5 = add t2, t4
        t6 = load value
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        return 0 u1
    end
    t10 = load x
    t11 = load value
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load i
    t15 = load t14
    t16 = add t13, t15
    t17 = cast t16 to i64
    t10 = t17
    t18 = load i
    t19 = load i
    t20 = load t19
    t21 = add t20, 1 i32
    t18 = t21
    return 1 u1
end
fn main() i32:
    declare big i64
    big = 0 i64
    t0 = call create(0 i32, 4 i32)
    declare create.value Range
    create.value = t0
    t1 = ref create.value
    declare a.index i32
    a.index = 0 i32
    declare a i64
    while:
        t2 = ref a.index
        t3 = ref a
        t4 = call operator.in(t1, t2, t3)
    then t4:
        t5 = load big
        t6 = load a
        t7 = mul t6, 1000000000 i64
        t8 = add t5, t7
        big = t8
    end
    t9 = array "%ld\n"
    t10 = load big
    t11 = call printf(t9, t10)
    return 0 i32
end
```

## 045 — for: a non-iterable value is an error

```ucg
```

## 046 — for: a name is needed after for

```ucg
```

## 047 — for: in is needed after the name

```ucg
```

## 048 — for: a struct without operator in is an error

```ucg
```

## 049 — for: operator in needs i and x as refs

```ucg
```

## 050 — operator: an undeclared right operand reports one error

```ucg
```

## 051 — clean: locals are cleaned at the end of the block, in reverse

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    declare a Tag
    t0 = call create(1 i32)
    a = t0
    declare b Tag
    t1 = call create(2 i32)
    b = t1
    t2 = array "body\n"
    t3 = call printf(t2)
    t4 = ref b
    call operator.clean(t4)
    t5 = ref a
    call operator.clean(t5)
    return 0 i32
end
```

## 052 — clean: return unwinds every scope and keeps the returned local

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn early() i32:
    declare a Tag
    t0 = call create(1 i32)
    a = t0
    if:
        t1 = lt 1 i32, 2 i32
    then t1:
        declare b Tag
        t2 = call create(10 i32)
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
    t0 = call create(99 i32)
    t = t0
    t1 = load t
    return t1
end
fn main() i32:
    declare r i32
    t0 = call early()
    r = t0
    t1 = array "early %d\n"
    t2 = load r
    t3 = call printf(t1, t2)
    declare g Tag
    t4 = call giveback()
    g = t4
    t5 = array "g %d\n"
    t6 = attr g, 0 i32
    t7 = load t6
    t8 = call printf(t5, t7)
    t9 = ref g
    call operator.clean(t9)
    return 0 i32
end
```

## 053 — clean: continue and break clean the loop body locals

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        declare h Tag
        t2 = load i
        t3 = add 20 i32, t2
        t4 = call create(t3)
        h = t4
        t5 = load i
        t6 = add t5, 1 i32
        i = t6
        if:
            t7 = load i
            t8 = eq t7, 2 i32
        then t8:
            t9 = ref h
            call operator.clean(t9)
            continue
        end
        if:
            t10 = load i
            t11 = eq t10, 3 i32
        then t11:
            t12 = ref h
            call operator.clean(t12)
            break
        end
        t13 = array "loop %d\n"
        t14 = load i
        t15 = call printf(t13, t14)
        t16 = ref h
        call operator.clean(t16)
    end
    t17 = array "end\n"
    t18 = call printf(t17)
    return 0 i32
end
```

## 054 — clean: a call result that is not stored is cleaned at once

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    t0 = call create(5 i32)
    declare create.value Tag
    create.value = t0
    t1 = ref create.value
    call operator.clean(t1)
    t2 = array "after\n"
    t3 = call printf(t2)
    return 0 i32
end
```

## 055 — clean: temporaries of operators die at the end of the statement

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn Tag.show(self &Tag) void:
    t0 = array "show %d\n"
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn operator+(left &Tag, right &Tag) Tag:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = add t2, t5
    t7 = call create(t6)
    return t7
end
fn main() i32:
    declare a Tag
    t0 = call create(1 i32)
    a = t0
    declare b Tag
    t1 = call create(2 i32)
    b = t1
    t2 = ref a
    t3 = ref b
    t4 = call operator+(t2, t3)
    declare operator+.value Tag
    operator+.value = t4
    t5 = ref operator+.value
    call Tag.show(t5)
    t6 = ref operator+.value
    call operator.clean(t6)
    t7 = array "--\n"
    t8 = call printf(t7)
    t9 = ref a
    t10 = ref b
    t11 = call operator+(t9, t10)
    declare operator+.value Tag
    operator+.value = t11
    t12 = ref operator+.value
    t13 = ref a
    t14 = call operator+(t12, t13)
    declare operator+.value Tag
    operator+.value = t14
    t15 = ref operator+.value
    call Tag.show(t15)
    t16 = ref operator+.value
    call operator.clean(t16)
    t17 = ref operator+.value
    call operator.clean(t17)
    t18 = array "end\n"
    t19 = call printf(t18)
    t20 = ref b
    call operator.clean(t20)
    t21 = ref a
    call operator.clean(t21)
    return 0 i32
end
```

## 056 — clean: attributes are cleaned after the struct, in reverse

```ucg
struct Tag(id i32)
struct Pair(first Tag, second Tag, n i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop tag %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn operator.clean(value &Pair) void:
    t0 = array "drop pair %d\n"
    t1 = load value
    t2 = attr t1, 2 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn main() i32:
    declare p Pair
    t0 = attr p, 0 i32
    t1 = attr t0, 0 i32
    t1 = 1 i32
    t2 = attr p, 1 i32
    t3 = attr t2, 0 i32
    t3 = 2 i32
    t4 = attr p, 2 i32
    t4 = 7 i32
    t5 = ref p
    call operator.clean(t5)
    t6 = attr p, 1 i32
    t7 = ref t6
    call operator.clean(t7)
    t8 = attr p, 0 i32
    t9 = ref t8
    call operator.clean(t9)
    return 0 i32
end
```

## 057 — clean: a struct without operator clean calls nothing

```ucg
struct Plain(x i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare p Plain
    t0 = attr p, 0 i32
    t0 = 3 i32
    t1 = array "%d\n"
    t2 = attr p, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    return 0 i32
end
```

## 058 — clean: locals of a match branch

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    declare n i32
    n = 2 i32
    t0 = load n
    if:
        t1 = eq t0, 2 i32
    then t1:
        declare a Tag
        t2 = call create(2 i32)
        a = t2
        t3 = array "case\n"
        t4 = call printf(t3)
        t5 = ref a
        call operator.clean(t5)
    else:
        declare b Tag
        t6 = call create(3 i32)
        b = t6
        t7 = ref b
        call operator.clean(t7)
    end
    t8 = array "end\n"
    t9 = call printf(t8)
    return 0 i32
end
```

## 059 — clean: locals of a for body, and the iterated temporary after the loop

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn operator.in(value &Tag, i &i32, x &i32) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load value
        t3 = attr t2, 0 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load x
    t7 = load i
    t8 = load t7
    t6 = t8
    t9 = load i
    t10 = load i
    t11 = load t10
    t12 = add t11, 1 i32
    t9 = t12
    return 1 u1
end
fn main() i32:
    t0 = call create(4 i32)
    declare create.value Tag
    create.value = t0
    t1 = ref create.value
    declare n.index i32
    n.index = 0 i32
    declare n i32
    while:
        t2 = ref n.index
        t3 = ref n
        t4 = call operator.in(t1, t2, t3)
    then t4:
        declare t Tag
        t5 = load n
        t6 = add t5, 100 i32
        t7 = call create(t6)
        t = t7
        if:
            t8 = load n
            t9 = eq t8, 2 i32
        then t9:
            t10 = ref t
            call operator.clean(t10)
            break
        end
        t11 = ref t
        call operator.clean(t11)
    end
    t12 = ref create.value
    call operator.clean(t12)
    t13 = array "end\n"
    t14 = call printf(t13)
    return 0 i32
end
```

## 060 — clean: operator clean takes one &Struct

```ucg
```

## 061 — copy: operator = builds a declared struct from another

```ucg
struct Vec(x i32, tag i32)
proto printf(fmt i8[], ...) i32
fn operator=(left &Vec, right &Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t6 = 99 i32
    return
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 5 i32
    declare b Vec
    t1 = ref a
    declare copy Vec
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    b = t3
    t4 = array "decl %d %d\n"
    t5 = attr b, 0 i32
    t6 = load t5
    t7 = attr b, 1 i32
    t8 = load t7
    t9 = call printf(t4, t6, t8)
    return 0 i32
end
```

## 062 — copy: operator = is used on reassignment

```ucg
struct Vec(x i32, tag i32)
proto printf(fmt i8[], ...) i32
fn operator=(left &Vec, right &Vec) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t6 = 99 i32
    return
end
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 5 i32
    declare c Vec
    t1 = ref a
    declare copy Vec
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    c = t3
    t4 = array "assign %d %d\n"
    t5 = attr c, 0 i32
    t6 = load t5
    t7 = attr c, 1 i32
    t8 = load t7
    t9 = call printf(t4, t6, t8)
    return 0 i32
end
```

## 063 — copy: operator = from another type, on declaration and assignment

```ucg
struct Vec(x i32, y i32)
proto printf(fmt i8[], ...) i32
fn operator=(left &Vec, n i32) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load n
    t1 = t2
    t3 = load left
    t4 = attr t3, 1 i32
    t5 = load n
    t6 = mul t5, 2 i32
    t4 = t6
    return
end
fn main() i32:
    declare v Vec
    declare copy Vec
    t0 = ref copy
    call operator=(t0, 4 i32)
    t1 = load copy
    v = t1
    t2 = array "%d %d\n"
    t3 = attr v, 0 i32
    t4 = load t3
    t5 = attr v, 1 i32
    t6 = load t5
    t7 = call printf(t2, t4, t6)
    declare copy Vec
    t8 = ref copy
    call operator=(t8, 7 i32)
    t9 = load copy
    v = t9
    t10 = array "%d %d\n"
    t11 = attr v, 0 i32
    t12 = load t11
    t13 = attr v, 1 i32
    t14 = load t13
    t15 = call printf(t10, t12, t14)
    return 0 i32
end
```

## 064 — copy: a call result is moved, not copied

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    declare b Tag
    t0 = call create(1 i32)
    b = t0
    t1 = array "b %d\n"
    t2 = attr b, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    t5 = ref b
    call operator.clean(t5)
    return 0 i32
end
```

## 065 — copy: a by-value argument is copied and cleaned by the callee

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator=(left &Tag, right &Tag) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = add t4, 1000 i32
    t1 = t5
    t6 = array "copy %d\n"
    t7 = load right
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = call printf(t6, t9)
    return
end
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn create(n i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load n
    t0 = t1
    t2 = load t
    return t2
end
fn take(t Tag) i32:
    t0 = array "take %d\n"
    t1 = attr t, 0 i32
    t2 = load t1
    t3 = call printf(t0, t2)
    t4 = attr t, 0 i32
    t5 = load t4
    t6 = ref t
    call operator.clean(t6)
    return t5
end
fn main() i32:
    declare a Tag
    t0 = call create(1 i32)
    a = t0
    declare n i32
    t1 = ref a
    declare copy Tag
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    t4 = call take(t3)
    n = t4
    t5 = array "after %d\n"
    t6 = load n
    t7 = call printf(t5, t6)
    declare m i32
    t8 = call create(2 i32)
    t9 = call take(t8)
    m = t9
    t10 = array "end %d\n"
    t11 = load m
    t12 = call printf(t10, t11)
    t13 = ref a
    call operator.clean(t13)
    return 0 i32
end
```

## 066 — copy: a struct with clean and no operator = can't be copied

```ucg
```

## 067 — copy: a struct with clean and no operator = can't be passed by value

```ucg
```

## 068 — copy: returning an attribute copies it

```ucg
struct Tag(id i32)
struct Holder(inner Tag)
proto printf(fmt i8[], ...) i32
fn operator=(left &Tag, right &Tag) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = add t4, 1000 i32
    t1 = t5
    t6 = array "copy %d\n"
    t7 = load right
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = call printf(t6, t9)
    return
end
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn inner(h &Holder) Tag:
    t0 = load h
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare copy Tag
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    return t4
end
fn main() i32:
    declare h Holder
    t0 = attr h, 0 i32
    t1 = attr t0, 0 i32
    t1 = 5 i32
    declare t Tag
    t2 = ref h
    t3 = call inner(t2)
    t = t3
    t4 = array "got %d\n"
    t5 = attr t, 0 i32
    t6 = load t5
    t7 = call printf(t4, t6)
    t8 = ref t
    call operator.clean(t8)
    t9 = attr h, 0 i32
    t10 = ref t9
    call operator.clean(t10)
    return 0 i32
end
```

## 069 — copy: a plain struct is copied bit by bit

```ucg
struct Vec(x i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a Vec
    t0 = attr a, 0 i32
    t0 = 3 i32
    declare b Vec
    t1 = load a
    b = t1
    t2 = attr b, 0 i32
    t2 = 4 i32
    t3 = array "%d %d\n"
    t4 = attr a, 0 i32
    t5 = load t4
    t6 = attr b, 0 i32
    t7 = load t6
    t8 = call printf(t3, t5, t7)
    return 0 i32
end
```

## 070 — static: a pub fn has no self, is called with ::, and statics compose

```ucg
struct Room(floor i32)
struct Tower(height i32)
proto printf(fmt i8[], ...) i32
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
    declare a Room
    t0 = call Room.create(3 i32)
    a = t0
    declare b Tower
    t1 = call Tower.create(9 i32)
    b = t1
    t2 = array "room %d tower %d\n"
    t3 = attr a, 0 i32
    t4 = load t3
    t5 = attr b, 0 i32
    t6 = load t5
    t7 = call printf(t2, t4, t6)
    t8 = array "zero %d\n"
    t9 = call Room.zero()
    declare zero.value Room
    zero.value = t9
    t10 = attr zero.value, 0 i32
    t11 = load t10
    t12 = call printf(t8, t11)
    t13 = array "level %d\n"
    t14 = call Room.level(4 i32)
    t15 = call printf(t13, t14)
    t16 = array "method %d\n"
    t17 = call Room.create(5 i32)
    declare create.value Room
    create.value = t17
    t18 = ref create.value
    t19 = call Room.depth(t18)
    t20 = call printf(t16, t19)
    declare n i32
    t21 = call Room.create(2 i32)
    declare create.value Room
    create.value = t21
    t22 = ref create.value
    t23 = call Room.depth(t22)
    t24 = call Tower.create(1 i32)
    declare create.value Tower
    create.value = t24
    t25 = attr create.value, 0 i32
    t26 = load t25
    t27 = add t23, t26
    n = t27
    t28 = array "mixed %d\n"
    t29 = load n
    t30 = call printf(t28, t29)
    return 0 i32
end
```

## 071 — static: calling a non-pub method with ::

```ucg
```

## 072 — static: :: on a name that does not exist

```ucg
```

## 073 — static: :: on a struct needs a call

```ucg
```

## 074 — static: pub inside a struct must be followed by fn

```ucg
```

## 075 — static: an instance method called with :: instead of .

```ucg
```

## 076 — static: a pub fn called with . instead of ::

```ucg
```

## 077 — static: pub may only be used inside a struct

```ucg
```

## 078 — clean: globals and mod globals are cleaned when main ends

```ucg
struct Tag(id i32)
global app.t Tag
global a Tag
global b Tag
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn make(id i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load id
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    t0 = attr a, 0 i32
    t0 = 1 i32
    t1 = attr b, 0 i32
    t1 = 2 i32
    t2 = attr app.t, 0 i32
    t2 = 3 i32
    declare local Tag
    t3 = call make(9 i32)
    local = t3
    t4 = array "run\n"
    t5 = call printf(t4)
    t6 = ref local
    call operator.clean(t6)
    t7 = ref b
    call operator.clean(t7)
    t8 = ref a
    call operator.clean(t8)
    t9 = ref app.t
    call operator.clean(t9)
    return 0 i32
end
```

## 079 — clean: globals are cleaned on an early return from main

```ucg
struct Tag(id i32)
global app.t Tag
global g Tag
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn stop(n i32) void:
    declare local Tag
    t0 = attr local, 0 i32
    t1 = load n
    t0 = t1
    t2 = array "stop %d\n"
    t3 = load n
    t4 = call printf(t2, t3)
    t5 = ref local
    call operator.clean(t5)
    return
end
fn main() i32:
    t0 = attr g, 0 i32
    t0 = 1 i32
    t1 = attr app.t, 0 i32
    t1 = 2 i32
    call stop(7 i32)
    if:
        t2 = attr g, 0 i32
        t3 = load t2
        t4 = eq t3, 1 i32
    then t4:
        t5 = array "early\n"
        t6 = call printf(t5)
        t7 = ref g
        call operator.clean(t7)
        t8 = ref app.t
        call operator.clean(t8)
        return 1 i32
    end
    t9 = ref g
    call operator.clean(t9)
    t10 = ref app.t
    call operator.clean(t10)
    return 0 i32
end
```

## 080 — clean: globals are cleaned when main falls off its end

```ucg
struct Tag(id i32)
global g Tag
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn main() i32:
    t0 = attr g, 0 i32
    t0 = 5 i32
    t1 = array "end\n"
    t2 = call printf(t1)
    t3 = ref g
    call operator.clean(t3)
    return 0 i32
end
```

## 081 — string: a String on malloc, copied, passed by ref and returned

```ucg
struct String(data i8[], size u64)
proto printf(fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn operator=(left &String, right i8[]) void:
    t0 = load left
    t1 = attr t0, 1 i32
    t2 = load right
    t3 = call strlen(t2)
    t1 = t3
    t4 = load left
    t5 = attr t4, 0 i32
    t6 = load left
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = add t8, 1 u64
    t10 = call malloc(t9)
    t5 = t10
    t11 = load left
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load right
    t15 = load left
    t16 = attr t15, 1 i32
    t17 = load t16
    t18 = add t17, 1 u64
    t19 = call memcpy(t13, t14, t18)
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = load right
    t2 = attr t1, 0 i32
    t3 = load t2
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = ref t0
    call operator.clean(t6)
    t0 = t5
    return
end
fn operator.clean(value &String) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    return
end
fn greet(name &String) String:
    declare hello String
    t0 = array "hello"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    hello = t2
    t3 = array "%s %s\n"
    t4 = attr hello, 0 i32
    t5 = load t4
    t6 = load name
    t7 = attr t6, 0 i32
    t8 = load t7
    t9 = call printf(t3, t5, t8)
    t10 = load hello
    return t10
end
fn main() i32:
    declare name String
    t0 = array "ura"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    name = t2
    declare copy String
    t3 = ref name
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    copy = t5
    t6 = attr copy, 0 i32
    t7 = load t6
    t8 = access t7, 0 i32
    t8 = 85 i8
    t9 = array "%s %s %d\n"
    t10 = attr name, 0 i32
    t11 = load t10
    t12 = attr copy, 0 i32
    t13 = load t12
    t14 = attr copy, 1 i32
    t15 = load t14
    t16 = call printf(t9, t11, t13, t15)
    declare back String
    t17 = ref name
    t18 = call greet(t17)
    back = t18
    t19 = array "%s\n"
    t20 = attr back, 0 i32
    t21 = load t20
    t22 = call printf(t19, t21)
    t23 = ref back
    call operator.clean(t23)
    t24 = ref copy
    call operator.clean(t24)
    t25 = ref name
    call operator.clean(t25)
    return 0 i32
end
```

## 082 — clean: the old value is cleaned when a variable is reassigned

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn make(id i32) Tag:
    declare t Tag
    t0 = attr t, 0 i32
    t1 = load id
    t0 = t1
    t2 = load t
    return t2
end
fn main() i32:
    declare tag Tag
    t0 = call make(1 i32)
    tag = t0
    t1 = call make(2 i32)
    t2 = ref tag
    call operator.clean(t2)
    tag = t1
    t3 = array "end\n"
    t4 = call printf(t3)
    t5 = ref tag
    call operator.clean(t5)
    return 0 i32
end
```

## 083 — operator $: a struct turns into text, through another struct too

```ucg
struct String(data i8[], size u64)
struct Point(x i32)
proto printf(fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn operator=(left &String, right i8[]) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = nq t2, t3
    then t4:
        t5 = load left
        t6 = attr t5, 0 i32
        t7 = load t6
        call free(t7)
        t8 = load left
        t9 = attr t8, 1 i32
        t9 = 0 u64
    end
    t10 = load left
    t11 = attr t10, 1 i32
    t12 = load right
    t13 = call strlen(t12)
    t11 = t13
    t14 = load left
    t15 = attr t14, 0 i32
    t16 = load left
    t17 = attr t16, 1 i32
    t18 = load t17
    t19 = add t18, 1 u64
    t20 = call malloc(t19)
    t15 = t20
    t21 = load left
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load right
    t25 = load left
    t26 = attr t25, 1 i32
    t27 = load t26
    t28 = add t27, 1 u64
    t29 = call memcpy(t23, t24, t28)
    return
end
fn operator.clean(value &String) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    return
end
fn operator$(value &String) i8[]:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn operator$(value &Point) String:
    declare text String
    t0 = array "a point"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    text = t2
    t3 = load text
    return t3
end
fn main() i32:
    declare name String
    t0 = array "ura"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    name = t2
    t3 = array "again"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = ref name
    call operator.clean(t6)
    name = t5
    declare p Point
    t7 = array "%s\n"
    t8 = ref name
    t9 = call operator$(t8)
    t10 = call printf(t7, t9)
    t11 = array "%s\n"
    t12 = ref p
    t13 = call operator$(t12)
    declare operator$.value String
    operator$.value = t13
    t14 = ref operator$.value
    t15 = call operator$(t14)
    t16 = call printf(t11, t15)
    t17 = ref operator$.value
    call operator.clean(t17)
    t18 = array "%s and %s\n"
    t19 = ref name
    t20 = call operator$(t19)
    t21 = ref p
    t22 = call operator$(t21)
    declare operator$.value String
    operator$.value = t22
    t23 = ref operator$.value
    t24 = call operator$(t23)
    t25 = call printf(t18, t20, t24)
    t26 = ref operator$.value
    call operator.clean(t26)
    t27 = array "%s\n"
    t28 = format "%d", 5 i32
    t29 = call printf(t27, t28)
    free t28
    t30 = ref name
    call operator.clean(t30)
    return 0 i32
end
```

## 084 — operator $: a struct without it prints its attributes, a returned literal stays alive

```ucg
struct Point(x i32, y i32)
struct Line(start Point, end_at Point)
struct User(name i8[], grade i8, active u1, scores i32[], home &Point)
struct Node(value i32, next &Node)
struct Tag(id i32)
struct Box(tag Tag, id i32)
proto printf(fmt i8[], ...) i32
fn text(line i8[]) void:
    t0 = array "%s"
    t1 = load line
    t2 = call printf(t0, t1)
    return
end
fn operator$(value &Tag) i8[]:
    t0 = array "my tag"
    return t0
end
fn make() Line:
    t0 = array "make runs once\n"
    call text(t0)
    declare line Line
    t1 = attr line, 1 i32
    t2 = attr t1, 0 i32
    t2 = 3 i32
    t3 = attr line, 1 i32
    t4 = attr t3, 1 i32
    t4 = 4 i32
    t5 = load line
    return t5
end
fn main() i32:
    declare point Point
    t0 = attr point, 0 i32
    t0 = 1 i32
    t1 = attr point, 1 i32
    t1 = 2 i32
    t2 = array ""
    t3 = array "Point{"
    t4 = array "x: "
    t5 = attr point, 0 i32
    t6 = load t5
    t7 = array ", y: "
    t8 = attr point, 1 i32
    t9 = load t8
    t10 = array "}"
    t11 = array "\n"
    t12 = format "%s%s%s%d%s%d%s%s", t2, t3, t4, t6, t7, t9, t10, t11
    call text(t12)
    free t12
    declare user User
    t13 = attr user, 0 i32
    t14 = array "abc"
    t13 = t14
    t15 = attr user, 1 i32
    t15 = 65 i8
    t16 = attr user, 2 i32
    t16 = 1 u1
    t17 = attr user, 4 i32
    t18 = ref point
    t17 = t18
    t19 = array ""
    t20 = array "User{"
    t21 = array "name: "
    t22 = attr user, 0 i32
    t23 = load t22
    t24 = array ", grade: "
    t25 = attr user, 1 i32
    t26 = load t25
    t27 = cast t26 to i32
    t28 = array ", active: "
    t29 = attr user, 2 i32
    t30 = load t29
    t31 = array ", scores: "
    t32 = array "[..]"
    t33 = array ", home: "
    t34 = array "&Point"
    t35 = array "}"
    t36 = array "\n"
    t37 = format "%s%s%s%s%s%c%s%s%s%s%s%s%s%s", t19, t20, t21, t23, t24, t27, t28, t30, t31, t32, t33, t34, t35, t36
    call text(t37)
    free t37
    declare node Node
    t38 = attr node, 0 i32
    t38 = 5 i32
    t39 = array ""
    t40 = array "Node{"
    t41 = array "value: "
    t42 = attr node, 0 i32
    t43 = load t42
    t44 = array ", next: "
    t45 = array "&Node"
    t46 = array "}"
    t47 = array "\n"
    t48 = format "%s%s%s%d%s%s%s%s", t39, t40, t41, t43, t44, t45, t46, t47
    call text(t48)
    free t48
    declare box Box
    t49 = attr box, 1 i32
    t49 = 7 i32
    t50 = array ""
    t51 = array "Box{"
    t52 = array "tag: "
    t53 = attr box, 0 i32
    t54 = ref t53
    t55 = call operator$(t54)
    t56 = array ", id: "
    t57 = attr box, 1 i32
    t58 = load t57
    t59 = array "}"
    t60 = array "\n"
    t61 = format "%s%s%s%s%s%d%s%s", t50, t51, t52, t55, t56, t58, t59, t60
    call text(t61)
    free t61
    t62 = array ""
    t63 = array "Line{"
    t64 = array "start: "
    t65 = array "Point{"
    t66 = array "x: "
    t67 = call make()
    declare make.value Line
    make.value = t67
    t68 = attr make.value, 0 i32
    t69 = attr t68, 0 i32
    t70 = load t69
    t71 = array ", y: "
    t72 = attr make.value, 0 i32
    t73 = attr t72, 1 i32
    t74 = load t73
    t75 = array "}"
    t76 = array ", end_at: "
    t77 = array "Point{"
    t78 = array "x: "
    t79 = attr make.value, 1 i32
    t80 = attr t79, 0 i32
    t81 = load t80
    t82 = array ", y: "
    t83 = attr make.value, 1 i32
    t84 = attr t83, 1 i32
    t85 = load t84
    t86 = array "}"
    t87 = array "}"
    t88 = array "\n"
    t89 = format "%s%s%s%s%s%d%s%d%s%s%s%s%d%s%d%s%s%s", t62, t63, t64, t65, t66, t70, t71, t74, t75, t76, t77, t78, t81, t82, t85, t86, t87, t88
    call text(t89)
    free t89
    return 0 i32
end
```

## 085 — operator $: two that call each other never end

```ucg
```

## 086 — format string: built-in types, char as a letter, structs through operator $

```ucg
struct Point(name i8[])
proto printf(fmt i8[], ...) i32
fn operator$(value &Point) i8[]:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    return t2
end
fn main() i32:
    declare letter i8
    letter = 65 i8
    declare number i8
    number = 65 i8
    declare ok u1
    ok = 1 u1
    declare ratio f32
    ratio = 1.5 f32
    declare large u64
    large = 18000000000000000000 u64
    declare name i8[]
    t0 = array "ura"
    name = t0
    declare point Point
    t1 = attr point, 0 i32
    t2 = array "(3, 4)"
    t1 = t2
    t3 = array "char "
    t4 = load letter
    t5 = cast t4 to i32
    t6 = array ", i8 "
    t7 = load number
    t8 = cast t7 to i32
    t9 = array ", bool "
    t10 = load ok
    t11 = array " "
    t12 = load ok
    t13 = not t12
    t14 = array "\n"
    t15 = format "%s%c%s%d%s%s%s%s%s", t3, t5, t6, t8, t9, t10, t11, t13, t14
    t16 = call printf(t15)
    free t15
    t17 = array "float "
    t18 = load ratio
    t19 = cast t18 to f64
    t20 = array ", u64 "
    t21 = load large
    t22 = array ", {brace}\n"
    t23 = format "%s%f%s%llu%s", t17, t19, t20, t21, t22
    t24 = call printf(t23)
    free t23
    t25 = array "point "
    t26 = ref point
    t27 = call operator$(t26)
    t28 = array ", math "
    t29 = mul 2 i32, 3 i32
    t30 = add 1 i32, t29
    t31 = array ", text "
    t32 = load name
    t33 = array "\n"
    t34 = format "%s%s%s%d%s%s%s", t25, t27, t28, t30, t31, t32, t33
    t35 = call printf(t34)
    free t34
    return 0 i32
end
```

## 087 — operator []: returns an address, so an item is read and written through it

```ucg
struct Bag(data i32[])
proto printf(fmt i8[], ...) i32
proto calloc(count u64, size u64) i32[]
proto free(ptr i32[]) void
fn operator[](list &Bag, index i32) &i32:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn main() i32:
    declare bag Bag
    t0 = attr bag, 0 i32
    t1 = call calloc(10 u64, 4 u64)
    t0 = t1
    t2 = ref bag
    t3 = call operator[](t2, 0 i32)
    t4 = load t3
    t3 = 5 i32
    t5 = ref bag
    t6 = call operator[](t5, 1 i32)
    t7 = load t6
    t8 = ref bag
    t9 = call operator[](t8, 0 i32)
    t10 = load t9
    t11 = load t9
    t12 = add t11, 2 i32
    t6 = t12
    t13 = ref bag
    t14 = call operator[](t13, 1 i32)
    t15 = load t14
    t16 = load t14
    t17 = add t16, 1 i32
    t14 = t17
    declare first &i32
    t18 = ref bag
    t19 = call operator[](t18, 0 i32)
    t20 = load t19
    t21 = ref t19
    first = t21
    t22 = array ""
    t23 = ref bag
    t24 = call operator[](t23, 0 i32)
    t25 = load t24
    t26 = load t24
    t27 = array " "
    t28 = ref bag
    t29 = call operator[](t28, 1 i32)
    t30 = load t29
    t31 = load t29
    t32 = array " "
    t33 = load first
    t34 = load t33
    t35 = array "\n"
    t36 = format "%s%d%s%d%s%d%s", t22, t26, t27, t31, t32, t34, t35
    t37 = call printf(t36)
    free t36
    t38 = attr bag, 0 i32
    t39 = load t38
    call free(t39)
    return 0 i32
end
```

## 088 — operator []: a struct without it can't be indexed

```ucg
```

## 089 — operator []: it must return an address

```ucg
```

## 090 — template: operators on Array<T> inside the template, and a cast between arrays

```ucg
struct Array<i32>(data i32[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn main() i32:
    declare list Array<i32>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 10 i32
    then t1:
        t2 = ref list
        t3 = load i
        call Array<i32>.push(t2, t3)
        t4 = load i
        t5 = add t4, 1 i32
        i = t5
    end
    t6 = ref list
    t7 = call operator[](t6, 0 i32)
    t8 = load t7
    t9 = load t7
    t10 = add t9, 100 i32
    t7 = t10
    t11 = ref list
    declare x.index i32
    x.index = 0 i32
    declare x i32
    while:
        t12 = ref x.index
        t13 = ref x
        t14 = call operator.in(t11, t12, t13)
    then t14:
        t15 = array ""
        t16 = load x
        t17 = array " "
        t18 = format "%s%d%s", t15, t16, t17
        t19 = call printf(t18)
        free t18
    end
    t20 = array "\nsize "
    t21 = attr list, 1 i32
    t22 = load t21
    t23 = array ", room "
    t24 = attr list, 2 i32
    t25 = load t24
    t26 = array "\n"
    t27 = format "%s%d%s%d%s", t20, t22, t23, t25, t26
    t28 = call printf(t27)
    free t27
    t29 = ref list
    call operator.clean(t29)
    return 0 i32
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
        call Array<i32>.grow(t8)
    end
    t9 = load self
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = access t11, t14
    t16 = load value
    t15 = t16
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = add t19, 1 i32
    t18 = t20
    return
end
fn Array<i32>.grow(self &Array<i32>) void:
    t0 = load self
    t1 = attr t0, 2 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = load t3
    t5 = mul t4, 2 i32
    t6 = add t5, 4 i32
    t1 = t6
    declare grown i32[]
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = load t8
    t10 = cast t9 to u64
    t11 = sizeof i32
    t12 = call calloc(t10, t11)
    t13 = cast t12 to i32[]
    grown = t13
    declare used u64
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    t17 = cast t16 to u64
    t18 = sizeof i32
    t19 = mul t17, t18
    used = t19
    if:
        t20 = load used
        t21 = gt t20, 0 u64
    then t21:
        t22 = load grown
        t23 = cast t22 to i8[]
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = cast t26 to i8[]
        t28 = load used
        t29 = call memcpy(t23, t27, t28)
    end
    t30 = load self
    t31 = attr t30, 0 i32
    t32 = load t31
    t33 = cast t32 to i8[]
    call free(t33)
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load grown
    t35 = t36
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
fn operator.in(list &Array<i32>, i &i32, item &i32) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load list
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load item
    t7 = load list
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load i
    t11 = load t10
    t12 = access t9, t11
    t13 = load t12
    t6 = t13
    t14 = load i
    t15 = load i
    t16 = load t15
    t17 = add t16, 1 i32
    t14 = t17
    return 1 u1
end
fn operator.clean(list &Array<i32>) void:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
    call free(t3)
    return
end
```

## 091 — clean(x): cleans one value now and clears it, does nothing for plain types

```ucg
struct Tag(id i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(value &Tag) void:
    t0 = array "drop %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn main() i32:
    declare tag Tag
    t0 = attr tag, 0 i32
    t0 = 1 i32
    t1 = ref tag
    call operator.clean(t1)
    tag = 0 Tag
    t2 = array "dropped\n"
    t3 = call printf(t2)
    declare number i32
    number = 5 i32
    t4 = ref tag
    call operator.clean(t4)
    return 0 i32
end
```

## 092 — clean(x): needs a variable, an attribute or an item

```ucg
```

## 093 — struct: from takes attributes and methods of a template, a struct and a grandparent; overrides win

```ucg
struct Text(first i8, second i8, label i8[], words i32)
struct Title(first i8, second i8, label i8[], words i32, size i32)
proto printf(fmt i8[], ...) i32
fn Text.name(self &Text) i8[]:
    t0 = load self
    t1 = attr t0, 2 i32
    t2 = load t1
    return t2
end
fn Text.set(self &Text, a i8, b i8) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load a
    t1 = t2
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load b
    t4 = t5
    t6 = load self
    t7 = attr t6, 3 i32
    t8 = load t7
    t9 = add t8, 2 i32
    t7 = t9
    return
end
fn Title.set(self &Title, a i8, b i8) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load a
    t1 = t2
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load b
    t4 = t5
    t6 = load self
    t7 = attr t6, 3 i32
    t8 = load t7
    t9 = add t8, 2 i32
    t7 = t9
    return
end
fn Title.kind(self &Title) i8[]:
    t0 = array "title"
    return t0
end
fn main() i32:
    declare text Text
    t0 = attr text, 2 i32
    t1 = array "greeting"
    t0 = t1
    t2 = array ""
    t3 = ref text
    t4 = call Text.name(t3)
    t5 = array " "
    t6 = attr text, 3 i32
    t7 = load t6
    t8 = array " "
    t9 = format "%s%s%s%d%s", t2, t4, t5, t7, t8
    t10 = call printf(t9)
    free t9
    t11 = ref text
    call Text.set(t11, 104 i8, 105 i8)
    t12 = array ""
    t13 = attr text, 3 i32
    t14 = load t13
    t15 = array "\n"
    t16 = format "%s%d%s", t12, t14, t15
    t17 = call printf(t16)
    free t16
    declare title Title
    t18 = attr title, 2 i32
    t19 = array "title"
    t18 = t19
    t20 = ref title
    call Title.set(t20, 104 i8, 105 i8)
    t21 = array ""
    t22 = ref title
    t23 = call Title.kind(t22)
    t24 = array " "
    t25 = attr title, 3 i32
    t26 = load t25
    t27 = array " "
    t28 = attr title, 3 i32
    t29 = load t28
    t30 = array "\n"
    t31 = format "%s%s%s%d%s%d%s", t21, t23, t24, t26, t27, t29, t30
    t32 = call printf(t31)
    free t31
    t33 = array ""
    t34 = attr title, 0 i32
    t35 = load t34
    t36 = cast t35 to i32
    t37 = array ""
    t38 = attr title, 1 i32
    t39 = load t38
    t40 = cast t39 to i32
    t41 = array " "
    t42 = attr text, 1 i32
    t43 = load t42
    t44 = cast t43 to i32
    t45 = array "\n"
    t46 = format "%s%c%s%c%s%c%s", t33, t36, t37, t40, t41, t44, t45
    t47 = call printf(t46)
    free t46
    return 0 i32
end
```

## 094 — struct: from a struct that doesn't exist

```ucg
```

## 095 — struct: can't inherit itself

```ucg
```

## 096 — struct: two structs that take from each other

```ucg
```

## 097 — struct: dropping a child also cleans its parents, child first

```ucg
struct Base(id i32)
struct Kid(id i32, n i32)
struct Baby(id i32, n i32, m i32)
struct Plain(id i32, p i32)
proto printf(fmt i8[], ...) i32
fn operator.clean(self &Base) void:
    t0 = array "clean Base %d\n"
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn operator.clean(self &Kid) void:
    t0 = array "clean Kid %d\n"
    t1 = load self
    t2 = attr t1, 1 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    return
end
fn main() i32:
    declare k Baby
    t0 = attr k, 0 i32
    t0 = 7 i32
    t1 = attr k, 1 i32
    t1 = 8 i32
    t2 = attr k, 2 i32
    t2 = 9 i32
    declare p Plain
    t3 = attr p, 0 i32
    t3 = 1 i32
    t4 = ref p
    t5 = cast t4 to &Base
    call operator.clean(t5)
    t6 = ref k
    t7 = cast t6 to &Kid
    call operator.clean(t7)
    t8 = ref k
    t9 = cast t8 to &Base
    call operator.clean(t9)
    return 0 i32
end
```

## 098 — enum: match over an enum inside a function

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn describe(s i32) i32:
    t0 = load s
    if:
        t1 = eq t0, 0 i32
    then t1:
        return 0 i32
    elif:
        t2 = eq t0, 1 i32
    then t2:
        return 1 i32
    else:
        return -1 i32
    end
    return -2 i32
end
fn main() i32:
    t0 = array ""
    t1 = call describe(1 i32)
    t2 = array " "
    t3 = call describe(2 i32)
    t4 = array "\n"
    t5 = format "%s%d%s%d%s", t0, t1, t2, t3, t4
    call io.out(t5)
    free t5
    return 0 i32
end
```

## 099 — loop: for without a loop variable

```ucg
```

## 100 — loop: for over a non-iterable

```ucg
```

## 101 — spec: build each case, pass and return one, sizeof is tag + room

```ucg
struct Shape.circle(radius f32)
struct Shape.rect(w f32, h f32)
struct Shape.empty()
spec Shape(Shape.circle, Shape.rect, Shape.empty)
fn keep(s Shape) Shape:
    t0 = load s
    return t0
end
fn main() i32:
    declare a Shape
    declare attr Shape
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Shape.circle
    t3 = attr t2, 0 i32
    t3 = 2.0 f32
    t4 = load attr
    a = t4
    declare b Shape
    declare attr Shape
    t5 = attr attr, 0 i32
    t5 = 1 i32
    t6 = attr attr, 1 i32
    t7 = cast t6 to &Shape.rect
    t8 = attr t7, 0 i32
    t8 = 3.0 f32
    t9 = attr t7, 1 i32
    t9 = 4.0 f32
    t10 = load attr
    t11 = call keep(t10)
    b = t11
    declare c Shape
    declare attr Shape
    t12 = attr attr, 0 i32
    t12 = 2 i32
    t13 = attr attr, 1 i32
    t14 = cast t13 to &Shape.empty
    t15 = load attr
    c = t15
    t16 = sizeof Shape
    t17 = cast t16 to i32
    return t17
end
```

## 102 — spec: a spec inside a spec, room sized and aligned by the biggest case

```ucg
fn main() i32:
    struct Inner.num(n i64)
    struct Inner.none()
    spec Inner(Inner.num, Inner.none)
    struct Outer.wrap(i Inner, tag i8)
    struct Outer.other(x f64)
    spec Outer(Outer.wrap, Outer.other)
    declare o Outer
    declare attr Outer
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Outer.wrap
    declare attr Inner
    t3 = attr attr, 0 i32
    t3 = 0 i32
    t4 = attr attr, 1 i32
    t5 = cast t4 to &Inner.num
    t6 = attr t5, 0 i32
    t6 = 5 i64
    t7 = load attr
    t8 = attr t2, 0 i32
    t8 = t7
    t9 = attr t2, 1 i32
    t9 = 3 i8
    t10 = load attr
    o = t10
    t11 = sizeof Outer
    t12 = cast t11 to i32
    return t12
end
```

## 103 — spec: a case with data built without its values

```ucg
```

## 104 — spec: a case that does not exist

```ucg
```

## 105 — spec: a case built with too few values

```ucg
```

## 106 — spec: match names the data of each case, area of three shapes

```ucg
struct Shape.circle(radius f32)
struct Shape.rect(w f32, h f32)
struct Shape.empty()
spec Shape(Shape.circle, Shape.rect, Shape.empty)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn area(s Shape) f32:
    t0 = attr s, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = attr s, 1 i32
        t4 = cast t3 to &Shape.circle
        declare r &f32
        t5 = attr t4, 0 i32
        r = t5
        t6 = load r
        t7 = load t6
        t8 = mul 3.14 f32, t7
        t9 = load r
        t10 = load t9
        t11 = mul t8, t10
        return t11
    elif:
        t12 = eq t1, 1 i32
    then t12:
        t13 = attr s, 1 i32
        t14 = cast t13 to &Shape.rect
        declare w &f32
        t15 = attr t14, 0 i32
        w = t15
        declare h &f32
        t16 = attr t14, 1 i32
        h = t16
        t17 = load w
        t18 = load t17
        t19 = load h
        t20 = load t19
        t21 = mul t18, t20
        return t21
    elif:
        t22 = eq t1, 2 i32
    then t22:
        return 0.0 f32
    end
    return 0 f32
end
fn main() i32:
    declare a Shape
    declare attr Shape
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Shape.circle
    t3 = attr t2, 0 i32
    t3 = 2.0 f32
    t4 = load attr
    a = t4
    declare b Shape
    declare attr Shape
    t5 = attr attr, 0 i32
    t5 = 1 i32
    t6 = attr attr, 1 i32
    t7 = cast t6 to &Shape.rect
    t8 = attr t7, 0 i32
    t8 = 3.0 f32
    t9 = attr t7, 1 i32
    t9 = 4.0 f32
    t10 = load attr
    b = t10
    declare c Shape
    declare attr Shape
    t11 = attr attr, 0 i32
    t11 = 2 i32
    t12 = attr attr, 1 i32
    t13 = cast t12 to &Shape.empty
    t14 = load attr
    c = t14
    t15 = array ""
    t16 = load a
    t17 = call area(t16)
    t18 = cast t17 to f64
    t19 = array " "
    t20 = load b
    t21 = call area(t20)
    t22 = cast t21 to f64
    t23 = array " "
    t24 = load c
    t25 = call area(t24)
    t26 = cast t25 to f64
    t27 = array "\n"
    t28 = format "%s%f%s%f%s%f%s", t15, t18, t19, t22, t23, t26, t27
    call io.out(t28)
    free t28
    return 0 i32
end
```

## 107 — spec: a name writes into the value, match on a call, default, cases with no names

```ucg
struct Shape.circle(radius f32)
struct Shape.rect(w f32, h f32)
struct Shape.empty()
spec Shape(Shape.circle, Shape.rect, Shape.empty)
proto printf(fmt i8[], ...) i32
fn make(n i32) Shape:
    if:
        t0 = load n
        t1 = eq t0, 0 i32
    then t1:
        declare attr Shape
        t2 = attr attr, 0 i32
        t2 = 2 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Shape.empty
        t5 = load attr
        return t5
    end
    declare attr Shape
    t6 = attr attr, 0 i32
    t6 = 1 i32
    t7 = attr attr, 1 i32
    t8 = cast t7 to &Shape.rect
    t9 = load n
    t10 = cast t9 to f32
    t11 = attr t8, 0 i32
    t11 = t10
    t12 = attr t8, 1 i32
    t12 = 2.0 f32
    t13 = load attr
    return t13
end
fn grow(s &Shape) void:
    t0 = load s
    t1 = attr t0, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 0 i32
    then t3:
        t4 = attr t0, 1 i32
        t5 = cast t4 to &Shape.circle
        declare r &f32
        t6 = attr t5, 0 i32
        r = t6
        t7 = load r
        t8 = load r
        t9 = load t8
        t10 = mul t9, 2.0 f32
        t7 = t10
    else:
        t11 = array "not a circle\n"
        t12 = call printf(t11)
    end
    return
end
fn main() i32:
    declare a Shape
    declare attr Shape
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Shape.circle
    t3 = attr t2, 0 i32
    t3 = 1.5 f32
    t4 = load attr
    a = t4
    t5 = ref a
    call grow(t5)
    t6 = attr a, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 0 i32
    then t8:
        t9 = attr a, 1 i32
        t10 = cast t9 to &Shape.circle
        declare r &f32
        t11 = attr t10, 0 i32
        r = t11
        t12 = array "grown %f\n"
        t13 = load r
        t14 = load t13
        t15 = cast t14 to f64
        t16 = call printf(t12, t15)
    elif:
        t17 = eq t7, 1 i32
        t18 = eq t7, 2 i32
        t19 = or t17, t18
    then t19:
        t20 = array "other\n"
        t21 = call printf(t20)
    end
    t22 = call make(3 i32)
    declare make.value Shape
    make.value = t22
    t23 = attr make.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 1 i32
    then t25:
        t26 = attr make.value, 1 i32
        t27 = cast t26 to &Shape.rect
        declare w &f32
        t28 = attr t27, 0 i32
        w = t28
        declare h &f32
        t29 = attr t27, 1 i32
        h = t29
        t30 = array "rect %f %f\n"
        t31 = load w
        t32 = load t31
        t33 = cast t32 to f64
        t34 = load h
        t35 = load t34
        t36 = cast t35 to f64
        t37 = call printf(t30, t33, t36)
    elif:
        t38 = eq t24, 0 i32
        t39 = eq t24, 2 i32
        t40 = or t38, t39
    then t40:
        t41 = array "no\n"
        t42 = call printf(t41)
    end
    declare count i32
    count = 0 i32
    declare i i32
    i = 0 i32
    while:
        t43 = load i
        t44 = lt t43, 4 i32
    then t44:
        t45 = load i
        t46 = call make(t45)
        declare make.value Shape
        make.value = t46
        t47 = attr make.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = load count
            t51 = add t50, 10 i32
            count = t51
        else:
            t52 = load count
            t53 = add t52, 1 i32
            count = t53
        end
        t54 = load i
        t55 = add t54, 1 i32
        i = t55
    end
    t56 = load count
    return t56
end
```

## 108 — spec: a match may leave cases out, they do nothing

```ucg
fn main() i32:
    struct Shape.circle(radius f32)
    struct Shape.rect(w f32, h f32)
    struct Shape.empty()
    spec Shape(Shape.circle, Shape.rect, Shape.empty)
    declare s Shape
    declare attr Shape
    t0 = attr attr, 0 i32
    t0 = 2 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Shape.empty
    t3 = load attr
    s = t3
    t4 = attr s, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 0 i32
    then t6:
        t7 = attr s, 1 i32
        t8 = cast t7 to &Shape.circle
        declare r &f32
        t9 = attr t8, 0 i32
        r = t9
        return 1 i32
    elif:
        t10 = eq t5, 1 i32
    then t10:
        t11 = attr s, 1 i32
        t12 = cast t11 to &Shape.rect
        declare w &f32
        t13 = attr t12, 0 i32
        w = t13
        declare h &f32
        t14 = attr t12, 1 i32
        h = t14
        return 2 i32
    end
    return 0 i32
end
```

## 109 — spec: a match on a case that does not exist

```ucg
```

## 110 — spec: a match case with too few names

```ucg
```

## 111 — spec: a match case with a value where a name goes

```ucg
```

## 112 — spec: a find that returns some(at) or none instead of a null

```ucg
struct MaybeIndex.some(at i32)
struct MaybeIndex.none()
spec MaybeIndex(MaybeIndex.some, MaybeIndex.none)
proto printf(fmt i8[], ...) i32
fn find(list i32[], size i32, wanted i32) MaybeIndex:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load size
        t2 = lt t0, t1
    then t2:
        if:
            t3 = load list
            t4 = load i
            t5 = access t3, t4
            t6 = load t5
            t7 = load wanted
            t8 = eq t6, t7
        then t8:
            declare attr MaybeIndex
            t9 = attr attr, 0 i32
            t9 = 0 i32
            t10 = attr attr, 1 i32
            t11 = cast t10 to &MaybeIndex.some
            t12 = load i
            t13 = attr t11, 0 i32
            t13 = t12
            t14 = load attr
            return t14
        end
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    declare attr MaybeIndex
    t17 = attr attr, 0 i32
    t17 = 1 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &MaybeIndex.none
    t20 = load attr
    return t20
end
fn main() i32:
    declare list i32[]
    t0 = array [10 i32, 20 i32, 30 i32, 40 i32]
    list = t0
    t1 = load list
    t2 = call find(t1, 4 i32, 30 i32)
    declare find.value MaybeIndex
    find.value = t2
    t3 = attr find.value, 0 i32
    t4 = load t3
    if:
        t5 = eq t4, 0 i32
    then t5:
        t6 = attr find.value, 1 i32
        t7 = cast t6 to &MaybeIndex.some
        declare at &i32
        t8 = attr t7, 0 i32
        at = t8
        t9 = array "found %d at %d\n"
        t10 = load list
        t11 = load at
        t12 = load t11
        t13 = access t10, t12
        t14 = load t13
        t15 = load at
        t16 = load t15
        t17 = call printf(t9, t14, t16)
    elif:
        t18 = eq t4, 1 i32
    then t18:
        t19 = array "not there\n"
        t20 = call printf(t19)
    end
    t21 = load list
    t22 = call find(t21, 4 i32, 99 i32)
    declare find.value MaybeIndex
    find.value = t22
    t23 = attr find.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr find.value, 1 i32
        t27 = cast t26 to &MaybeIndex.some
        declare at &i32
        t28 = attr t27, 0 i32
        at = t28
        t29 = array "found at %d\n"
        t30 = load at
        t31 = load t30
        t32 = call printf(t29, t31)
    elif:
        t33 = eq t24, 1 i32
    then t33:
        t34 = array "99 is not there\n"
        t35 = call printf(t34)
    end
    return 0 i32
end
```

## 113 — spec: a parse that returns ok(value) or error(text), the error passed up by hand

```ucg
struct Parsed.ok(value i32)
struct Parsed.error(text i8[])
spec Parsed(Parsed.ok, Parsed.error)
proto printf(fmt i8[], ...) i32
fn parse(text i8[]) Parsed:
    declare value i32
    value = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load text
        t1 = load i
        t2 = access t0, t1
        t3 = load t2
        t4 = nq t3, 0 i8
    then t4:
        declare c i8
        t5 = load text
        t6 = load i
        t7 = access t5, t6
        t8 = load t7
        c = t8
        if:
            t9 = load c
            t10 = lt t9, 48 i8
            t11 = load c
            t12 = gt t11, 57 i8
            t13 = or t10, t12
        then t13:
            declare attr Parsed
            t14 = attr attr, 0 i32
            t14 = 1 i32
            t15 = attr attr, 1 i32
            t16 = cast t15 to &Parsed.error
            t17 = load text
            t18 = attr t16, 0 i32
            t18 = t17
            t19 = load attr
            return t19
        end
        t20 = load value
        t21 = mul t20, 10 i32
        t22 = load c
        t23 = sub t22, 48 i8
        t24 = cast t23 to i32
        t25 = add t21, t24
        value = t25
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    declare attr Parsed
    t28 = attr attr, 0 i32
    t28 = 0 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Parsed.ok
    t31 = load value
    t32 = attr t30, 0 i32
    t32 = t31
    t33 = load attr
    return t33
end
fn add(a i8[], b i8[]) Parsed:
    declare left i32
    left = 0 i32
    t0 = load a
    t1 = call parse(t0)
    declare parse.value Parsed
    parse.value = t1
    t2 = attr parse.value, 0 i32
    t3 = load t2
    if:
        t4 = eq t3, 0 i32
    then t4:
        t5 = attr parse.value, 1 i32
        t6 = cast t5 to &Parsed.ok
        declare value &i32
        t7 = attr t6, 0 i32
        value = t7
        t8 = load value
        t9 = load t8
        left = t9
    elif:
        t10 = eq t3, 1 i32
    then t10:
        t11 = attr parse.value, 1 i32
        t12 = cast t11 to &Parsed.error
        declare text &i8[]
        t13 = attr t12, 0 i32
        text = t13
        declare attr Parsed
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Parsed.error
        t17 = load text
        t18 = load t17
        t19 = attr t16, 0 i32
        t19 = t18
        t20 = load attr
        return t20
    end
    t21 = load b
    t22 = call parse(t21)
    declare parse.value Parsed
    parse.value = t22
    t23 = attr parse.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr parse.value, 1 i32
        t27 = cast t26 to &Parsed.ok
        declare value &i32
        t28 = attr t27, 0 i32
        value = t28
        declare attr Parsed
        t29 = attr attr, 0 i32
        t29 = 0 i32
        t30 = attr attr, 1 i32
        t31 = cast t30 to &Parsed.ok
        t32 = load left
        t33 = load value
        t34 = load t33
        t35 = add t32, t34
        t36 = attr t31, 0 i32
        t36 = t35
        t37 = load attr
        return t37
    elif:
        t38 = eq t24, 1 i32
    then t38:
        t39 = attr parse.value, 1 i32
        t40 = cast t39 to &Parsed.error
        declare text &i8[]
        t41 = attr t40, 0 i32
        text = t41
        declare attr Parsed
        t42 = attr attr, 0 i32
        t42 = 1 i32
        t43 = attr attr, 1 i32
        t44 = cast t43 to &Parsed.error
        t45 = load text
        t46 = load t45
        t47 = attr t44, 0 i32
        t47 = t46
        t48 = load attr
        return t48
    end
    return 0 Parsed
end
fn main() i32:
    declare total i32
    total = 0 i32
    t0 = array "42"
    t1 = array "8"
    t2 = call add(t0, t1)
    declare add.value Parsed
    add.value = t2
    t3 = attr add.value, 0 i32
    t4 = load t3
    if:
        t5 = eq t4, 0 i32
    then t5:
        t6 = attr add.value, 1 i32
        t7 = cast t6 to &Parsed.ok
        declare value &i32
        t8 = attr t7, 0 i32
        value = t8
        t9 = array "42 + 8 = %d\n"
        t10 = load value
        t11 = load t10
        t12 = call printf(t9, t11)
        t13 = load value
        t14 = load t13
        t15 = load total
        t16 = add t15, t14
        total = t16
    elif:
        t17 = eq t4, 1 i32
    then t17:
        t18 = attr add.value, 1 i32
        t19 = cast t18 to &Parsed.error
        declare text &i8[]
        t20 = attr t19, 0 i32
        text = t20
        t21 = array "error: '%s' is not a number\n"
        t22 = load text
        t23 = load t22
        t24 = call printf(t21, t23)
    end
    t25 = array "1"
    t26 = array "4x"
    t27 = call add(t25, t26)
    declare add.value Parsed
    add.value = t27
    t28 = attr add.value, 0 i32
    t29 = load t28
    if:
        t30 = eq t29, 0 i32
    then t30:
        t31 = attr add.value, 1 i32
        t32 = cast t31 to &Parsed.ok
        declare value &i32
        t33 = attr t32, 0 i32
        value = t33
        t34 = load value
        t35 = load t34
        t36 = load total
        t37 = add t36, t35
        total = t37
    elif:
        t38 = eq t29, 1 i32
    then t38:
        t39 = attr add.value, 1 i32
        t40 = cast t39 to &Parsed.error
        declare text &i8[]
        t41 = attr t40, 0 i32
        text = t41
        t42 = array "error: '%s' is not a number\n"
        t43 = load text
        t44 = load t43
        t45 = call printf(t42, t44)
    end
    t46 = array "total %d\n"
    t47 = load total
    t48 = call printf(t46, t47)
    return 0 i32
end
```

## 114 — spec: two cases with names in one branch

```ucg
```

## 115 — spec: an Error with a String message in a case, cleaned when the value goes

```ucg
struct String(data i8[], size i32, capacity i32)
struct Error(code i32, message String)
struct Array<char>(data i8[], size i32, capacity i32)
struct Age.ok(value i32)
struct Age.error(e Error)
spec Age(Age.ok, Age.error)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn parse_age(text i8[]) Age:
    if:
        t0 = load text
        t1 = access t0, 0 i32
        t2 = load t1
        t3 = eq t2, 0 i8
    then t3:
        declare attr Age
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Age.error
        declare attr Error
        t7 = attr attr, 0 i32
        t7 = 1 i32
        t8 = array "empty"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr attr, 1 i32
        t11 = t10
        t12 = load attr
        t13 = attr t6, 0 i32
        t13 = t12
        t14 = load attr
        return t14
    end
    declare value i32
    value = 0 i32
    declare i i32
    i = 0 i32
    while:
        t15 = load text
        t16 = load i
        t17 = access t15, t16
        t18 = load t17
        t19 = nq t18, 0 i8
    then t19:
        declare c i8
        t20 = load text
        t21 = load i
        t22 = access t20, t21
        t23 = load t22
        c = t23
        if:
            t24 = load c
            t25 = lt t24, 48 i8
            t26 = load c
            t27 = gt t26, 57 i8
            t28 = or t25, t27
        then t28:
            declare attr Age
            t29 = attr attr, 0 i32
            t29 = 1 i32
            t30 = attr attr, 1 i32
            t31 = cast t30 to &Age.error
            declare attr Error
            t32 = attr attr, 0 i32
            t32 = 2 i32
            t33 = array "not a number"
            declare copy String
            t34 = ref copy
            call operator=(t34, t33)
            t35 = load copy
            t36 = attr attr, 1 i32
            t36 = t35
            t37 = load attr
            t38 = attr t31, 0 i32
            t38 = t37
            t39 = load attr
            return t39
        end
        t40 = load value
        t41 = mul t40, 10 i32
        t42 = load c
        t43 = sub t42, 48 i8
        t44 = cast t43 to i32
        t45 = add t41, t44
        value = t45
        t46 = load i
        t47 = add t46, 1 i32
        i = t47
    end
    if:
        t48 = load value
        t49 = gt t48, 150 i32
    then t49:
        declare attr Age
        t50 = attr attr, 0 i32
        t50 = 1 i32
        t51 = attr attr, 1 i32
        t52 = cast t51 to &Age.error
        declare attr Error
        t53 = attr attr, 0 i32
        t53 = 3 i32
        t54 = array "too old"
        declare copy String
        t55 = ref copy
        call operator=(t55, t54)
        t56 = load copy
        t57 = attr attr, 1 i32
        t57 = t56
        t58 = load attr
        t59 = attr t52, 0 i32
        t59 = t58
        t60 = load attr
        return t60
    end
    declare attr Age
    t61 = attr attr, 0 i32
    t61 = 0 i32
    t62 = attr attr, 1 i32
    t63 = cast t62 to &Age.ok
    t64 = load value
    t65 = attr t63, 0 i32
    t65 = t64
    t66 = load attr
    return t66
end
fn show(text i8[]) void:
    t0 = load text
    t1 = call parse_age(t0)
    declare parse_age.value Age
    parse_age.value = t1
    t2 = attr parse_age.value, 0 i32
    t3 = load t2
    if:
        t4 = eq t3, 0 i32
    then t4:
        t5 = attr parse_age.value, 1 i32
        t6 = cast t5 to &Age.ok
        declare value &i32
        t7 = attr t6, 0 i32
        value = t7
        t8 = array "'"
        t9 = load text
        t10 = array "' -> age "
        t11 = load value
        t12 = load t11
        t13 = array "\n"
        t14 = format "%s%s%s%d%s", t8, t9, t10, t12, t13
        call io.out(t14)
        free t14
    elif:
        t15 = eq t3, 1 i32
    then t15:
        t16 = attr parse_age.value, 1 i32
        t17 = cast t16 to &Age.error
        declare e &Error
        t18 = attr t17, 0 i32
        e = t18
        t19 = array "'"
        t20 = load text
        t21 = array "' -> error "
        t22 = load e
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = array ": "
        t26 = load e
        t27 = attr t26, 1 i32
        t28 = ref t27
        t29 = call operator$(t28)
        t30 = array "\n"
        t31 = format "%s%s%s%d%s%s%s", t19, t20, t21, t24, t25, t29, t30
        call io.out(t31)
        free t31
    end
    t32 = attr parse_age.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 1 i32
    then t34:
        t35 = attr parse_age.value, 1 i32
        t36 = cast t35 to &Age.error
        t37 = attr t36, 0 i32
        t38 = attr t37, 1 i32
        t39 = ref t38
        t40 = cast t39 to &Array<char>
        call operator.clean(t40)
    end
    return
end
fn main() i32:
    t0 = array "42"
    call show(t0)
    t1 = array ""
    call show(t1)
    t2 = array "4x"
    call show(t2)
    t3 = array "200"
    call show(t3)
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
```

## 116 — spec: reassign cleans the old case, a spec inside a spec, temporaries in a match

```ucg
struct String(data i8[], size i32, capacity i32)
struct Error(code i32, message String)
struct Array<char>(data i8[], size i32, capacity i32)
struct Age.ok(value i32)
struct Age.error(e Error)
spec Age(Age.ok, Age.error)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn bad(text i8[]) Age:
    declare attr Age
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Age.error
    declare attr Error
    t3 = attr attr, 0 i32
    t3 = 7 i32
    t4 = load text
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = attr attr, 1 i32
    t7 = t6
    t8 = load attr
    t9 = attr t2, 0 i32
    t9 = t8
    t10 = load attr
    return t10
end
fn keep(a Age) i32:
    t0 = attr a, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = attr a, 1 i32
        t4 = cast t3 to &Age.ok
        declare v &i32
        t5 = attr t4, 0 i32
        v = t5
        t6 = load v
        t7 = load t6
        t8 = attr a, 0 i32
        t9 = load t8
        if:
            t10 = eq t9, 1 i32
        then t10:
            t11 = attr a, 1 i32
            t12 = cast t11 to &Age.error
            t13 = attr t12, 0 i32
            t14 = attr t13, 1 i32
            t15 = ref t14
            t16 = cast t15 to &Array<char>
            call operator.clean(t16)
        end
        return t7
    elif:
        t17 = eq t1, 1 i32
    then t17:
        t18 = attr a, 1 i32
        t19 = cast t18 to &Age.error
        declare e &Error
        t20 = attr t19, 0 i32
        e = t20
        t21 = load e
        t22 = attr t21, 0 i32
        t23 = load t22
        t24 = attr a, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 1 i32
        then t26:
            t27 = attr a, 1 i32
            t28 = cast t27 to &Age.error
            t29 = attr t28, 0 i32
            t30 = attr t29, 1 i32
            t31 = ref t30
            t32 = cast t31 to &Array<char>
            call operator.clean(t32)
        end
        return t23
    end
    t33 = attr a, 0 i32
    t34 = load t33
    if:
        t35 = eq t34, 1 i32
    then t35:
        t36 = attr a, 1 i32
        t37 = cast t36 to &Age.error
        t38 = attr t37, 0 i32
        t39 = attr t38, 1 i32
        t40 = ref t39
        t41 = cast t40 to &Array<char>
        call operator.clean(t41)
    end
    return 0 i32
end
fn main() i32:
    declare a Age
    t0 = array "first"
    t1 = call bad(t0)
    a = t1
    t2 = array "second"
    t3 = call bad(t2)
    t4 = attr a, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr a, 1 i32
        t8 = cast t7 to &Age.error
        t9 = attr t8, 0 i32
        t10 = attr t9, 1 i32
        t11 = ref t10
        t12 = cast t11 to &Array<char>
        call operator.clean(t12)
    end
    a = t3
    declare attr Age
    t13 = attr attr, 0 i32
    t13 = 0 i32
    t14 = attr attr, 1 i32
    t15 = cast t14 to &Age.ok
    t16 = attr t15, 0 i32
    t16 = 3 i32
    t17 = load attr
    t18 = attr a, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 1 i32
    then t20:
        t21 = attr a, 1 i32
        t22 = cast t21 to &Age.error
        t23 = attr t22, 0 i32
        t24 = attr t23, 1 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
    end
    a = t17
    declare total i32
    t27 = array "third"
    t28 = call bad(t27)
    t29 = call keep(t28)
    total = t29
    struct Twice.one(a Age)
    struct Twice.two(a Age, b Age)
    struct Twice.nothing()
    spec Twice(Twice.one, Twice.two, Twice.nothing)
    declare t Twice
    declare attr Twice
    t30 = attr attr, 0 i32
    t30 = 1 i32
    t31 = attr attr, 1 i32
    t32 = cast t31 to &Twice.two
    t33 = array "x"
    t34 = call bad(t33)
    t35 = attr t32, 0 i32
    t35 = t34
    declare attr Age
    t36 = attr attr, 0 i32
    t36 = 0 i32
    t37 = attr attr, 1 i32
    t38 = cast t37 to &Age.ok
    t39 = attr t38, 0 i32
    t39 = 5 i32
    t40 = load attr
    t41 = attr t32, 1 i32
    t41 = t40
    t42 = load attr
    t = t42
    t43 = attr t, 0 i32
    t44 = load t43
    if:
        t45 = eq t44, 1 i32
    then t45:
        t46 = attr t, 1 i32
        t47 = cast t46 to &Twice.two
        declare x &Age
        t48 = attr t47, 0 i32
        x = t48
        declare y &Age
        t49 = attr t47, 1 i32
        y = t49
        declare attr Age
        t50 = attr attr, 0 i32
        t50 = 0 i32
        t51 = attr attr, 1 i32
        t52 = cast t51 to &Age.ok
        t53 = attr t52, 0 i32
        t53 = 100 i32
        t54 = load attr
        t55 = call keep(t54)
        t56 = load total
        t57 = add t56, t55
        total = t57
    else:
        t58 = load total
        t59 = add t58, 0 i32
        total = t59
    end
    t60 = load total
    t61 = attr t, 0 i32
    t62 = load t61
    if:
        t63 = eq t62, 0 i32
    then t63:
        t64 = attr t, 1 i32
        t65 = cast t64 to &Twice.one
        t66 = attr t65, 0 i32
        t67 = attr t66, 0 i32
        t68 = load t67
        if:
            t69 = eq t68, 1 i32
        then t69:
            t70 = attr t66, 1 i32
            t71 = cast t70 to &Age.error
            t72 = attr t71, 0 i32
            t73 = attr t72, 1 i32
            t74 = ref t73
            t75 = cast t74 to &Array<char>
            call operator.clean(t75)
        end
    elif:
        t76 = eq t62, 1 i32
    then t76:
        t77 = attr t, 1 i32
        t78 = cast t77 to &Twice.two
        t79 = attr t78, 1 i32
        t80 = attr t79, 0 i32
        t81 = load t80
        if:
            t82 = eq t81, 1 i32
        then t82:
            t83 = attr t79, 1 i32
            t84 = cast t83 to &Age.error
            t85 = attr t84, 0 i32
            t86 = attr t85, 1 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = attr t78, 0 i32
        t90 = attr t89, 0 i32
        t91 = load t90
        if:
            t92 = eq t91, 1 i32
        then t92:
            t93 = attr t89, 1 i32
            t94 = cast t93 to &Age.error
            t95 = attr t94, 0 i32
            t96 = attr t95, 1 i32
            t97 = ref t96
            t98 = cast t97 to &Array<char>
            call operator.clean(t98)
        end
    end
    t99 = attr a, 0 i32
    t100 = load t99
    if:
        t101 = eq t100, 1 i32
    then t101:
        t102 = attr a, 1 i32
        t103 = cast t102 to &Age.error
        t104 = attr t103, 0 i32
        t105 = attr t104, 1 i32
        t106 = ref t105
        t107 = cast t106 to &Array<char>
        call operator.clean(t107)
    end
    return t60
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
```

## 117 — spec: copying a spec whose case needs a clean

```ucg
```

## 118 — spec: a case written without ()

```ucg
```

## 119 — spec: a case built without ()

```ucg
```

## 120 — spec: a return inside a match case leaves the function

```ucg
struct Pick.ok(value i32)
struct Pick.error(message i8[])
spec Pick(Pick.ok, Pick.error)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn get() Pick:
    declare attr Pick
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Pick.ok
    t3 = attr t2, 0 i32
    t3 = 5 i32
    t4 = load attr
    return t4
end
fn pick() i32:
    t0 = call get()
    declare get.value Pick
    get.value = t0
    t1 = attr get.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 0 i32
    then t3:
        t4 = attr get.value, 1 i32
        t5 = cast t4 to &Pick.ok
        declare value &i32
        t6 = attr t5, 0 i32
        value = t6
        t7 = load value
        t8 = load t7
        return t8
    elif:
        t9 = eq t2, 1 i32
    then t9:
        t10 = attr get.value, 1 i32
        t11 = cast t10 to &Pick.error
        declare message &i8[]
        t12 = attr t11, 0 i32
        message = t12
        return 0 i32
    end
    return -1 i32
end
fn main() i32:
    t0 = array "ret = "
    t1 = call pick()
    t2 = array "\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
    return 0 i32
end
```

## 121 — spec: a return inside a match inside a loop stops the loop

```ucg
struct Step.go(value i32)
struct Step.stop(at i32)
spec Step(Step.go, Step.stop)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn step(i i32) Step:
    if:
        t0 = load i
        t1 = eq t0, 3 i32
    then t1:
        declare attr Step
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Step.stop
        t5 = load i
        t6 = attr t4, 0 i32
        t6 = t5
        t7 = load attr
        return t7
    end
    declare attr Step
    t8 = attr attr, 0 i32
    t8 = 0 i32
    t9 = attr attr, 1 i32
    t10 = cast t9 to &Step.go
    t11 = load i
    t12 = attr t10, 0 i32
    t12 = t11
    t13 = load attr
    return t13
end
fn run() i32:
    declare i i32
    i = 1 i32
    while:
        t0 = load i
        t1 = lt t0, 10 i32
    then t1:
        t2 = load i
        t3 = call step(t2)
        declare step.value Step
        step.value = t3
        t4 = attr step.value, 0 i32
        t5 = load t4
        if:
            t6 = eq t5, 0 i32
        then t6:
            t7 = attr step.value, 1 i32
            t8 = cast t7 to &Step.go
            declare value &i32
            t9 = attr t8, 0 i32
            value = t9
            t10 = array ""
            t11 = load value
            t12 = load t11
            t13 = array "\n"
            t14 = format "%s%d%s", t10, t12, t13
            call io.out(t14)
            free t14
        elif:
            t15 = eq t5, 1 i32
        then t15:
            t16 = attr step.value, 1 i32
            t17 = cast t16 to &Step.stop
            declare at &i32
            t18 = attr t17, 0 i32
            at = t18
            t19 = array "stop at "
            t20 = load at
            t21 = load t20
            t22 = array "\n"
            t23 = format "%s%d%s", t19, t21, t22
            call io.out(t23)
            free t23
            t24 = load at
            t25 = load t24
            return t25
        end
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    return 0 i32
end
fn main() i32:
    t0 = call run()
    return 0 i32
end
```

## 122 — spec: an error that reaches main is printed and main returns 1

```ucg
struct Opened.ok(fd i32)
struct Opened.error(message i8[])
spec Opened(Opened.ok, Opened.error)
proto dprintf(fd i32, fmt i8[], ...) i32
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
fn open(path i8[]) Opened:
    declare attr Opened
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Opened.error
    t3 = array "no file\n"
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    return t5
end
fn main() i32:
    t0 = array "a.txt"
    t1 = call open(t0)
    declare open.value Opened
    open.value = t1
    t2 = attr open.value, 0 i32
    t3 = load t2
    if:
        t4 = eq t3, 0 i32
    then t4:
        t5 = attr open.value, 1 i32
        t6 = cast t5 to &Opened.ok
        declare fd &i32
        t7 = attr t6, 0 i32
        fd = t7
        t8 = array "opened\n"
        call io.out(t8)
    elif:
        t9 = eq t3, 1 i32
    then t9:
        t10 = attr open.value, 1 i32
        t11 = cast t10 to &Opened.error
        declare message &i8[]
        t12 = attr t11, 0 i32
        message = t12
        t13 = load message
        t14 = load t13
        call io.err(t14)
        return 1 i32
    end
    return 0 i32
end
```

## 123 — spec: one spec holds several kinds of error, match takes the one stored

```ucg
struct Failed.ok()
struct Failed.message(text i8[])
struct Failed.code(number i32)
spec Failed(Failed.ok, Failed.message, Failed.code)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn fail() Failed:
    declare attr Failed
    t0 = attr attr, 0 i32
    t0 = 2 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Failed.code
    t3 = attr t2, 0 i32
    t3 = 42 i32
    t4 = load attr
    return t4
end
fn main() i32:
    t0 = call fail()
    declare fail.value Failed
    fail.value = t0
    t1 = attr fail.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 0 i32
    then t3:
        t4 = array "ok\n"
        call io.out(t4)
    elif:
        t5 = eq t2, 1 i32
    then t5:
        t6 = attr fail.value, 1 i32
        t7 = cast t6 to &Failed.message
        declare text &i8[]
        t8 = attr t7, 0 i32
        text = t8
        t9 = array "error "
        t10 = load text
        t11 = load t10
        t12 = array "\n"
        t13 = format "%s%s%s", t9, t11, t12
        call io.out(t13)
        free t13
    elif:
        t14 = eq t2, 2 i32
    then t14:
        t15 = attr fail.value, 1 i32
        t16 = cast t15 to &Failed.code
        declare number &i32
        t17 = attr t16, 0 i32
        number = t17
        t18 = array "code "
        t19 = load number
        t20 = load t19
        t21 = array "\n"
        t22 = format "%s%d%s", t18, t20, t21
        call io.out(t22)
        free t22
    end
    t23 = array "after\n"
    call io.out(t23)
    return 0 i32
end
```

## 124 — spec: a case without a matching match is an error

```ucg
```

## 125 — spec: code after a return does not run, the caller matches the error

```ucg
struct Done.ok()
struct Done.error(text i8[])
spec Done(Done.ok, Done.error)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn boom() Done:
    declare attr Done
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Done.error
    t3 = array "x"
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    return t5
end
fn main() i32:
    t0 = call boom()
    declare boom.value Done
    boom.value = t0
    t1 = attr boom.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 0 i32
    then t3:
        t4 = array "fine\n"
        call io.out(t4)
    elif:
        t5 = eq t2, 1 i32
    then t5:
        t6 = attr boom.value, 1 i32
        t7 = cast t6 to &Done.error
        declare text &i8[]
        t8 = attr t7, 0 i32
        text = t8
        t9 = array "caught: "
        t10 = load text
        t11 = load t10
        t12 = array "\n"
        t13 = format "%s%s%s", t9, t11, t12
        call io.out(t13)
        free t13
    end
    return 0 i32
end
```

## 126 — spec: a case in a match written without ()

```ucg
```

## 127 — spec: an error handled in the same function

```ucg
struct Done.ok()
struct Done.error(text i8[])
spec Done(Done.ok, Done.error)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn boom() Done:
    declare attr Done
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Done.error
    t3 = array "boom"
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    return t5
end
fn main() i32:
    t0 = call boom()
    declare boom.value Done
    boom.value = t0
    t1 = attr boom.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 0 i32
    then t3:
        t4 = array "fine\n"
        call io.out(t4)
    elif:
        t5 = eq t2, 1 i32
    then t5:
        t6 = attr boom.value, 1 i32
        t7 = cast t6 to &Done.error
        declare text &i8[]
        t8 = attr t7, 0 i32
        text = t8
        t9 = array "caught: "
        t10 = load text
        t11 = load t10
        t12 = array "\n"
        t13 = format "%s%s%s", t9, t11, t12
        call io.out(t13)
        free t13
    end
    return 0 i32
end
```

## 128 — spec: an error passed up across two calls by hand

```ucg
struct Done.ok()
struct Done.error(text i8[])
spec Done(Done.ok, Done.error)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn deep() Done:
    declare attr Done
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Done.error
    t3 = array "from deep"
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    return t5
end
fn middle() Done:
    t0 = call deep()
    declare deep.value Done
    deep.value = t0
    t1 = attr deep.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 1 i32
    then t3:
        t4 = attr deep.value, 1 i32
        t5 = cast t4 to &Done.error
        declare text &i8[]
        t6 = attr t5, 0 i32
        text = t6
        declare attr Done
        t7 = attr attr, 0 i32
        t7 = 1 i32
        t8 = attr attr, 1 i32
        t9 = cast t8 to &Done.error
        t10 = load text
        t11 = load t10
        t12 = attr t9, 0 i32
        t12 = t11
        t13 = load attr
        return t13
    end
    declare attr Done
    t14 = attr attr, 0 i32
    t14 = 0 i32
    t15 = attr attr, 1 i32
    t16 = cast t15 to &Done.ok
    t17 = load attr
    return t17
end
fn main() i32:
    t0 = call middle()
    declare middle.value Done
    middle.value = t0
    t1 = attr middle.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 1 i32
    then t3:
        t4 = attr middle.value, 1 i32
        t5 = cast t4 to &Done.error
        declare text &i8[]
        t6 = attr t5, 0 i32
        text = t6
        t7 = array "caught: "
        t8 = load text
        t9 = load t8
        t10 = array "\n"
        t11 = format "%s%s%s", t7, t9, t10
        call io.out(t11)
        free t11
    end
    t12 = array "after\n"
    call io.out(t12)
    return 0 i32
end
```

## 129 — spec: a function handles an error, then gives its caller a new one

```ucg
struct Done.ok()
struct Done.error(text i8[])
spec Done(Done.ok, Done.error)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn first() Done:
    declare attr Done
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Done.error
    t3 = array "first"
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    return t5
end
fn middle() Done:
    t0 = call first()
    declare first.value Done
    first.value = t0
    t1 = attr first.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 1 i32
    then t3:
        t4 = attr first.value, 1 i32
        t5 = cast t4 to &Done.error
        declare text &i8[]
        t6 = attr t5, 0 i32
        text = t6
        t7 = array "mid: "
        t8 = load text
        t9 = load t8
        t10 = array "\n"
        t11 = format "%s%s%s", t7, t9, t10
        call io.out(t11)
        free t11
        declare attr Done
        t12 = attr attr, 0 i32
        t12 = 1 i32
        t13 = attr attr, 1 i32
        t14 = cast t13 to &Done.error
        t15 = array "second"
        t16 = attr t14, 0 i32
        t16 = t15
        t17 = load attr
        return t17
    end
    declare attr Done
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Done.ok
    t21 = load attr
    return t21
end
fn main() i32:
    t0 = call middle()
    declare middle.value Done
    middle.value = t0
    t1 = attr middle.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 1 i32
    then t3:
        t4 = attr middle.value, 1 i32
        t5 = cast t4 to &Done.error
        declare text &i8[]
        t6 = attr t5, 0 i32
        text = t6
        t7 = array "main: "
        t8 = load text
        t9 = load t8
        t10 = array "\n"
        t11 = format "%s%s%s", t7, t9, t10
        call io.out(t11)
        free t11
    end
    return 0 i32
end
```

## 130 — spec: a match inside a match, the inner one handles its error

```ucg
struct Done.ok()
struct Done.error(text i8[])
spec Done(Done.ok, Done.error)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn fail(text i8[]) Done:
    declare attr Done
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Done.error
    t3 = load text
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    return t5
end
fn main() i32:
    t0 = array "outer"
    t1 = call fail(t0)
    declare fail.value Done
    fail.value = t1
    t2 = attr fail.value, 0 i32
    t3 = load t2
    if:
        t4 = eq t3, 1 i32
    then t4:
        t5 = attr fail.value, 1 i32
        t6 = cast t5 to &Done.error
        declare outer &i8[]
        t7 = attr t6, 0 i32
        outer = t7
        t8 = array "inner"
        t9 = call fail(t8)
        declare fail.value Done
        fail.value = t9
        t10 = attr fail.value, 0 i32
        t11 = load t10
        if:
            t12 = eq t11, 1 i32
        then t12:
            t13 = attr fail.value, 1 i32
            t14 = cast t13 to &Done.error
            declare text &i8[]
            t15 = attr t14, 0 i32
            text = t15
            t16 = array "inner: "
            t17 = load text
            t18 = load t17
            t19 = array "\n"
            t20 = format "%s%s%s", t16, t18, t19
            call io.out(t20)
            free t20
        end
    end
    return 0 i32
end
```

## 131 — loop: continue: skip wall tiles '#', count open spaces

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare tiles String
    t0 = array "#.#..#.@.#"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    tiles = t2
    declare open i32
    open = 0 i32
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = attr tiles, 1 i32
        t5 = load t4
        t6 = lt t3, t5
    then t6:
        if:
            t7 = ref tiles
            t8 = cast t7 to &Array<char>
            t9 = load i
            t10 = call operator[](t8, t9)
            t11 = load t10
            t12 = load t10
            t13 = eq t12, 35 i8
        then t13:
            t14 = load i
            t15 = add t14, 1 i32
            i = t15
            continue
        end
        t16 = load open
        t17 = add t16, 1 i32
        open = t17
        t18 = load i
        t19 = add t18, 1 i32
        i = t19
    end
    t20 = array "Open tiles: "
    t21 = load open
    t22 = array "\n"
    t23 = format "%s%d%s", t20, t21, t22
    call io.out(t23)
    free t23
    t24 = ref tiles
    t25 = cast t24 to &Array<char>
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
```

## 132 — loop: loop (infinite) with break + continue

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare i i32
    i = 0 i32
    while:
    then 1 u1:
        t0 = load i
        t1 = add t0, 1 i32
        i = t1
        if:
            t2 = load i
            t3 = eq t2, 3 i32
        then t3:
            continue
        end
        if:
            t4 = load i
            t5 = eq t4, 6 i32
        then t5:
            break
        end
        t6 = array ""
        t7 = load i
        t8 = array " "
        t9 = format "%s%d%s", t6, t7, t8
        call io.out(t9)
        free t9
    end
    t10 = array "\n"
    call io.out(t10)
    return 0 i32
end
```

## 133 — loop: for over Range::create in both directions

```ucg
struct Range(start i32, stop i32, step i32)
proto dprintf(fd i32, fmt i8[], ...) i32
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
fn main() i32:
    t0 = call Range.create(0 i32, 5 i32)
    declare create.value Range
    create.value = t0
    t1 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t2 = ref i.index
        t3 = ref i
        t4 = call operator.in(t1, t2, t3)
    then t4:
        t5 = array ""
        t6 = load i
        t7 = array " "
        t8 = format "%s%d%s", t5, t6, t7
        call io.out(t8)
        free t8
    end
    t9 = array "| "
    call io.out(t9)
    t10 = call Range.create(5 i32, 0 i32)
    declare create.value Range
    create.value = t10
    t11 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        t15 = array ""
        t16 = load i
        t17 = array " "
        t18 = format "%s%d%s", t15, t16, t17
        call io.out(t18)
        free t18
    end
    t19 = array "\n"
    call io.out(t19)
    return 0 i32
end
```

## 134 — loop: Range::create with a step

```ucg
struct Range(start i32, stop i32, step i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Range.create(start i32, stop i32, step i32) Range:
    declare r Range
    declare attr Range
    t0 = load start
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = load stop
    t3 = attr attr, 1 i32
    t3 = t2
    t4 = load step
    t5 = attr attr, 2 i32
    t5 = t4
    t6 = load attr
    r = t6
    t7 = load r
    return t7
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
fn main() i32:
    t0 = call Range.create(0 i32, 10 i32, 3 i32)
    declare create.value Range
    create.value = t0
    t1 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t2 = ref i.index
        t3 = ref i
        t4 = call operator.in(t1, t2, t3)
    then t4:
        t5 = array ""
        t6 = load i
        t7 = array " "
        t8 = format "%s%d%s", t5, t6, t7
        call io.out(t8)
        free t8
    end
    t9 = array "\n"
    call io.out(t9)
    t10 = call Range.create(10 i32, 0 i32, -3 i32)
    declare create.value Range
    create.value = t10
    t11 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        t15 = array ""
        t16 = load i
        t17 = array " "
        t18 = format "%s%d%s", t15, t16, t17
        call io.out(t18)
        free t18
    end
    t19 = array "\n"
    call io.out(t19)
    declare n i32
    n = 4 i32
    t20 = load n
    t21 = call Range.create(0 i32, 20 i32, t20)
    declare create.value Range
    create.value = t21
    t22 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t23 = ref i.index
        t24 = ref i
        t25 = call operator.in(t22, t23, t24)
    then t25:
        t26 = array ""
        t27 = load i
        t28 = array " "
        t29 = format "%s%d%s", t26, t27, t28
        call io.out(t29)
        free t29
    end
    t30 = array "\n"
    call io.out(t30)
    t31 = call Range.create(0 i32, 3 i32, 10 i32)
    declare create.value Range
    create.value = t31
    t32 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t33 = ref i.index
        t34 = ref i
        t35 = call operator.in(t32, t33, t34)
    then t35:
        t36 = array ""
        t37 = load i
        t38 = array " "
        t39 = format "%s%d%s", t36, t37, t38
        call io.out(t39)
        free t39
    end
    t40 = array "\n"
    call io.out(t40)
    return 0 i32
end
```

## 135 — loop: break and continue inside a for

```ucg
struct Range(start i32, stop i32, step i32)
proto dprintf(fd i32, fmt i8[], ...) i32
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
fn main() i32:
    t0 = array "break:    "
    call io.out(t0)
    t1 = call Range.create(0 i32, 10 i32)
    declare create.value Range
    create.value = t1
    t2 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        if:
            t6 = load i
            t7 = eq t6, 4 i32
        then t7:
            break
        end
        t8 = array ""
        t9 = load i
        t10 = array " "
        t11 = format "%s%d%s", t8, t9, t10
        call io.out(t11)
        free t11
    end
    t12 = array "\ncontinue: "
    call io.out(t12)
    t13 = call Range.create(0 i32, 8 i32)
    declare create.value Range
    create.value = t13
    t14 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t15 = ref i.index
        t16 = ref i
        t17 = call operator.in(t14, t15, t16)
    then t17:
        if:
            t18 = load i
            t19 = mod t18, 2 i32
            t20 = eq t19, 0 i32
        then t20:
            continue
        end
        t21 = array ""
        t22 = load i
        t23 = array " "
        t24 = format "%s%d%s", t21, t22, t23
        call io.out(t24)
        free t24
    end
    t25 = array "\nnested:   "
    call io.out(t25)
    t26 = call Range.create(0 i32, 3 i32)
    declare create.value Range
    create.value = t26
    t27 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t28 = ref i.index
        t29 = ref i
        t30 = call operator.in(t27, t28, t29)
    then t30:
        t31 = call Range.create(0 i32, 3 i32)
        declare create.value Range
        create.value = t31
        t32 = ref create.value
        declare j.index i32
        j.index = 0 i32
        declare j i32
        while:
            t33 = ref j.index
            t34 = ref j
            t35 = call operator.in(t32, t33, t34)
        then t35:
            if:
                t36 = load j
                t37 = eq t36, 2 i32
            then t37:
                break
            end
            t38 = array ""
            t39 = load i
            t40 = array ""
            t41 = load j
            t42 = array " "
            t43 = format "%s%d%s%d%s", t38, t39, t40, t41, t42
            call io.out(t43)
            free t43
        end
    end
    t44 = array "\n"
    call io.out(t44)
    return 0 i32
end
```

## 136 — loop: array-for iterates elements by value

```ucg
struct Array<i32>(data i32[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare nums Array<i32>
    declare list Array<i32>
    t0 = ref list
    call Array<i32>.push(t0, 10 i32)
    t1 = ref list
    call Array<i32>.push(t1, 20 i32)
    t2 = ref list
    call Array<i32>.push(t2, 30 i32)
    t3 = load list
    nums = t3
    declare total i32
    total = 0 i32
    t4 = ref nums
    declare x.index i32
    x.index = 0 i32
    declare x i32
    while:
        t5 = ref x.index
        t6 = ref x
        t7 = call operator.in(t4, t5, t6)
    then t7:
        t8 = load total
        t9 = load x
        t10 = add t8, t9
        total = t10
    end
    t11 = array "sum = "
    t12 = load total
    t13 = array "\n"
    t14 = format "%s%d%s", t11, t12, t13
    call io.out(t14)
    free t14
    t15 = ref nums
    call operator.clean(t15)
    return 0 i32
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
    declare grown i32[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i32
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i32[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i32
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn operator.in(list &Array<i32>, i &i32, item &i32) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load list
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load item
    t7 = load list
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load i
    t11 = load t10
    t12 = access t9, t11
    t13 = load t12
    t6 = t13
    t14 = load i
    t15 = load i
    t16 = load t15
    t17 = add t16, 1 i32
    t14 = t17
    return 1 u1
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
```

## 137 — loop: change array elements through an index

```ucg
struct Range(start i32, stop i32, step i32)
struct Array<i32>(data i32[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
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
fn main() i32:
    declare nums Array<i32>
    declare list Array<i32>
    t0 = ref list
    call Array<i32>.push(t0, 1 i32)
    t1 = ref list
    call Array<i32>.push(t1, 2 i32)
    t2 = ref list
    call Array<i32>.push(t2, 3 i32)
    t3 = ref list
    call Array<i32>.push(t3, 4 i32)
    t4 = load list
    nums = t4
    t5 = ref nums
    t6 = call Array<i32>.size(t5)
    t7 = call Range.create(0 i32, t6)
    declare create.value Range
    create.value = t7
    t8 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t9 = ref i.index
        t10 = ref i
        t11 = call operator.in(t8, t9, t10)
    then t11:
        t12 = ref nums
        t13 = load i
        t14 = call operator[](t12, t13)
        t15 = load t14
        t16 = ref nums
        t17 = load i
        t18 = call operator[](t16, t17)
        t19 = load t18
        t20 = load t18
        t21 = mul t20, 2 i32
        t14 = t21
    end
    t22 = ref nums
    declare x.index i32
    x.index = 0 i32
    declare x i32
    while:
        t23 = ref x.index
        t24 = ref x
        t25 = call operator.in(t22, t23, t24)
    then t25:
        t26 = array ""
        t27 = load x
        t28 = array " "
        t29 = format "%s%d%s", t26, t27, t28
        call io.out(t29)
        free t29
    end
    t30 = array "\n"
    call io.out(t30)
    t31 = ref nums
    call operator.clean(t31)
    return 0 i32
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
    declare grown i32[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i32
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i32[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i32
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn Array<i32>.size(self &Array<i32>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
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
fn operator.in(list &Array<i32>, i &i32, item &i32) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load list
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load item
    t7 = load list
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load i
    t11 = load t10
    t12 = access t9, t11
    t13 = load t12
    t6 = t13
    t14 = load i
    t15 = load i
    t16 = load t15
    t17 = add t16, 1 i32
    t14 = t17
    return 1 u1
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
```

## 138 — loop: for over struct fields: an Array of rows and an Array of structs

```ucg
struct Range(start i32, stop i32, step i32)
struct Room(floor i32)
struct Array<i32>(data i32[], size i32, capacity i32)
struct Array<Array<i32>>(data Array<i32>[], size i32, capacity i32)
struct Array<Room>(data Room[], size i32, capacity i32)
struct World(grid Array<Array<i32>>, rooms Array<Room>)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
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
fn World.create() World:
    declare w World
    t0 = attr w, 0 i32
    t1 = ref t0
    declare list Array<i32>
    t2 = ref list
    call Array<i32>.push(t2, 0 i32)
    t3 = ref list
    call Array<i32>.push(t3, 0 i32)
    t4 = ref list
    call Array<i32>.push(t4, 0 i32)
    t5 = load list
    call Array<Array<i32>>.push(t1, t5)
    t6 = attr w, 0 i32
    t7 = ref t6
    declare list Array<i32>
    t8 = ref list
    call Array<i32>.push(t8, 0 i32)
    t9 = ref list
    call Array<i32>.push(t9, 0 i32)
    t10 = ref list
    call Array<i32>.push(t10, 9 i32)
    t11 = load list
    call Array<Array<i32>>.push(t7, t11)
    t12 = call Range.create(0 i32, 3 i32)
    declare create.value Range
    create.value = t12
    t13 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t14 = ref i.index
        t15 = ref i
        t16 = call operator.in(t13, t14, t15)
    then t16:
        declare r Room
        t17 = attr r, 0 i32
        t18 = load i
        t17 = t18
        t19 = attr w, 1 i32
        t20 = ref t19
        t21 = load r
        call Array<Room>.push(t20, t21)
    end
    t22 = load w
    return t22
end
fn World.show_grid(self &World) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare row.index i32
    row.index = 0 i32
    declare row Array<i32>
    while:
        t3 = ref row.index
        t4 = ref row
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref row
        declare v.index i32
        v.index = 0 i32
        declare v i32
        while:
            t7 = ref v.index
            t8 = ref v
            t9 = call operator.in(t6, t7, t8)
        then t9:
            t10 = array ""
            t11 = load v
            t12 = array " "
            t13 = format "%s%d%s", t10, t11, t12
            call io.out(t13)
            free t13
        end
        t14 = array "\n"
        call io.out(t14)
    end
    t15 = ref row
    call operator.clean(t15)
    return
end
fn World.bump(self &World) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = ref t1
    declare r.index i32
    r.index = 0 i32
    declare r Room
    while:
        t3 = ref r.index
        t4 = ref r
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = array ""
        t7 = attr r, 0 i32
        t8 = load t7
        t9 = array " "
        t10 = format "%s%d%s", t6, t8, t9
        call io.out(t10)
        free t10
    end
    t11 = array "\n"
    call io.out(t11)
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = ref t13
    t15 = call Array<Room>.size(t14)
    t16 = call Range.create(0 i32, t15)
    declare create.value Range
    create.value = t16
    t17 = ref create.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        t21 = load self
        t22 = attr t21, 1 i32
        t23 = ref t22
        t24 = load i
        t25 = call operator[](t23, t24)
        t26 = load t25
        t27 = attr t25, 0 i32
        t28 = load self
        t29 = attr t28, 1 i32
        t30 = ref t29
        t31 = load i
        t32 = call operator[](t30, t31)
        t33 = load t32
        t34 = attr t32, 0 i32
        t35 = load t34
        t36 = mul t35, 10 i32
        t27 = t36
    end
    t37 = load self
    t38 = attr t37, 1 i32
    t39 = ref t38
    declare r.index i32
    r.index = 0 i32
    declare r Room
    while:
        t40 = ref r.index
        t41 = ref r
        t42 = call operator.in(t39, t40, t41)
    then t42:
        t43 = array ""
        t44 = attr r, 0 i32
        t45 = load t44
        t46 = array " "
        t47 = format "%s%d%s", t43, t45, t46
        call io.out(t47)
        free t47
    end
    t48 = array "\n"
    call io.out(t48)
    return
end
fn main() i32:
    declare w World
    t0 = call World.create()
    w = t0
    t1 = ref w
    call World.show_grid(t1)
    t2 = ref w
    call World.bump(t2)
    t3 = attr w, 1 i32
    t4 = ref t3
    call operator.clean(t4)
    t5 = attr w, 0 i32
    t6 = ref t5
    call operator.clean(t6)
    return 0 i32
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
    declare grown i32[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i32
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i32[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i32
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn operator.in(list &Array<i32>, i &i32, item &i32) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load list
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load item
    t7 = load list
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load i
    t11 = load t10
    t12 = access t9, t11
    t13 = load t12
    t6 = t13
    t14 = load i
    t15 = load i
    t16 = load t15
    t17 = add t16, 1 i32
    t14 = t17
    return 1 u1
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
    t24 = ref t20
    call operator.clean(t24)
    t20 = t23
    t25 = load self
    t26 = attr t25, 1 i32
    t27 = load t26
    t28 = add t27, 1 i32
    t26 = t28
    t29 = ref value
    call operator.clean(t29)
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
    declare grown Array<i32>[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Array<i32>
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Array<i32>[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Array<i32>
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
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
fn operator.in(list &Array<Array<i32>>, i &i32, item &Array<i32>) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load list
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load item
    t7 = load list
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load i
    t11 = load t10
    t12 = access t9, t11
    t13 = ref t12
    declare copy Array<i32>
    t14 = ref copy
    call operator=(t14, t13)
    t15 = load copy
    t16 = ref t6
    call operator.clean(t16)
    t6 = t15
    t17 = load i
    t18 = load i
    t19 = load t18
    t20 = add t19, 1 i32
    t17 = t20
    return 1 u1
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
    declare grown Room[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Room
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Room[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Room
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn Array<Room>.size(self &Array<Room>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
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
fn operator.in(list &Array<Room>, i &i32, item &Room) u1:
    if:
        t0 = load i
        t1 = load t0
        t2 = load list
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = ge t1, t4
    then t5:
        return 0 u1
    end
    t6 = load item
    t7 = load list
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load i
    t11 = load t10
    t12 = access t9, t11
    t13 = load t12
    t6 = t13
    t14 = load i
    t15 = load i
    t16 = load t15
    t17 = add t16, 1 i32
    t14 = t17
    return 1 u1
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
```

## 139 — mod: an enum inside a module, read as mod::Enum::VARIANT

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    t0 = array ""
    t1 = array " "
    t2 = array "\n"
    t3 = format "%s%d%s%d%s", t0, 0 i32, t1, 2 i32, t2
    call io.out(t3)
    free t3
    return 0 i32
end
```

## 140 — mod: a pub static method on a struct inside a module

```ucg
struct Point(x i32)
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn Point.create(v i32) Point:
    declare p Point
    t0 = attr p, 0 i32
    t1 = load v
    t0 = t1
    t2 = load p
    return t2
end
fn main() i32:
    declare p Point
    t0 = call Point.create(3 i32)
    p = t0
    t1 = array ""
    t2 = attr p, 0 i32
    t3 = load t2
    t4 = array "\n"
    t5 = format "%s%d%s", t1, t3, t4
    call io.out(t5)
    free t5
    return 0 i32
end
```

## 141 — unic: utf-8 char literals, printed as utf-8

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a i21
    a = 97 i21
    declare e i21
    e = 233 i21
    declare bay i21
    bay = 28006 i21
    declare wave i21
    wave = 127754 i21
    declare shell i21
    shell = 128026 i21
    declare octopus i21
    octopus = 128025 i21
    t0 = array ""
    t1 = load a
    t2 = array " "
    t3 = load e
    t4 = array " "
    t5 = load bay
    t6 = array " "
    t7 = load wave
    t8 = array " "
    t9 = load shell
    t10 = array " "
    t11 = load octopus
    t12 = array "\n"
    t13 = cast t1 to i32
    t14 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t15 = lt t13, 128 i32
    then t15:
        t16 = div t13, 1 i32
        t17 = add t16, 0 i32
        t18 = access t14, 0 i32
        t19 = cast t17 to i8
        t18 = t19
    elif:
        t20 = lt t13, 2048 i32
    then t20:
        t21 = div t13, 1 i32
        t22 = mod t21, 64 i32
        t23 = add t22, 128 i32
        t24 = access t14, 1 i32
        t25 = cast t23 to i8
        t24 = t25
        t26 = div t13, 64 i32
        t27 = add t26, 192 i32
        t28 = access t14, 0 i32
        t29 = cast t27 to i8
        t28 = t29
    elif:
        t30 = lt t13, 65536 i32
    then t30:
        t31 = div t13, 1 i32
        t32 = mod t31, 64 i32
        t33 = add t32, 128 i32
        t34 = access t14, 2 i32
        t35 = cast t33 to i8
        t34 = t35
        t36 = div t13, 64 i32
        t37 = mod t36, 64 i32
        t38 = add t37, 128 i32
        t39 = access t14, 1 i32
        t40 = cast t38 to i8
        t39 = t40
        t41 = div t13, 4096 i32
        t42 = add t41, 224 i32
        t43 = access t14, 0 i32
        t44 = cast t42 to i8
        t43 = t44
    elif:
        t45 = lt t13, 1114112 i32
    then t45:
        t46 = div t13, 1 i32
        t47 = mod t46, 64 i32
        t48 = add t47, 128 i32
        t49 = access t14, 3 i32
        t50 = cast t48 to i8
        t49 = t50
        t51 = div t13, 64 i32
        t52 = mod t51, 64 i32
        t53 = add t52, 128 i32
        t54 = access t14, 2 i32
        t55 = cast t53 to i8
        t54 = t55
        t56 = div t13, 4096 i32
        t57 = mod t56, 64 i32
        t58 = add t57, 128 i32
        t59 = access t14, 1 i32
        t60 = cast t58 to i8
        t59 = t60
        t61 = div t13, 262144 i32
        t62 = add t61, 240 i32
        t63 = access t14, 0 i32
        t64 = cast t62 to i8
        t63 = t64
    end
    t65 = cast t3 to i32
    t66 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t67 = lt t65, 128 i32
    then t67:
        t68 = div t65, 1 i32
        t69 = add t68, 0 i32
        t70 = access t66, 0 i32
        t71 = cast t69 to i8
        t70 = t71
    elif:
        t72 = lt t65, 2048 i32
    then t72:
        t73 = div t65, 1 i32
        t74 = mod t73, 64 i32
        t75 = add t74, 128 i32
        t76 = access t66, 1 i32
        t77 = cast t75 to i8
        t76 = t77
        t78 = div t65, 64 i32
        t79 = add t78, 192 i32
        t80 = access t66, 0 i32
        t81 = cast t79 to i8
        t80 = t81
    elif:
        t82 = lt t65, 65536 i32
    then t82:
        t83 = div t65, 1 i32
        t84 = mod t83, 64 i32
        t85 = add t84, 128 i32
        t86 = access t66, 2 i32
        t87 = cast t85 to i8
        t86 = t87
        t88 = div t65, 64 i32
        t89 = mod t88, 64 i32
        t90 = add t89, 128 i32
        t91 = access t66, 1 i32
        t92 = cast t90 to i8
        t91 = t92
        t93 = div t65, 4096 i32
        t94 = add t93, 224 i32
        t95 = access t66, 0 i32
        t96 = cast t94 to i8
        t95 = t96
    elif:
        t97 = lt t65, 1114112 i32
    then t97:
        t98 = div t65, 1 i32
        t99 = mod t98, 64 i32
        t100 = add t99, 128 i32
        t101 = access t66, 3 i32
        t102 = cast t100 to i8
        t101 = t102
        t103 = div t65, 64 i32
        t104 = mod t103, 64 i32
        t105 = add t104, 128 i32
        t106 = access t66, 2 i32
        t107 = cast t105 to i8
        t106 = t107
        t108 = div t65, 4096 i32
        t109 = mod t108, 64 i32
        t110 = add t109, 128 i32
        t111 = access t66, 1 i32
        t112 = cast t110 to i8
        t111 = t112
        t113 = div t65, 262144 i32
        t114 = add t113, 240 i32
        t115 = access t66, 0 i32
        t116 = cast t114 to i8
        t115 = t116
    end
    t117 = cast t5 to i32
    t118 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t119 = lt t117, 128 i32
    then t119:
        t120 = div t117, 1 i32
        t121 = add t120, 0 i32
        t122 = access t118, 0 i32
        t123 = cast t121 to i8
        t122 = t123
    elif:
        t124 = lt t117, 2048 i32
    then t124:
        t125 = div t117, 1 i32
        t126 = mod t125, 64 i32
        t127 = add t126, 128 i32
        t128 = access t118, 1 i32
        t129 = cast t127 to i8
        t128 = t129
        t130 = div t117, 64 i32
        t131 = add t130, 192 i32
        t132 = access t118, 0 i32
        t133 = cast t131 to i8
        t132 = t133
    elif:
        t134 = lt t117, 65536 i32
    then t134:
        t135 = div t117, 1 i32
        t136 = mod t135, 64 i32
        t137 = add t136, 128 i32
        t138 = access t118, 2 i32
        t139 = cast t137 to i8
        t138 = t139
        t140 = div t117, 64 i32
        t141 = mod t140, 64 i32
        t142 = add t141, 128 i32
        t143 = access t118, 1 i32
        t144 = cast t142 to i8
        t143 = t144
        t145 = div t117, 4096 i32
        t146 = add t145, 224 i32
        t147 = access t118, 0 i32
        t148 = cast t146 to i8
        t147 = t148
    elif:
        t149 = lt t117, 1114112 i32
    then t149:
        t150 = div t117, 1 i32
        t151 = mod t150, 64 i32
        t152 = add t151, 128 i32
        t153 = access t118, 3 i32
        t154 = cast t152 to i8
        t153 = t154
        t155 = div t117, 64 i32
        t156 = mod t155, 64 i32
        t157 = add t156, 128 i32
        t158 = access t118, 2 i32
        t159 = cast t157 to i8
        t158 = t159
        t160 = div t117, 4096 i32
        t161 = mod t160, 64 i32
        t162 = add t161, 128 i32
        t163 = access t118, 1 i32
        t164 = cast t162 to i8
        t163 = t164
        t165 = div t117, 262144 i32
        t166 = add t165, 240 i32
        t167 = access t118, 0 i32
        t168 = cast t166 to i8
        t167 = t168
    end
    t169 = cast t7 to i32
    t170 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t171 = lt t169, 128 i32
    then t171:
        t172 = div t169, 1 i32
        t173 = add t172, 0 i32
        t174 = access t170, 0 i32
        t175 = cast t173 to i8
        t174 = t175
    elif:
        t176 = lt t169, 2048 i32
    then t176:
        t177 = div t169, 1 i32
        t178 = mod t177, 64 i32
        t179 = add t178, 128 i32
        t180 = access t170, 1 i32
        t181 = cast t179 to i8
        t180 = t181
        t182 = div t169, 64 i32
        t183 = add t182, 192 i32
        t184 = access t170, 0 i32
        t185 = cast t183 to i8
        t184 = t185
    elif:
        t186 = lt t169, 65536 i32
    then t186:
        t187 = div t169, 1 i32
        t188 = mod t187, 64 i32
        t189 = add t188, 128 i32
        t190 = access t170, 2 i32
        t191 = cast t189 to i8
        t190 = t191
        t192 = div t169, 64 i32
        t193 = mod t192, 64 i32
        t194 = add t193, 128 i32
        t195 = access t170, 1 i32
        t196 = cast t194 to i8
        t195 = t196
        t197 = div t169, 4096 i32
        t198 = add t197, 224 i32
        t199 = access t170, 0 i32
        t200 = cast t198 to i8
        t199 = t200
    elif:
        t201 = lt t169, 1114112 i32
    then t201:
        t202 = div t169, 1 i32
        t203 = mod t202, 64 i32
        t204 = add t203, 128 i32
        t205 = access t170, 3 i32
        t206 = cast t204 to i8
        t205 = t206
        t207 = div t169, 64 i32
        t208 = mod t207, 64 i32
        t209 = add t208, 128 i32
        t210 = access t170, 2 i32
        t211 = cast t209 to i8
        t210 = t211
        t212 = div t169, 4096 i32
        t213 = mod t212, 64 i32
        t214 = add t213, 128 i32
        t215 = access t170, 1 i32
        t216 = cast t214 to i8
        t215 = t216
        t217 = div t169, 262144 i32
        t218 = add t217, 240 i32
        t219 = access t170, 0 i32
        t220 = cast t218 to i8
        t219 = t220
    end
    t221 = cast t9 to i32
    t222 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t223 = lt t221, 128 i32
    then t223:
        t224 = div t221, 1 i32
        t225 = add t224, 0 i32
        t226 = access t222, 0 i32
        t227 = cast t225 to i8
        t226 = t227
    elif:
        t228 = lt t221, 2048 i32
    then t228:
        t229 = div t221, 1 i32
        t230 = mod t229, 64 i32
        t231 = add t230, 128 i32
        t232 = access t222, 1 i32
        t233 = cast t231 to i8
        t232 = t233
        t234 = div t221, 64 i32
        t235 = add t234, 192 i32
        t236 = access t222, 0 i32
        t237 = cast t235 to i8
        t236 = t237
    elif:
        t238 = lt t221, 65536 i32
    then t238:
        t239 = div t221, 1 i32
        t240 = mod t239, 64 i32
        t241 = add t240, 128 i32
        t242 = access t222, 2 i32
        t243 = cast t241 to i8
        t242 = t243
        t244 = div t221, 64 i32
        t245 = mod t244, 64 i32
        t246 = add t245, 128 i32
        t247 = access t222, 1 i32
        t248 = cast t246 to i8
        t247 = t248
        t249 = div t221, 4096 i32
        t250 = add t249, 224 i32
        t251 = access t222, 0 i32
        t252 = cast t250 to i8
        t251 = t252
    elif:
        t253 = lt t221, 1114112 i32
    then t253:
        t254 = div t221, 1 i32
        t255 = mod t254, 64 i32
        t256 = add t255, 128 i32
        t257 = access t222, 3 i32
        t258 = cast t256 to i8
        t257 = t258
        t259 = div t221, 64 i32
        t260 = mod t259, 64 i32
        t261 = add t260, 128 i32
        t262 = access t222, 2 i32
        t263 = cast t261 to i8
        t262 = t263
        t264 = div t221, 4096 i32
        t265 = mod t264, 64 i32
        t266 = add t265, 128 i32
        t267 = access t222, 1 i32
        t268 = cast t266 to i8
        t267 = t268
        t269 = div t221, 262144 i32
        t270 = add t269, 240 i32
        t271 = access t222, 0 i32
        t272 = cast t270 to i8
        t271 = t272
    end
    t273 = cast t11 to i32
    t274 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t275 = lt t273, 128 i32
    then t275:
        t276 = div t273, 1 i32
        t277 = add t276, 0 i32
        t278 = access t274, 0 i32
        t279 = cast t277 to i8
        t278 = t279
    elif:
        t280 = lt t273, 2048 i32
    then t280:
        t281 = div t273, 1 i32
        t282 = mod t281, 64 i32
        t283 = add t282, 128 i32
        t284 = access t274, 1 i32
        t285 = cast t283 to i8
        t284 = t285
        t286 = div t273, 64 i32
        t287 = add t286, 192 i32
        t288 = access t274, 0 i32
        t289 = cast t287 to i8
        t288 = t289
    elif:
        t290 = lt t273, 65536 i32
    then t290:
        t291 = div t273, 1 i32
        t292 = mod t291, 64 i32
        t293 = add t292, 128 i32
        t294 = access t274, 2 i32
        t295 = cast t293 to i8
        t294 = t295
        t296 = div t273, 64 i32
        t297 = mod t296, 64 i32
        t298 = add t297, 128 i32
        t299 = access t274, 1 i32
        t300 = cast t298 to i8
        t299 = t300
        t301 = div t273, 4096 i32
        t302 = add t301, 224 i32
        t303 = access t274, 0 i32
        t304 = cast t302 to i8
        t303 = t304
    elif:
        t305 = lt t273, 1114112 i32
    then t305:
        t306 = div t273, 1 i32
        t307 = mod t306, 64 i32
        t308 = add t307, 128 i32
        t309 = access t274, 3 i32
        t310 = cast t308 to i8
        t309 = t310
        t311 = div t273, 64 i32
        t312 = mod t311, 64 i32
        t313 = add t312, 128 i32
        t314 = access t274, 2 i32
        t315 = cast t313 to i8
        t314 = t315
        t316 = div t273, 4096 i32
        t317 = mod t316, 64 i32
        t318 = add t317, 128 i32
        t319 = access t274, 1 i32
        t320 = cast t318 to i8
        t319 = t320
        t321 = div t273, 262144 i32
        t322 = add t321, 240 i32
        t323 = access t274, 0 i32
        t324 = cast t322 to i8
        t323 = t324
    end
    t325 = format "%s%s%s%s%s%s%s%s%s%s%s%s%s", t0, t14, t2, t66, t4, t118, t6, t170, t8, t222, t10, t274, t12
    call io.out(t325)
    free t325
    t326 = array ""
    t327 = load e
    t328 = cast t327 to i32
    t329 = array " "
    t330 = load bay
    t331 = cast t330 to i32
    t332 = array " "
    t333 = load wave
    t334 = cast t333 to i32
    t335 = array "\n"
    t336 = format "%s%d%s%d%s%d%s", t326, t328, t329, t331, t332, t334, t335
    call io.out(t336)
    free t336
    return 0 i32
end
```

## 142 — spec: none() is the empty slot in a list of numbers and letters

```ucg
struct Num.some(n i32)
struct Num.none()
spec Num(Num.some, Num.none)
fn count_none(a Num[], n i32) i32:
    declare c i32
    c = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load n
        t2 = lt t0, t1
    then t2:
        t3 = load a
        t4 = load i
        t5 = access t3, t4
        t6 = attr t5, 0 i32
        t7 = load t6
        if:
            t8 = eq t7, 1 i32
        then t8:
            t9 = load c
            t10 = add t9, 1 i32
            c = t10
        elif:
            t11 = eq t7, 0 i32
        then t11:
            t12 = attr t5, 1 i32
            t13 = cast t12 to &Num.some
            declare n &i32
            t14 = attr t13, 0 i32
            n = t14
        end
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    t17 = load c
    return t17
end
fn main() i32:
    declare a Num[]
    declare attr Num
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Num.none
    t3 = load attr
    declare attr Num
    t4 = attr attr, 0 i32
    t4 = 0 i32
    t5 = attr attr, 1 i32
    t6 = cast t5 to &Num.some
    t7 = attr t6, 0 i32
    t7 = 5 i32
    t8 = load attr
    declare attr Num
    t9 = attr attr, 0 i32
    t9 = 1 i32
    t10 = attr attr, 1 i32
    t11 = cast t10 to &Num.none
    t12 = load attr
    declare attr Num
    t13 = attr attr, 0 i32
    t13 = 1 i32
    t14 = attr attr, 1 i32
    t15 = cast t14 to &Num.none
    t16 = load attr
    declare attr Num
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Num.some
    t20 = attr t19, 0 i32
    t20 = 7 i32
    t21 = load attr
    t22 = array [t3, t8, t12, t16, t21]
    a = t22
    struct Letter.some(c i8)
    struct Letter.none()
    spec Letter(Letter.some, Letter.none)
    declare s Letter[]
    declare attr Letter
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Letter.some
    t26 = attr t25, 0 i32
    t26 = 97 i8
    t27 = load attr
    declare attr Letter
    t28 = attr attr, 0 i32
    t28 = 0 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Letter.some
    t31 = attr t30, 0 i32
    t31 = 98 i8
    t32 = load attr
    declare attr Letter
    t33 = attr attr, 0 i32
    t33 = 1 i32
    t34 = attr attr, 1 i32
    t35 = cast t34 to &Letter.none
    t36 = load attr
    t37 = array [t27, t32, t36]
    s = t37
    declare r i32
    t38 = load a
    t39 = call count_none(t38, 5 i32)
    t40 = mul t39, 10 i32
    r = t40
    t41 = load s
    t42 = access t41, 2 i32
    t43 = attr t42, 0 i32
    t44 = load t43
    if:
        t45 = eq t44, 1 i32
    then t45:
        t46 = load r
        t47 = add t46, 1 i32
        r = t47
    elif:
        t48 = eq t44, 0 i32
    then t48:
        t49 = attr t42, 1 i32
        t50 = cast t49 to &Letter.some
        declare c &i8
        t51 = attr t50, 0 i32
        c = t51
    end
    t52 = load s
    t53 = access t52, 0 i32
    t54 = attr t53, 0 i32
    t55 = load t54
    if:
        t56 = eq t55, 0 i32
    then t56:
        t57 = attr t53, 1 i32
        t58 = cast t57 to &Letter.some
        declare c &i8
        t59 = attr t58, 0 i32
        c = t59
        t60 = load r
        t61 = add t60, 2 i32
        r = t61
    elif:
        t62 = eq t55, 1 i32
    then t62:
    end
    t63 = load r
    return t63
end
```

## 143 — spec: skip none(), count some() odds and evens

```ucg
struct Num.some(n i32)
struct Num.none()
spec Num(Num.some, Num.none)
fn count_if(a Num[], n i32, odd u1) i32:
    declare c i32
    c = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load n
        t2 = lt t0, t1
    then t2:
        t3 = load a
        t4 = load i
        t5 = access t3, t4
        t6 = attr t5, 0 i32
        t7 = load t6
        if:
            t8 = eq t7, 1 i32
        then t8:
        elif:
            t9 = eq t7, 0 i32
        then t9:
            t10 = attr t5, 1 i32
            t11 = cast t10 to &Num.some
            declare n &i32
            t12 = attr t11, 0 i32
            n = t12
            declare is_odd u1
            t13 = load n
            t14 = load t13
            t15 = mod t14, 2 i32
            t16 = cast t15 to u1
            is_odd = t16
            if:
                t17 = load is_odd
                t18 = load odd
                t19 = eq t17, t18
            then t19:
                t20 = load c
                t21 = add t20, 1 i32
                c = t21
            end
        end
        t22 = load i
        t23 = add t22, 1 i32
        i = t23
    end
    t24 = load c
    return t24
end
fn main() i32:
    declare a Num[]
    declare attr Num
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Num.none
    t3 = load attr
    declare attr Num
    t4 = attr attr, 0 i32
    t4 = 0 i32
    t5 = attr attr, 1 i32
    t6 = cast t5 to &Num.some
    t7 = attr t6, 0 i32
    t7 = 1 i32
    t8 = load attr
    declare attr Num
    t9 = attr attr, 0 i32
    t9 = 0 i32
    t10 = attr attr, 1 i32
    t11 = cast t10 to &Num.some
    t12 = attr t11, 0 i32
    t12 = 2 i32
    t13 = load attr
    declare attr Num
    t14 = attr attr, 0 i32
    t14 = 0 i32
    t15 = attr attr, 1 i32
    t16 = cast t15 to &Num.some
    t17 = attr t16, 0 i32
    t17 = 3 i32
    t18 = load attr
    declare attr Num
    t19 = attr attr, 0 i32
    t19 = 0 i32
    t20 = attr attr, 1 i32
    t21 = cast t20 to &Num.some
    t22 = attr t21, 0 i32
    t22 = 4 i32
    t23 = load attr
    declare attr Num
    t24 = attr attr, 0 i32
    t24 = 0 i32
    t25 = attr attr, 1 i32
    t26 = cast t25 to &Num.some
    t27 = attr t26, 0 i32
    t27 = 5 i32
    t28 = load attr
    declare attr Num
    t29 = attr attr, 0 i32
    t29 = 0 i32
    t30 = attr attr, 1 i32
    t31 = cast t30 to &Num.some
    t32 = attr t31, 0 i32
    t32 = -3 i32
    t33 = load attr
    declare attr Num
    t34 = attr attr, 0 i32
    t34 = 1 i32
    t35 = attr attr, 1 i32
    t36 = cast t35 to &Num.none
    t37 = load attr
    t38 = array [t3, t8, t13, t18, t23, t28, t33, t37]
    a = t38
    t39 = load a
    t40 = call count_if(t39, 8 i32, 1 u1)
    t41 = mul t40, 10 i32
    t42 = load a
    t43 = call count_if(t42, 8 i32, 0 u1)
    t44 = add t41, t43
    return t44
end
```

## 144 — format: values inside {} and ura::filename ura::line

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn main() i32:
    declare hp i32
    hp = 10 i32
    declare name String
    t0 = array "ura"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    name = t2
    declare s String
    t3 = array ""
    t4 = array "test.ura"
    t5 = array ":"
    t6 = array " hp "
    t7 = load hp
    t8 = array " "
    t9 = cast 2.5 f32 to f64
    t10 = array " "
    t11 = load hp
    t12 = eq t11, 10 i32
    t13 = array " "
    t14 = cast 99 i8 to i32
    t15 = array ""
    t16 = format "%s%s%s%d%s%d%s%f%s%s%s%c%s", t3, t4, t5, 8 i32, t6, t7, t8, t9, t10, t12, t13, t14, t15
    declare copy String
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    s = t18
    free t16
    t19 = array ""
    t20 = ref s
    t21 = call operator$(t20)
    t22 = array "\n"
    t23 = format "%s%s%s", t19, t21, t22
    call io.out(t23)
    free t23
    declare bay i21
    bay = 28006 i21
    t24 = array "name: "
    t25 = ref name
    t26 = call operator$(t25)
    t27 = array ", "
    t28 = load bay
    t29 = array "\n"
    t30 = cast t28 to i32
    t31 = array [0 i8, 0 i8, 0 i8, 0 i8, 0 i8]
    if:
        t32 = lt t30, 128 i32
    then t32:
        t33 = div t30, 1 i32
        t34 = add t33, 0 i32
        t35 = access t31, 0 i32
        t36 = cast t34 to i8
        t35 = t36
    elif:
        t37 = lt t30, 2048 i32
    then t37:
        t38 = div t30, 1 i32
        t39 = mod t38, 64 i32
        t40 = add t39, 128 i32
        t41 = access t31, 1 i32
        t42 = cast t40 to i8
        t41 = t42
        t43 = div t30, 64 i32
        t44 = add t43, 192 i32
        t45 = access t31, 0 i32
        t46 = cast t44 to i8
        t45 = t46
    elif:
        t47 = lt t30, 65536 i32
    then t47:
        t48 = div t30, 1 i32
        t49 = mod t48, 64 i32
        t50 = add t49, 128 i32
        t51 = access t31, 2 i32
        t52 = cast t50 to i8
        t51 = t52
        t53 = div t30, 64 i32
        t54 = mod t53, 64 i32
        t55 = add t54, 128 i32
        t56 = access t31, 1 i32
        t57 = cast t55 to i8
        t56 = t57
        t58 = div t30, 4096 i32
        t59 = add t58, 224 i32
        t60 = access t31, 0 i32
        t61 = cast t59 to i8
        t60 = t61
    elif:
        t62 = lt t30, 1114112 i32
    then t62:
        t63 = div t30, 1 i32
        t64 = mod t63, 64 i32
        t65 = add t64, 128 i32
        t66 = access t31, 3 i32
        t67 = cast t65 to i8
        t66 = t67
        t68 = div t30, 64 i32
        t69 = mod t68, 64 i32
        t70 = add t69, 128 i32
        t71 = access t31, 2 i32
        t72 = cast t70 to i8
        t71 = t72
        t73 = div t30, 4096 i32
        t74 = mod t73, 64 i32
        t75 = add t74, 128 i32
        t76 = access t31, 1 i32
        t77 = cast t75 to i8
        t76 = t77
        t78 = div t30, 262144 i32
        t79 = add t78, 240 i32
        t80 = access t31, 0 i32
        t81 = cast t79 to i8
        t80 = t81
    end
    t82 = format "%s%s%s%s%s", t24, t26, t27, t31, t29
    call io.out(t82)
    free t82
    t83 = ref s
    t84 = cast t83 to &Array<char>
    call operator.clean(t84)
    t85 = ref name
    t86 = cast t85 to &Array<char>
    call operator.clean(t86)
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
```

## 145 — string: assign, size, push, pop and clear

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn String.is_empty(self &String) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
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
fn String.pop(self &String) i8:
    declare letter i8
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load letter
        return t4
    end
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = sub t7, 1 i32
    t6 = t8
    t9 = load self
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = access t11, t14
    t16 = load t15
    letter = t16
    t17 = load self
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = load self
    t21 = attr t20, 1 i32
    t22 = load t21
    t23 = access t19, t22
    t24 = cast 0 i32 to i8
    t23 = t24
    t25 = load letter
    return t25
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
fn main() i32:
    declare s String
    t0 = array ""
    t1 = ref s
    t2 = call String.size(t1)
    t3 = array " "
    t4 = ref s
    t5 = call String.is_empty(t4)
    t6 = array "\n"
    t7 = format "%s%d%s%s%s", t0, t2, t3, t5, t6
    call io.out(t7)
    free t7
    t8 = array "hello"
    declare copy String
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    t11 = ref s
    t12 = cast t11 to &Array<char>
    call operator.clean(t12)
    s = t10
    t13 = array ""
    t14 = ref s
    t15 = call operator$(t14)
    t16 = array " "
    t17 = ref s
    t18 = call String.size(t17)
    t19 = array " "
    t20 = ref s
    t21 = call String.is_empty(t20)
    t22 = array "\n"
    t23 = format "%s%s%s%d%s%s%s", t13, t15, t16, t18, t19, t21, t22
    call io.out(t23)
    free t23
    t24 = ref s
    call String.push(t24, 33 i8)
    t25 = array ""
    t26 = ref s
    t27 = call operator$(t26)
    t28 = array " "
    t29 = ref s
    t30 = call String.size(t29)
    t31 = array "\n"
    t32 = format "%s%s%s%d%s", t25, t27, t28, t30, t31
    call io.out(t32)
    free t32
    t33 = ref s
    t34 = call String.pop(t33)
    t35 = array ""
    t36 = ref s
    t37 = call operator$(t36)
    t38 = array " "
    t39 = ref s
    t40 = call String.size(t39)
    t41 = array "\n"
    t42 = format "%s%s%s%d%s", t35, t37, t38, t40, t41
    call io.out(t42)
    free t42
    t43 = ref s
    call String.clear(t43)
    t44 = array ""
    t45 = ref s
    t46 = call String.size(t45)
    t47 = array " "
    t48 = ref s
    t49 = call String.is_empty(t48)
    t50 = array "\n"
    t51 = format "%s%d%s%s%s", t44, t46, t47, t49, t50
    call io.out(t51)
    free t51
    t52 = ref s
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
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
```

## 146 — crazy: linked list over Array with i32 next links

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare nodes Array<Node>
    t0 = ref nodes
    declare attr Node
    t1 = attr attr, 0 i32
    t1 = 10 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Node>.push(t0, t3)
    t4 = ref nodes
    declare attr Node
    t5 = attr attr, 0 i32
    t5 = 20 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    call Array<Node>.push(t4, t7)
    t8 = ref nodes
    declare attr Node
    t9 = attr attr, 0 i32
    t9 = 30 i32
    t10 = attr attr, 1 i32
    t10 = -1 i32
    t11 = load attr
    call Array<Node>.push(t8, t11)
    declare cur i32
    cur = 0 i32
    declare sum i32
    sum = 0 i32
    while:
        t12 = load cur
        t13 = ge t12, 0 i32
    then t13:
        t14 = ref nodes
        t15 = load cur
        t16 = call operator[](t14, t15)
        t17 = load t16
        t18 = attr t16, 0 i32
        t19 = load t18
        t20 = load sum
        t21 = add t20, t19
        sum = t21
        t22 = ref nodes
        t23 = load cur
        t24 = call operator[](t22, t23)
        t25 = load t24
        t26 = attr t24, 1 i32
        t27 = load t26
        cur = t27
    end
    t28 = array "sum="
    t29 = load sum
    t30 = array "\n"
    t31 = format "%s%d%s", t28, t29, t30
    call io.out(t31)
    free t31
    t32 = ref nodes
    call operator.clean(t32)
    return 0 i32
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 147 — enum: a variant as an array index and in arithmetic

```ucg
struct Array<i32>(data i32[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare gear Array<i32>
    t0 = ref gear
    call Array<i32>.push(t0, 0 i32)
    t1 = ref gear
    call Array<i32>.push(t1, 0 i32)
    t2 = ref gear
    call Array<i32>.push(t2, 0 i32)
    t3 = ref gear
    t4 = cast 0 i32 to i32
    t5 = call operator[](t3, t4)
    t6 = load t5
    t5 = 5 i32
    t7 = ref gear
    t8 = cast 2 i32 to i32
    t9 = call operator[](t7, t8)
    t10 = load t9
    t9 = 9 i32
    t11 = array ""
    t12 = ref gear
    t13 = cast 0 i32 to i32
    t14 = call operator[](t12, t13)
    t15 = load t14
    t16 = load t14
    t17 = ref gear
    t18 = cast 2 i32 to i32
    t19 = call operator[](t17, t18)
    t20 = load t19
    t21 = load t19
    t22 = add t16, t21
    t23 = array " "
    t24 = sub 2 i32, 0 i32
    t25 = array "\n"
    t26 = format "%s%d%s%d%s", t11, t22, t23, t24, t25
    call io.out(t26)
    free t26
    t27 = ref gear
    call operator.clean(t27)
    return 0 i32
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
    declare grown i32[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i32
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i32[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i32
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

## 148 — crazy: binary tree recursion through i32 child links

```ucg
struct Tree(value i32, left i32, right i32)
struct Array<Tree>(data Tree[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn sum(nodes &Array<Tree>, at i32) i32:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return 0 i32
    end
    declare t &Tree
    t2 = load nodes
    t3 = ref t2
    t4 = load at
    t5 = call operator[](t3, t4)
    t6 = load t5
    t7 = ref t5
    t = t7
    t8 = load t
    t9 = attr t8, 0 i32
    t10 = load t9
    t11 = load nodes
    t12 = ref t11
    t13 = load t
    t14 = attr t13, 1 i32
    t15 = load t14
    t16 = call sum(t12, t15)
    t17 = add t10, t16
    t18 = load nodes
    t19 = ref t18
    t20 = load t
    t21 = attr t20, 2 i32
    t22 = load t21
    t23 = call sum(t19, t22)
    t24 = add t17, t23
    return t24
end
fn depth(nodes &Array<Tree>, at i32) i32:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return 0 i32
    end
    declare t &Tree
    t2 = load nodes
    t3 = ref t2
    t4 = load at
    t5 = call operator[](t3, t4)
    t6 = load t5
    t7 = ref t5
    t = t7
    declare l i32
    t8 = load nodes
    t9 = ref t8
    t10 = load t
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = call depth(t9, t12)
    l = t13
    declare r i32
    t14 = load nodes
    t15 = ref t14
    t16 = load t
    t17 = attr t16, 2 i32
    t18 = load t17
    t19 = call depth(t15, t18)
    r = t19
    if:
        t20 = load l
        t21 = load r
        t22 = gt t20, t21
    then t22:
        t23 = load l
        t24 = add t23, 1 i32
        return t24
    end
    t25 = load r
    t26 = add t25, 1 i32
    return t26
end
fn main() i32:
    declare nodes Array<Tree>
    t0 = ref nodes
    declare attr Tree
    t1 = attr attr, 0 i32
    t1 = 1 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = attr attr, 2 i32
    t3 = 2 i32
    t4 = load attr
    call Array<Tree>.push(t0, t4)
    t5 = ref nodes
    declare attr Tree
    t6 = attr attr, 0 i32
    t6 = 2 i32
    t7 = attr attr, 1 i32
    t7 = 3 i32
    t8 = attr attr, 2 i32
    t8 = -1 i32
    t9 = load attr
    call Array<Tree>.push(t5, t9)
    t10 = ref nodes
    declare attr Tree
    t11 = attr attr, 0 i32
    t11 = 3 i32
    t12 = attr attr, 1 i32
    t12 = -1 i32
    t13 = attr attr, 2 i32
    t13 = -1 i32
    t14 = load attr
    call Array<Tree>.push(t10, t14)
    t15 = ref nodes
    declare attr Tree
    t16 = attr attr, 0 i32
    t16 = 4 i32
    t17 = attr attr, 1 i32
    t17 = -1 i32
    t18 = attr attr, 2 i32
    t18 = -1 i32
    t19 = load attr
    call Array<Tree>.push(t15, t19)
    t20 = ref nodes
    t21 = call sum(t20, 0 i32)
    t22 = mul t21, 10 i32
    t23 = ref nodes
    t24 = call depth(t23, 0 i32)
    t25 = add t22, t24
    t26 = ref nodes
    call operator.clean(t26)
    return t25
end
fn Array<Tree>.push(self &Array<Tree>, value Tree) void:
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
        call Array<Tree>.reserve(t8, t13)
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
fn Array<Tree>.reserve(self &Array<Tree>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Tree[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Tree
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Tree[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Tree
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Tree>.clear(self &Array<Tree>) void:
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
fn operator[](list &Array<Tree>, index i32) &Tree:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Tree>) void:
    t0 = load list
    t1 = ref t0
    call Array<Tree>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 149 — crazy: search a linked list, -1 when missing

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn find(nodes &Array<Node>, head i32, v i32) i32:
    declare i i32
    i = 0 i32
    declare cur i32
    t0 = load head
    cur = t0
    while:
        t1 = load cur
        t2 = ge t1, 0 i32
    then t2:
        if:
            t3 = load nodes
            t4 = ref t3
            t5 = load cur
            t6 = call operator[](t4, t5)
            t7 = load t6
            t8 = attr t6, 0 i32
            t9 = load t8
            t10 = load v
            t11 = eq t9, t10
        then t11:
            t12 = load i
            return t12
        end
        t13 = load nodes
        t14 = ref t13
        t15 = load cur
        t16 = call operator[](t14, t15)
        t17 = load t16
        t18 = attr t16, 1 i32
        t19 = load t18
        cur = t19
        t20 = load i
        t21 = add t20, 1 i32
        i = t21
    end
    return -1 i32
end
fn main() i32:
    declare nodes Array<Node>
    t0 = ref nodes
    declare attr Node
    t1 = attr attr, 0 i32
    t1 = 5 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Node>.push(t0, t3)
    t4 = ref nodes
    declare attr Node
    t5 = attr attr, 0 i32
    t5 = 8 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    call Array<Node>.push(t4, t7)
    t8 = ref nodes
    declare attr Node
    t9 = attr attr, 0 i32
    t9 = 13 i32
    t10 = attr attr, 1 i32
    t10 = -1 i32
    t11 = load attr
    call Array<Node>.push(t8, t11)
    declare r i32
    t12 = ref nodes
    t13 = call find(t12, 0 i32, 13 i32)
    t14 = mul t13, 10 i32
    t15 = ref nodes
    t16 = call find(t15, 0 i32, 8 i32)
    t17 = add t14, t16
    r = t17
    if:
        t18 = ref nodes
        t19 = call find(t18, 0 i32, 99 i32)
        t20 = eq t19, -1 i32
    then t20:
        t21 = load r
        t22 = add t21, 100 i32
        r = t22
    end
    t23 = load r
    t24 = ref nodes
    call operator.clean(t24)
    return t23
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 150 — crazy: compound assignment through an i32 next link

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn main() i32:
    declare nodes Array<Node>
    t0 = ref nodes
    declare attr Node
    t1 = attr attr, 0 i32
    t1 = 0 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Node>.push(t0, t3)
    t4 = ref nodes
    declare attr Node
    t5 = attr attr, 0 i32
    t5 = 0 i32
    t6 = attr attr, 1 i32
    t6 = -1 i32
    t7 = load attr
    call Array<Node>.push(t4, t7)
    t8 = ref nodes
    t9 = ref nodes
    t10 = call operator[](t9, 0 i32)
    t11 = load t10
    t12 = attr t10, 1 i32
    t13 = load t12
    t14 = call operator[](t8, t13)
    t15 = load t14
    t16 = attr t14, 0 i32
    t17 = load t16
    t18 = add t17, 5 i32
    t16 = t18
    t19 = ref nodes
    t20 = ref nodes
    t21 = call operator[](t20, 0 i32)
    t22 = load t21
    t23 = attr t21, 1 i32
    t24 = load t23
    t25 = call operator[](t19, t24)
    t26 = load t25
    t27 = attr t25, 0 i32
    t28 = load t27
    t29 = mul t28, 3 i32
    t27 = t29
    t30 = ref nodes
    t31 = call operator[](t30, 1 i32)
    t32 = load t31
    t33 = attr t31, 0 i32
    t34 = load t33
    t35 = sub t34, 1 i32
    t33 = t35
    t36 = ref nodes
    t37 = call operator[](t36, 1 i32)
    t38 = load t37
    t39 = attr t37, 0 i32
    t40 = load t39
    t41 = ref nodes
    call operator.clean(t41)
    return t40
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 151 — crazy: method and field chain on Array items

```ucg
struct Item(worth i32, next i32)
struct Array<Item>(data Item[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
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
    declare items Array<Item>
    t0 = ref items
    declare attr Item
    t1 = attr attr, 0 i32
    t1 = 5 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Item>.push(t0, t3)
    t4 = ref items
    declare attr Item
    t5 = attr attr, 0 i32
    t5 = 7 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    call Array<Item>.push(t4, t7)
    t8 = ref items
    declare attr Item
    t9 = attr attr, 0 i32
    t9 = 9 i32
    t10 = attr attr, 1 i32
    t10 = -1 i32
    t11 = load attr
    call Array<Item>.push(t8, t11)
    t12 = ref items
    t13 = call operator[](t12, 0 i32)
    t14 = load t13
    t15 = ref t13
    call Item.show(t15)
    t16 = ref items
    t17 = ref items
    t18 = call operator[](t17, 0 i32)
    t19 = load t18
    t20 = attr t18, 1 i32
    t21 = load t20
    t22 = call operator[](t16, t21)
    t23 = load t22
    t24 = ref t22
    call Item.show(t24)
    t25 = ref items
    t26 = ref items
    t27 = call operator[](t26, 1 i32)
    t28 = load t27
    t29 = attr t27, 1 i32
    t30 = load t29
    t31 = call operator[](t25, t30)
    t32 = load t31
    t33 = ref t31
    call Item.show(t33)
    t34 = array "chained field "
    t35 = ref items
    t36 = call operator[](t35, 2 i32)
    t37 = load t36
    t38 = attr t36, 0 i32
    t39 = load t38
    t40 = array "\n"
    t41 = format "%s%d%s", t34, t39, t40
    call io.out(t41)
    free t41
    t42 = ref items
    call operator.clean(t42)
    return 0 i32
end
fn Array<Item>.push(self &Array<Item>, value Item) void:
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
        call Array<Item>.reserve(t8, t13)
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
fn Array<Item>.reserve(self &Array<Item>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Item[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Item
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Item[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Item
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Item>.clear(self &Array<Item>) void:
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
fn operator[](list &Array<Item>, index i32) &Item:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Item>) void:
    t0 = load list
    t1 = ref t0
    call Array<Item>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 152 — crazy: bind, read and write through an i32 next link

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare nodes Array<Node>
    t0 = ref nodes
    declare attr Node
    t1 = attr attr, 0 i32
    t1 = 1 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Node>.push(t0, t3)
    t4 = ref nodes
    declare attr Node
    t5 = attr attr, 0 i32
    t5 = 2 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    call Array<Node>.push(t4, t7)
    t8 = ref nodes
    declare attr Node
    t9 = attr attr, 0 i32
    t9 = 3 i32
    t10 = attr attr, 1 i32
    t10 = -1 i32
    t11 = load attr
    call Array<Node>.push(t8, t11)
    t12 = ref nodes
    t13 = ref nodes
    t14 = call operator[](t13, 0 i32)
    t15 = load t14
    t16 = attr t14, 1 i32
    t17 = load t16
    t18 = call operator[](t12, t17)
    t19 = load t18
    t20 = attr t18, 0 i32
    t20 = 20 i32
    t21 = array ""
    t22 = ref nodes
    t23 = call operator[](t22, 1 i32)
    t24 = load t23
    t25 = attr t23, 0 i32
    t26 = load t25
    t27 = array " "
    t28 = ref nodes
    t29 = call operator[](t28, 2 i32)
    t30 = load t29
    t31 = attr t29, 0 i32
    t32 = load t31
    t33 = array " "
    t34 = ref nodes
    t35 = call operator[](t34, 1 i32)
    t36 = load t35
    t37 = attr t35, 0 i32
    t38 = load t37
    t39 = array "\n"
    t40 = format "%s%d%s%d%s%d%s", t21, t26, t27, t32, t33, t38, t39
    call io.out(t40)
    free t40
    t41 = ref nodes
    call operator.clean(t41)
    return 0 i32
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 153 — crazy: linked list walk returns sum plus last*10

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn main() i32:
    declare nodes Array<Node>
    t0 = ref nodes
    declare attr Node
    t1 = attr attr, 0 i32
    t1 = 1 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Node>.push(t0, t3)
    t4 = ref nodes
    declare attr Node
    t5 = attr attr, 0 i32
    t5 = 2 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    call Array<Node>.push(t4, t7)
    t8 = ref nodes
    declare attr Node
    t9 = attr attr, 0 i32
    t9 = 3 i32
    t10 = attr attr, 1 i32
    t10 = -1 i32
    t11 = load attr
    call Array<Node>.push(t8, t11)
    declare cur i32
    cur = 0 i32
    declare sum i32
    sum = 0 i32
    while:
        t12 = load cur
        t13 = ge t12, 0 i32
    then t13:
        t14 = ref nodes
        t15 = load cur
        t16 = call operator[](t14, t15)
        t17 = load t16
        t18 = attr t16, 0 i32
        t19 = load t18
        t20 = load sum
        t21 = add t20, t19
        sum = t21
        t22 = ref nodes
        t23 = load cur
        t24 = call operator[](t22, t23)
        t25 = load t24
        t26 = attr t24, 1 i32
        t27 = load t26
        cur = t27
    end
    t28 = load sum
    t29 = ref nodes
    t30 = call operator[](t29, 2 i32)
    t31 = load t30
    t32 = attr t30, 0 i32
    t33 = load t32
    t34 = mul t33, 10 i32
    t35 = add t28, t34
    t36 = ref nodes
    call operator.clean(t36)
    return t35
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 154 — crazy: push-front list with Array and i32 head

```ucg
struct Node(content i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
struct Lst(nodes Array<Node>, head i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn push(lst &Lst, content i32) void:
    declare node Node
    declare attr Node
    t0 = load content
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = load lst
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = load attr
    node = t6
    t7 = load lst
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = load node
    call Array<Node>.push(t9, t10)
    t11 = load lst
    t12 = attr t11, 1 i32
    t13 = load lst
    t14 = attr t13, 0 i32
    t15 = ref t14
    t16 = call Array<Node>.size(t15)
    t17 = sub t16, 1 i32
    t12 = t17
    return
end
fn main() i32:
    declare lst Lst
    t0 = attr lst, 1 i32
    t0 = -1 i32
    t1 = ref lst
    call push(t1, 1 i32)
    t2 = ref lst
    call push(t2, 2 i32)
    declare cur i32
    t3 = attr lst, 1 i32
    t4 = load t3
    cur = t4
    declare first u1
    first = 1 u1
    while:
        t5 = load cur
        t6 = ge t5, 0 i32
    then t6:
        if:
            t7 = load first
            t8 = not t7
        then t8:
            t9 = array " "
            call io.out(t9)
        end
        first = 0 u1
        t10 = array ""
        t11 = attr lst, 0 i32
        t12 = ref t11
        t13 = load cur
        t14 = call operator[](t12, t13)
        t15 = load t14
        t16 = attr t14, 0 i32
        t17 = load t16
        t18 = array ""
        t19 = format "%s%d%s", t10, t17, t18
        call io.out(t19)
        free t19
        t20 = attr lst, 0 i32
        t21 = ref t20
        t22 = load cur
        t23 = call operator[](t21, t22)
        t24 = load t23
        t25 = attr t23, 1 i32
        t26 = load t25
        cur = t26
    end
    t27 = array "\n"
    call io.out(t27)
    t28 = attr lst, 0 i32
    t29 = ref t28
    call operator.clean(t29)
    return 0 i32
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn Array<Node>.size(self &Array<Node>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 155 — crazy: tree walk with a ref out-parameter

```ucg
struct Tree(value i32, left i32, right i32)
struct Array<Tree>(data Tree[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn walk(nodes &Array<Tree>, at i32, count &i32) i32:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return 0 i32
    end
    t2 = load count
    t3 = load t2
    t4 = add t3, 1 i32
    t2 = t4
    declare t &Tree
    t5 = load nodes
    t6 = ref t5
    t7 = load at
    t8 = call operator[](t6, t7)
    t9 = load t8
    t10 = ref t8
    t = t10
    t11 = load t
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load nodes
    t15 = ref t14
    t16 = load t
    t17 = attr t16, 1 i32
    t18 = load t17
    t19 = load count
    t20 = ref t19
    t21 = call walk(t15, t18, t20)
    t22 = add t13, t21
    t23 = load nodes
    t24 = ref t23
    t25 = load t
    t26 = attr t25, 2 i32
    t27 = load t26
    t28 = load count
    t29 = ref t28
    t30 = call walk(t24, t27, t29)
    t31 = add t22, t30
    return t31
end
fn main() i32:
    declare nodes Array<Tree>
    t0 = ref nodes
    declare attr Tree
    t1 = attr attr, 0 i32
    t1 = 5 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = attr attr, 2 i32
    t3 = -1 i32
    t4 = load attr
    call Array<Tree>.push(t0, t4)
    t5 = ref nodes
    declare attr Tree
    t6 = attr attr, 0 i32
    t6 = 6 i32
    t7 = attr attr, 1 i32
    t7 = -1 i32
    t8 = attr attr, 2 i32
    t8 = 2 i32
    t9 = load attr
    call Array<Tree>.push(t5, t9)
    t10 = ref nodes
    declare attr Tree
    t11 = attr attr, 0 i32
    t11 = 7 i32
    t12 = attr attr, 1 i32
    t12 = -1 i32
    t13 = attr attr, 2 i32
    t13 = -1 i32
    t14 = load attr
    call Array<Tree>.push(t10, t14)
    declare n i32
    n = 0 i32
    declare s i32
    t15 = ref nodes
    t16 = ref n
    t17 = call walk(t15, 0 i32, t16)
    s = t17
    t18 = load s
    t19 = mul t18, 10 i32
    t20 = load n
    t21 = add t19, t20
    t22 = ref nodes
    call operator.clean(t22)
    return t21
end
fn Array<Tree>.push(self &Array<Tree>, value Tree) void:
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
        call Array<Tree>.reserve(t8, t13)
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
fn Array<Tree>.reserve(self &Array<Tree>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Tree[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Tree
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Tree[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Tree
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Tree>.clear(self &Array<Tree>) void:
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
fn operator[](list &Array<Tree>, index i32) &Tree:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Tree>) void:
    t0 = load list
    t1 = ref t0
    call Array<Tree>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 156 — crazy: print a linked list backwards with recursion

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn print_rev(nodes &Array<Node>, at i32) void:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return
    end
    t2 = load nodes
    t3 = ref t2
    t4 = load nodes
    t5 = ref t4
    t6 = load at
    t7 = call operator[](t5, t6)
    t8 = load t7
    t9 = attr t7, 1 i32
    t10 = load t9
    call print_rev(t3, t10)
    t11 = array ""
    t12 = load nodes
    t13 = ref t12
    t14 = load at
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 0 i32
    t18 = load t17
    t19 = array ""
    t20 = format "%s%d%s", t11, t18, t19
    call io.out(t20)
    free t20
    return
end
fn main() i32:
    declare nodes Array<Node>
    t0 = ref nodes
    declare attr Node
    t1 = attr attr, 0 i32
    t1 = 1 i32
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = load attr
    call Array<Node>.push(t0, t3)
    t4 = ref nodes
    declare attr Node
    t5 = attr attr, 0 i32
    t5 = 2 i32
    t6 = attr attr, 1 i32
    t6 = 2 i32
    t7 = load attr
    call Array<Node>.push(t4, t7)
    t8 = ref nodes
    declare attr Node
    t9 = attr attr, 0 i32
    t9 = 3 i32
    t10 = attr attr, 1 i32
    t10 = -1 i32
    t11 = load attr
    call Array<Node>.push(t8, t11)
    t12 = ref nodes
    call print_rev(t12, 0 i32)
    t13 = array "\n"
    call io.out(t13)
    t14 = ref nodes
    t15 = call operator[](t14, 0 i32)
    t16 = load t15
    t17 = attr t15, 0 i32
    t18 = load t17
    t19 = ref nodes
    t20 = call operator[](t19, 1 i32)
    t21 = load t20
    t22 = attr t20, 0 i32
    t23 = load t22
    t24 = add t18, t23
    t25 = ref nodes
    t26 = call operator[](t25, 2 i32)
    t27 = load t26
    t28 = attr t26, 0 i32
    t29 = load t28
    t30 = add t24, t29
    t31 = ref nodes
    call operator.clean(t31)
    return t30
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 157 — crazy: binary search tree with i32 child links

```ucg
struct Tree(value i32, left i32, right i32)
struct Array<Tree>(data Tree[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn insert(nodes &Array<Tree>, root i32, t i32) void:
    if:
        t0 = load nodes
        t1 = ref t0
        t2 = load t
        t3 = call operator[](t1, t2)
        t4 = load t3
        t5 = attr t3, 0 i32
        t6 = load t5
        t7 = load nodes
        t8 = ref t7
        t9 = load root
        t10 = call operator[](t8, t9)
        t11 = load t10
        t12 = attr t10, 0 i32
        t13 = load t12
        t14 = lt t6, t13
    then t14:
        if:
            t15 = load nodes
            t16 = ref t15
            t17 = load root
            t18 = call operator[](t16, t17)
            t19 = load t18
            t20 = attr t18, 1 i32
            t21 = load t20
            t22 = lt t21, 0 i32
        then t22:
            t23 = load nodes
            t24 = ref t23
            t25 = load root
            t26 = call operator[](t24, t25)
            t27 = load t26
            t28 = attr t26, 1 i32
            t29 = load t
            t28 = t29
        else:
            t30 = load nodes
            t31 = ref t30
            t32 = load nodes
            t33 = ref t32
            t34 = load root
            t35 = call operator[](t33, t34)
            t36 = load t35
            t37 = attr t35, 1 i32
            t38 = load t37
            t39 = load t
            call insert(t31, t38, t39)
        end
    else:
        if:
            t40 = load nodes
            t41 = ref t40
            t42 = load root
            t43 = call operator[](t41, t42)
            t44 = load t43
            t45 = attr t43, 2 i32
            t46 = load t45
            t47 = lt t46, 0 i32
        then t47:
            t48 = load nodes
            t49 = ref t48
            t50 = load root
            t51 = call operator[](t49, t50)
            t52 = load t51
            t53 = attr t51, 2 i32
            t54 = load t
            t53 = t54
        else:
            t55 = load nodes
            t56 = ref t55
            t57 = load nodes
            t58 = ref t57
            t59 = load root
            t60 = call operator[](t58, t59)
            t61 = load t60
            t62 = attr t60, 2 i32
            t63 = load t62
            t64 = load t
            call insert(t56, t63, t64)
        end
    end
    return
end
fn sum(nodes &Array<Tree>, at i32) i32:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return 0 i32
    end
    t2 = load nodes
    t3 = ref t2
    t4 = load at
    t5 = call operator[](t3, t4)
    t6 = load t5
    t7 = attr t5, 0 i32
    t8 = load t7
    t9 = load nodes
    t10 = ref t9
    t11 = load nodes
    t12 = ref t11
    t13 = load at
    t14 = call operator[](t12, t13)
    t15 = load t14
    t16 = attr t14, 1 i32
    t17 = load t16
    t18 = call sum(t10, t17)
    t19 = add t8, t18
    t20 = load nodes
    t21 = ref t20
    t22 = load nodes
    t23 = ref t22
    t24 = load at
    t25 = call operator[](t23, t24)
    t26 = load t25
    t27 = attr t25, 2 i32
    t28 = load t27
    t29 = call sum(t21, t28)
    t30 = add t19, t29
    return t30
end
fn depth(nodes &Array<Tree>, at i32) i32:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return 0 i32
    end
    declare l i32
    t2 = load nodes
    t3 = ref t2
    t4 = load nodes
    t5 = ref t4
    t6 = load at
    t7 = call operator[](t5, t6)
    t8 = load t7
    t9 = attr t7, 1 i32
    t10 = load t9
    t11 = call depth(t3, t10)
    l = t11
    declare r i32
    t12 = load nodes
    t13 = ref t12
    t14 = load nodes
    t15 = ref t14
    t16 = load at
    t17 = call operator[](t15, t16)
    t18 = load t17
    t19 = attr t17, 2 i32
    t20 = load t19
    t21 = call depth(t13, t20)
    r = t21
    if:
        t22 = load l
        t23 = load r
        t24 = gt t22, t23
    then t24:
        t25 = load l
        t26 = add t25, 1 i32
        return t26
    end
    t27 = load r
    t28 = add t27, 1 i32
    return t28
end
fn main() i32:
    declare nodes Array<Tree>
    t0 = ref nodes
    declare attr Tree
    t1 = attr attr, 0 i32
    t1 = 50 i32
    t2 = attr attr, 1 i32
    t2 = -1 i32
    t3 = attr attr, 2 i32
    t3 = -1 i32
    t4 = load attr
    call Array<Tree>.push(t0, t4)
    t5 = ref nodes
    declare attr Tree
    t6 = attr attr, 0 i32
    t6 = 30 i32
    t7 = attr attr, 1 i32
    t7 = -1 i32
    t8 = attr attr, 2 i32
    t8 = -1 i32
    t9 = load attr
    call Array<Tree>.push(t5, t9)
    t10 = ref nodes
    declare attr Tree
    t11 = attr attr, 0 i32
    t11 = 70 i32
    t12 = attr attr, 1 i32
    t12 = -1 i32
    t13 = attr attr, 2 i32
    t13 = -1 i32
    t14 = load attr
    call Array<Tree>.push(t10, t14)
    t15 = ref nodes
    declare attr Tree
    t16 = attr attr, 0 i32
    t16 = 20 i32
    t17 = attr attr, 1 i32
    t17 = -1 i32
    t18 = attr attr, 2 i32
    t18 = -1 i32
    t19 = load attr
    call Array<Tree>.push(t15, t19)
    t20 = ref nodes
    declare attr Tree
    t21 = attr attr, 0 i32
    t21 = 40 i32
    t22 = attr attr, 1 i32
    t22 = -1 i32
    t23 = attr attr, 2 i32
    t23 = -1 i32
    t24 = load attr
    call Array<Tree>.push(t20, t24)
    t25 = ref nodes
    call insert(t25, 0 i32, 1 i32)
    t26 = ref nodes
    call insert(t26, 0 i32, 2 i32)
    t27 = ref nodes
    call insert(t27, 0 i32, 3 i32)
    t28 = ref nodes
    call insert(t28, 0 i32, 4 i32)
    t29 = ref nodes
    t30 = call sum(t29, 0 i32)
    t31 = ref nodes
    t32 = call depth(t31, 0 i32)
    t33 = add t30, t32
    t34 = ref nodes
    call operator.clean(t34)
    return t33
end
fn Array<Tree>.push(self &Array<Tree>, value Tree) void:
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
        call Array<Tree>.reserve(t8, t13)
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
fn Array<Tree>.reserve(self &Array<Tree>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Tree[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Tree
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Tree[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Tree
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Tree>.clear(self &Array<Tree>) void:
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
fn operator[](list &Array<Tree>, index i32) &Tree:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Tree>) void:
    t0 = load list
    t1 = ref t0
    call Array<Tree>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 158 — crazy: a linked list built in an Array loop

```ucg
struct Node(value i32, next i32)
struct Array<Node>(data Node[], size i32, capacity i32)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn length(nodes &Array<Node>, at i32) i32:
    if:
        t0 = load at
        t1 = lt t0, 0 i32
    then t1:
        return 0 i32
    end
    t2 = load nodes
    t3 = ref t2
    t4 = load nodes
    t5 = ref t4
    t6 = load at
    t7 = call operator[](t5, t6)
    t8 = load t7
    t9 = attr t7, 1 i32
    t10 = load t9
    t11 = call length(t3, t10)
    t12 = add 1 i32, t11
    return t12
end
fn main() i32:
    declare nodes Array<Node>
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        declare nxt i32
        nxt = -1 i32
        if:
            t2 = load i
            t3 = lt t2, 2 i32
        then t3:
            t4 = load i
            t5 = add t4, 1 i32
            nxt = t5
        end
        t6 = ref nodes
        declare attr Node
        t7 = load i
        t8 = add t7, 1 i32
        t9 = mul t8, 10 i32
        t10 = attr attr, 0 i32
        t10 = t9
        t11 = load nxt
        t12 = attr attr, 1 i32
        t12 = t11
        t13 = load attr
        call Array<Node>.push(t6, t13)
        t14 = load i
        t15 = add t14, 1 i32
        i = t15
    end
    declare third i32
    t16 = ref nodes
    t17 = ref nodes
    t18 = ref nodes
    t19 = call operator[](t18, 0 i32)
    t20 = load t19
    t21 = attr t19, 1 i32
    t22 = load t21
    t23 = call operator[](t17, t22)
    t24 = load t23
    t25 = attr t23, 1 i32
    t26 = load t25
    t27 = call operator[](t16, t26)
    t28 = load t27
    t29 = attr t27, 0 i32
    t30 = load t29
    third = t30
    t31 = ref nodes
    t32 = call length(t31, 0 i32)
    t33 = load third
    t34 = add t32, t33
    t35 = ref nodes
    call operator.clean(t35)
    return t34
end
fn Array<Node>.push(self &Array<Node>, value Node) void:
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
        call Array<Node>.reserve(t8, t13)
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
fn Array<Node>.reserve(self &Array<Node>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown Node[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof Node
    t8 = call calloc(t6, t7)
    t9 = cast t8 to Node[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof Node
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
    return
end
fn Array<Node>.clear(self &Array<Node>) void:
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
fn operator[](list &Array<Node>, index i32) &Node:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Node>) void:
    t0 = load list
    t1 = ref t0
    call Array<Node>.clear(t1)
    t2 = load list
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 159 — string: empty, assign, size and at

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.at(self &String, index i32) i8:
    declare value i8
    if:
        t0 = load index
        t1 = ge t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
        t7 = and t1, t6
    then t7:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load index
        t12 = access t10, t11
        t13 = load t12
        value = t13
    end
    t14 = load value
    return t14
end
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn String.is_empty(self &String) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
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
fn main() i32:
    declare s1 String
    t0 = array ""
    t1 = ref s1
    t2 = call String.size(t1)
    t3 = array " "
    t4 = ref s1
    t5 = call String.is_empty(t4)
    t6 = array "\n"
    t7 = format "%s%d%s%s%s", t0, t2, t3, t5, t6
    call io.out(t7)
    free t7
    declare s2 String
    t8 = array "hello"
    declare copy String
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    s2 = t10
    t11 = array ""
    t12 = ref s2
    t13 = call operator$(t12)
    t14 = array " "
    t15 = ref s2
    t16 = call String.size(t15)
    t17 = array " "
    t18 = ref s2
    t19 = call String.is_empty(t18)
    t20 = array "\n"
    t21 = format "%s%s%s%d%s%s%s", t11, t13, t14, t16, t17, t19, t20
    call io.out(t21)
    free t21
    t22 = array ""
    t23 = ref s2
    t24 = call String.at(t23, 0 i32)
    t25 = cast t24 to i32
    t26 = array " "
    t27 = ref s2
    t28 = call String.at(t27, 4 i32)
    t29 = cast t28 to i32
    t30 = array " "
    t31 = ref s2
    t32 = call String.at(t31, -1 i32)
    t33 = cast t32 to i32
    t34 = array " "
    t35 = ref s2
    t36 = call String.at(t35, 99 i32)
    t37 = cast t36 to i32
    t38 = array "\n"
    t39 = format "%s%c%s%c%s%d%s%d%s", t22, t25, t26, t29, t30, t33, t34, t37, t38
    call io.out(t39)
    free t39
    t40 = ref s2
    t41 = cast t40 to &Array<char>
    call operator.clean(t41)
    t42 = ref s1
    t43 = cast t42 to &Array<char>
    call operator.clean(t43)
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
```

## 160 — string: reverse mutates in place

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.reverse(self &String) void:
    declare i i32
    i = 0 i32
    declare j i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = sub t2, 1 i32
    j = t3
    while:
        t4 = load i
        t5 = load j
        t6 = lt t4, t5
    then t6:
        declare tmp i8
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        tmp = t12
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        t16 = load i
        t17 = access t15, t16
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load j
        t22 = access t20, t21
        t23 = load t22
        t17 = t23
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = load j
        t28 = access t26, t27
        t29 = load tmp
        t28 = t29
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
        t32 = load j
        t33 = sub t32, 1 i32
        j = t33
    end
    return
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
fn main() i32:
    declare s String
    t0 = array "hello"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    s = t2
    t3 = ref s
    call String.reverse(t3)
    t4 = array ""
    t5 = ref s
    t6 = call operator$(t5)
    t7 = array "\n"
    t8 = format "%s%s%s", t4, t6, t7
    call io.out(t8)
    free t8
    t9 = ref s
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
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
```

## 161 — string: assign, push, pop, join and clear

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn String.is_empty(self &String) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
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
fn String.pop(self &String) i8:
    declare letter i8
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load letter
        return t4
    end
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = sub t7, 1 i32
    t6 = t8
    t9 = load self
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = access t11, t14
    t16 = load t15
    letter = t16
    t17 = load self
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = load self
    t21 = attr t20, 1 i32
    t22 = load t21
    t23 = access t19, t22
    t24 = cast 0 i32 to i8
    t23 = t24
    t25 = load letter
    return t25
end
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn main() i32:
    declare s String
    t0 = array ""
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    s = t2
    t3 = array "abc"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = ref s
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    s = t5
    t8 = array ""
    t9 = ref s
    t10 = call operator$(t9)
    t11 = array " "
    t12 = ref s
    t13 = call String.size(t12)
    t14 = array "\n"
    t15 = format "%s%s%s%d%s", t8, t10, t11, t13, t14
    call io.out(t15)
    free t15
    t16 = array "hello world this is a longer string"
    declare copy String
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    t19 = ref s
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    s = t18
    t21 = array ""
    t22 = ref s
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s", t21, t23, t24
    call io.out(t25)
    free t25
    t26 = array ""
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = ref s
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    s = t28
    t31 = array ""
    t32 = ref s
    t33 = call String.size(t32)
    t34 = array " "
    t35 = ref s
    t36 = call String.is_empty(t35)
    t37 = array "\n"
    t38 = format "%s%d%s%s%s", t31, t33, t34, t36, t37
    call io.out(t38)
    free t38
    declare s2 String
    t39 = array ""
    declare copy String
    t40 = ref copy
    call operator=(t40, t39)
    t41 = load copy
    s2 = t41
    t42 = ref s2
    call String.push(t42, 88 i8)
    t43 = ref s2
    call String.push(t43, 89 i8)
    t44 = ref s2
    call String.push(t44, 90 i8)
    t45 = array ""
    t46 = ref s2
    t47 = call operator$(t46)
    t48 = array " "
    t49 = ref s2
    t50 = call String.size(t49)
    t51 = array "\n"
    t52 = format "%s%s%s%d%s", t45, t47, t48, t50, t51
    call io.out(t52)
    free t52
    declare c i8
    t53 = ref s2
    t54 = call String.pop(t53)
    c = t54
    t55 = array ""
    t56 = load c
    t57 = cast t56 to i32
    t58 = array " "
    t59 = ref s2
    t60 = call operator$(t59)
    t61 = array " "
    t62 = ref s2
    t63 = call String.size(t62)
    t64 = array "\n"
    t65 = format "%s%c%s%s%s%d%s", t55, t57, t58, t60, t61, t63, t64
    call io.out(t65)
    free t65
    t66 = ref s2
    t67 = call String.pop(t66)
    t68 = ref s2
    t69 = call String.pop(t68)
    declare c2 i8
    t70 = ref s2
    t71 = call String.pop(t70)
    c2 = t71
    t72 = array ""
    t73 = load c2
    t74 = cast t73 to i32
    t75 = array " "
    t76 = ref s2
    t77 = call String.size(t76)
    t78 = array "\n"
    t79 = format "%s%d%s%d%s", t72, t74, t75, t77, t78
    call io.out(t79)
    free t79
    declare s3 String
    t80 = array "hello"
    declare copy String
    t81 = ref copy
    call operator=(t81, t80)
    t82 = load copy
    s3 = t82
    t83 = ref s3
    t84 = array " world"
    call String.join(t83, t84)
    t85 = array ""
    t86 = ref s3
    t87 = call operator$(t86)
    t88 = array "\n"
    t89 = format "%s%s%s", t85, t87, t88
    call io.out(t89)
    free t89
    t90 = ref s3
    call String.clear(t90)
    t91 = array ""
    t92 = ref s3
    t93 = call String.size(t92)
    t94 = array " "
    t95 = ref s3
    t96 = call String.is_empty(t95)
    t97 = array "\n"
    t98 = format "%s%d%s%s%s", t91, t93, t94, t96, t97
    call io.out(t98)
    free t98
    t99 = ref s3
    t100 = cast t99 to &Array<char>
    call operator.clean(t100)
    t101 = ref s2
    t102 = cast t101 to &Array<char>
    call operator.clean(t102)
    t103 = ref s
    t104 = cast t103 to &Array<char>
    call operator.clean(t104)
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
```

## 162 — string: find, contains, starts_with and ends_with

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    declare i i32
    i = 0 i32
    while:
        t10 = load i
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = load needle
        t15 = sub t13, t14
        t16 = le t10, t15
    then t16:
        declare j i32
        j = 0 i32
        while:
            t17 = load j
            t18 = load needle
            t19 = lt t17, t18
            t20 = load self
            t21 = attr t20, 0 i32
            t22 = load t21
            t23 = load i
            t24 = load j
            t25 = add t23, t24
            t26 = access t22, t25
            t27 = load t26
            t28 = load text
            t29 = load j
            t30 = access t28, t29
            t31 = load t30
            t32 = cast t31 to i8
            t33 = eq t27, t32
            t34 = and t19, t33
        then t34:
            t35 = load j
            t36 = add t35, 1 i32
            j = t36
        end
        if:
            t37 = load j
            t38 = load needle
            t39 = eq t37, t38
        then t39:
            t40 = load i
            return t40
        end
        t41 = load i
        t42 = add t41, 1 i32
        i = t42
    end
    return -1 i32
end
fn String.contains(self &String, text i8[]) u1:
    t0 = load self
    t1 = ref t0
    t2 = load text
    t3 = call String.find(t1, t2)
    t4 = ge t3, 0 i32
    return t4
end
fn String.starts_with(self &String, text i8[]) u1:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load needle
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load self
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load text
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn String.ends_with(self &String, text i8[]) u1:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        return 0 u1
    end
    declare start i32
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load t9
    t11 = load needle
    t12 = sub t10, t11
    start = t12
    declare i i32
    i = 0 i32
    while:
        t13 = load i
        t14 = load needle
        t15 = lt t13, t14
    then t15:
        if:
            t16 = load self
            t17 = attr t16, 0 i32
            t18 = load t17
            t19 = load start
            t20 = load i
            t21 = add t19, t20
            t22 = access t18, t21
            t23 = load t22
            t24 = load text
            t25 = load i
            t26 = access t24, t25
            t27 = load t26
            t28 = cast t27 to i8
            t29 = nq t23, t28
        then t29:
            return 0 u1
        end
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
    end
    return 1 u1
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare s String
    t0 = array "hello world"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    s = t2
    t3 = array ""
    t4 = ref s
    t5 = array "world"
    t6 = call String.find(t4, t5)
    t7 = array "\n"
    t8 = format "%s%d%s", t3, t6, t7
    call io.out(t8)
    free t8
    t9 = array ""
    t10 = ref s
    t11 = array "hello"
    t12 = call String.find(t10, t11)
    t13 = array "\n"
    t14 = format "%s%d%s", t9, t12, t13
    call io.out(t14)
    free t14
    t15 = array ""
    t16 = ref s
    t17 = array "xyz"
    t18 = call String.find(t16, t17)
    t19 = array "\n"
    t20 = format "%s%d%s", t15, t18, t19
    call io.out(t20)
    free t20
    t21 = array ""
    t22 = ref s
    t23 = array ""
    t24 = call String.find(t22, t23)
    t25 = array "\n"
    t26 = format "%s%d%s", t21, t24, t25
    call io.out(t26)
    free t26
    t27 = array ""
    t28 = ref s
    t29 = array "d"
    t30 = call String.find(t28, t29)
    t31 = array "\n"
    t32 = format "%s%d%s", t27, t30, t31
    call io.out(t32)
    free t32
    t33 = array ""
    t34 = ref s
    t35 = array "world"
    t36 = call String.contains(t34, t35)
    t37 = array "\n"
    t38 = format "%s%s%s", t33, t36, t37
    call io.out(t38)
    free t38
    t39 = array ""
    t40 = ref s
    t41 = array "xyz"
    t42 = call String.contains(t40, t41)
    t43 = array "\n"
    t44 = format "%s%s%s", t39, t42, t43
    call io.out(t44)
    free t44
    t45 = array ""
    t46 = ref s
    t47 = array "hello"
    t48 = call String.starts_with(t46, t47)
    t49 = array "\n"
    t50 = format "%s%s%s", t45, t48, t49
    call io.out(t50)
    free t50
    t51 = array ""
    t52 = ref s
    t53 = array "world"
    t54 = call String.starts_with(t52, t53)
    t55 = array "\n"
    t56 = format "%s%s%s", t51, t54, t55
    call io.out(t56)
    free t56
    t57 = array ""
    t58 = ref s
    t59 = array ""
    t60 = call String.starts_with(t58, t59)
    t61 = array "\n"
    t62 = format "%s%s%s", t57, t60, t61
    call io.out(t62)
    free t62
    t63 = array ""
    t64 = ref s
    t65 = array "world"
    t66 = call String.ends_with(t64, t65)
    t67 = array "\n"
    t68 = format "%s%s%s", t63, t66, t67
    call io.out(t68)
    free t68
    t69 = array ""
    t70 = ref s
    t71 = array "hello"
    t72 = call String.ends_with(t70, t71)
    t73 = array "\n"
    t74 = format "%s%s%s", t69, t72, t73
    call io.out(t74)
    free t74
    t75 = array ""
    t76 = ref s
    t77 = array "d"
    t78 = call String.ends_with(t76, t77)
    t79 = array "\n"
    t80 = format "%s%s%s", t75, t78, t79
    call io.out(t80)
    free t80
    declare empty String
    t81 = array ""
    declare copy String
    t82 = ref copy
    call operator=(t82, t81)
    t83 = load copy
    empty = t83
    t84 = array ""
    t85 = ref empty
    t86 = array "x"
    t87 = call String.find(t85, t86)
    t88 = array "\n"
    t89 = format "%s%d%s", t84, t87, t88
    call io.out(t89)
    free t89
    t90 = array ""
    t91 = ref empty
    t92 = array "x"
    t93 = call String.contains(t91, t92)
    t94 = array "\n"
    t95 = format "%s%s%s", t90, t93, t94
    call io.out(t95)
    free t95
    t96 = array ""
    t97 = ref empty
    t98 = array ""
    t99 = call String.starts_with(t97, t98)
    t100 = array "\n"
    t101 = format "%s%s%s", t96, t99, t100
    call io.out(t101)
    free t101
    t102 = array ""
    t103 = ref empty
    t104 = array ""
    t105 = call String.ends_with(t103, t104)
    t106 = array "\n"
    t107 = format "%s%s%s", t102, t105, t106
    call io.out(t107)
    free t107
    t108 = ref empty
    t109 = cast t108 to &Array<char>
    call operator.clean(t109)
    t110 = ref s
    t111 = cast t110 to &Array<char>
    call operator.clean(t111)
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
```

## 163 — string: transforms: upper, lower, substr, trim, replace, repeat, reverse

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.reverse(self &String) void:
    declare i i32
    i = 0 i32
    declare j i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = sub t2, 1 i32
    j = t3
    while:
        t4 = load i
        t5 = load j
        t6 = lt t4, t5
    then t6:
        declare tmp i8
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        tmp = t12
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        t16 = load i
        t17 = access t15, t16
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load j
        t22 = access t20, t21
        t23 = load t22
        t17 = t23
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = load j
        t28 = access t26, t27
        t29 = load tmp
        t28 = t29
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
        t32 = load j
        t33 = sub t32, 1 i32
        j = t33
    end
    return
end
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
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
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
    return
end
fn String.upper(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = attr result, 1 i32
        t6 = load t5
        t7 = lt t4, t6
    then t7:
        declare c i8
        t8 = attr result, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        c = t12
        if:
            t13 = load c
            t14 = ge t13, 97 i8
            t15 = load c
            t16 = le t15, 122 i8
            t17 = and t14, t16
        then t17:
            t18 = attr result, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load c
            t23 = cast t22 to i32
            t24 = sub t23, 32 i32
            t25 = cast t24 to i8
            t21 = t25
        end
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    t28 = load result
    return t28
end
fn String.lower(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = attr result, 1 i32
        t6 = load t5
        t7 = lt t4, t6
    then t7:
        declare c i8
        t8 = attr result, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        c = t12
        if:
            t13 = load c
            t14 = ge t13, 65 i8
            t15 = load c
            t16 = le t15, 90 i8
            t17 = and t14, t16
        then t17:
            t18 = attr result, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load c
            t23 = cast t22 to i32
            t24 = add t23, 32 i32
            t25 = cast t24 to i8
            t21 = t25
        end
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    t28 = load result
    return t28
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    declare i i32
    t23 = load start
    i = t23
    while:
        t24 = load i
        t25 = load end
        t26 = lt t24, t25
    then t26:
        t27 = ref result
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = load t29
        t31 = load i
        t32 = access t30, t31
        t33 = load t32
        call String.push(t27, t33)
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    t36 = load result
    return t36
end
fn String.trim(self &String) String:
    declare result String
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load result
        return t4
    end
    declare start i32
    start = 0 i32
    while:
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = lt t5, t8
    then t9:
        declare c i8
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load start
        t14 = access t12, t13
        t15 = load t14
        c = t15
        declare space u1
        t16 = load c
        t17 = eq t16, 32 i8
        t18 = load c
        t19 = eq t18, 9 i8
        t20 = or t17, t19
        t21 = load c
        t22 = eq t21, 10 i8
        t23 = or t20, t22
        t24 = load c
        t25 = eq t24, 13 i8
        t26 = or t23, t25
        space = t26
        if:
            t27 = load space
            t28 = not t27
        then t28:
            break
        end
        t29 = load start
        t30 = add t29, 1 i32
        start = t30
    end
    declare end i32
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    end = t33
    while:
        t34 = load end
        t35 = load start
        t36 = gt t34, t35
    then t36:
        declare c i8
        t37 = load self
        t38 = attr t37, 0 i32
        t39 = load t38
        t40 = load end
        t41 = sub t40, 1 i32
        t42 = access t39, t41
        t43 = load t42
        c = t43
        declare space u1
        t44 = load c
        t45 = eq t44, 32 i8
        t46 = load c
        t47 = eq t46, 9 i8
        t48 = or t45, t47
        t49 = load c
        t50 = eq t49, 10 i8
        t51 = or t48, t50
        t52 = load c
        t53 = eq t52, 13 i8
        t54 = or t51, t53
        space = t54
        if:
            t55 = load space
            t56 = not t55
        then t56:
            break
        end
        t57 = load end
        t58 = sub t57, 1 i32
        end = t58
    end
    declare i i32
    t59 = load start
    i = t59
    while:
        t60 = load i
        t61 = load end
        t62 = lt t60, t61
    then t62:
        t63 = ref result
        t64 = load self
        t65 = attr t64, 0 i32
        t66 = load t65
        t67 = load i
        t68 = access t66, t67
        t69 = load t68
        call String.push(t63, t69)
        t70 = load i
        t71 = add t70, 1 i32
        i = t71
    end
    t72 = load result
    return t72
end
fn String.replace(self &String, old i8[], new i8[]) String:
    declare result String
    declare needle i32
    t0 = load old
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        t5 = load self
        t6 = ref t5
        declare copy String
        t7 = ref copy
        call operator=(t7, t6)
        t8 = load copy
        t9 = ref result
        t10 = cast t9 to &Array<char>
        call operator.clean(t10)
        result = t8
        t11 = load result
        return t11
    end
    declare i i32
    i = 0 i32
    while:
        t12 = load i
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = lt t12, t15
    then t16:
        declare found u1
        found = 0 u1
        if:
            t17 = load i
            t18 = load needle
            t19 = add t17, t18
            t20 = load self
            t21 = attr t20, 1 i32
            t22 = load t21
            t23 = le t19, t22
        then t23:
            declare j i32
            j = 0 i32
            while:
                t24 = load j
                t25 = load needle
                t26 = lt t24, t25
                t27 = load self
                t28 = attr t27, 0 i32
                t29 = load t28
                t30 = load i
                t31 = load j
                t32 = add t30, t31
                t33 = access t29, t32
                t34 = load t33
                t35 = load old
                t36 = load j
                t37 = access t35, t36
                t38 = load t37
                t39 = cast t38 to i8
                t40 = eq t34, t39
                t41 = and t26, t40
            then t41:
                t42 = load j
                t43 = add t42, 1 i32
                j = t43
            end
            t44 = load j
            t45 = load needle
            t46 = eq t44, t45
            found = t46
        end
        if:
            t47 = load found
        then t47:
            t48 = ref result
            t49 = load new
            call String.join(t48, t49)
            t50 = load needle
            t51 = load i
            t52 = add t51, t50
            i = t52
        else:
            t53 = ref result
            t54 = load self
            t55 = attr t54, 0 i32
            t56 = load t55
            t57 = load i
            t58 = access t56, t57
            t59 = load t58
            call String.push(t53, t59)
            t60 = load i
            t61 = add t60, 1 i32
            i = t61
        end
    end
    t62 = load result
    return t62
end
fn String.repeat(self &String, times i32) String:
    declare result String
    if:
        t0 = load times
        t1 = le t0, 0 i32
        t2 = load self
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = eq t4, 0 i32
        t6 = or t1, t5
    then t6:
        t7 = load result
        return t7
    end
    declare n i32
    n = 0 i32
    while:
        t8 = load n
        t9 = load times
        t10 = lt t8, t9
    then t10:
        declare i i32
        i = 0 i32
        while:
            t11 = load i
            t12 = load self
            t13 = attr t12, 1 i32
            t14 = load t13
            t15 = lt t11, t14
        then t15:
            t16 = ref result
            t17 = load self
            t18 = attr t17, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load t21
            call String.push(t16, t22)
            t23 = load i
            t24 = add t23, 1 i32
            i = t24
        end
        t25 = load n
        t26 = add t25, 1 i32
        n = t26
    end
    t27 = load result
    return t27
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
fn main() i32:
    declare s String
    t0 = array "Hello World"
    t1 = call String.create(t0)
    s = t1
    declare u String
    t2 = ref s
    t3 = call String.upper(t2)
    u = t3
    t4 = array ""
    t5 = ref u
    t6 = call operator$(t5)
    t7 = array "\n"
    t8 = format "%s%s%s", t4, t6, t7
    call io.out(t8)
    free t8
    declare l String
    t9 = ref s
    t10 = call String.lower(t9)
    l = t10
    t11 = array ""
    t12 = ref l
    t13 = call operator$(t12)
    t14 = array "\n"
    t15 = format "%s%s%s", t11, t13, t14
    call io.out(t15)
    free t15
    declare sub String
    t16 = ref s
    t17 = call String.substr(t16, 6 i32, 5 i32)
    sub = t17
    t18 = array ""
    t19 = ref sub
    t20 = call operator$(t19)
    t21 = array "\n"
    t22 = format "%s%s%s", t18, t20, t21
    call io.out(t22)
    free t22
    declare sub2 String
    t23 = ref s
    t24 = call String.substr(t23, 0 i32, 5 i32)
    sub2 = t24
    t25 = array ""
    t26 = ref sub2
    t27 = call operator$(t26)
    t28 = array "\n"
    t29 = format "%s%s%s", t25, t27, t28
    call io.out(t29)
    free t29
    declare sub3 String
    t30 = ref s
    t31 = call String.substr(t30, 0 i32, 100 i32)
    sub3 = t31
    t32 = array ""
    t33 = ref sub3
    t34 = call operator$(t33)
    t35 = array "\n"
    t36 = format "%s%s%s", t32, t34, t35
    call io.out(t36)
    free t36
    declare sub4 String
    t37 = ref s
    t38 = call String.substr(t37, -1 i32, 5 i32)
    sub4 = t38
    t39 = array ""
    t40 = ref sub4
    t41 = call String.size(t40)
    t42 = array "\n"
    t43 = format "%s%d%s", t39, t41, t42
    call io.out(t43)
    free t43
    declare t1 String
    t44 = array "   hello   "
    t45 = call String.create(t44)
    t1 = t45
    declare t2 String
    t46 = ref t1
    t47 = call String.trim(t46)
    t2 = t47
    t48 = array ""
    t49 = ref t2
    t50 = call operator$(t49)
    t51 = array "\n"
    t52 = format "%s%s%s", t48, t50, t51
    call io.out(t52)
    free t52
    declare t3 String
    t53 = array "hello"
    t54 = call String.create(t53)
    t3 = t54
    declare t4 String
    t55 = ref t3
    t56 = call String.trim(t55)
    t4 = t56
    t57 = array ""
    t58 = ref t4
    t59 = call operator$(t58)
    t60 = array "\n"
    t61 = format "%s%s%s", t57, t59, t60
    call io.out(t61)
    free t61
    declare t5 String
    t62 = array "   "
    t63 = call String.create(t62)
    t5 = t63
    declare t6 String
    t64 = ref t5
    t65 = call String.trim(t64)
    t6 = t65
    t66 = array ""
    t67 = ref t6
    t68 = call String.size(t67)
    t69 = array "\n"
    t70 = format "%s%d%s", t66, t68, t69
    call io.out(t70)
    free t70
    declare r1 String
    t71 = array "foo bar foo baz"
    t72 = call String.create(t71)
    r1 = t72
    declare r2 String
    t73 = ref r1
    t74 = array "foo"
    t75 = array "qux"
    t76 = call String.replace(t73, t74, t75)
    r2 = t76
    t77 = array ""
    t78 = ref r2
    t79 = call operator$(t78)
    t80 = array "\n"
    t81 = format "%s%s%s", t77, t79, t80
    call io.out(t81)
    free t81
    declare r3 String
    t82 = ref r1
    t83 = array "xyz"
    t84 = array "qux"
    t85 = call String.replace(t82, t83, t84)
    r3 = t85
    t86 = array ""
    t87 = ref r3
    t88 = call operator$(t87)
    t89 = array "\n"
    t90 = format "%s%s%s", t86, t88, t89
    call io.out(t90)
    free t90
    declare r4 String
    t91 = ref r1
    t92 = array ""
    t93 = array "qux"
    t94 = call String.replace(t91, t92, t93)
    r4 = t94
    t95 = array ""
    t96 = ref r4
    t97 = call operator$(t96)
    t98 = array "\n"
    t99 = format "%s%s%s", t95, t97, t98
    call io.out(t99)
    free t99
    declare rep String
    t100 = array "ab"
    t101 = call String.create(t100)
    rep = t101
    declare rep2 String
    t102 = ref rep
    t103 = call String.repeat(t102, 3 i32)
    rep2 = t103
    t104 = array ""
    t105 = ref rep2
    t106 = call operator$(t105)
    t107 = array "\n"
    t108 = format "%s%s%s", t104, t106, t107
    call io.out(t108)
    free t108
    declare rep3 String
    t109 = ref rep
    t110 = call String.repeat(t109, 0 i32)
    rep3 = t110
    t111 = array ""
    t112 = ref rep3
    t113 = call String.size(t112)
    t114 = array "\n"
    t115 = format "%s%d%s", t111, t113, t114
    call io.out(t115)
    free t115
    declare rev String
    t116 = array "abcde"
    t117 = call String.create(t116)
    rev = t117
    declare rev2 String
    t118 = ref rev
    declare copy String
    t119 = ref copy
    call operator=(t119, t118)
    t120 = load copy
    rev2 = t120
    t121 = ref rev2
    call String.reverse(t121)
    t122 = array ""
    t123 = ref rev2
    t124 = call operator$(t123)
    t125 = array "\n"
    t126 = format "%s%s%s", t122, t124, t125
    call io.out(t126)
    free t126
    declare rev3 String
    t127 = array "a"
    t128 = call String.create(t127)
    rev3 = t128
    declare rev4 String
    t129 = ref rev3
    declare copy String
    t130 = ref copy
    call operator=(t130, t129)
    t131 = load copy
    rev4 = t131
    t132 = ref rev4
    call String.reverse(t132)
    t133 = array ""
    t134 = ref rev4
    t135 = call operator$(t134)
    t136 = array "\n"
    t137 = format "%s%s%s", t133, t135, t136
    call io.out(t137)
    free t137
    t138 = ref rev4
    t139 = cast t138 to &Array<char>
    call operator.clean(t139)
    t140 = ref rev3
    t141 = cast t140 to &Array<char>
    call operator.clean(t141)
    t142 = ref rev2
    t143 = cast t142 to &Array<char>
    call operator.clean(t143)
    t144 = ref rev
    t145 = cast t144 to &Array<char>
    call operator.clean(t145)
    t146 = ref rep3
    t147 = cast t146 to &Array<char>
    call operator.clean(t147)
    t148 = ref rep2
    t149 = cast t148 to &Array<char>
    call operator.clean(t149)
    t150 = ref rep
    t151 = cast t150 to &Array<char>
    call operator.clean(t151)
    t152 = ref r4
    t153 = cast t152 to &Array<char>
    call operator.clean(t153)
    t154 = ref r3
    t155 = cast t154 to &Array<char>
    call operator.clean(t155)
    t156 = ref r2
    t157 = cast t156 to &Array<char>
    call operator.clean(t157)
    t158 = ref r1
    t159 = cast t158 to &Array<char>
    call operator.clean(t159)
    t160 = ref t6
    t161 = cast t160 to &Array<char>
    call operator.clean(t161)
    t162 = ref t5
    t163 = cast t162 to &Array<char>
    call operator.clean(t163)
    t164 = ref t4
    t165 = cast t164 to &Array<char>
    call operator.clean(t165)
    t166 = ref t3
    t167 = cast t166 to &Array<char>
    call operator.clean(t167)
    t168 = ref t2
    t169 = cast t168 to &Array<char>
    call operator.clean(t169)
    t170 = ref t1
    t171 = cast t170 to &Array<char>
    call operator.clean(t171)
    t172 = ref sub4
    t173 = cast t172 to &Array<char>
    call operator.clean(t173)
    t174 = ref sub3
    t175 = cast t174 to &Array<char>
    call operator.clean(t175)
    t176 = ref sub2
    t177 = cast t176 to &Array<char>
    call operator.clean(t177)
    t178 = ref sub
    t179 = cast t178 to &Array<char>
    call operator.clean(t179)
    t180 = ref l
    t181 = cast t180 to &Array<char>
    call operator.clean(t181)
    t182 = ref u
    t183 = cast t182 to &Array<char>
    call operator.clean(t183)
    t184 = ref s
    t185 = cast t184 to &Array<char>
    call operator.clean(t185)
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
```

## 164 — string: operators: + += == != < > against String and against a literal

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
    return
end
fn String.compare(self &String, other &String) i32:
    declare n i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    n = t2
    if:
        t3 = load other
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load n
        t7 = lt t5, t6
    then t7:
        t8 = load other
        t9 = attr t8, 1 i32
        t10 = load t9
        n = t10
    end
    declare i i32
    i = 0 i32
    while:
        t11 = load i
        t12 = load n
        t13 = lt t11, t12
    then t13:
        declare a i32
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = load i
        t18 = access t16, t17
        t19 = load t18
        t20 = cast t19 to i32
        a = t20
        declare b i32
        t21 = load other
        t22 = attr t21, 0 i32
        t23 = load t22
        t24 = load i
        t25 = access t23, t24
        t26 = load t25
        t27 = cast t26 to i32
        b = t27
        if:
            t28 = load a
            t29 = load b
            t30 = lt t28, t29
        then t30:
            return -1 i32
        end
        if:
            t31 = load a
            t32 = load b
            t33 = gt t31, t32
        then t33:
            return 1 i32
        end
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    if:
        t36 = load self
        t37 = attr t36, 1 i32
        t38 = load t37
        t39 = load other
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = lt t38, t41
    then t42:
        return -1 i32
    end
    if:
        t43 = load self
        t44 = attr t43, 1 i32
        t45 = load t44
        t46 = load other
        t47 = attr t46, 1 i32
        t48 = load t47
        t49 = gt t45, t48
    then t49:
        return 1 i32
    end
    return 0 i32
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
fn operator+(left &String, right &String) String:
    declare result String
    t0 = load left
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = load right
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = lt t4, t7
    then t8:
        t9 = ref result
        t10 = load right
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        call String.push(t9, t15)
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load result
    return t18
end
fn operator+(left &String, right i8[]) String:
    declare result String
    t0 = load left
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    t4 = ref result
    t5 = load right
    call String.join(t4, t5)
    t6 = load result
    return t6
end
fn operator+=(left &String, right &String) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = load right
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = lt t0, t3
    then t4:
        t5 = load left
        t6 = ref t5
        t7 = load right
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        call String.push(t6, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
    return
end
fn operator+=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    call String.join(t1, t2)
    return
end
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        if:
            t12 = load left
            t13 = attr t12, 0 i32
            t14 = load t13
            t15 = load i
            t16 = access t14, t15
            t17 = load t16
            t18 = load right
            t19 = attr t18, 0 i32
            t20 = load t19
            t21 = load i
            t22 = access t20, t21
            t23 = load t22
            t24 = nq t17, t23
        then t24:
            return 0 u1
        end
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
    end
    return 1 u1
end
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn operator!=(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call operator==(t1, t3)
    t5 = not t4
    return t5
end
fn operator!=(left &String, right i8[]) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = call operator==(t1, t2)
    t4 = not t3
    return t4
end
fn operator<(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call String.compare(t1, t3)
    t5 = lt t4, 0 i32
    return t5
end
fn operator>(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call String.compare(t1, t3)
    t5 = gt t4, 0 i32
    return t5
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a String
    t0 = array "hello"
    t1 = call String.create(t0)
    a = t1
    declare b String
    t2 = array " world"
    t3 = call String.create(t2)
    b = t3
    declare c String
    t4 = ref a
    t5 = ref b
    t6 = call operator+(t4, t5)
    c = t6
    t7 = array ""
    t8 = ref c
    t9 = call operator$(t8)
    t10 = array "\n"
    t11 = format "%s%s%s", t7, t9, t10
    call io.out(t11)
    free t11
    declare d String
    t12 = ref a
    t13 = array " there"
    t14 = call operator+(t12, t13)
    d = t14
    t15 = array ""
    t16 = ref d
    t17 = call operator$(t16)
    t18 = array "\n"
    t19 = format "%s%s%s", t15, t17, t18
    call io.out(t19)
    free t19
    t20 = ref a
    t21 = ref b
    call operator+=(t20, t21)
    t22 = array ""
    t23 = ref a
    t24 = call operator$(t23)
    t25 = array "\n"
    t26 = format "%s%s%s", t22, t24, t25
    call io.out(t26)
    free t26
    declare e String
    t27 = array "test"
    t28 = call String.create(t27)
    e = t28
    t29 = ref e
    t30 = array "ing"
    call operator+=(t29, t30)
    t31 = array ""
    t32 = ref e
    t33 = call operator$(t32)
    t34 = array "\n"
    t35 = format "%s%s%s", t31, t33, t34
    call io.out(t35)
    free t35
    declare x String
    t36 = array "abc"
    t37 = call String.create(t36)
    x = t37
    declare y String
    t38 = array "abc"
    t39 = call String.create(t38)
    y = t39
    declare z String
    t40 = array "xyz"
    t41 = call String.create(t40)
    z = t41
    t42 = array ""
    t43 = ref x
    t44 = ref y
    t45 = call operator==(t43, t44)
    t46 = array "\n"
    t47 = format "%s%s%s", t42, t45, t46
    call io.out(t47)
    free t47
    t48 = array ""
    t49 = ref x
    t50 = ref z
    t51 = call operator==(t49, t50)
    t52 = array "\n"
    t53 = format "%s%s%s", t48, t51, t52
    call io.out(t53)
    free t53
    t54 = array ""
    t55 = ref x
    t56 = ref z
    t57 = call operator!=(t55, t56)
    t58 = array "\n"
    t59 = format "%s%s%s", t54, t57, t58
    call io.out(t59)
    free t59
    t60 = array ""
    t61 = ref x
    t62 = ref y
    t63 = call operator!=(t61, t62)
    t64 = array "\n"
    t65 = format "%s%s%s", t60, t63, t64
    call io.out(t65)
    free t65
    t66 = array ""
    t67 = ref x
    t68 = ref z
    t69 = call operator<(t67, t68)
    t70 = array "\n"
    t71 = format "%s%s%s", t66, t69, t70
    call io.out(t71)
    free t71
    t72 = array ""
    t73 = ref z
    t74 = ref x
    t75 = call operator<(t73, t74)
    t76 = array "\n"
    t77 = format "%s%s%s", t72, t75, t76
    call io.out(t77)
    free t77
    t78 = array ""
    t79 = ref z
    t80 = ref x
    t81 = call operator>(t79, t80)
    t82 = array "\n"
    t83 = format "%s%s%s", t78, t81, t82
    call io.out(t83)
    free t83
    t84 = array ""
    t85 = ref x
    t86 = ref z
    t87 = call operator>(t85, t86)
    t88 = array "\n"
    t89 = format "%s%s%s", t84, t87, t88
    call io.out(t89)
    free t89
    t90 = array ""
    t91 = ref x
    t92 = array "abc"
    t93 = call operator==(t91, t92)
    t94 = array "\n"
    t95 = format "%s%s%s", t90, t93, t94
    call io.out(t95)
    free t95
    t96 = array ""
    t97 = ref x
    t98 = array "xyz"
    t99 = call operator==(t97, t98)
    t100 = array "\n"
    t101 = format "%s%s%s", t96, t99, t100
    call io.out(t101)
    free t101
    t102 = array ""
    t103 = ref x
    t104 = array "xyz"
    t105 = call operator!=(t103, t104)
    t106 = array "\n"
    t107 = format "%s%s%s", t102, t105, t106
    call io.out(t107)
    free t107
    t108 = array ""
    t109 = ref x
    t110 = array "abc"
    t111 = call operator!=(t109, t110)
    t112 = array "\n"
    t113 = format "%s%s%s", t108, t111, t112
    call io.out(t113)
    free t113
    declare f String
    t114 = array ""
    t115 = call String.create(t114)
    f = t115
    declare g String
    t116 = array ""
    t117 = call String.create(t116)
    g = t117
    t118 = ref y
    declare copy String
    t119 = ref copy
    call operator=(t119, t118)
    t120 = load copy
    t121 = ref f
    t122 = cast t121 to &Array<char>
    call operator.clean(t122)
    f = t120
    t123 = array ""
    t124 = ref f
    t125 = call operator$(t124)
    t126 = array " "
    t127 = ref f
    t128 = ref y
    t129 = call operator==(t127, t128)
    t130 = array "\n"
    t131 = format "%s%s%s%s%s", t123, t125, t126, t129, t130
    call io.out(t131)
    free t131
    t132 = ref g
    t133 = cast t132 to &Array<char>
    call operator.clean(t133)
    t134 = ref f
    t135 = cast t134 to &Array<char>
    call operator.clean(t135)
    t136 = ref z
    t137 = cast t136 to &Array<char>
    call operator.clean(t137)
    t138 = ref y
    t139 = cast t138 to &Array<char>
    call operator.clean(t139)
    t140 = ref x
    t141 = cast t140 to &Array<char>
    call operator.clean(t141)
    t142 = ref e
    t143 = cast t142 to &Array<char>
    call operator.clean(t143)
    t144 = ref d
    t145 = cast t144 to &Array<char>
    call operator.clean(t145)
    t146 = ref c
    t147 = cast t146 to &Array<char>
    call operator.clean(t147)
    t148 = ref b
    t149 = cast t148 to &Array<char>
    call operator.clean(t149)
    t150 = ref a
    t151 = cast t150 to &Array<char>
    call operator.clean(t151)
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
```

## 165 — string: to_int, compare and chained transformations

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.reverse(self &String) void:
    declare i i32
    i = 0 i32
    declare j i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = sub t2, 1 i32
    j = t3
    while:
        t4 = load i
        t5 = load j
        t6 = lt t4, t5
    then t6:
        declare tmp i8
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        tmp = t12
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        t16 = load i
        t17 = access t15, t16
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load j
        t22 = access t20, t21
        t23 = load t22
        t17 = t23
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = load j
        t28 = access t26, t27
        t29 = load tmp
        t28 = t29
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
        t32 = load j
        t33 = sub t32, 1 i32
        j = t33
    end
    return
end
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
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
fn String.create(n i32) String:
    declare result String
    t0 = array ""
    t1 = load n
    t2 = array ""
    t3 = format "%s%d%s", t0, t1, t2
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    result = t5
    free t3
    t6 = load result
    return t6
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
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
    return
end
fn String.compare(self &String, other &String) i32:
    declare n i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    n = t2
    if:
        t3 = load other
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load n
        t7 = lt t5, t6
    then t7:
        t8 = load other
        t9 = attr t8, 1 i32
        t10 = load t9
        n = t10
    end
    declare i i32
    i = 0 i32
    while:
        t11 = load i
        t12 = load n
        t13 = lt t11, t12
    then t13:
        declare a i32
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = load i
        t18 = access t16, t17
        t19 = load t18
        t20 = cast t19 to i32
        a = t20
        declare b i32
        t21 = load other
        t22 = attr t21, 0 i32
        t23 = load t22
        t24 = load i
        t25 = access t23, t24
        t26 = load t25
        t27 = cast t26 to i32
        b = t27
        if:
            t28 = load a
            t29 = load b
            t30 = lt t28, t29
        then t30:
            return -1 i32
        end
        if:
            t31 = load a
            t32 = load b
            t33 = gt t31, t32
        then t33:
            return 1 i32
        end
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    if:
        t36 = load self
        t37 = attr t36, 1 i32
        t38 = load t37
        t39 = load other
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = lt t38, t41
    then t42:
        return -1 i32
    end
    if:
        t43 = load self
        t44 = attr t43, 1 i32
        t45 = load t44
        t46 = load other
        t47 = attr t46, 1 i32
        t48 = load t47
        t49 = gt t45, t48
    then t49:
        return 1 i32
    end
    return 0 i32
end
fn String.to_int(self &String) i32:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return 0 i32
    end
    declare i i32
    i = 0 i32
    declare negative u1
    negative = 0 u1
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = access t6, 0 i32
        t8 = load t7
        t9 = eq t8, 45 i8
    then t9:
        negative = 1 u1
        i = 1 i32
    end
    declare value i32
    value = 0 i32
    while:
        t10 = load i
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = lt t10, t13
    then t14:
        declare c i8
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = load t16
        t18 = load i
        t19 = access t17, t18
        t20 = load t19
        c = t20
        if:
            t21 = load c
            t22 = lt t21, 48 i8
            t23 = load c
            t24 = gt t23, 57 i8
            t25 = or t22, t24
        then t25:
            break
        end
        t26 = load value
        t27 = mul t26, 10 i32
        t28 = load c
        t29 = cast t28 to i32
        t30 = cast 48 i8 to i32
        t31 = sub t29, t30
        t32 = add t27, t31
        value = t32
        t33 = load i
        t34 = add t33, 1 i32
        i = t34
    end
    if:
        t35 = load negative
    then t35:
        t36 = load value
        t37 = neg t36
        return t37
    end
    t38 = load value
    return t38
end
fn String.upper(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = attr result, 1 i32
        t6 = load t5
        t7 = lt t4, t6
    then t7:
        declare c i8
        t8 = attr result, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        c = t12
        if:
            t13 = load c
            t14 = ge t13, 97 i8
            t15 = load c
            t16 = le t15, 122 i8
            t17 = and t14, t16
        then t17:
            t18 = attr result, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load c
            t23 = cast t22 to i32
            t24 = sub t23, 32 i32
            t25 = cast t24 to i8
            t21 = t25
        end
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    t28 = load result
    return t28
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
fn main() i32:
    declare s1 String
    t0 = array "12345"
    t1 = call String.create(t0)
    s1 = t1
    t2 = array ""
    t3 = ref s1
    t4 = call String.to_int(t3)
    t5 = array "\n"
    t6 = format "%s%d%s", t2, t4, t5
    call io.out(t6)
    free t6
    declare s2 String
    t7 = array "-99"
    t8 = call String.create(t7)
    s2 = t8
    t9 = array ""
    t10 = ref s2
    t11 = call String.to_int(t10)
    t12 = array "\n"
    t13 = format "%s%d%s", t9, t11, t12
    call io.out(t13)
    free t13
    declare s3 String
    t14 = array "0"
    t15 = call String.create(t14)
    s3 = t15
    t16 = array ""
    t17 = ref s3
    t18 = call String.to_int(t17)
    t19 = array "\n"
    t20 = format "%s%d%s", t16, t18, t19
    call io.out(t20)
    free t20
    declare a String
    t21 = array "apple"
    t22 = call String.create(t21)
    a = t22
    declare b String
    t23 = array "banana"
    t24 = call String.create(t23)
    b = t24
    t25 = array ""
    t26 = ref a
    t27 = ref b
    t28 = call String.compare(t26, t27)
    t29 = array "\n"
    t30 = format "%s%d%s", t25, t28, t29
    call io.out(t30)
    free t30
    t31 = array ""
    t32 = ref b
    t33 = ref a
    t34 = call String.compare(t32, t33)
    t35 = array "\n"
    t36 = format "%s%d%s", t31, t34, t35
    call io.out(t36)
    free t36
    t37 = array ""
    t38 = ref a
    t39 = ref a
    t40 = call String.compare(t38, t39)
    t41 = array "\n"
    t42 = format "%s%d%s", t37, t40, t41
    call io.out(t42)
    free t42
    declare s String
    t43 = array "Hello World"
    t44 = call String.create(t43)
    s = t44
    declare r String
    t45 = ref s
    t46 = call String.upper(t45)
    r = t46
    declare r2 String
    t47 = ref r
    declare copy String
    t48 = ref copy
    call operator=(t48, t47)
    t49 = load copy
    r2 = t49
    t50 = ref r2
    call String.reverse(t50)
    t51 = array ""
    t52 = ref r2
    t53 = call operator$(t52)
    t54 = array "\n"
    t55 = format "%s%s%s", t51, t53, t54
    call io.out(t55)
    free t55
    declare big String
    t56 = array "aaaa"
    t57 = call String.create(t56)
    big = t57
    declare i i32
    i = 0 i32
    while:
        t58 = load i
        t59 = lt t58, 5 i32
    then t59:
        t60 = ref big
        t61 = array "bbbb"
        call String.join(t60, t61)
        t62 = load i
        t63 = add t62, 1 i32
        i = t63
    end
    t64 = array ""
    t65 = ref big
    t66 = call String.size(t65)
    t67 = array "\n"
    t68 = format "%s%d%s", t64, t66, t67
    call io.out(t68)
    free t68
    declare n1 String
    t69 = call String.create(1000000 i32)
    n1 = t69
    t70 = array ""
    t71 = ref n1
    t72 = call operator$(t71)
    t73 = array "\n"
    t74 = format "%s%s%s", t70, t72, t73
    call io.out(t74)
    free t74
    declare n2 String
    t75 = call String.create(-2000000 i32)
    n2 = t75
    t76 = array ""
    t77 = ref n2
    t78 = call operator$(t77)
    t79 = array "\n"
    t80 = format "%s%s%s", t76, t78, t79
    call io.out(t80)
    free t80
    t81 = ref n2
    t82 = cast t81 to &Array<char>
    call operator.clean(t82)
    t83 = ref n1
    t84 = cast t83 to &Array<char>
    call operator.clean(t84)
    t85 = ref big
    t86 = cast t85 to &Array<char>
    call operator.clean(t86)
    t87 = ref r2
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    t89 = ref r
    t90 = cast t89 to &Array<char>
    call operator.clean(t90)
    t91 = ref s
    t92 = cast t91 to &Array<char>
    call operator.clean(t92)
    t93 = ref b
    t94 = cast t93 to &Array<char>
    call operator.clean(t94)
    t95 = ref a
    t96 = cast t95 to &Array<char>
    call operator.clean(t96)
    t97 = ref s3
    t98 = cast t97 to &Array<char>
    call operator.clean(t98)
    t99 = ref s2
    t100 = cast t99 to &Array<char>
    call operator.clean(t100)
    t101 = ref s1
    t102 = cast t101 to &Array<char>
    call operator.clean(t102)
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
```

## 166 — string: String::create empty literal int and at

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.at(self &String, index i32) i8:
    declare value i8
    if:
        t0 = load index
        t1 = ge t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = lt t2, t5
        t7 = and t1, t6
    then t7:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load index
        t12 = access t10, t11
        t13 = load t12
        value = t13
    end
    t14 = load value
    return t14
end
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn String.is_empty(self &String) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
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
fn String.create(n i32) String:
    declare result String
    t0 = array ""
    t1 = load n
    t2 = array ""
    t3 = format "%s%d%s", t0, t1, t2
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    result = t5
    free t3
    t6 = load result
    return t6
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
fn main() i32:
    declare s1 String
    t0 = array ""
    t1 = call String.create(t0)
    s1 = t1
    t2 = array ""
    t3 = ref s1
    t4 = call String.size(t3)
    t5 = array " "
    t6 = ref s1
    t7 = call String.is_empty(t6)
    t8 = array "\n"
    t9 = format "%s%d%s%s%s", t2, t4, t5, t7, t8
    call io.out(t9)
    free t9
    declare s2 String
    t10 = array "hello"
    t11 = call String.create(t10)
    s2 = t11
    t12 = array ""
    t13 = ref s2
    t14 = call operator$(t13)
    t15 = array " "
    t16 = ref s2
    t17 = call String.size(t16)
    t18 = array " "
    t19 = ref s2
    t20 = call String.is_empty(t19)
    t21 = array "\n"
    t22 = format "%s%s%s%d%s%s%s", t12, t14, t15, t17, t18, t20, t21
    call io.out(t22)
    free t22
    declare s3 String
    t23 = array ""
    t24 = call String.create(t23)
    s3 = t24
    t25 = array ""
    t26 = ref s3
    t27 = call String.size(t26)
    t28 = array " "
    t29 = ref s3
    t30 = call String.is_empty(t29)
    t31 = array "\n"
    t32 = format "%s%d%s%s%s", t25, t27, t28, t30, t31
    call io.out(t32)
    free t32
    declare s4 String
    t33 = call String.create(42 i32)
    s4 = t33
    t34 = array ""
    t35 = ref s4
    t36 = call operator$(t35)
    t37 = array "\n"
    t38 = format "%s%s%s", t34, t36, t37
    call io.out(t38)
    free t38
    declare s5 String
    t39 = call String.create(-123 i32)
    s5 = t39
    t40 = array ""
    t41 = ref s5
    t42 = call operator$(t41)
    t43 = array "\n"
    t44 = format "%s%s%s", t40, t42, t43
    call io.out(t44)
    free t44
    declare s6 String
    t45 = call String.create(0 i32)
    s6 = t45
    t46 = array ""
    t47 = ref s6
    t48 = call operator$(t47)
    t49 = array "\n"
    t50 = format "%s%s%s", t46, t48, t49
    call io.out(t50)
    free t50
    t51 = array ""
    t52 = ref s2
    t53 = call String.at(t52, 0 i32)
    t54 = cast t53 to i32
    t55 = array " "
    t56 = ref s2
    t57 = call String.at(t56, 4 i32)
    t58 = cast t57 to i32
    t59 = array " "
    t60 = ref s2
    t61 = call String.at(t60, -1 i32)
    t62 = cast t61 to i32
    t63 = array " "
    t64 = ref s2
    t65 = call String.at(t64, 99 i32)
    t66 = cast t65 to i32
    t67 = array "\n"
    t68 = format "%s%c%s%c%s%d%s%d%s", t51, t54, t55, t58, t59, t62, t63, t66, t67
    call io.out(t68)
    free t68
    t69 = array ""
    t70 = ref s2
    t71 = call operator$(t70)
    t72 = array "\n"
    t73 = format "%s%s%s", t69, t71, t72
    call io.out(t73)
    free t73
    t74 = ref s6
    t75 = cast t74 to &Array<char>
    call operator.clean(t75)
    t76 = ref s5
    t77 = cast t76 to &Array<char>
    call operator.clean(t77)
    t78 = ref s4
    t79 = cast t78 to &Array<char>
    call operator.clean(t79)
    t80 = ref s3
    t81 = cast t80 to &Array<char>
    call operator.clean(t81)
    t82 = ref s2
    t83 = cast t82 to &Array<char>
    call operator.clean(t83)
    t84 = ref s1
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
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
```

## 167 — string: trim find ops transforms to_int typeof

```ucg
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn String.reverse(self &String) void:
    declare i i32
    i = 0 i32
    declare j i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = sub t2, 1 i32
    j = t3
    while:
        t4 = load i
        t5 = load j
        t6 = lt t4, t5
    then t6:
        declare tmp i8
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        tmp = t12
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        t16 = load i
        t17 = access t15, t16
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load j
        t22 = access t20, t21
        t23 = load t22
        t17 = t23
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = load j
        t28 = access t26, t27
        t29 = load tmp
        t28 = t29
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
        t32 = load j
        t33 = sub t32, 1 i32
        j = t33
    end
    return
end
fn String.size(self &String) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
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
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
    return
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    declare i i32
    i = 0 i32
    while:
        t10 = load i
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = load needle
        t15 = sub t13, t14
        t16 = le t10, t15
    then t16:
        declare j i32
        j = 0 i32
        while:
            t17 = load j
            t18 = load needle
            t19 = lt t17, t18
            t20 = load self
            t21 = attr t20, 0 i32
            t22 = load t21
            t23 = load i
            t24 = load j
            t25 = add t23, t24
            t26 = access t22, t25
            t27 = load t26
            t28 = load text
            t29 = load j
            t30 = access t28, t29
            t31 = load t30
            t32 = cast t31 to i8
            t33 = eq t27, t32
            t34 = and t19, t33
        then t34:
            t35 = load j
            t36 = add t35, 1 i32
            j = t36
        end
        if:
            t37 = load j
            t38 = load needle
            t39 = eq t37, t38
        then t39:
            t40 = load i
            return t40
        end
        t41 = load i
        t42 = add t41, 1 i32
        i = t42
    end
    return -1 i32
end
fn String.contains(self &String, text i8[]) u1:
    t0 = load self
    t1 = ref t0
    t2 = load text
    t3 = call String.find(t1, t2)
    t4 = ge t3, 0 i32
    return t4
end
fn String.starts_with(self &String, text i8[]) u1:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load needle
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load self
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load text
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn String.ends_with(self &String, text i8[]) u1:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = load self
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = gt t3, t6
    then t7:
        return 0 u1
    end
    declare start i32
    t8 = load self
    t9 = attr t8, 1 i32
    t10 = load t9
    t11 = load needle
    t12 = sub t10, t11
    start = t12
    declare i i32
    i = 0 i32
    while:
        t13 = load i
        t14 = load needle
        t15 = lt t13, t14
    then t15:
        if:
            t16 = load self
            t17 = attr t16, 0 i32
            t18 = load t17
            t19 = load start
            t20 = load i
            t21 = add t19, t20
            t22 = access t18, t21
            t23 = load t22
            t24 = load text
            t25 = load i
            t26 = access t24, t25
            t27 = load t26
            t28 = cast t27 to i8
            t29 = nq t23, t28
        then t29:
            return 0 u1
        end
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
    end
    return 1 u1
end
fn String.compare(self &String, other &String) i32:
    declare n i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    n = t2
    if:
        t3 = load other
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load n
        t7 = lt t5, t6
    then t7:
        t8 = load other
        t9 = attr t8, 1 i32
        t10 = load t9
        n = t10
    end
    declare i i32
    i = 0 i32
    while:
        t11 = load i
        t12 = load n
        t13 = lt t11, t12
    then t13:
        declare a i32
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = load i
        t18 = access t16, t17
        t19 = load t18
        t20 = cast t19 to i32
        a = t20
        declare b i32
        t21 = load other
        t22 = attr t21, 0 i32
        t23 = load t22
        t24 = load i
        t25 = access t23, t24
        t26 = load t25
        t27 = cast t26 to i32
        b = t27
        if:
            t28 = load a
            t29 = load b
            t30 = lt t28, t29
        then t30:
            return -1 i32
        end
        if:
            t31 = load a
            t32 = load b
            t33 = gt t31, t32
        then t33:
            return 1 i32
        end
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    if:
        t36 = load self
        t37 = attr t36, 1 i32
        t38 = load t37
        t39 = load other
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = lt t38, t41
    then t42:
        return -1 i32
    end
    if:
        t43 = load self
        t44 = attr t43, 1 i32
        t45 = load t44
        t46 = load other
        t47 = attr t46, 1 i32
        t48 = load t47
        t49 = gt t45, t48
    then t49:
        return 1 i32
    end
    return 0 i32
end
fn String.to_int(self &String) i32:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return 0 i32
    end
    declare i i32
    i = 0 i32
    declare negative u1
    negative = 0 u1
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = access t6, 0 i32
        t8 = load t7
        t9 = eq t8, 45 i8
    then t9:
        negative = 1 u1
        i = 1 i32
    end
    declare value i32
    value = 0 i32
    while:
        t10 = load i
        t11 = load self
        t12 = attr t11, 1 i32
        t13 = load t12
        t14 = lt t10, t13
    then t14:
        declare c i8
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = load t16
        t18 = load i
        t19 = access t17, t18
        t20 = load t19
        c = t20
        if:
            t21 = load c
            t22 = lt t21, 48 i8
            t23 = load c
            t24 = gt t23, 57 i8
            t25 = or t22, t24
        then t25:
            break
        end
        t26 = load value
        t27 = mul t26, 10 i32
        t28 = load c
        t29 = cast t28 to i32
        t30 = cast 48 i8 to i32
        t31 = sub t29, t30
        t32 = add t27, t31
        value = t32
        t33 = load i
        t34 = add t33, 1 i32
        i = t34
    end
    if:
        t35 = load negative
    then t35:
        t36 = load value
        t37 = neg t36
        return t37
    end
    t38 = load value
    return t38
end
fn String.upper(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = attr result, 1 i32
        t6 = load t5
        t7 = lt t4, t6
    then t7:
        declare c i8
        t8 = attr result, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        c = t12
        if:
            t13 = load c
            t14 = ge t13, 97 i8
            t15 = load c
            t16 = le t15, 122 i8
            t17 = and t14, t16
        then t17:
            t18 = attr result, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load c
            t23 = cast t22 to i32
            t24 = sub t23, 32 i32
            t25 = cast t24 to i8
            t21 = t25
        end
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    t28 = load result
    return t28
end
fn String.lower(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = attr result, 1 i32
        t6 = load t5
        t7 = lt t4, t6
    then t7:
        declare c i8
        t8 = attr result, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        c = t12
        if:
            t13 = load c
            t14 = ge t13, 65 i8
            t15 = load c
            t16 = le t15, 90 i8
            t17 = and t14, t16
        then t17:
            t18 = attr result, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load c
            t23 = cast t22 to i32
            t24 = add t23, 32 i32
            t25 = cast t24 to i8
            t21 = t25
        end
        t26 = load i
        t27 = add t26, 1 i32
        i = t27
    end
    t28 = load result
    return t28
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    declare i i32
    t23 = load start
    i = t23
    while:
        t24 = load i
        t25 = load end
        t26 = lt t24, t25
    then t26:
        t27 = ref result
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = load t29
        t31 = load i
        t32 = access t30, t31
        t33 = load t32
        call String.push(t27, t33)
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    t36 = load result
    return t36
end
fn String.trim(self &String) String:
    declare result String
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load result
        return t4
    end
    declare start i32
    start = 0 i32
    while:
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = lt t5, t8
    then t9:
        declare c i8
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load start
        t14 = access t12, t13
        t15 = load t14
        c = t15
        declare space u1
        t16 = load c
        t17 = eq t16, 32 i8
        t18 = load c
        t19 = eq t18, 9 i8
        t20 = or t17, t19
        t21 = load c
        t22 = eq t21, 10 i8
        t23 = or t20, t22
        t24 = load c
        t25 = eq t24, 13 i8
        t26 = or t23, t25
        space = t26
        if:
            t27 = load space
            t28 = not t27
        then t28:
            break
        end
        t29 = load start
        t30 = add t29, 1 i32
        start = t30
    end
    declare end i32
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    end = t33
    while:
        t34 = load end
        t35 = load start
        t36 = gt t34, t35
    then t36:
        declare c i8
        t37 = load self
        t38 = attr t37, 0 i32
        t39 = load t38
        t40 = load end
        t41 = sub t40, 1 i32
        t42 = access t39, t41
        t43 = load t42
        c = t43
        declare space u1
        t44 = load c
        t45 = eq t44, 32 i8
        t46 = load c
        t47 = eq t46, 9 i8
        t48 = or t45, t47
        t49 = load c
        t50 = eq t49, 10 i8
        t51 = or t48, t50
        t52 = load c
        t53 = eq t52, 13 i8
        t54 = or t51, t53
        space = t54
        if:
            t55 = load space
            t56 = not t55
        then t56:
            break
        end
        t57 = load end
        t58 = sub t57, 1 i32
        end = t58
    end
    declare i i32
    t59 = load start
    i = t59
    while:
        t60 = load i
        t61 = load end
        t62 = lt t60, t61
    then t62:
        t63 = ref result
        t64 = load self
        t65 = attr t64, 0 i32
        t66 = load t65
        t67 = load i
        t68 = access t66, t67
        t69 = load t68
        call String.push(t63, t69)
        t70 = load i
        t71 = add t70, 1 i32
        i = t71
    end
    t72 = load result
    return t72
end
fn String.replace(self &String, old i8[], new i8[]) String:
    declare result String
    declare needle i32
    t0 = load old
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        t5 = load self
        t6 = ref t5
        declare copy String
        t7 = ref copy
        call operator=(t7, t6)
        t8 = load copy
        t9 = ref result
        t10 = cast t9 to &Array<char>
        call operator.clean(t10)
        result = t8
        t11 = load result
        return t11
    end
    declare i i32
    i = 0 i32
    while:
        t12 = load i
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = lt t12, t15
    then t16:
        declare found u1
        found = 0 u1
        if:
            t17 = load i
            t18 = load needle
            t19 = add t17, t18
            t20 = load self
            t21 = attr t20, 1 i32
            t22 = load t21
            t23 = le t19, t22
        then t23:
            declare j i32
            j = 0 i32
            while:
                t24 = load j
                t25 = load needle
                t26 = lt t24, t25
                t27 = load self
                t28 = attr t27, 0 i32
                t29 = load t28
                t30 = load i
                t31 = load j
                t32 = add t30, t31
                t33 = access t29, t32
                t34 = load t33
                t35 = load old
                t36 = load j
                t37 = access t35, t36
                t38 = load t37
                t39 = cast t38 to i8
                t40 = eq t34, t39
                t41 = and t26, t40
            then t41:
                t42 = load j
                t43 = add t42, 1 i32
                j = t43
            end
            t44 = load j
            t45 = load needle
            t46 = eq t44, t45
            found = t46
        end
        if:
            t47 = load found
        then t47:
            t48 = ref result
            t49 = load new
            call String.join(t48, t49)
            t50 = load needle
            t51 = load i
            t52 = add t51, t50
            i = t52
        else:
            t53 = ref result
            t54 = load self
            t55 = attr t54, 0 i32
            t56 = load t55
            t57 = load i
            t58 = access t56, t57
            t59 = load t58
            call String.push(t53, t59)
            t60 = load i
            t61 = add t60, 1 i32
            i = t61
        end
    end
    t62 = load result
    return t62
end
fn String.repeat(self &String, times i32) String:
    declare result String
    if:
        t0 = load times
        t1 = le t0, 0 i32
        t2 = load self
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = eq t4, 0 i32
        t6 = or t1, t5
    then t6:
        t7 = load result
        return t7
    end
    declare n i32
    n = 0 i32
    while:
        t8 = load n
        t9 = load times
        t10 = lt t8, t9
    then t10:
        declare i i32
        i = 0 i32
        while:
            t11 = load i
            t12 = load self
            t13 = attr t12, 1 i32
            t14 = load t13
            t15 = lt t11, t14
        then t15:
            t16 = ref result
            t17 = load self
            t18 = attr t17, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load t21
            call String.push(t16, t22)
            t23 = load i
            t24 = add t23, 1 i32
            i = t24
        end
        t25 = load n
        t26 = add t25, 1 i32
        n = t26
    end
    t27 = load result
    return t27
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
fn operator+(left &String, right &String) String:
    declare result String
    t0 = load left
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    declare i i32
    i = 0 i32
    while:
        t4 = load i
        t5 = load right
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = lt t4, t7
    then t8:
        t9 = ref result
        t10 = load right
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        call String.push(t9, t15)
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load result
    return t18
end
fn operator+(left &String, right i8[]) String:
    declare result String
    t0 = load left
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    t4 = ref result
    t5 = load right
    call String.join(t4, t5)
    t6 = load result
    return t6
end
fn operator+=(left &String, right i8[]) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    call String.join(t1, t2)
    return
end
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        if:
            t12 = load left
            t13 = attr t12, 0 i32
            t14 = load t13
            t15 = load i
            t16 = access t14, t15
            t17 = load t16
            t18 = load right
            t19 = attr t18, 0 i32
            t20 = load t19
            t21 = load i
            t22 = access t20, t21
            t23 = load t22
            t24 = nq t17, t23
        then t24:
            return 0 u1
        end
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
    end
    return 1 u1
end
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn operator!=(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call operator==(t1, t3)
    t5 = not t4
    return t5
end
fn operator<(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call String.compare(t1, t3)
    t5 = lt t4, 0 i32
    return t5
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare s String
    t0 = array "  Hello World  "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    s = t2
    declare t String
    t3 = ref s
    t4 = call String.trim(t3)
    t = t4
    t5 = array "["
    t6 = ref t
    t7 = call operator$(t6)
    t8 = array "] "
    t9 = ref t
    t10 = call String.size(t9)
    t11 = array "\n"
    t12 = format "%s%s%s%d%s", t5, t7, t8, t10, t11
    call io.out(t12)
    free t12
    declare u String
    t13 = ref t
    t14 = call String.upper(t13)
    u = t14
    declare l String
    t15 = ref t
    t16 = call String.lower(t15)
    l = t16
    declare rev String
    t17 = ref t
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    rev = t19
    t20 = ref rev
    call String.reverse(t20)
    t21 = array ""
    t22 = ref u
    t23 = call operator$(t22)
    t24 = array " "
    t25 = ref l
    t26 = call operator$(t25)
    t27 = array " "
    t28 = ref rev
    t29 = call operator$(t28)
    t30 = array "\n"
    t31 = format "%s%s%s%s%s%s%s", t21, t23, t24, t26, t27, t29, t30
    call io.out(t31)
    free t31
    t32 = array ""
    t33 = ref t
    t34 = array "World"
    t35 = call String.find(t33, t34)
    t36 = array " "
    t37 = ref t
    t38 = array "lo W"
    t39 = call String.contains(t37, t38)
    t40 = array " "
    t41 = ref t
    t42 = array "Hell"
    t43 = call String.starts_with(t41, t42)
    t44 = array " "
    t45 = ref t
    t46 = array "ld"
    t47 = call String.ends_with(t45, t46)
    t48 = array " "
    t49 = ref t
    t50 = array "xyz"
    t51 = call String.find(t49, t50)
    t52 = array "\n"
    t53 = format "%s%d%s%s%s%s%s%s%s%d%s", t32, t35, t36, t39, t40, t43, t44, t47, t48, t51, t52
    call io.out(t53)
    free t53
    declare r String
    t54 = ref t
    t55 = array "World"
    t56 = array "ura"
    t57 = call String.replace(t54, t55, t56)
    r = t57
    t58 = array ""
    t59 = ref r
    t60 = call operator$(t59)
    t61 = array " "
    t62 = ref r
    t63 = call String.substr(t62, 1 i32, 3 i32)
    declare substr.value String
    substr.value = t63
    t64 = ref substr.value
    t65 = call operator$(t64)
    t66 = array " "
    t67 = ref r
    t68 = call String.repeat(t67, 2 i32)
    declare repeat.value String
    repeat.value = t68
    t69 = ref repeat.value
    t70 = call operator$(t69)
    t71 = array "\n"
    t72 = format "%s%s%s%s%s%s%s", t58, t60, t61, t65, t66, t70, t71
    call io.out(t72)
    free t72
    t73 = ref repeat.value
    t74 = cast t73 to &Array<char>
    call operator.clean(t74)
    t75 = ref substr.value
    t76 = cast t75 to &Array<char>
    call operator.clean(t76)
    declare a String
    t77 = array "abc"
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    a = t79
    declare b String
    t80 = array "abd"
    declare copy String
    t81 = ref copy
    call operator=(t81, t80)
    t82 = load copy
    b = t82
    declare c String
    t83 = ref a
    t84 = array "-"
    t85 = call operator+(t83, t84)
    declare operator+.value String
    operator+.value = t85
    t86 = ref operator+.value
    t87 = ref b
    t88 = call operator+(t86, t87)
    c = t88
    t89 = ref operator+.value
    t90 = cast t89 to &Array<char>
    call operator.clean(t90)
    t91 = ref c
    t92 = array "!"
    call operator+=(t91, t92)
    t93 = array ""
    t94 = ref c
    t95 = call operator$(t94)
    t96 = array " "
    t97 = ref a
    t98 = ref b
    t99 = call operator<(t97, t98)
    t100 = array " "
    t101 = ref a
    t102 = array "abc"
    t103 = call operator==(t101, t102)
    t104 = array " "
    t105 = ref a
    t106 = ref b
    t107 = call operator!=(t105, t106)
    t108 = array " "
    t109 = ref c
    t110 = call String.size(t109)
    t111 = array "\n"
    t112 = format "%s%s%s%s%s%s%s%s%s%d%s", t93, t95, t96, t99, t100, t103, t104, t107, t108, t110, t111
    call io.out(t112)
    free t112
    declare n String
    t113 = array "42"
    declare copy String
    t114 = ref copy
    call operator=(t114, t113)
    t115 = load copy
    n = t115
    t116 = array ""
    t117 = ref n
    t118 = call String.to_int(t117)
    t119 = add t118, 1 i32
    t120 = array " "
    t121 = array "String"
    t122 = array "\n"
    t123 = format "%s%d%s%s%s", t116, t119, t120, t121, t122
    call io.out(t123)
    free t123
    t124 = ref n
    t125 = cast t124 to &Array<char>
    call operator.clean(t125)
    t126 = ref c
    t127 = cast t126 to &Array<char>
    call operator.clean(t127)
    t128 = ref b
    t129 = cast t128 to &Array<char>
    call operator.clean(t129)
    t130 = ref a
    t131 = cast t130 to &Array<char>
    call operator.clean(t131)
    t132 = ref r
    t133 = cast t132 to &Array<char>
    call operator.clean(t133)
    t134 = ref rev
    t135 = cast t134 to &Array<char>
    call operator.clean(t135)
    t136 = ref l
    t137 = cast t136 to &Array<char>
    call operator.clean(t137)
    t138 = ref u
    t139 = cast t138 to &Array<char>
    call operator.clean(t139)
    t140 = ref t
    t141 = cast t140 to &Array<char>
    call operator.clean(t141)
    t142 = ref s
    t143 = cast t142 to &Array<char>
    call operator.clean(t143)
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
```

## 168 — string: compare with == and continue drops temps

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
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
fn kind(s String) i32:
    if:
        t0 = ref s
        t1 = array "hello"
        t2 = call operator==(t0, t1)
        t3 = ref s
        t4 = array "test"
        t5 = call operator==(t3, t4)
        t6 = or t2, t5
    then t6:
        t7 = ref s
        t8 = cast t7 to &Array<char>
        call operator.clean(t8)
        return 1 i32
    end
    if:
        t9 = ref s
        t10 = array "stop"
        t11 = call operator==(t9, t10)
    then t11:
        t12 = ref s
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return 2 i32
    end
    t14 = ref s
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return 0 i32
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare name String
    t2 = array "test"
    t3 = call String.create(t2)
    name = t3
    t4 = array ""
    t5 = array "hello"
    t6 = call String.create(t5)
    t7 = call kind(t6)
    t8 = array ""
    t9 = ref name
    declare copy String
    t10 = ref copy
    call operator=(t10, t9)
    t11 = load copy
    t12 = call kind(t11)
    t13 = array ""
    t14 = array "stop"
    t15 = call String.create(t14)
    t16 = call kind(t15)
    t17 = array ""
    t18 = array "x"
    t19 = call String.create(t18)
    t20 = call kind(t19)
    t21 = array "\n"
    t22 = format "%s%d%s%d%s%d%s%d%s", t4, t7, t8, t12, t13, t16, t17, t20, t21
    call io.out(t22)
    free t22
    declare i i32
    i = 0 i32
    while:
        t23 = load i
        t24 = lt t23, 3 i32
    then t24:
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
        declare tmp String
        t27 = array "abc"
        t28 = call String.create(t27)
        tmp = t28
        if:
            t29 = ref tmp
            t30 = array "abc"
            t31 = call operator==(t29, t30)
        then t31:
            t32 = ref tmp
            t33 = cast t32 to &Array<char>
            call operator.clean(t33)
            continue
        end
        t34 = array "never\n"
        call io.out(t34)
        t35 = ref tmp
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
    end
    t37 = array ""
    t38 = ref name
    t39 = call operator$(t38)
    t40 = array "\n"
    t41 = format "%s%s%s", t37, t39, t40
    call io.out(t41)
    free t41
    t42 = ref name
    t43 = cast t42 to &Array<char>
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
    t24 = ref t20
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t20 = t23
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = add t28, 1 i32
    t27 = t29
    t30 = ref value
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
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
    declare grown String[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof String
    t8 = call calloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof String
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

## 169 — operator: heap Buffer deep-copy = and clean

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Buffer(value i8[])
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
proto strcpy(dst i8[], src i8[]) i8[]
fn Buffer.create() Buffer:
    declare b Buffer
    t0 = attr b, 0 i32
    t1 = call calloc(64 u64, 1 u64)
    t0 = t1
    t2 = load b
    return t2
end
fn operator.clean(value &Buffer) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    t3 = load value
    t4 = attr t3, 0 i32
    t5 = array []
    t4 = t5
    return
end
fn operator=(left &Buffer, s i8[]) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = call calloc(64 u64, 1 u64)
    t1 = t2
    t3 = load left
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = load s
    t7 = call strcpy(t5, t6)
    return
end
fn operator=(left &Buffer, b &Buffer) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = call calloc(64 u64, 1 u64)
    t1 = t2
    t3 = load left
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = load b
    t7 = attr t6, 0 i32
    t8 = load t7
    t9 = call strcpy(t5, t8)
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare b1 Buffer
    t2 = call Buffer.create()
    b1 = t2
    t3 = array "hello"
    declare copy Buffer
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = ref b1
    call operator.clean(t6)
    b1 = t5
    declare b2 Buffer
    t7 = call Buffer.create()
    b2 = t7
    t8 = ref b1
    declare copy Buffer
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    t11 = ref b2
    call operator.clean(t11)
    b2 = t10
    t12 = attr b2, 0 i32
    t13 = load t12
    t14 = array "world"
    t15 = call strcpy(t13, t14)
    t16 = array "b1: "
    t17 = attr b1, 0 i32
    t18 = load t17
    t19 = array "\n"
    t20 = format "%s%s%s", t16, t18, t19
    call io.out(t20)
    free t20
    t21 = array "b2: "
    t22 = attr b2, 0 i32
    t23 = load t22
    t24 = array "\n"
    t25 = format "%s%s%s", t21, t23, t24
    call io.out(t25)
    free t25
    t26 = ref b2
    call operator.clean(t26)
    t27 = ref b1
    call operator.clean(t27)
    t28 = ref os.argv
    call operator.clean(t28)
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
    t24 = ref t20
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t20 = t23
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = add t28, 1 i32
    t27 = t29
    t30 = ref value
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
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
    declare grown String[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof String
    t8 = call calloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof String
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

## 170 — operator: growable String2 join and clean

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct String2(value i8[], count i32, size i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
proto strcpy(dst i8[], src i8[]) i8[]
proto strcat(dst i8[], src i8[]) i8[]
proto bzero(s i8[], n i64) void
fn String2.create() String2:
    declare s String2
    t0 = attr s, 2 i32
    t0 = 10 i32
    t1 = attr s, 0 i32
    t2 = call calloc(10 u64, 1 u64)
    t1 = t2
    t3 = load s
    return t3
end
fn String2.grow(self &String2, want i32) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load want
        t4 = ge t2, t3
    then t4:
        return
    end
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = eq t7, 0 i32
    then t8:
        t9 = load self
        t10 = attr t9, 2 i32
        t10 = 10 i32
    end
    while:
        t11 = load self
        t12 = attr t11, 2 i32
        t13 = load t12
        t14 = load want
        t15 = lt t13, t14
    then t15:
        t16 = load self
        t17 = attr t16, 2 i32
        t18 = load t17
        t19 = mul t18, 2 i32
        t17 = t19
    end
    declare bigger i8[]
    t20 = load self
    t21 = attr t20, 2 i32
    t22 = load t21
    t23 = cast t22 to u64
    t24 = call calloc(t23, 1 u64)
    bigger = t24
    if:
        t25 = load self
        t26 = attr t25, 1 i32
        t27 = load t26
        t28 = gt t27, 0 i32
    then t28:
        t29 = load bigger
        t30 = load self
        t31 = attr t30, 0 i32
        t32 = load t31
        t33 = call strcpy(t29, t32)
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    call free(t36)
    t37 = load self
    t38 = attr t37, 0 i32
    t39 = load bigger
    t38 = t39
    return
end
fn String2.assign(self &String2, str i8[]) void:
    declare len i32
    t0 = load str
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    len = t2
    t3 = load self
    t4 = ref t3
    t5 = load len
    t6 = add t5, 1 i32
    call String2.grow(t4, t6)
    t7 = load self
    t8 = attr t7, 0 i32
    t9 = load t8
    t10 = load self
    t11 = attr t10, 2 i32
    t12 = load t11
    t13 = cast t12 to i64
    call bzero(t9, t13)
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load str
    t18 = call strcpy(t16, t17)
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load len
    t20 = t21
    return
end
fn String2.join(self &String2, str i8[]) void:
    declare len i32
    t0 = load str
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    len = t2
    t3 = load self
    t4 = ref t3
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = load len
    t9 = add t7, t8
    t10 = add t9, 1 i32
    call String2.grow(t4, t10)
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = load str
    t15 = call strcat(t13, t14)
    t16 = load self
    t17 = attr t16, 1 i32
    t18 = load len
    t19 = load t17
    t20 = add t19, t18
    t17 = t20
    return
end
fn operator.clean(value &String2) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    t3 = load value
    t4 = attr t3, 0 i32
    t5 = array []
    t4 = t5
    return
end
fn operator=(left &String2, str i8[]) void:
    t0 = load left
    t1 = ref t0
    t2 = load str
    call String2.assign(t1, t2)
    return
end
fn operator=(left &String2, v &String2) void:
    t0 = load left
    t1 = ref t0
    t2 = load v
    t3 = attr t2, 0 i32
    t4 = load t3
    call String2.assign(t1, t4)
    return
end
fn add(v &String2, w &String2) String2:
    declare res String2
    t0 = call String2.create()
    res = t0
    t1 = load v
    t2 = ref t1
    declare copy String2
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = ref res
    call operator.clean(t5)
    res = t4
    t6 = ref res
    t7 = load w
    t8 = attr t7, 0 i32
    t9 = load t8
    call String2.join(t6, t9)
    t10 = load res
    return t10
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare s0 String2
    t2 = call String2.create()
    s0 = t2
    t3 = array "1x2345"
    declare copy String2
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = ref s0
    call operator.clean(t6)
    s0 = t5
    declare s1 String2
    t7 = call String2.create()
    s1 = t7
    t8 = array "6x789"
    declare copy String2
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    t11 = ref s1
    call operator.clean(t11)
    s1 = t10
    declare s2 String2
    t12 = call String2.create()
    s2 = t12
    t13 = ref s0
    t14 = ref s1
    t15 = call add(t13, t14)
    t16 = ref s2
    call operator.clean(t16)
    s2 = t15
    t17 = array "s0:    "
    t18 = attr s0, 0 i32
    t19 = load t18
    t20 = array " ("
    t21 = attr s0, 1 i32
    t22 = load t21
    t23 = array ")\n"
    t24 = format "%s%s%s%d%s", t17, t19, t20, t22, t23
    call io.out(t24)
    free t24
    t25 = array "s1:    "
    t26 = attr s1, 0 i32
    t27 = load t26
    t28 = array " ("
    t29 = attr s1, 1 i32
    t30 = load t29
    t31 = array ")\n"
    t32 = format "%s%s%s%d%s", t25, t27, t28, t30, t31
    call io.out(t32)
    free t32
    t33 = array "s0+s1: "
    t34 = attr s2, 0 i32
    t35 = load t34
    t36 = array " ("
    t37 = attr s2, 1 i32
    t38 = load t37
    t39 = array ")\n"
    t40 = format "%s%s%s%d%s", t33, t35, t36, t38, t39
    call io.out(t40)
    free t40
    t41 = ref s2
    call operator.clean(t41)
    t42 = ref s1
    call operator.clean(t42)
    t43 = ref s0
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
    t24 = ref t20
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t20 = t23
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = add t28, 1 i32
    t27 = t29
    t30 = ref value
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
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
    declare grown String[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof String
    t8 = call calloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof String
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

## 171 — operator: Hero deep-copy = and clean

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Hero(name i8[], title i8[])
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
proto strcpy(dst i8[], src i8[]) i8[]
fn Hero.create() Hero:
    declare h Hero
    t0 = attr h, 0 i32
    t1 = call calloc(32 u64, 1 u64)
    t0 = t1
    t2 = attr h, 1 i32
    t3 = call calloc(32 u64, 1 u64)
    t2 = t3
    t4 = load h
    return t4
end
fn Hero.setup(self &Hero, name i8[], title i8[]) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load name
    t4 = call strcpy(t2, t3)
    t5 = load self
    t6 = attr t5, 1 i32
    t7 = load t6
    t8 = load title
    t9 = call strcpy(t7, t8)
    return
end
fn Hero.announce(self &Hero) void:
    t0 = array ""
    t1 = load self
    t2 = attr t1, 1 i32
    t3 = load t2
    t4 = array " "
    t5 = load self
    t6 = attr t5, 0 i32
    t7 = load t6
    t8 = array " enters!\n"
    t9 = format "%s%s%s%s%s", t0, t3, t4, t7, t8
    call io.out(t9)
    free t9
    return
end
fn operator=(left &Hero, other &Hero) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = call calloc(32 u64, 1 u64)
    t1 = t2
    t3 = load left
    t4 = attr t3, 1 i32
    t5 = call calloc(32 u64, 1 u64)
    t4 = t5
    t6 = load left
    t7 = attr t6, 0 i32
    t8 = load t7
    t9 = load other
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = call strcpy(t8, t11)
    t13 = load left
    t14 = attr t13, 1 i32
    t15 = load t14
    t16 = load other
    t17 = attr t16, 1 i32
    t18 = load t17
    t19 = call strcpy(t15, t18)
    return
end
fn operator.clean(value &Hero) void:
    t0 = load value
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    t3 = load value
    t4 = attr t3, 1 i32
    t5 = load t4
    call free(t5)
    t6 = load value
    t7 = attr t6, 0 i32
    t8 = array []
    t7 = t8
    t9 = load value
    t10 = attr t9, 1 i32
    t11 = array []
    t10 = t11
    return
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare hero Hero
    t2 = call Hero.create()
    hero = t2
    t3 = ref hero
    t4 = array "Aldric"
    t5 = array "The Bold"
    call Hero.setup(t3, t4, t5)
    t6 = ref hero
    call Hero.announce(t6)
    declare other Hero
    t7 = call Hero.create()
    other = t7
    t8 = ref other
    t9 = array "Borin"
    t10 = array "The Grim"
    call Hero.setup(t8, t9, t10)
    t11 = ref other
    declare copy Hero
    t12 = ref copy
    call operator=(t12, t11)
    t13 = load copy
    t14 = ref hero
    call operator.clean(t14)
    hero = t13
    t15 = ref hero
    call Hero.announce(t15)
    t16 = ref other
    t17 = array "Cass"
    t18 = array "The Quick"
    call Hero.setup(t16, t17, t18)
    t19 = ref hero
    call Hero.announce(t19)
    t20 = ref other
    call Hero.announce(t20)
    t21 = ref other
    call operator.clean(t21)
    t22 = ref hero
    call operator.clean(t22)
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
    t24 = ref t20
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t20 = t23
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = add t28, 1 i32
    t27 = t29
    t30 = ref value
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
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
    declare grown String[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof String
    t8 = call calloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof String
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

## 172 — infer: Maybe::case from place type

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
struct Maybe<i32>.some(value i32)
struct Maybe<i32>.none()
spec Maybe<i32>(Maybe<i32>.some, Maybe<i32>.none)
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
fn take(m Maybe<i32>) i32:
    t0 = attr m, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = attr m, 1 i32
        t4 = cast t3 to &Maybe<i32>.some
        declare n &i32
        t5 = attr t4, 0 i32
        n = t5
        t6 = load n
        t7 = load t6
        return t7
    elif:
        t8 = eq t1, 1 i32
    then t8:
        return 0 i32
    end
    return 0 i32
end
fn make() Maybe<i32>:
    declare attr Maybe<i32>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<i32>.some
    t3 = attr t2, 0 i32
    t3 = 7 i32
    t4 = load attr
    return t4
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a Maybe<i32>
    declare attr Maybe<i32>
    t2 = attr attr, 0 i32
    t2 = 0 i32
    t3 = attr attr, 1 i32
    t4 = cast t3 to &Maybe<i32>.some
    t5 = attr t4, 0 i32
    t5 = 5 i32
    t6 = load attr
    a = t6
    declare b Maybe<i32>
    declare attr Maybe<i32>
    t7 = attr attr, 0 i32
    t7 = 1 i32
    t8 = attr attr, 1 i32
    t9 = cast t8 to &Maybe<i32>.none
    t10 = load attr
    b = t10
    t11 = attr a, 0 i32
    t12 = load t11
    if:
        t13 = eq t12, 0 i32
    then t13:
        t14 = attr a, 1 i32
        t15 = cast t14 to &Maybe<i32>.some
        declare n &i32
        t16 = attr t15, 0 i32
        n = t16
        t17 = array "a="
        t18 = load n
        t19 = load t18
        t20 = array "\n"
        t21 = format "%s%d%s", t17, t19, t20
        call io.out(t21)
        free t21
    elif:
        t22 = eq t12, 1 i32
    then t22:
        t23 = array "a=none\n"
        call io.out(t23)
    end
    t24 = attr b, 0 i32
    t25 = load t24
    if:
        t26 = eq t25, 0 i32
    then t26:
        t27 = attr b, 1 i32
        t28 = cast t27 to &Maybe<i32>.some
        declare n &i32
        t29 = attr t28, 0 i32
        n = t29
        t30 = array "b="
        t31 = load n
        t32 = load t31
        t33 = array "\n"
        t34 = format "%s%d%s", t30, t32, t33
        call io.out(t34)
        free t34
    elif:
        t35 = eq t25, 1 i32
    then t35:
        t36 = array "b=none\n"
        call io.out(t36)
    end
    t37 = array ""
    declare attr Maybe<i32>
    t38 = attr attr, 0 i32
    t38 = 0 i32
    t39 = attr attr, 1 i32
    t40 = cast t39 to &Maybe<i32>.some
    t41 = attr t40, 0 i32
    t41 = 7 i32
    t42 = load attr
    t43 = call take(t42)
    t44 = array "\n"
    t45 = format "%s%d%s", t37, t43, t44
    call io.out(t45)
    free t45
    declare m Maybe<i32>
    t46 = call make()
    m = t46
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
    t24 = ref t20
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t20 = t23
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = add t28, 1 i32
    t27 = t29
    t30 = ref value
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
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
    declare grown String[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof String
    t8 = call calloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof String
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

## 173 — infer: a Maybe from RHS instance

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<String>(data String[], size i32, capacity i32)
global os.argc i32
global os.argv Array<String>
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
    declare grown i8[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof i8
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
    struct Maybe<i32>.some(value i32)
    struct Maybe<i32>.none()
    spec Maybe<i32>(Maybe<i32>.some, Maybe<i32>.none)
    declare a Maybe<i32>
    declare attr Maybe<i32>
    t2 = attr attr, 0 i32
    t2 = 0 i32
    t3 = attr attr, 1 i32
    t4 = cast t3 to &Maybe<i32>.some
    t5 = attr t4, 0 i32
    t5 = 5 i32
    t6 = load attr
    a = t6
    t7 = attr a, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = attr a, 1 i32
        t11 = cast t10 to &Maybe<i32>.some
        declare n &i32
        t12 = attr t11, 0 i32
        n = t12
        t13 = array ""
        t14 = load n
        t15 = load t14
        t16 = array "\n"
        t17 = format "%s%d%s", t13, t15, t16
        call io.out(t17)
        free t17
    elif:
        t18 = eq t8, 1 i32
    then t18:
    end
    t19 = ref os.argv
    call operator.clean(t19)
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
    t24 = ref t20
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t20 = t23
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = add t28, 1 i32
    t27 = t29
    t30 = ref value
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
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
    declare grown String[]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof String
    t8 = call calloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load self
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = gt t12, 0 i32
    then t13:
        declare used u64
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = cast t16 to u64
        t18 = sizeof String
        t19 = mul t17, t18
        used = t19
        t20 = load grown
        t21 = cast t20 to i8[]
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = load t23
        t25 = cast t24 to i8[]
        t26 = load used
        t27 = call memcpy(t21, t25, t26)
    end
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = cast t30 to i8[]
    call free(t31)
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load grown
    t33 = t34
    t35 = load self
    t36 = attr t35, 2 i32
    t37 = load capacity
    t36 = t37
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
```

