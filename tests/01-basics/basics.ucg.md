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

## 188 — operator: all comparison ops on hero/enemy stats

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
fn enemy_atk() i32:
    return 18 i32
end
fn main() i32:
    declare hero_hp i32
    hero_hp = 100 i32
    declare orc_hp i32
    orc_hp = 60 i32
    declare min_hp i32
    min_hp = 100 i32
    t0 = array "hero_hp == min_hp: "
    t1 = load hero_hp
    t2 = load min_hp
    t3 = eq t1, t2
    t4 = array "\n"
    t5 = format "%s%s%s", t0, t3, t4
    call io.out(t5)
    free t5
    t6 = array "hero_hp != orc_hp: "
    t7 = load hero_hp
    t8 = load orc_hp
    t9 = nq t7, t8
    t10 = array "\n"
    t11 = format "%s%s%s", t6, t9, t10
    call io.out(t11)
    free t11
    t12 = array "orc_hp < hero_hp:  "
    t13 = load orc_hp
    t14 = load hero_hp
    t15 = lt t13, t14
    t16 = array "\n"
    t17 = format "%s%s%s", t12, t15, t16
    call io.out(t17)
    free t17
    t18 = array "orc_hp > hero_hp:  "
    t19 = load orc_hp
    t20 = load hero_hp
    t21 = gt t19, t20
    t22 = array "\n"
    t23 = format "%s%s%s", t18, t21, t22
    call io.out(t23)
    free t23
    t24 = array "orc_hp <= 60:      "
    t25 = load orc_hp
    t26 = le t25, 60 i32
    t27 = array "\n"
    t28 = format "%s%s%s", t24, t26, t27
    call io.out(t28)
    free t28
    t29 = array "hero_hp >= 100:    "
    t30 = load hero_hp
    t31 = ge t30, 100 i32
    t32 = array "\n"
    t33 = format "%s%s%s", t29, t31, t32
    call io.out(t33)
    free t33
    if:
        t34 = call enemy_atk()
        t35 = gt t34, 15 i32
    then t35:
        t36 = array "strong enemy\n"
        call io.out(t36)
    else:
        t37 = array "weak enemy\n"
        call io.out(t37)
    end
    if:
        t38 = load hero_hp
        t39 = eq t38, 100 i32
        t40 = load orc_hp
        t41 = load hero_hp
        t42 = lt t40, t41
        t43 = and t39, t42
    then t43:
        t44 = array "hero is at full health and winning\n"
        call io.out(t44)
    end
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 189 — operator: compound assignment += -= *= /= %=

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare x i32
    x = 10 i32
    t0 = load x
    t1 = add t0, 5 i32
    x = t1
    t2 = array ""
    t3 = load x
    t4 = array "\n"
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
    t6 = load x
    t7 = sub t6, 3 i32
    x = t7
    t8 = array ""
    t9 = load x
    t10 = array "\n"
    t11 = format "%s%d%s", t8, t9, t10
    call io.out(t11)
    free t11
    t12 = load x
    t13 = mul t12, 4 i32
    x = t13
    t14 = array ""
    t15 = load x
    t16 = array "\n"
    t17 = format "%s%d%s", t14, t15, t16
    call io.out(t17)
    free t17
    t18 = load x
    t19 = div t18, 6 i32
    x = t19
    t20 = array ""
    t21 = load x
    t22 = array "\n"
    t23 = format "%s%d%s", t20, t21, t22
    call io.out(t23)
    free t23
    t24 = load x
    t25 = mod t24, 5 i32
    x = t25
    t26 = array ""
    t27 = load x
    t28 = array "\n"
    t29 = format "%s%d%s", t26, t27, t28
    call io.out(t29)
    free t29
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 190 — operator: and / or with comparisons and precedence

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a i32
    a = 5 i32
    declare b i32
    b = 9 i32
    t0 = array ""
    t1 = load a
    t2 = load b
    t3 = lt t1, t2
    t4 = load b
    t5 = eq t4, 9 i32
    t6 = and t3, t5
    t7 = array "\n"
    t8 = format "%s%s%s", t0, t6, t7
    call io.out(t8)
    free t8
    t9 = array ""
    t10 = load a
    t11 = load b
    t12 = gt t10, t11
    t13 = load b
    t14 = eq t13, 9 i32
    t15 = or t12, t14
    t16 = array "\n"
    t17 = format "%s%s%s", t9, t15, t16
    call io.out(t17)
    free t17
    t18 = array ""
    t19 = load a
    t20 = load b
    t21 = lt t19, t20
    t22 = load a
    t23 = load b
    t24 = gt t22, t23
    t25 = and t21, t24
    t26 = array "\n"
    t27 = format "%s%s%s", t18, t25, t26
    call io.out(t27)
    free t27
    t28 = array ""
    t29 = load a
    t30 = load b
    t31 = lt t29, t30
    t32 = load a
    t33 = load b
    t34 = gt t32, t33
    t35 = or t31, t34
    t36 = array "\n"
    t37 = format "%s%s%s", t28, t35, t36
    call io.out(t37)
    free t37
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 191 — variable: hero stats: declare all common types

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare name i8[]
    t0 = array "Aldric"
    name = t0
    declare hp i32
    hp = 100 i32
    declare mp i32
    mp = 50 i32
    declare alive u1
    alive = 1 u1
    declare speed f32
    speed = 1.5 f32
    t1 = array "=== "
    t2 = load name
    t3 = array " enters the dungeon ===\n"
    t4 = format "%s%s%s", t1, t2, t3
    call io.out(t4)
    free t4
    t5 = array "HP: "
    t6 = load hp
    t7 = array " | MP: "
    t8 = load mp
    t9 = array " | Speed: "
    t10 = load speed
    t11 = cast t10 to f64
    t12 = array "\n"
    t13 = format "%s%d%s%d%s%f%s", t5, t6, t7, t8, t9, t11, t12
    call io.out(t13)
    free t13
    t14 = array "Alive: "
    t15 = load alive
    t16 = array "\n"
    t17 = format "%s%s%s", t14, t15, t16
    call io.out(t17)
    free t17
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 192 — variable: reassignment: hp loss, xp gain, mp drain

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare hp i32
    hp = 100 i32
    declare mp i32
    mp = 50 i32
    declare xp i32
    xp = 0 i32
    t0 = load hp
    t1 = sub t0, 12 i32
    hp = t1
    t2 = load mp
    t3 = sub t2, 10 i32
    mp = t3
    t4 = load xp
    t5 = add t4, 50 i32
    xp = t5
    t6 = array "After combat:\n"
    call io.out(t6)
    t7 = array "HP: "
    t8 = load hp
    t9 = array "\n"
    t10 = format "%s%d%s", t7, t8, t9
    call io.out(t10)
    free t10
    t11 = array "MP: "
    t12 = load mp
    t13 = array "\n"
    t14 = format "%s%d%s", t11, t12, t13
    call io.out(t14)
    free t14
    t15 = array "XP: "
    t16 = load xp
    t17 = array "\n"
    t18 = format "%s%d%s", t15, t16, t17
    call io.out(t18)
    free t18
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 193 — variable: all primitive types in one place

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare name i8[]
    t0 = array "Aldric"
    name = t0
    declare hp i32
    hp = 100 i32
    declare xp i64
    t1 = cast 999999 i32 to i64
    xp = t1
    declare level i16
    t2 = cast 12 i32 to i16
    level = t2
    declare grade i8
    grade = 83 i8
    declare alive u1
    alive = 1 u1
    declare ratio f32
    ratio = 0.85 f32
    t3 = array "name:  "
    t4 = load name
    t5 = array "\n"
    t6 = format "%s%s%s", t3, t4, t5
    call io.out(t6)
    free t6
    t7 = array "hp:    "
    t8 = load hp
    t9 = array "\n"
    t10 = format "%s%d%s", t7, t8, t9
    call io.out(t10)
    free t10
    t11 = array "xp:    "
    t12 = load xp
    t13 = array "\n"
    t14 = format "%s%lld%s", t11, t12, t13
    call io.out(t14)
    free t14
    t15 = array "level: "
    t16 = load level
    t17 = cast t16 to i32
    t18 = array "\n"
    t19 = format "%s%d%s", t15, t17, t18
    call io.out(t19)
    free t19
    t20 = array "grade: "
    t21 = load grade
    t22 = cast t21 to i32
    t23 = array "\n"
    t24 = format "%s%c%s", t20, t22, t23
    call io.out(t24)
    free t24
    t25 = array "alive: "
    t26 = load alive
    t27 = array "\n"
    t28 = format "%s%s%s", t25, t26, t27
    call io.out(t28)
    free t28
    t29 = array "ratio: "
    t30 = load ratio
    t31 = cast t30 to f64
    t32 = array "\n"
    t33 = format "%s%f%s", t29, t31, t32
    call io.out(t33)
    free t33
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 194 — unsigned: u8 wraps, u32 divides and compares unsigned, u64, casts

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare small u8
    small = 250 u8
    t0 = load small
    t1 = add t0, 10 u8
    small = t1
    declare big u32
    big = 4000000000 u32
    declare half u32
    t2 = load big
    t3 = div t2, 2 u32
    half = t3
    declare wide u64
    wide = 18000000000 u64
    t4 = array ""
    t5 = array "u8"
    t6 = array " "
    t7 = load small
    t8 = cast t7 to i32
    t9 = array " "
    t10 = load big
    t11 = array " "
    t12 = load half
    t13 = array " "
    t14 = load big
    t15 = gt t14, 100 u32
    t16 = array " "
    t17 = load wide
    t18 = array "\n"
    t19 = format "%s%s%s%u%s%u%s%u%s%s%s%llu%s", t4, t5, t6, t8, t9, t10, t11, t12, t13, t15, t16, t17, t18
    call io.out(t19)
    free t19
    t20 = array ""
    t21 = sizeof u16
    t22 = array " "
    t23 = load big
    t24 = cast t23 to f64
    t25 = array " "
    t26 = cast -1 i32 to u8
    t27 = cast t26 to i32
    t28 = array "\n"
    t29 = format "%s%llu%s%f%s%u%s", t20, t21, t22, t24, t25, t27, t28
    call io.out(t29)
    free t29
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 195 — bool: not, with and / or and in if / elif

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare x i32
    x = 5 i32
    declare big u1
    t0 = load x
    t1 = lt t0, 3 i32
    t2 = not t1
    big = t2
    if:
        t3 = load big
        t4 = not t3
        t5 = load x
        t6 = eq t5, 0 i32
        t7 = or t4, t6
    then t7:
        t8 = array "no\n"
        call io.out(t8)
    elif:
        t9 = load x
        t10 = gt t9, 10 i32
        t11 = not t10
        t12 = load big
        t13 = and t11, t12
    then t13:
        t14 = array "yes "
        t15 = load big
        t16 = not t15
        t17 = array "\n"
        t18 = format "%s%s%s", t14, t16, t17
        call io.out(t18)
        free t18
    end
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 196 — float: 2.5f is an f32

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a f32
    t0 = neg 2.5 f32
    a = t0
    declare b f32
    t1 = load a
    t2 = add 1.5 f32, t1
    b = t2
    declare c f32
    c = 0.5 f32
    t3 = array ""
    t4 = load a
    t5 = cast t4 to f64
    t6 = array " "
    t7 = load b
    t8 = cast t7 to f64
    t9 = array " "
    t10 = load c
    t11 = cast t10 to f64
    t12 = array "\n"
    t13 = format "%s%f%s%f%s%f%s", t3, t5, t6, t8, t9, t11, t12
    call io.out(t13)
    free t13
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 197 — float: a negative literal into an f32 takes f32, like 2.5 does

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a f32
    t0 = neg 2.5 f32
    a = t0
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 198 — array: any integer type is an index, an unsigned one is zero-extended

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a i32[]
    t0 = array [10 i32, 20 i32, 30 i32, 40 i32]
    a = t0
    declare i u64
    i = 2 u64
    declare j u8
    j = 1 u8
    declare k i64
    k = 0 i64
    declare big u8
    big = 3 u8
    t1 = array ""
    t2 = load a
    t3 = load i
    t4 = access t2, t3
    t5 = load t4
    t6 = array " "
    t7 = load a
    t8 = load j
    t9 = access t7, t8
    t10 = load t9
    t11 = array " "
    t12 = load a
    t13 = load k
    t14 = access t12, t13
    t15 = load t14
    t16 = array " "
    t17 = load a
    t18 = load big
    t19 = access t17, t18
    t20 = load t19
    t21 = array "\n"
    t22 = format "%s%d%s%d%s%d%s%d%s", t1, t5, t6, t10, t11, t15, t16, t20, t21
    call io.out(t22)
    free t22
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 199 — sizeof: takes a struct type name

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Pair(a i32, b i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    t0 = array ""
    t1 = sizeof Pair
    t2 = array "\n"
    t3 = format "%s%llu%s", t0, t1, t2
    call io.out(t3)
    free t3
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 200 — operator: logical ops: &&, ||, !, and, or, not

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
fn is_alive(hp i32) u1:
    t0 = load hp
    t1 = gt t0, 0 i32
    return t1
end
fn has_key(keys i32) u1:
    t0 = load keys
    t1 = gt t0, 0 i32
    return t1
end
fn main() i32:
    declare hp i32
    hp = 60 i32
    declare keys i32
    keys = 1 i32
    declare exhausted u1
    exhausted = 0 u1
    declare can_proceed u1
    t0 = load hp
    t1 = call is_alive(t0)
    t2 = load keys
    t3 = call has_key(t2)
    t4 = and t1, t3
    t5 = load exhausted
    t6 = not t5
    t7 = and t4, t6
    can_proceed = t7
    t8 = array "can_proceed: "
    t9 = load can_proceed
    t10 = array "\n"
    t11 = format "%s%s%s", t8, t9, t10
    call io.out(t11)
    free t11
    declare escape u1
    t12 = load hp
    t13 = lt t12, 10 i32
    t14 = load keys
    t15 = eq t14, 0 i32
    t16 = or t13, t15
    escape = t16
    t17 = array "escape:      "
    t18 = load escape
    t19 = array "\n"
    t20 = format "%s%s%s", t17, t18, t19
    call io.out(t20)
    free t20
    declare blocked u1
    t21 = load can_proceed
    t22 = not t21
    blocked = t22
    t23 = array "blocked:     "
    t24 = load blocked
    t25 = array "\n"
    t26 = format "%s%s%s", t23, t24, t25
    call io.out(t26)
    free t26
    if:
        t27 = load hp
        t28 = call is_alive(t27)
        t29 = load exhausted
        t30 = not t29
        t31 = and t28, t30
    then t31:
        t32 = array "hero fights\n"
        call io.out(t32)
    end
    if:
        t33 = load hp
        t34 = lt t33, 10 i32
        t35 = load keys
        t36 = eq t35, 0 i32
        t37 = or t34, t36
    then t37:
        t38 = array "hero retreats\n"
        call io.out(t38)
    else:
        t39 = array "hero advances\n"
        call io.out(t39)
    end
    declare alive u1
    t40 = load hp
    t41 = call is_alive(t40)
    alive = t41
    t42 = array "!!alive: "
    t43 = load alive
    t44 = not t43
    t45 = not t44
    t46 = array "\n"
    t47 = format "%s%s%s", t42, t45, t46
    call io.out(t47)
    free t47
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 201 — operator: a comparison result is a bool, not an i32

```ucg
```

## 202 — variable: redeclaring a variable in the same scope

```ucg
```

## 203 — variable: using a name that was never declared

```ucg
```

## 204 — variable: assigning to a name that was never declared

```ucg
```

## 205 — variable: a variable does not outlive the block that declared it

```ucg
```

## 206 — variable: redeclaring a global

```ucg
```

## 207 — variable: a bool takes only True or False

```ucg
```

## 208 — variable: assigning a string or a struct to an integer

```ucg
```

## 209 — use: a package that doesn't exist

```ucg
```

## 210 — variables: a variable with the name of a parameter

```ucg
```

## 211 — operator: all arithmetic ops in dungeon combat context

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
fn base_atk() i32:
    return 10 i32
end
fn clamp(t f32) f32:
    if:
        t0 = load t
        t1 = lt t0, 0.05 f32
    then t1:
        return 0.05 f32
    end
    t2 = load t
    return t2
end
fn main() i32:
    declare atk i32
    atk = 25 i32
    declare def i32
    def = 8 i32
    declare kills i32
    kills = 3 i32
    declare total i32
    total = 100 i32
    declare count i32
    count = 4 i32
    declare xp_cap i32
    xp_cap = 70 i32
    t0 = array "atk + def:       "
    t1 = load atk
    t2 = load def
    t3 = add t1, t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    t6 = array "atk - def:       "
    t7 = load atk
    t8 = load def
    t9 = sub t7, t8
    t10 = array "\n"
    t11 = format "%s%d%s", t6, t9, t10
    call io.out(t11)
    free t11
    t12 = array "kills * 50:      "
    t13 = load kills
    t14 = mul t13, 50 i32
    t15 = array "\n"
    t16 = format "%s%d%s", t12, t14, t15
    call io.out(t16)
    free t16
    t17 = array "total / count:   "
    t18 = load total
    t19 = load count
    t20 = div t18, t19
    t21 = array "\n"
    t22 = format "%s%d%s", t17, t20, t21
    call io.out(t22)
    free t22
    t23 = array "atk % xp_cap:    "
    t24 = load atk
    t25 = load xp_cap
    t26 = mod t24, t25
    t27 = array "\n"
    t28 = format "%s%d%s", t23, t26, t27
    call io.out(t28)
    free t28
    t29 = array "10 + 5:          "
    t30 = add 10 i32, 5 i32
    t31 = array "\n"
    t32 = format "%s%d%s", t29, t30, t31
    call io.out(t32)
    free t32
    t33 = array "base_atk + atk:  "
    t34 = call base_atk()
    t35 = load atk
    t36 = add t34, t35
    t37 = array "\n"
    t38 = format "%s%d%s", t33, t36, t37
    call io.out(t38)
    free t38
    t39 = array "2 + 3 * 4:       "
    t40 = mul 3 i32, 4 i32
    t41 = add 2 i32, t40
    t42 = array "\n"
    t43 = format "%s%d%s", t39, t41, t42
    call io.out(t43)
    free t43
    t44 = array "(2 + 3) * 4:     "
    t45 = add 2 i32, 3 i32
    t46 = mul t45, 4 i32
    t47 = array "\n"
    t48 = format "%s%d%s", t44, t46, t47
    call io.out(t48)
    free t48
    declare a f32
    a = 1.5 f32
    declare b f32
    b = 0.3 f32
    t49 = array "add:  "
    t50 = load a
    t51 = load b
    t52 = add t50, t51
    t53 = cast t52 to f64
    t54 = array "\n"
    t55 = format "%s%f%s", t49, t53, t54
    call io.out(t55)
    free t55
    t56 = array "sub:  "
    t57 = load a
    t58 = load b
    t59 = sub t57, t58
    t60 = cast t59 to f64
    t61 = array "\n"
    t62 = format "%s%f%s", t56, t60, t61
    call io.out(t62)
    free t62
    t63 = array "mul:  "
    t64 = load a
    t65 = load b
    t66 = mul t64, t65
    t67 = cast t66 to f64
    t68 = array "\n"
    t69 = format "%s%f%s", t63, t67, t68
    call io.out(t69)
    free t69
    t70 = array "div:  "
    t71 = load a
    t72 = load b
    t73 = div t71, t72
    t74 = cast t73 to f64
    t75 = array "\n"
    t76 = format "%s%f%s", t70, t74, t75
    call io.out(t76)
    free t76
    t77 = array "lt:   "
    t78 = load a
    t79 = load b
    t80 = lt t78, t79
    t81 = array "\n"
    t82 = format "%s%s%s", t77, t80, t81
    call io.out(t82)
    free t82
    t83 = array "gt:   "
    t84 = load a
    t85 = load b
    t86 = gt t84, t85
    t87 = array "\n"
    t88 = format "%s%s%s", t83, t86, t87
    call io.out(t88)
    free t88
    t89 = array "lte:  "
    t90 = load a
    t91 = load b
    t92 = le t90, t91
    t93 = array "\n"
    t94 = format "%s%s%s", t89, t92, t93
    call io.out(t94)
    free t94
    t95 = array "gte:  "
    t96 = load a
    t97 = load b
    t98 = ge t96, t97
    t99 = array "\n"
    t100 = format "%s%s%s", t95, t98, t99
    call io.out(t100)
    free t100
    declare t f32
    t101 = sub 0.8 f32, 0.28 f32
    t = t101
    t102 = array "clamp(0.52): "
    t103 = load t
    t104 = call clamp(t103)
    t105 = cast t104 to f64
    t106 = array "\n"
    t107 = format "%s%f%s", t102, t105, t106
    call io.out(t107)
    free t107
    t108 = array "clamp(0.01): "
    t109 = call clamp(0.01 f32)
    t110 = cast t109 to f64
    t111 = array "\n"
    t112 = format "%s%f%s", t108, t110, t111
    call io.out(t112)
    free t112
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 212 — bool: i1 and bool are the same type

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a u1
    a = 1 u1
    declare b u1
    t0 = load a
    b = t0
    if:
        t1 = load b
    then t1:
        return 2 i32
    end
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 213 — operator: bitwise & | ^ << >> on scalars, compound forms, & stays a ref before a type, >> closes nested templates

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Array<i32>(data i32[], size i32, capacity i32)
struct Array<Array<i32>>(data Array<i32>[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a i32
    a = 6 i32
    declare b i32
    b = 3 i32
    t0 = array ""
    t1 = load a
    t2 = load b
    t3 = and t1, t2
    t4 = array " "
    t5 = load a
    t6 = load b
    t7 = or t5, t6
    t8 = array " "
    t9 = load a
    t10 = load b
    t11 = xor t9, t10
    t12 = array " "
    t13 = shl 1 i32, 4 i32
    t14 = array " "
    t15 = shr -16 i32, 2 i32
    t16 = array "\n"
    t17 = format "%s%d%s%d%s%d%s%d%s%d%s", t0, t3, t4, t7, t8, t11, t12, t13, t14, t15, t16
    call io.out(t17)
    free t17
    declare u u32
    u = 4294967280 u32
    t18 = array ""
    t19 = load u
    t20 = shr t19, 28 u32
    t21 = array "\n"
    t22 = format "%s%u%s", t18, t20, t21
    call io.out(t22)
    free t22
    declare c i32
    c = 1 i32
    t23 = load c
    t24 = shl t23, 3 i32
    c = t24
    t25 = load c
    t26 = or t25, 1 i32
    c = t26
    t27 = load c
    t28 = and t27, 13 i32
    c = t28
    t29 = load c
    t30 = xor t29, 4 i32
    c = t30
    t31 = load c
    t32 = shr t31, 1 i32
    c = t32
    t33 = array ""
    t34 = load c
    t35 = array " "
    t36 = add 1 i32, 2 i32
    t37 = shl t36, 1 i32
    t38 = array " "
    t39 = load a
    t40 = load b
    t41 = and t39, t40
    t42 = eq t41, 2 i32
    t43 = array "\n"
    t44 = format "%s%d%s%d%s%s%s", t33, t34, t35, t37, t38, t42, t43
    call io.out(t44)
    free t44
    declare r &i32
    t45 = ref a
    r = t45
    t46 = load r
    t46 = 9 i32
    declare grid Array<Array<i32>>
    t47 = array ""
    t48 = load a
    t49 = array " "
    t50 = ref grid
    t51 = call Array<Array<i32>>.size(t50)
    t52 = add t51, 1 i32
    t53 = array "\n"
    t54 = format "%s%d%s%d%s", t47, t48, t49, t52, t53
    call io.out(t54)
    free t54
    t55 = ref grid
    call operator.clean(t55)
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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
fn Array<i32>.insert(self &Array<i32>, index i32, value i32) void:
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
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<i32>.remove(self &Array<i32>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<i32>.pop(self &Array<i32>, index i32) i32:
    declare value i32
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<i32>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<i32>.pop(self &Array<i32>) i32:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<i32>.pop(t1, t5)
    return t6
end
fn Array<i32>.resize(self &Array<i32>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<i32>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn Array<i32>.reverse(self &Array<i32>) void:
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
        declare tmp i32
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
fn Array<i32>.at(self &Array<i32>, index i32) i32:
    declare value i32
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
fn Array<i32>.first(self &Array<i32>) &i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<i32>.last(self &Array<i32>) &i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<i32>.front(self &Array<i32>) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<i32>.back(self &Array<i32>) i32:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<i32>.size(self &Array<i32>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<i32>.is_empty(self &Array<i32>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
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
fn Array<Array<i32>>.insert(self &Array<Array<i32>>, index i32, value Array<i32>) void:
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
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = ref t30
        declare copy Array<i32>
        t32 = ref copy
        call operator=(t32, t31)
        t33 = load copy
        t34 = ref t24
        call operator.clean(t34)
        t24 = t33
        t35 = load i
        t36 = sub t35, 1 i32
        i = t36
    end
    t37 = load self
    t38 = attr t37, 0 i32
    t39 = load t38
    t40 = load index
    t41 = access t39, t40
    t42 = ref value
    declare copy Array<i32>
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    t45 = ref t41
    call operator.clean(t45)
    t41 = t44
    t46 = load self
    t47 = attr t46, 1 i32
    t48 = load t47
    t49 = add t48, 1 i32
    t47 = t49
    t50 = ref value
    call operator.clean(t50)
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
        t29 = ref t19
        call operator.clean(t29)
        t19 = t28
        t30 = load i
        t31 = add t30, 1 i32
        i = t31
    end
    t32 = load self
    t33 = attr t32, 1 i32
    t34 = load t33
    t35 = sub t34, 1 i32
    t33 = t35
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load t37
    t39 = load self
    t40 = attr t39, 1 i32
    t41 = load t40
    t42 = access t38, t41
    t43 = ref t42
    call operator.clean(t43)
    t42 = 0 Array<i32>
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
fn Array<Array<i32>>.resize(self &Array<Array<i32>>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<Array<i32>>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
        t12 = load self
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = load self
        t16 = attr t15, 1 i32
        t17 = load t16
        t18 = access t14, t17
        t19 = ref t18
        call operator.clean(t19)
        t18 = 0 Array<i32>
    end
    t20 = load self
    t21 = attr t20, 1 i32
    t22 = load size
    t21 = t22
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
fn Array<Array<i32>>.reverse(self &Array<Array<i32>>) void:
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
        declare tmp Array<i32>
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = load i
        t11 = access t9, t10
        t12 = ref t11
        declare copy Array<i32>
        t13 = ref copy
        call operator=(t13, t12)
        t14 = load copy
        tmp = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = load t16
        t18 = load i
        t19 = access t17, t18
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load j
        t24 = access t22, t23
        t25 = ref t24
        declare copy Array<i32>
        t26 = ref copy
        call operator=(t26, t25)
        t27 = load copy
        t28 = ref t19
        call operator.clean(t28)
        t19 = t27
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = load t30
        t32 = load j
        t33 = access t31, t32
        t34 = ref tmp
        declare copy Array<i32>
        t35 = ref copy
        call operator=(t35, t34)
        t36 = load copy
        t37 = ref t33
        call operator.clean(t37)
        t33 = t36
        t38 = load i
        t39 = add t38, 1 i32
        i = t39
        t40 = load j
        t41 = sub t40, 1 i32
        j = t41
        t42 = ref tmp
        call operator.clean(t42)
    end
    return
end
fn Array<Array<i32>>.at(self &Array<Array<i32>>, index i32) Array<i32>:
    declare value Array<i32>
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
        t13 = ref t12
        declare copy Array<i32>
        t14 = ref copy
        call operator=(t14, t13)
        t15 = load copy
        t16 = ref value
        call operator.clean(t16)
        value = t15
    end
    t17 = load value
    return t17
end
fn Array<Array<i32>>.first(self &Array<Array<i32>>) &Array<i32>:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<Array<i32>>.last(self &Array<Array<i32>>) &Array<i32>:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<Array<i32>>.front(self &Array<Array<i32>>) Array<i32>:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    declare copy Array<i32>
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    return t6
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
fn Array<Array<i32>>.size(self &Array<Array<i32>>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<Array<i32>>.is_empty(self &Array<Array<i32>>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<Array<i32>>, right &Array<Array<i32>>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Array<i32>>.reserve(t1, t4)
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
        t21 = ref t20
        declare copy Array<i32>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Array<i32>>.push(t13, t23)
    end
    return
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
```

## 214 — joined strings: two literals on two lines are one string

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    declare a String
    t0 = array "hello world\n"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    a = t2
    t3 = array ""
    t4 = ref a
    t5 = call operator$(t4)
    t6 = array ""
    t7 = format "%s%s%s", t3, t5, t6
    call io.out(t7)
    free t7
    declare b String
    t8 = array "hello again\n"
    declare copy String
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    b = t10
    t11 = array ""
    t12 = ref b
    t13 = call operator$(t12)
    t14 = array ""
    t15 = format "%s%s%s", t11, t13, t14
    call io.out(t15)
    free t15
    t16 = array "line "
    t17 = array "\n"
    t18 = format "%s%d%s", t16, 13 i32, t17
    call io.out(t18)
    free t18
    t19 = ref b
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t21 = ref a
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 215 — joined strings: as a call argument

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
fn show(text String) void:
    t0 = array ""
    t1 = ref text
    t2 = call operator$(t1)
    t3 = array ""
    t4 = format "%s%s%s", t0, t2, t3
    call io.out(t4)
    free t4
    t5 = ref text
    t6 = cast t5 to &Array<char>
    call operator.clean(t6)
    return
end
fn main() i32:
    t0 = array "one two\nthree\n"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    call show(t2)
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 216 — joined strings: escapes and quotes inside

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
    t0 = array "name: \"ura\"\n\ttab\n"
    call io.out(t0)
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 217 — operator: type mismatch between operands

```ucg
```

## 218 — variable: a use before a shadowing declaration binds to the outer one

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
fn pick(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    declare x i32
    x = 1 i32
    if:
        t0 = lt 1 i32, 2 i32
    then t0:
        t1 = array "outer "
        t2 = load x
        t3 = array "\n"
        t4 = format "%s%d%s", t1, t2, t3
        call io.out(t4)
        free t4
        declare x i32
        x = 2 i32
        t5 = array "inner "
        t6 = load x
        t7 = array "\n"
        t8 = format "%s%d%s", t5, t6, t7
        call io.out(t8)
        free t8
    end
    t9 = array "after "
    t10 = load x
    t11 = array "\n"
    t12 = format "%s%d%s", t9, t10, t11
    call io.out(t12)
    free t12
    declare y i32
    t13 = call pick(3 i32)
    y = t13
    while:
        t14 = load y
        t15 = gt t14, 0 i32
    then t15:
        t16 = array "loop y "
        t17 = load y
        t18 = array "\n"
        t19 = format "%s%d%s", t16, t17, t18
        call io.out(t19)
        free t19
        declare y i32
        y = 0 i32
        t20 = array "shadow y "
        t21 = load y
        t22 = array "\n"
        t23 = format "%s%d%s", t20, t21, t22
        call io.out(t23)
        free t23
        break
    end
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

## 219 — variables: the type written before the name

```ucg
```

## 220 — ref: &T and T[] are the same pointer, passed across with as

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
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
fn String.insert(self &String, index i32, value i8) void:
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
        call String.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn String.remove(self &String, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn String.pop(self &String, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call String.remove(t16, t17)
    t18 = load value
    return t18
end
fn String.resize(self &String, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call String.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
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
fn String.first(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn String.last(self &String) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn String.front(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn String.back(self &String) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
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
fn String.pop(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return
    end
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
    t15 = cast 0 i32 to i8
    t14 = t15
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
fn io.err(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(2 i32, t0, t1)
    return
end
fn io.write(fd i32, data i8[], size i32) void:
    t0 = load fd
    t1 = array "%.*s"
    t2 = load size
    t3 = load data
    t4 = call dprintf(t0, t1, t2, t3)
    return
end
fn reversed(digits i8[], count i32, negative u1) String:
    declare data i8[]
    t0 = call malloc(90 u64)
    data = t0
    declare size i32
    size = 0 i32
    if:
        t1 = load negative
    then t1:
        t2 = load data
        t3 = load size
        t4 = access t2, t3
        t4 = 45 i8
        t5 = load size
        t6 = add t5, 1 i32
        size = t6
    end
    while:
        t7 = load count
        t8 = gt t7, 0 i32
    then t8:
        t9 = load count
        t10 = sub t9, 1 i32
        count = t10
        t11 = load data
        t12 = load size
        t13 = access t11, t12
        t14 = load digits
        t15 = load count
        t16 = access t14, t15
        t17 = load t16
        t13 = t17
        t18 = load size
        t19 = add t18, 1 i32
        size = t19
    end
    t20 = load data
    t21 = load size
    t22 = access t20, t21
    t23 = cast 0 i32 to i8
    t22 = t23
    declare text String
    t24 = load data
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    text = t26
    t27 = load data
    call free(t27)
    t28 = load digits
    call free(t28)
    t29 = load text
    return t29
end
fn operator$(value &i128) String:
    declare rest i128
    t0 = load value
    t1 = load t0
    rest = t1
    declare digits i8[]
    t2 = call malloc(80 u64)
    digits = t2
    declare count i32
    count = 0 i32
    while:
    then 1 u1:
        declare digit i32
        t3 = load rest
        t4 = mod t3, 10 i128
        t5 = cast t4 to i32
        digit = t5
        if:
            t6 = load digit
            t7 = lt t6, 0 i32
        then t7:
            t8 = load digit
            t9 = neg t8
            digit = t9
        end
        t10 = load digits
        t11 = load count
        t12 = access t10, t11
        t13 = cast 48 i8 to i32
        t14 = load digit
        t15 = add t13, t14
        t16 = cast t15 to i8
        t12 = t16
        t17 = load count
        t18 = add t17, 1 i32
        count = t18
        t19 = load rest
        t20 = div t19, 10 i128
        rest = t20
        if:
            t21 = load rest
            t22 = eq t21, 0 i128
        then t22:
            break
        end
    end
    t23 = load digits
    t24 = load count
    t25 = load value
    t26 = load t25
    t27 = lt t26, 0 i128
    t28 = call reversed(t23, t24, t27)
    return t28
end
fn pieces(words u32[], negative u1) String:
    declare digits i8[]
    t0 = call malloc(80 u64)
    digits = t0
    declare count i32
    count = 0 i32
    declare more u1
    more = 1 u1
    while:
        t1 = load more
    then t1:
        declare left u64
        left = 0 u64
        more = 0 u1
        declare at i32
        at = 7 i32
        while:
            t2 = load at
            t3 = ge t2, 0 i32
        then t3:
            declare current u64
            t4 = load left
            t5 = shl t4, 32 u64
            t6 = load words
            t7 = load at
            t8 = access t6, t7
            t9 = load t8
            t10 = cast t9 to u64
            t11 = or t5, t10
            current = t11
            t12 = load words
            t13 = load at
            t14 = access t12, t13
            t15 = load current
            t16 = div t15, 10 u64
            t17 = cast t16 to u32
            t14 = t17
            t18 = load current
            t19 = mod t18, 10 u64
            left = t19
            if:
                t20 = load words
                t21 = load at
                t22 = access t20, t21
                t23 = load t22
                t24 = nq t23, 0 u32
            then t24:
                more = 1 u1
            end
            t25 = load at
            t26 = sub t25, 1 i32
            at = t26
        end
        t27 = load digits
        t28 = load count
        t29 = access t27, t28
        t30 = cast 48 i8 to i32
        t31 = load left
        t32 = cast t31 to i32
        t33 = add t30, t32
        t34 = cast t33 to i8
        t29 = t34
        t35 = load count
        t36 = add t35, 1 i32
        count = t36
    end
    t37 = load digits
    t38 = load count
    t39 = load negative
    t40 = call reversed(t37, t38, t39)
    return t40
end
fn operator$(value &u256) String:
    declare rest u256
    t0 = load value
    t1 = load t0
    rest = t1
    declare words u32[]
    t2 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t2
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = lt t3, 8 i32
    then t4:
        t5 = load words
        t6 = load i
        t7 = access t5, t6
        t8 = load rest
        t9 = cast t8 to u32
        t7 = t9
        t10 = load rest
        t11 = shr t10, 32 u256
        rest = t11
        t12 = load i
        t13 = add t12, 1 i32
        i = t13
    end
    t14 = load words
    t15 = call pieces(t14, 0 u1)
    return t15
end
fn operator$(value &i256) String:
    declare rest i256
    t0 = load value
    t1 = load t0
    rest = t1
    if:
        t2 = load rest
        t3 = lt t2, 0 i256
    then t3:
        t4 = load rest
        t5 = neg t4
        rest = t5
    end
    declare words u32[]
    t6 = array [0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32, 0 u32]
    words = t6
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = lt t7, 8 i32
    then t8:
        t9 = load words
        t10 = load i
        t11 = access t9, t10
        t12 = load rest
        t13 = cast t12 to u32
        t11 = t13
        t14 = load rest
        t15 = shr t14, 32 i256
        rest = t15
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
    end
    t18 = load words
    t19 = load value
    t20 = load t19
    t21 = lt t20, 0 i256
    t22 = call pieces(t18, t21)
    return t22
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
proto read(fd i32, text i8[], count i64) i64
fn first(values &i32) i32:
    t0 = load values
    t1 = load t0
    return t1
end
fn main() i32:
    declare c i8
    declare line String
    while:
        t0 = ref c
        t1 = cast t0 to i8[]
        t2 = call read(0 i32, t1, 1 i64)
        t3 = eq t2, 1 i64
        t4 = load c
        t5 = nq t4, 10 i8
        t6 = and t3, t5
    then t6:
        t7 = ref line
        t8 = load c
        call String.push(t7, t8)
    end
    t9 = array ""
    t10 = ref line
    t11 = call operator$(t10)
    t12 = array "\n"
    t13 = format "%s%s%s", t9, t11, t12
    call io.out(t13)
    free t13
    declare numbers i32[]
    t14 = array [7 i32, 8 i32]
    numbers = t14
    t15 = array ""
    t16 = load numbers
    t17 = cast t16 to &i32
    t18 = call first(t17)
    t19 = array "\n"
    t20 = format "%s%d%s", t15, t18, t19
    call io.out(t20)
    free t20
    t21 = ref line
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return 0 i32
end
fn Array<char>.push(self &Array<char>, value i8) void:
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
        call Array<char>.reserve(t8, t13)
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
fn Array<char>.reserve(self &Array<char>, capacity i32) void:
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
fn Array<char>.insert(self &Array<char>, index i32, value i8) void:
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
        call Array<char>.reserve(t8, t13)
    end
    declare i i32
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = load t15
    i = t16
    while:
        t17 = load i
        t18 = load index
        t19 = gt t17, t18
    then t19:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load i
        t29 = sub t28, 1 i32
        t30 = access t27, t29
        t31 = load t30
        t24 = t31
        t32 = load i
        t33 = sub t32, 1 i32
        i = t33
    end
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = load index
    t38 = access t36, t37
    t39 = load value
    t38 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    return
end
fn Array<char>.remove(self &Array<char>, index i32) void:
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
        t26 = load t25
        t19 = t26
        t27 = load i
        t28 = add t27, 1 i32
        i = t28
    end
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = sub t31, 1 i32
    t30 = t32
    return
end
fn Array<char>.pop(self &Array<char>, index i32) i8:
    declare value i8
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
    t14 = load t13
    value = t14
    t15 = load self
    t16 = ref t15
    t17 = load index
    call Array<char>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<char>.pop(self &Array<char>) i8:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<char>.pop(t1, t5)
    return t6
end
fn Array<char>.resize(self &Array<char>, size i32) void:
    t0 = load self
    t1 = ref t0
    t2 = load size
    call Array<char>.reserve(t1, t2)
    while:
        t3 = load self
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load size
        t7 = gt t5, t6
    then t7:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = sub t10, 1 i32
        t9 = t11
    end
    t12 = load self
    t13 = attr t12, 1 i32
    t14 = load size
    t13 = t14
    return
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
fn Array<char>.reverse(self &Array<char>) void:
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
fn Array<char>.at(self &Array<char>, index i32) i8:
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
fn Array<char>.first(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = ref t3
    return t4
end
fn Array<char>.last(self &Array<char>) &i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = ref t7
    return t8
end
fn Array<char>.front(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
fn Array<char>.back(self &Array<char>) i8:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load self
    t4 = attr t3, 1 i32
    t5 = load t4
    t6 = sub t5, 1 i32
    t7 = access t2, t6
    t8 = load t7
    return t8
end
fn Array<char>.size(self &Array<char>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn Array<char>.is_empty(self &Array<char>) u1:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = eq t2, 0 i32
    return t3
end
fn operator=(left &Array<char>, right &Array<char>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<char>.reserve(t1, t4)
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
        call Array<char>.push(t13, t21)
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
fn operator.in(list &Array<char>, i &i32, item &i8) u1:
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

