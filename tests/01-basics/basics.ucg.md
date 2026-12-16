# basics ucg

## 001 — variables: declare with a value

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    t0 = load a
    return t0
end
```

## 002 — variables: reassign

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    a = 20 i32
    t0 = load a
    return t0
end
```

## 003 — variables: use another variable

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare b i32
    t0 = load a
    t1 = mul t0, 2 i32
    b = t1
    t2 = load a
    t3 = load b
    t4 = add t2, t3
    a = t4
    t5 = load a
    return t5
end
```

## 004 — variables: compound assignment

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare b i32
    t0 = load a
    t1 = mul t0, 2 i32
    b = t1
    t2 = load a
    t3 = load b
    t4 = add t2, t3
    a = t4
    t5 = load a
    t6 = add t5, 5 i32
    a = t6
    t7 = load a
    t8 = sub t7, 3 i32
    a = t8
    t9 = load a
    t10 = mul t9, 2 i32
    a = t10
    t11 = load a
    t12 = div t11, 4 i32
    a = t12
    t13 = load a
    t14 = mod t13, 5 i32
    a = t14
    t15 = load a
    t16 = load b
    t17 = add t15, t16
    return t17
end
```

## 005 — variables: declare variable

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    a = 20 i32
    return 0 i32
end
```

## 006 — array: declarations without a value start at zero

```ucg
fn main() i32:
    declare x i32
    declare b u1
    declare c i8
    if:
        t0 = load b
        t1 = load c
        t2 = nq t1, 0 i8
        t3 = or t0, t2
    then t3:
        return 1 i32
    end
    t4 = load x
    return t4
end
```

## 007 — bool: a bool variable

```ucg
fn main() i32:
    declare flag u1
    flag = 1 u1
    if:
        t0 = load flag
    then t0:
        return 1 i32
    end
    return 0 i32
end
```

## 008 — bool: False skips the branch

```ucg
fn main() i32:
    declare flag u1
    flag = 0 u1
    if:
        t0 = load flag
    then t0:
        return 1 i32
    end
    return 0 i32
end
```

## 009 — bool: a comparison stored in a bool, reassigned

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare big u1
    t0 = load a
    t1 = gt t0, 3 i32
    big = t1
    declare n i32
    n = 0 i32
    if:
        t2 = load big
    then t2:
        t3 = load n
        t4 = add t3, 1 i32
        n = t4
    end
    t5 = load a
    t6 = gt t5, 9 i32
    big = t6
    if:
        t7 = load big
    then t7:
        t8 = load n
        t9 = add t8, 10 i32
        n = t9
    end
    big = 0 u1
    if:
        t10 = load big
    then t10:
        t11 = load n
        t12 = add t11, 100 i32
        n = t12
    end
    if:
        t13 = load big
        t14 = eq t13, 0 u1
    then t14:
        t15 = load n
        t16 = add t15, 1 i32
        n = t16
    end
    t17 = load n
    return t17
end
```

## 010 — bool: bool parameters and return values

```ucg
fn is_even(n i32) u1:
    t0 = load n
    t1 = mod t0, 2 i32
    t2 = eq t1, 0 i32
    return t2
end
fn both(a u1, b u1) u1:
    t0 = load a
    t1 = load b
    t2 = and t0, t1
    return t2
end
fn main() i32:
    declare n i32
    n = 0 i32
    if:
        t0 = call is_even(4 i32)
    then t0:
        t1 = load n
        t2 = add t1, 1 i32
        n = t2
    end
    if:
        t3 = call is_even(2 i32)
        t4 = call is_even(6 i32)
        t5 = call both(t3, t4)
    then t5:
        t6 = load n
        t7 = add t6, 2 i32
        n = t7
    end
    if:
        t8 = call is_even(2 i32)
        t9 = call is_even(7 i32)
        t10 = call both(t8, t9)
    then t10:
        t11 = load n
        t12 = add t11, 10 i32
        n = t12
    end
    t13 = load n
    return t13
end
```

## 011 — bool: or between bool variables

```ucg
fn main() i32:
    declare a u1
    a = 0 u1
    declare b u1
    b = 1 u1
    declare n i32
    n = 0 i32
    if:
        t0 = load a
        t1 = load b
        t2 = or t0, t1
    then t2:
        t3 = load n
        t4 = add t3, 5 i32
        n = t4
    end
    if:
        t5 = load a
        t6 = load b
        t7 = and t5, t6
    then t7:
        t8 = load n
        t9 = add t8, 50 i32
        n = t9
    end
    t10 = load n
    return t10
end
```

## 012 — bool: a bool as a while condition

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare going u1
    going = 1 u1
    while:
        t0 = load going
    then t0:
        t1 = load i
        t2 = add t1, 1 i32
        i = t2
        t3 = load i
        t4 = lt t3, 4 i32
        going = t4
    end
    t5 = load i
    return t5
end
```

## 013 — bool: a bool default value is False

```ucg
fn main() i32:
    declare flag u1
    if:
        t0 = load flag
    then t0:
        return 1 i32
    end
    return 7 i32
end
```

## 015 — char: print chars

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare c1 i8
    c1 = 97 i8
    declare c2 i8
    c2 = 98 i8
    t0 = array "%c %c\n"
    t1 = load c1
    t2 = cast t1 to i32
    t3 = load c2
    t4 = cast t3 to i32
    t5 = call printf(t0, t2, t4)
    return 0 i32
end
```

## 016 — char: compare chars

```ucg
fn main() i32:
    declare c i8
    c = 120 i8
    declare n i32
    n = 0 i32
    if:
        t0 = load c
        t1 = eq t0, 120 i8
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
    end
    if:
        t4 = load c
        t5 = nq t4, 121 i8
    then t5:
        t6 = load n
        t7 = add t6, 1 i32
        n = t7
    end
    if:
        t8 = load c
        t9 = eq t8, 122 i8
    then t9:
        t10 = load n
        t11 = add t10, 10 i32
        n = t11
    end
    t12 = load n
    return t12
end
```

## 017 — char: order of chars

```ucg
fn main() i32:
    declare c i8
    c = 109 i8
    declare n i32
    n = 0 i32
    if:
        t0 = load c
        t1 = gt t0, 97 i8
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
    end
    if:
        t4 = load c
        t5 = lt t4, 122 i8
    then t5:
        t6 = load n
        t7 = add t6, 1 i32
        n = t7
    end
    if:
        t8 = load c
        t9 = ge t8, 109 i8
        t10 = load c
        t11 = le t10, 109 i8
        t12 = and t9, t11
    then t12:
        t13 = load n
        t14 = add t13, 1 i32
        n = t14
    end
    t15 = load n
    return t15
end
```

## 018 — char: escaped chars

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare nl i8
    nl = 10 i8
    declare tab i8
    tab = 9 i8
    t0 = array "[%c]\n"
    t1 = load nl
    t2 = cast t1 to i32
    t3 = call printf(t0, t2)
    t4 = array "[%c]\n"
    t5 = load tab
    t6 = cast t5 to i32
    t7 = call printf(t4, t6)
    t8 = array "[%c] [%c]\n"
    t9 = cast 39 i8 to i32
    t10 = cast 92 i8 to i32
    t11 = call printf(t8, t9, t10)
    return 0 i32
