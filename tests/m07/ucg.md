# m07 ucg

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
        t4 = array "after\n"
        t5 = call printf(t4)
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