end
```

## 019 — char: reassign a char

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare c i8
    c = 112 i8
    c = 113 i8
    t0 = array "%c\n"
    t1 = load c
    t2 = cast t1 to i32
    t3 = call printf(t0, t2)
    return 0 i32
end
```

## 020 — char: char parameter and return value

```ucg
proto printf(fmt i8[], ...) i32
fn answer(yes u1) i8:
    if:
        t0 = load yes
    then t0:
        return 89 i8
    end
    return 78 i8
end
fn show(c i8) void:
    t0 = array "%c"
    t1 = load c
    t2 = cast t1 to i32
    t3 = call printf(t0, t2)
    return
end
fn main() i32:
    t0 = call answer(1 u1)
    call show(t0)
    t1 = array " "
    t2 = call printf(t1)
    t3 = call answer(0 u1)
    call show(t3)
    t4 = array "\n"
    t5 = call printf(t4)
    return 0 i32
end
```

## 021 — char: a char decides a loop

```ucg
fn main() i32:
    declare c i8
    c = 97 i8
    declare n i32
    n = 0 i32
    while:
        t0 = load c
        t1 = nq t0, 101 i8
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
        if:
            t4 = load n
            t5 = eq t4, 1 i32
        then t5:
            c = 98 i8
        elif:
            t6 = load n
            t7 = eq t6, 2 i32
        then t7:
            c = 99 i8
        elif:
            t8 = load n
            t9 = eq t8, 3 i32
        then t9:
            c = 100 i8
        else:
            c = 101 i8
        end
    end
    t10 = load n
    return t10
end
```

## 022 — char: default value of a char is '\0'

```ucg
fn main() i32:
    declare c i8
    if:
        t0 = load c
        t1 = eq t0, 0 i8
    then t1:
        return 1 i32
    end
    return 0 i32
end
```

## 023 — char: declaring char/i8 variable

```ucg
proto exit(code i32) void
fn main() i32:
    declare c1 i8
    c1 = 97 i8
    declare c2 i8
    c2 = 98 i8
    return 0 i32
end
```

## 024 — if: if / elif / else chain

```ucg
fn grade(n i32) i32:
    if:
        t0 = load n
        t1 = lt t0, 10 i32
    then t1:
        return 1 i32
    elif:
        t2 = load n
        t3 = lt t2, 20 i32
    then t3:
        return 2 i32
    else:
        return 3 i32
    end
    return 0 i32
end
fn main() i32:
    t0 = call grade(5 i32)
    t1 = mul t0, 100 i32
    t2 = call grade(15 i32)
    t3 = mul t2, 10 i32
    t4 = add t1, t3
    t5 = call grade(25 i32)
    t6 = add t4, t5
    return t6
end
```

## 025 — if: every comparison

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare n i32
    n = 0 i32
    if:
        t0 = load a
        t1 = eq t0, 5 i32
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
    end
    if:
        t4 = load a
        t5 = nq t4, 4 i32
    then t5:
        t6 = load n
        t7 = add t6, 1 i32
        n = t7
    end
    if:
        t8 = load a
        t9 = lt t8, 6 i32
    then t9:
        t10 = load n
        t11 = add t10, 1 i32
        n = t11
    end
    if:
        t12 = load a
        t13 = le t12, 5 i32
    then t13:
        t14 = load n
        t15 = add t14, 1 i32
        n = t15
    end
    if:
        t16 = load a
        t17 = gt t16, 4 i32
    then t17:
        t18 = load n
        t19 = add t18, 1 i32
        n = t19
    end
    if:
        t20 = load a
        t21 = ge t20, 5 i32
    then t21:
        t22 = load n
        t23 = add t22, 1 i32
        n = t23
    end
    if:
        t24 = load a
        t25 = gt t24, 5 i32
    then t25:
        t26 = load n
        t27 = add t26, 100 i32
        n = t27
    end
    t28 = load n
    return t28
end
```

## 026 — if: and / or

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare n i32
    n = 0 i32
    if:
        t0 = load a
        t1 = gt t0, 1 i32
        t2 = load a
        t3 = lt t2, 10 i32
        t4 = and t1, t3
    then t4:
        t5 = load n
        t6 = add t5, 1 i32
        n = t6
    end
    if:
        t7 = load a
        t8 = lt t7, 1 i32
        t9 = load a
        t10 = eq t9, 5 i32
        t11 = or t8, t10
    then t11:
        t12 = load n
        t13 = add t12, 10 i32
        n = t13
    end
    if:
        t14 = load a
        t15 = lt t14, 1 i32
        t16 = load a
        t17 = eq t16, 5 i32
        t18 = and t15, t17
    then t18:
        t19 = load n
        t20 = add t19, 100 i32
        n = t20
    end
    t21 = load n
    return t21
end
```

## 027 — if: body on the same line

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare n i32
    n = 0 i32
    if:
        t0 = load a
        t1 = gt t0, 3 i32
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
    end
    if:
        t4 = load a
        t5 = gt t4, 9 i32
    then t5:
        t6 = load n
        t7 = add t6, 10 i32
        n = t7
    end
    if:
        t8 = load a
        t9 = eq t8, 5 i32
    then t9:
        t10 = load n
        t11 = add t10, 2 i32
        n = t11
    end
    t12 = load n
    return t12
end
```

## 028 — if: nested ifs

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare b i32
    b = 7 i32
    if:
        t0 = load a
        t1 = eq t0, 5 i32
    then t1:
        if:
            t2 = load b
            t3 = eq t2, 7 i32
        then t3:
            return 1 i32
        end
        return 2 i32
    end
    return 3 i32
end
```

## 029 — if: no branch taken: code after the if runs

```ucg
fn main() i32:
    declare a i32
    a = 1 i32
    if:
        t0 = load a
        t1 = eq t0, 2 i32
    then t1:
        a = 100 i32
    elif:
        t2 = load a
        t3 = eq t2, 3 i32
    then t3:
        a = 200 i32
    end
    t4 = load a
    t5 = add t4, 8 i32
    return t5
end
```

## 030 — if: recursion

```ucg
fn fact(n i32) i32:
    if:
        t0 = load n
        t1 = le t0, 1 i32
    then t1:
        return 1 i32
    end
    t2 = load n
    t3 = load n
    t4 = sub t3, 1 i32
    t5 = call fact(t4)
    t6 = mul t2, t5
    return t6
end
fn main() i32:
    t0 = call fact(5 i32)
    return t0
end
```

## 031 — if: a variable declared in a block

```ucg
fn main() i32:
    declare a i32
    a = 1 i32
    if:
        t0 = load a
        t1 = eq t0, 1 i32
    then t1:
        declare b i32
        b = 2 i32
        t2 = load a
        t3 = load b
        t4 = add t2, t3
        a = t4
    end
    t5 = load a
    return t5
end
```

## 032 — if: basic if

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    if:
        t0 = load a
        t1 = lt t0, 1 i32
    then t1:
        return 1 i32
    end
    return 2 i32
end
```

## 033 — if: basic if/elif/else chain

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    if:
        t0 = load a
        t1 = lt t0, 1 i32
    then t1:
        return 1 i32
    elif:
        t2 = load a
        t3 = lt t2, 2 i32
    then t3:
        return 2 i32
    else:
        return 3 i32
    end
    t4 = load a
    return t4
end
```

## 034 — if: ifs with comparision operators

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare n i32
    n = 0 i32
    if:
        t0 = load a
        t1 = gt t0, 3 i32
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
    end
    if:
        t4 = load a
        t5 = gt t4, 5 i32
    then t5:
        t6 = load n
        t7 = add t6, 10 i32
        n = t7
    end
    if:
        t8 = load a
        t9 = lt t8, 6 i32
    then t9:
        t10 = load n
        t11 = add t10, 1 i32
        n = t11
    end
    if:
        t12 = load a
        t13 = lt t12, 5 i32
    then t13:
        t14 = load n
        t15 = add t14, 10 i32
        n = t15
    end
    if:
        t16 = load a
        t17 = ge t16, 5 i32
    then t17:
        t18 = load n
        t19 = add t18, 1 i32
        n = t19
    end
    if:
        t20 = load a
        t21 = ge t20, 6 i32
    then t21:
        t22 = load n
        t23 = add t22, 10 i32
        n = t23
    end
    if:
        t24 = load a
        t25 = le t24, 5 i32
    then t25:
        t26 = load n
        t27 = add t26, 1 i32
        n = t27
    end
    if:
        t28 = load a
        t29 = le t28, 4 i32
    then t29:
        t30 = load n
        t31 = add t30, 10 i32
        n = t31
    end
    if:
        t32 = load a
        t33 = eq t32, 5 i32
    then t33:
        t34 = load n
        t35 = add t34, 1 i32
        n = t35
    end
    if:
        t36 = load a
        t37 = eq t36, 4 i32
    then t37:
        t38 = load n
        t39 = add t38, 10 i32
        n = t39
    end
    if:
        t40 = load a
        t41 = nq t40, 4 i32
    then t41:
        t42 = load n
        t43 = add t42, 1 i32
        n = t43
    end
    if:
        t44 = load a
        t45 = nq t44, 5 i32
    then t45:
        t46 = load n
        t47 = add t46, 10 i32
        n = t47
    end
    t48 = load n
    return t48
end
```

## 035 — if: nested ifs

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare b i32
    b = 7 i32
    if:
        t0 = load a
        t1 = eq t0, 5 i32
    then t1:
        if:
            t2 = load b
            t3 = eq t2, 7 i32
        then t3:
            return 1 i32
        end
        return 2 i32
    end
    return 3 i32
end
```

## 036 — if: logic operators and/or

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    if:
        t0 = load a
        t1 = gt t0, 1 i32
        t2 = load a
        t3 = lt t2, 10 i32
        t4 = and t1, t3
    then t4:
        return 1 i32
    end
    return 0 i32
end
```

## 037 — while: count to 10

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    while:
        t0 = load a
        t1 = lt t0, 10 i32
    then t1:
        t2 = load a
        t3 = add t2, 1 i32
        a = t3
    end
    t4 = load a
    return t4
end
```

## 038 — while: break

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    while:
        t0 = load a
        t1 = lt t0, 10 i32
    then t1:
        if:
            t2 = load a
            t3 = eq t2, 3 i32
        then t3:
            break
        end
        t4 = load a
        t5 = add t4, 1 i32
        a = t5
    end
    t6 = load a
    return t6
end
```

## 039 — while: continue

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare sum i32
    sum = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 10 i32
    then t1:
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
        if:
            t4 = load i
            t5 = mod t4, 2 i32
            t6 = eq t5, 0 i32
        then t6:
            continue
        end
        t7 = load i
        t8 = load sum
        t9 = add t8, t7
        sum = t9
    end
    t10 = load sum
    return t10
end
```

## 040 — while: nested loops

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare c i32
    c = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        declare j i32
        j = 0 i32
        while:
            t2 = load j
            t3 = lt t2, 4 i32
        then t3:
            t4 = load c
            t5 = add t4, 1 i32
            c = t5
            t6 = load j
            t7 = add t6, 1 i32
            j = t7
        end
        t8 = load i
        t9 = add t8, 1 i32
        i = t9
    end
    t10 = load c
    return t10
end
```

## 041 — while: break leaves only the inner loop

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare c i32
    c = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        while:
            t2 = load c
            t3 = lt t2, 100 i32
        then t3:
            t4 = load c
            t5 = add t4, 1 i32
            c = t5
            break
        end
        t6 = load i
        t7 = add t6, 1 i32
        i = t7
    end
    t8 = load c
    return t8
end
```

## 042 — while: continue in the inner loop

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare c i32
    c = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        declare j i32
        j = 0 i32
        while:
            t2 = load j
            t3 = lt t2, 4 i32
        then t3:
            t4 = load j
            t5 = add t4, 1 i32
            j = t5
            if:
                t6 = load j
                t7 = mod t6, 2 i32
                t8 = eq t7, 0 i32
            then t8:
                continue
            end
            t9 = load c
            t10 = add t9, 1 i32
            c = t10
        end
        t11 = load i
        t12 = add t11, 1 i32
        i = t12
    end
    t13 = load c
    return t13
end
```

## 043 — while: return from inside a loop

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 100 i32
    then t1:
        if:
            t2 = load i
            t3 = eq t2, 7 i32
        then t3:
            t4 = load i
            return t4
        end
        t5 = load i
        t6 = add t5, 1 i32
        i = t6
    end
    return 0 i32
end
```

## 044 — while: loop that never runs

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    while:
        t0 = load a
        t1 = lt t0, 0 i32
    then t1:
        a = 100 i32
    end
    t2 = load a
    return t2
end
```

## 045 — while: loop in a function, called from main

```ucg
fn sum_to(n i32) i32:
    declare total i32
    total = 0 i32
    declare i i32
    i = 1 i32
    while:
        t0 = load i
        t1 = load n
        t2 = le t0, t1
    then t2:
        t3 = load i
        t4 = load total
        t5 = add t4, t3
        total = t5
        t6 = load i
        t7 = add t6, 1 i32
        i = t7
    end
    t8 = load total
    return t8
end
fn main() i32:
    t0 = call sum_to(10 i32)
    return t0
end
```

## 046 — while: basic while loop

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    while:
        t0 = load a
        t1 = lt t0, 10 i32
    then t1:
        t2 = load a
        t3 = add t2, 1 i32
        a = t3
    end
    t4 = load a
    return t4
end
```

## 047 — while: break

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    while:
        t0 = load a
        t1 = lt t0, 10 i32
    then t1:
        if:
            t2 = load a
            t3 = eq t2, 3 i32
        then t3:
            break
        end
        t4 = load a
        t5 = add t4, 1 i32
        a = t5
    end
    t6 = load a
    return t6
end
```

## 048 — while: continue

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    while:
        t0 = load a
        t1 = lt t0, 10 i32
    then t1:
        if:
            t2 = load a
            t3 = eq t2, 3 i32
        then t3:
            t4 = load a
            t5 = add t4, 2 i32
            a = t5
            continue
        end
        t6 = load a
        t7 = add t6, 1 i32
        a = t7
    end
    t8 = load a
    return t8
end
```

## 049 — while: nested whiles

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare c i32
    c = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        while:
        then 1 u1:
            t2 = load c
            t3 = add t2, 1 i32
            c = t3
            break
        end
        t4 = load i
        t5 = add t4, 1 i32
        i = t5
    end
    t6 = load c
    return t6
end
```

## 050 — while: get crazy

```ucg
fn main() i32:
    declare i i32
    i = 0 i32
    declare c i32
    c = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        declare j i32
        j = 0 i32
        while:
            t2 = load j
            t3 = lt t2, 4 i32
        then t3:
            t4 = load c
            t5 = add t4, 1 i32
            c = t5
            t6 = load j
            t7 = add t6, 1 i32
            j = t7
        end
        t8 = load i
        t9 = add t8, 1 i32
        i = t9
    end
    t10 = load c
    return t10
end
```

## 051 — function: parameters and calls

```ucg
fn square(x i32) i32:
    t0 = load x
    t1 = load x
    t2 = mul t0, t1
    return t2
end
fn add(a i32, b i32) i32:
    t0 = load a
    t1 = load b
    t2 = add t0, t1
    return t2
end
fn main() i32:
    t0 = call square(3 i32)
    t1 = call square(4 i32)
    t2 = call add(t0, t1)
    return t2
end
```

## 052 — function: call before the definition

```ucg
fn main() i32:
    t0 = call later(2 i32)
    return t0
end
fn later(n i32) i32:
    t0 = load n
    t1 = mul t0, 9 i32
    return t1
end
```

## 053 — function: nested calls

```ucg
fn inc(x i32) i32:
    t0 = load x
    t1 = add t0, 1 i32
    return t1
end
fn main() i32:
    t0 = call inc(0 i32)
    t1 = call inc(t0)
    t2 = call inc(t1)
    return t2
end
```

## 054 — function: a parameter is a copy

```ucg
fn bump(x i32) i32:
    t0 = load x
    t1 = add t0, 1 i32
    x = t1
    t2 = load x
    return t2
end
fn main() i32:
    declare a i32
    a = 5 i32
    declare b i32
    t0 = load a
    t1 = call bump(t0)
    b = t1
    t2 = load a
    t3 = mul t2, 10 i32
    t4 = load b
    t5 = add t3, t4
    return t5
end
```

## 055 — function: call result in a variable

```ucg
fn twice(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    declare a i32
    t0 = call twice(3 i32)
    a = t0
    declare b i32
    t1 = load a
    t2 = call twice(t1)
    t3 = add t2, 2 i32
    b = t3
    t4 = load b
    return t4
end
```

## 056 — function: void function and bare return

```ucg
fn nothing() void:
    return
end
fn main() i32:
    call nothing()
    return 4 i32
end
```

## 057 — function: function inside a function

```ucg
fn main() i32:
    t0 = call main.help()
    return t0
end
fn main.help() i32:
    return 7 i32
end
```

## 058 — function: calling function before declaration

```ucg
fn main() i32:
    t0 = call later()
    return t0
end
fn later() i32:
    return 9 i32
end
```

## 059 — function: math op on functions

```ucg
fn square(x i32) i32:
    t0 = load x
    t1 = load x
    t2 = mul t0, t1
    return t2
end
fn main() i32:
    t0 = call square(3 i32)
    t1 = call square(4 i32)
    t2 = add t0, t1
    return t2
end
```

## 060 — function: bare return in a void function

```ucg
fn foo(a i32) void:
    return
end
fn foo(a u1) void:
    return
end
fn main() i32:
    call foo(1 i32)
    call foo(1 u1)
    return 7 i32
end
```

## 061 — proto: printf with a number

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "hello %d\n"
    t1 = call printf(t0, 42 i32)
    return 0 i32
end
```

## 062 — proto: several extra arguments

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    t0 = array "%d + %d = %d\n"
    t1 = load a
    t2 = load b
    t3 = load a
    t4 = load b
    t5 = add t3, t4
    t6 = call printf(t0, t1, t2, t5)
    return 0 i32
end
```

## 063 — proto: exit from C

```ucg
proto exit(code i32) void
fn main() i32:
    call exit(10 i32)
    return 0 i32
end
```

## 064 — proto: escapes

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "a\tb\n"
    t1 = call printf(t0)
    t2 = array "\"quoted\" \\ done\n"
    t3 = call printf(t2)
    return 0 i32
end
```

## 065 — proto: printf returns how many chars it wrote

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "abc"
    t1 = call printf(t0)
    return t1
end
```

## 066 — proto: printf in a loop

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = array "%d"
        t3 = load i
        t4 = call printf(t2, t3)
        if:
            t5 = load i
            t6 = lt t5, 2 i32
        then t6:
            t7 = array " "
            t8 = call printf(t7)
        end
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = array "\n"
    t12 = call printf(t11)
    return 0 i32
end
```

## 067 — proto: proto function

```ucg
proto exit(code i32) void
fn main() i32:
    call exit(10 i32)
    return 0 i32
end
```

## 068 — proto: escaped characters

```ucg
proto printf(s i8[], ...) void
fn main() i32:
    t0 = array "tab\there\n"
    call printf(t0)
    return 0 i32
end
```

## 069 — global scope: a global variable changed by a function

```ucg
global count i32
fn tick() void:
    t0 = load count
    t1 = add t0, 1 i32
    count = t1
    return
end
fn main() i32:
    count = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 4 i32
    then t1:
        call tick()
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
    end
    t4 = load count
    return t4
end
```

## 070 — crazy: mutual recursion, used before it's declared

```ucg
fn is_even(n i32) u1:
    if:
        t0 = load n
        t1 = eq t0, 0 i32
    then t1:
        return 1 u1
    end
    t2 = load n
    t3 = sub t2, 1 i32
    t4 = call is_odd(t3)
    return t4
end
fn is_odd(n i32) u1:
    if:
        t0 = load n
        t1 = eq t0, 0 i32
    then t1:
        return 0 u1
    end
    t2 = load n
    t3 = sub t2, 1 i32
    t4 = call is_even(t3)
    return t4
end
fn main() i32:
    declare r i32
    r = 0 i32
    if:
        t0 = call is_even(10 i32)
    then t0:
        t1 = load r
        t2 = add t1, 1 i32
        r = t2
    end
    if:
        t3 = call is_odd(7 i32)
    then t3:
        t4 = load r
        t5 = add t4, 2 i32
        r = t5
    end
    if:
        t6 = call is_even(3 i32)
    then t6:
        t7 = load r
        t8 = add t7, 4 i32
        r = t8
    end
    t9 = load r
    return t9
end
```

## 071 — crazy: gcd, printf with many arguments

```ucg
proto printf(fmt i8[], ...) i32
fn gcd(a i32, b i32) i32:
    if:
        t0 = load b
        t1 = eq t0, 0 i32
    then t1:
        t2 = load a
        return t2
    end
    t3 = load b
    t4 = load a
    t5 = load b
    t6 = mod t4, t5
    t7 = call gcd(t3, t6)
    return t7
end
fn main() i32:
    declare x i32
    t0 = call gcd(84 i32, 36 i32)
    x = t0
    declare y i32
    t1 = call gcd(17 i32, 5 i32)
    y = t1
    t2 = array "%d %d %d\n"
    t3 = load x
    t4 = load y
    t5 = load x
    t6 = call gcd(t5, 4 i32)
    t7 = call printf(t2, t3, t4, t6)
    t8 = load x
    t9 = load y
    t10 = add t8, t9
    return t10
end
```

## 072 — crazy: collatz: a parameter changed in a loop

```ucg
fn steps(n i32) i32:
    declare c i32
    c = 0 i32
    while:
        t0 = load n
        t1 = nq t0, 1 i32
    then t1:
        if:
            t2 = load n
            t3 = mod t2, 2 i32
            t4 = eq t3, 0 i32
        then t4:
            t5 = load n
            t6 = div t5, 2 i32
            n = t6
        else:
            t7 = load n
            t8 = mul t7, 3 i32
            t9 = add t8, 1 i32
            n = t9
        end
        t10 = load c
        t11 = add t10, 1 i32
        c = t11
    end
    t12 = load c
    return t12
end
fn main() i32:
    t0 = call steps(27 i32)
    return t0
end
```

## 073 — crazy: the 20th prime: continue, break, a bool function

```ucg
fn is_prime(n i32) u1:
    if:
        t0 = load n
        t1 = lt t0, 2 i32
    then t1:
        return 0 u1
    end
    declare d i32
    d = 2 i32
    while:
        t2 = load d
        t3 = load d
        t4 = mul t2, t3
        t5 = load n
        t6 = le t4, t5
    then t6:
        if:
            t7 = load n
            t8 = load d
            t9 = mod t7, t8
            t10 = eq t9, 0 i32
        then t10:
            return 0 u1
        end
        t11 = load d
        t12 = add t11, 1 i32
        d = t12
    end
    return 1 u1
end
fn main() i32:
    declare count i32
    count = 0 i32
    declare n i32
    n = 0 i32
    while:
        t0 = load n
        t1 = lt t0, 100 i32
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        n = t3
        if:
            t4 = load n
            t5 = call is_prime(t4)
            t6 = eq t5, 0 u1
        then t6:
            continue
        end
        t7 = load count
        t8 = add t7, 1 i32
        count = t8
        if:
            t9 = load count
            t10 = eq t9, 20 i32
        then t10:
            break
        end
    end
    t11 = load n
    return t11
end
```

## 074 — crazy: return from two nested loops

```ucg
fn main() i32:
    declare i i32
    i = 1 i32
    while:
        t0 = load i
        t1 = lt t0, 20 i32
    then t1:
        declare j i32
        t2 = load i
        j = t2
        while:
            t3 = load j
            t4 = lt t3, 20 i32
        then t4:
            if:
                t5 = load i
                t6 = load j
                t7 = mul t5, t6
                t8 = eq t7, 42 i32
                t9 = load i
                t10 = load j
                t11 = add t9, t10
                t12 = eq t11, 13 i32
                t13 = and t8, t12
            then t13:
                t14 = load i
                t15 = mul t14, 10 i32
                t16 = load j
                t17 = add t15, t16
                return t17
            end
            t18 = load j
            t19 = add t18, 1 i32
            j = t19
        end
        t20 = load i
        t21 = add t20, 1 i32
        i = t21
    end
    return 0 i32
end
```

## 075 — crazy: operator precedence soup

```ucg
fn main() i32:
    declare a i32
    t0 = mul 2 i32, 3 i32
    t1 = add 1 i32, t0
    t2 = div 4 i32, 2 i32
    t3 = mod t2, 3 i32
    t4 = sub t1, t3
    a = t4
    declare b i32
    t5 = add 1 i32, 2 i32
    t6 = div 4 i32, 2 i32
    t7 = sub 3 i32, t6
    t8 = mul t5, t7
    t9 = mod t8, 3 i32
    b = t9
    declare c i32
    t10 = sub 10 i32, 3 i32
    t11 = sub t10, 2 i32
    c = t11
    declare d i32
    t12 = div 100 i32, 10 i32
    t13 = div t12, 5 i32
    d = t13
    t14 = load a
    t15 = mul t14, 40 i32
    t16 = load b
    t17 = mul t16, 7 i32
    t18 = add t15, t17
    t19 = load c
    t20 = mul t19, 3 i32
    t21 = add t18, t20
    t22 = load d
    t23 = add t21, t22
    return t23
end
```

## 076 — crazy: negative numbers: signed / and %

```ucg
fn main() i32:
    declare a i32
    t0 = div -7 i32, 2 i32
    a = t0
    declare b i32
    t1 = mod -7 i32, 3 i32
    b = t1
    declare c i32
    t2 = load a
    t3 = load b
    t4 = mul t2, t3
    t5 = sub 0 i32, t4
    c = t5
    declare d i32
    t6 = neg -5 i32
    d = t6
    t7 = load a
    t8 = load b
    t9 = add t7, t8
    t10 = load c
    t11 = add t9, t10
    t12 = load d
    t13 = add t11, t12
    t14 = add t13, 100 i32
    return t14
end
```

## 077 — crazy: ackermann: deep recursion, a call as an argument

```ucg
fn ack(m i32, n i32) i32:
    if:
        t0 = load m
        t1 = eq t0, 0 i32
    then t1:
        t2 = load n
        t3 = add t2, 1 i32
        return t3
    end
    if:
        t4 = load n
        t5 = eq t4, 0 i32
    then t5:
        t6 = load m
        t7 = sub t6, 1 i32
        t8 = call ack(t7, 1 i32)
        return t8
    end
    t9 = load m
    t10 = sub t9, 1 i32
    t11 = load m
    t12 = load n
    t13 = sub t12, 1 i32
    t14 = call ack(t11, t13)
    t15 = call ack(t10, t14)
    return t15
end
fn main() i32:
    t0 = call ack(3 i32, 3 i32)
    return t0
end
```

## 078 — crazy: one name declared in sibling blocks

```ucg
fn main() i32:
    declare x i32
    x = 1 i32
    declare r i32
    r = 0 i32
    if:
        t0 = load x
        t1 = eq t0, 1 i32
    then t1:
        declare y i32
        y = 10 i32
        t2 = load y
        t3 = load r
        t4 = add t3, t2
        r = t4
    end
    if:
        t5 = load x
        t6 = eq t5, 1 i32
    then t6:
        declare y i32
        y = 20 i32
        t7 = load y
        t8 = load r
        t9 = add t8, t7
        r = t9
    end
    declare i i32
    i = 0 i32
    while:
        t10 = load i
        t11 = lt t10, 2 i32
    then t11:
        declare z i32
        t12 = load i
        t13 = mul t12, 100 i32
        z = t13
        t14 = load z
        t15 = load r
        t16 = add t15, t14
        r = t16
        t17 = load i
        t18 = add t17, 1 i32
        i = t18
    end
    t19 = load r
    return t19
end
```

## 079 — crazy: script: a global counts recursive calls

```ucg
global calls i32
global r i32
proto printf(fmt i8[], ...) i32
fn fib(n i32) i32:
    t0 = load calls
    t1 = add t0, 1 i32
    calls = t1
    if:
        t2 = load n
        t3 = lt t2, 2 i32
    then t3:
        t4 = load n
        return t4
    end
    t5 = load n
    t6 = sub t5, 1 i32
    t7 = call fib(t6)
    t8 = load n
    t9 = sub t8, 2 i32
    t10 = call fib(t9)
    t11 = add t7, t10
    return t11
end
fn main() i32:
    calls = 0 i32
    t0 = call fib(10 i32)
    r = t0
    t1 = array "%d %d\n"
    t2 = load r
    t3 = load calls
    t4 = call printf(t1, t2, t3)
    t5 = load calls
    return t5
end
```

## 080 — crazy: script: nested loops with continue and break at file level

```ucg
global found i32
global i i32
fn main() i32:
    found = -1 i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 10 i32
    then t1:
        t2 = load i
        t3 = add t2, 1 i32
        i = t3
        if:
            t4 = load i
            t5 = mod t4, 2 i32
            t6 = eq t5, 0 i32
        then t6:
            continue
        end
        declare j i32
        j = 0 i32
        while:
            t7 = load j
            t8 = lt t7, 10 i32
        then t8:
            if:
                t9 = load i
                t10 = load j
                t11 = mul t9, t10
                t12 = eq t11, 21 i32
            then t12:
                t13 = load i
                t14 = mul t13, 10 i32
                t15 = load j
                t16 = add t14, t15
                found = t16
                break
            end
            t17 = load j
            t18 = add t17, 1 i32
            j = t18
        end
        if:
            t19 = load found
            t20 = nq t19, -1 i32
        then t20:
            break
        end
    end
    t21 = load found
    return t21
end
```

## 081 — if: inline statement, else on the same line

```ucg
fn main() i32:
    declare x i32
    x = 5 i32
    declare y i32
    y = 0 i32
    if:
        t0 = load x
        t1 = eq t0, 30 i32
    then t1:
        y = 0 i32
    else:
        y = 100 i32
    end
    t2 = load y
    return t2
end
```

## 082 — if: an if as the returned value

```ucg
fn main() i32:
    declare b i32
    b = 10 i32
    declare if.3 i32
    if:
        t0 = load b
        t1 = eq t0, 10 i32
    then t1:
        if.3 = 12 i32
    else:
        if.3 = 15 i32
    end
    t2 = load if.3
    return t2
end
```

## 083 — if: an if value with elif

```ucg
fn main() i32:
    declare a i32
    a = 0 i32
    declare b i32
    b = 1 i32
    declare x i32
    declare if.6 i32
    if:
        t0 = load a
        t1 = eq t0, 1 i32
    then t1:
        if.6 = 1 i32
    elif:
        t2 = load b
        t3 = eq t2, 1 i32
    then t3:
        if.6 = 2 i32
    else:
        if.6 = 3 i32
    end
    t4 = load if.6
    x = t4
    t5 = load x
    return t5
end
```

## 084 — if: an if used as a value needs an else

```ucg
```

## 085 — while: inline loop body

```ucg
fn main() i32:
    declare n i32
    n = 5 i32
    while:
        t0 = load n
        t1 = gt t0, 0 i32
    then t1:
        t2 = load n
        t3 = sub t2, 1 i32
        n = t3
    end
    t4 = load n
    t5 = add t4, 7 i32
    return t5
end
```

## 086 — operator: arithmetic with precedence (2*3 + 20/4 - 1)

```ucg
fn main() i32:
    t0 = mul 2 i32, 3 i32
    t1 = div 20 i32, 4 i32
    t2 = add t0, t1
    t3 = sub t2, 1 i32
    return t3
end
```

## 087 — operator: reassign an existing variable (2*10 + 3)

```ucg
fn main() i32:
    declare a i32
    a = 2 i32
    t0 = load a
    t1 = mul t0, 10 i32
    t2 = add t1, 3 i32
    a = t2
    t3 = load a
    return t3
end
```

## 088 — operator: modulo

```ucg
fn main() i32:
    t0 = mod 17 i32, 5 i32
    return t0
end
```

## 089 — operator: comparisons produce bools (with precedence)

```ucg
fn main() i32:
    declare a i32
    a = 5 i32
    declare b i32
    b = 9 i32
    declare t u1
    t0 = load a
    t1 = load b
    t2 = lt t0, t1
    t = t2
    declare u u1
    t3 = load a
    t4 = eq t3, 5 i32
    u = t4
    declare v u1
    t5 = load b
    t6 = load a
    t7 = nq t5, t6
    v = t7
    declare w u1
    t8 = load b
    t9 = ge t8, 9 i32
    w = t9
    declare x u1
    t10 = load a
    t11 = le t10, 4 i32
    x = t11
    declare y u1
    t12 = load a
    t13 = load b
    t14 = gt t12, t13
    y = t14
    declare z u1
    t15 = load a
    t16 = eq t15, 5 i32
    z = t16
    declare m u1
    t17 = load a
    t18 = add t17, 1 i32
    t19 = load b
    t20 = mul t19, 2 i32
    t21 = lt t18, t20
    m = t21
    return 3 i32
end
```

## 090 — proto: a string passed to a fn with an i8[] param

```ucg
proto printf(fmt i8[], ...) i32
fn greet(name i8[]) void:
    t0 = array "hi %s\n"
    t1 = load name
    t2 = call printf(t0, t1)
    return
end
fn main() i32:
    t0 = array "ura"
    call greet(t0)
    return 0 i32
end
```

## 091 — variables: unary minus on a variable and a parameter

```ucg
fn neg(n i32) i32:
    t0 = load n
    t1 = neg t0
    return t1
end
fn main() i32:
    declare a i32
    a = 5 i32
    declare b i32
    t0 = load a
    t1 = neg t0
    b = t1
    t2 = load b
    t3 = call neg(t2)
    t4 = neg -7 i32
    t5 = add t3, t4
    return t5
end
```

## 092 — global scope: a top-level statement runs before main

```ucg
global count i32
fn main() i32:
    count = 10 i32
    t0 = load count
    t1 = add t0, 5 i32
    count = t1
    t2 = load count
    return t2
end
```

## 093 — function: early bare return in a void function

```ucg
global total i32
fn add_small(n i32) void:
    if:
        t0 = load n
        t1 = gt t0, 2 i32
    then t1:
        return
    end
    t2 = load n
    t3 = load total
    t4 = add t3, t2
    total = t4
    return
end
fn main() i32:
    total = 0 i32
    call add_small(1 i32)
    call add_small(5 i32)
    call add_small(2 i32)
    t0 = load total
    return t0
end
```

## 094 — tokenizer: a block comment over two lines, /*/ does not close it

```ucg
fn main() i32:
    return 5 i32
end
```

## 095 — calls: arguments over several lines

```ucg
fn add(a i32, b i32, c i32) i32:
    t0 = load a
    t1 = load b
    t2 = add t0, t1
    t3 = load c
    t4 = add t2, t3
    return t4
end
fn main() i32:
    t0 = call add(1 i32, 2 i32, 3 i32)
    return t0
end
```

## 096 — variables: a number literal takes the type of its i8 target

```ucg
fn main() i32:
    declare c i8
    c = 5 i8
    if:
        t0 = load c
        t1 = eq t0, 5 i8
    then t1:
        return 1 i32
    end
    return 0 i32
end
```

## 097 — variables: a variable first set inside an if still starts at zero

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare b i32
    declare c i32
    if:
        t0 = load a
        t1 = gt t0, 50 i32
    then t1:
        c = 7 i32
    end
    if:
        t2 = load a
        t3 = gt t2, 5 i32
    then t3:
        b = 3 i32
    end
    t4 = load a
    t5 = load b
    t6 = add t4, t5
    t7 = load c
    t8 = add t6, t7
    return t8
end
```

## 098 — unsigned: a number that doesn't fit in u8

```ucg
```

## 099 — bool: not on an i32

```ucg
```

## 100 — tokenizer error: unknown character

```ucg
```

## 101 — tokenizer error: unclosed string

```ucg
```

## 102 — tokenizer error: unclosed character

```ucg
```

## 103 — tokenizer error: unknown escape

```ucg
```

## 104 — tokenizer error: unclosed comment

```ucg
```

## 105 — tokenizer error: number too big for i32

```ucg
```

## 106 — tokenizer: indentation that is not a multiple of 4 works

```ucg
fn main() i32:
    declare a i32
    a = 7 i32
    if:
        t0 = load a
        t1 = eq t0, 7 i32
    then t1:
        t2 = load a
        return t2
    end
    return 0 i32
end
```

## 107 — tokenizer error: two errors in one file: both are shown

```ucg
```

## 108 — parser error: missing : after a function header

```ucg
```

## 109 — parser error: missing ( after a function name

```ucg
```

## 110 — parser error: missing ) after the parameters

```ucg
```

## 111 — parser error: a parameter with no type

```ucg
```

## 112 — parser error: missing : after an if condition

```ucg
```

## 113 — parser error: missing : after a while condition

```ucg
```

## 114 — parser error: else with a condition

```ucg
```

## 115 — parser error: elif without an if

```ucg
```

## 116 — parser error: unclosed (

```ucg
```

## 117 — parser error: unclosed ( in a call

```ucg
```

## 118 — name error: undeclared variable

```ucg
```

## 119 — name error: a typo in a variable name

```ucg
```

## 120 — name error: undeclared function

```ucg
```

## 121 — name error: a typo in a function name

```ucg
```

## 122 — name error: wrong number of arguments

```ucg
```

## 123 — name error: break outside a loop

```ucg
```

## 124 — name error: continue outside a loop

```ucg
```

## 125 — name error: calling a variable

```ucg
```

## 126 — tokenizer: unexpected character

```ucg
```

## 127 — tokenizer: unterminated character

```ucg
```

## 128 — tokenizer: empty character

```ucg
fn main() i32:
    declare c i8
    c = 0 i8
    if:
        t0 = load c
        t1 = eq t0, 0 i8
    then t1:
        return 0 i32
    end
    return 1 i32
end
```

## 129 — tokenizer: integer too big for i32

```ucg
```

## 130 — functions: unclosed parameters

```ucg
```

## 131 — functions: parameter without a type

```ucg
```

## 132 — functions: missing comma between parameters

```ucg
```

## 133 — structs: dot on a non-struct

```ucg
```

## 134 — variables: used outside its block

```ucg
```

## 135 — variables: assigned without a declaration

```ucg
```

## 136 — expressions: unclosed parenthesis

```ucg
```

## 137 — expressions: unexpected parenthesis

```ucg
```

## 138 — expressions: add a number and a string

```ucg
```

## 139 — expressions: and on numbers

```ucg
```

## 140 — calls: unknown function

```ucg
```

## 141 — calls: too many arguments

```ucg
```

## 142 — calls: wrong argument type

```ucg
```

## 143 — calls: missing comma between arguments

```ucg
```

## 144 — calls: unclosed call

```ucg
```

## 145 — calls: call a variable

```ucg
```

## 146 — types: string into i8

```ucg
```

## 147 — types: number too big for i8

```ucg
```

## 148 — types: wrong return type

```ucg
```

## 149 — types: value returned from a void fn

```ucg
```

## 150 — types: bare return in a fn with a type

```ucg
```

## 151 — types: number as an if condition

```ucg
```

## 152 — types: number as a while condition

```ucg
```

## 153 — control flow: continue outside a loop

```ucg
```

## 154 — control flow: elif without if

```ucg
```

## 155 — control flow: else without if

```ucg
```

## 156 — control flow: missing colon after if

```ucg
```

## 157 — control flow: missing colon after elif

```ucg
```

## 158 — control flow: missing colon after else

```ucg
```

## 159 — control flow: missing colon after while

```ucg
```

## 160 — control flow: else with a condition

```ucg
```

## 161 — recovery: three analysis errors

```ucg
```

## 162 — recovery: two syntax errors in two functions

```ucg
```

## 163 — diagnostics: error past line 9

```ucg
```

## 164 — function: bare return in a void function

```ucg
fn foo(a i32) void:
    return
end
fn foo(a u1) void:
    return
end
fn main() i32:
    call foo(1 i32)
    call foo(1 u1)
    return 7 i32
end
```

## 165 — type: boolean type

```ucg
fn main() i32:
    declare flag u1
    flag = 1 u1
    if:
        t0 = load flag
    then t0:
        return 1 i32
    end
    return 0 i32
end
```

## 166 — builtin: puts: simple messages, char comparison on hero grade

```ucg
proto puts(str i8[]) i32
fn is_s_rank(grade i8) u1:
    t0 = load grade
    t1 = eq t0, 83 i8
    return t1
end
fn main() i32:
    declare grade i8
    grade = 83 i8
    if:
        t0 = load grade
        t1 = call is_s_rank(t0)
    then t1:
        t2 = array "S-rank hero — unstoppable"
        t3 = call puts(t2)
    else:
        t4 = array "keep training"
        t5 = call puts(t4)
    end
    return 0 i32
end
```

## 167 — builtin: proto printf: hello world with a format string

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare s i8[]
    t0 = array "ura"
    s = t0
    t1 = array "hello %s %d\n"
    t2 = load s
    t3 = call printf(t1, t2, 42 i32)
    return 0 i32
end
```

## 168 — function: return an integer literal

```ucg
fn main() i32:
    return 42 i32
end
```

## 169 — function: declare a variable and return it

```ucg
fn main() i32:
    declare a i32
    a = 7 i32
    t0 = load a
    return t0
end
```

## 170 — function: function parameters and a direct call

```ucg
fn add(a i32, b i32) i32:
    t0 = load a
    t1 = load b
    t2 = add t0, t1
    return t2
end
fn main() i32:
    t0 = call add(40 i32, 2 i32)
    return t0
end
```

## 171 — function: forward reference: call a function declared later

```ucg
fn main() i32:
    t0 = call dbl(21 i32)
    return t0
end
fn dbl(n i32) i32:
    t0 = load n
    t1 = load n
    t2 = add t0, t1
    return t2
end
```

## 172 — function: a call used as an argument to another call

```ucg
fn square(n i32) i32:
    t0 = load n
    t1 = load n
    t2 = mul t0, t1
    return t2
end
fn add(a i32, b i32) i32:
    t0 = load a
    t1 = load b
    t2 = add t0, t1
    return t2
end
fn main() i32:
    t0 = call square(5 i32)
    t1 = call add(t0, 3 i32)
    return t1
end
```

## 173 — function: a by-value parameter does not change the caller

```ucg
fn inc(n i32) i32:
    t0 = load n
    t1 = add t0, 1 i32
    n = t1
    t2 = load n
    return t2
end
fn main() i32:
    declare n i32
    n = 5 i32
    t0 = load n
    t1 = call inc(t0)
    t2 = load n
    return t2
end
```

## 174 — function: calling a function that does not exist

```ucg
```

## 175 — function: a variadic call missing its required arguments

```ucg
```

## 176 — lexer: unterminated string literal

```ucg
```

## 177 — lexer: unterminated character literal

```ucg
```

## 178 — lexer: an unexpected character

```ucg
```

## 179 — lexer: as with no type after it

```ucg
```

## 180 — lexer: a call with no closing parenthesis

```ucg
```

## 181 — lexer: an unexpected token in an expression

```ucg
```

## 182 — literal: bool literals: declare, zero-init, bool function, reassign

```ucg
fn flag() u1:
    return 1 u1
end
fn main() i32:
    declare b u1
    t0 = call flag()
    b = t0
    declare c u1
    c = 0 u1
    declare d u1
    c = 1 u1
    return 9 i32
end
```

## 183 — float: a compound bitwise operator is rejected

```ucg
```

## 184 — functions: return at top level

```ucg
```

## 185 — operator: & between two values is bit and, alone it is an address

```ucg
proto printf(fmt i8[], ...) i32
fn read(n &i32) i32:
    t0 = load n
    t1 = load t0
    return t1
end
fn main() i32:
    declare a i32
    a = 17 i32
    declare b i32
    b = 5 i32
    declare c i32
    t0 = load a
    t1 = load b
    t2 = and t0, t1
    c = t2
    t3 = array "and "
    t4 = load c
    t5 = array ", or "
    t6 = load a
    t7 = load b
    t8 = or t6, t7
    t9 = array ", xor "
    t10 = load a
    t11 = load b
    t12 = xor t10, t11
    t13 = array "\n"
    t14 = format "%s%d%s%d%s%d%s", t3, t4, t5, t8, t9, t12, t13
    t15 = call printf(t14)
    free t14
    t16 = ref a
    t17 = array "addr "
    t18 = ref b
    t19 = call read(t18)
    t20 = and t19, 3 i32
    t21 = array "\n"
    t22 = format "%s%d%s", t17, t20, t21
    t23 = call printf(t22)
    free t22
    t24 = array "nested "
    t25 = load a
    t26 = load b
    t27 = and t25, t26
    t28 = and t27, 3 i32
    t29 = array "\n"
    t30 = format "%s%d%s", t24, t28, t29
    t31 = call printf(t30)
    free t30
    t32 = load a
    t33 = load b
    t34 = and t32, t33
    return t34
end
```

## 186 — function: a local function changes the variables of its parent, also nested and recursive

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare count i32
    count = 0 i32
    t0 = ref count
    call main.bump(3 i32, t0)
    t1 = array "%d %d\n"
    t2 = load count
    t3 = ref count
    t4 = call main.twice(t3)
    t5 = call printf(t1, t2, t4)
    return 0 i32
end
fn main.bump(n i32, count &i32) void:
    t0 = load count
    t1 = load n
    t2 = load t0
    t3 = add t2, t1
    t0 = t3
    if:
        t4 = load n
        t5 = gt t4, 1 i32
    then t5:
        t6 = load n
        t7 = sub t6, 1 i32
        t8 = load count
        t9 = ref t8
        call main.bump(t7, t9)
    end
    return
end
fn main.twice(count &i32) i32:
    t0 = load count
    t1 = ref t0
    t2 = call main.twice.inner(t1)
    return t2
end
fn main.twice.inner(count &i32) i32:
    t0 = load count
    t1 = load t0
    t2 = mul t1, 2 i32
    return t2
end
```

## 187 — function: a local function uses a parent struct and a function declared after main

```ucg
struct Tag(id i32, data i8[])
proto printf(fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
fn operator.clean(value &Tag) void:
    t0 = array "clean %d\n"
    t1 = load value
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = call printf(t0, t3)
    t5 = load value
    t6 = attr t5, 1 i32
    t7 = load t6
    call free(t7)
    return
end
fn main() i32:
    declare t Tag
    t0 = attr t, 0 i32
    t0 = 5 i32
    t1 = attr t, 1 i32
    t2 = call calloc(8 u64, 1 u64)
    t1 = t2
    declare total i32
    total = 0 i32
    call show()
    t3 = array "%d %d\n"
    t4 = ref t
    t5 = ref total
    t6 = call main.add(1 i32, t4, t5)
    t7 = ref t
    t8 = ref total
    t9 = call main.add(2 i32, t7, t8)
    t10 = call printf(t3, t6, t9)
    t11 = ref t
    call operator.clean(t11)
    return 0 i32
end
fn show() void:
    t0 = array "show\n"
    t1 = call printf(t0)
    return
end
fn main.add(n i32, t &Tag, total &i32) i32:
    t0 = load t
    t1 = attr t0, 0 i32
    t2 = load n
    t3 = load t1
    t4 = add t3, t2
    t1 = t4
    t5 = load total
    t6 = load t
    t7 = attr t6, 0 i32
    t8 = load t7
    t9 = load t5
    t10 = add t9, t8
    t5 = t10
    t11 = load total
    t12 = load t11
    return t12
end
```

