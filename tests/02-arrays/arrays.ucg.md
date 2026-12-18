# arrays ucg

## 001 — array: literal and indexing

```ucg
fn main() i32:
    declare a i32[]
    t0 = array [4 i32, 5 i32, 6 i32]
    a = t0
    t1 = load a
    t2 = access t1, 0 i32
    t3 = load t2
    t4 = load a
    t5 = access t4, 2 i32
    t6 = load t5
    t7 = add t3, t6
    return t7
end
```

## 002 — array: write through an index

```ucg
fn main() i32:
    declare a i32[]
    t0 = array [1 i32, 2 i32, 3 i32]
    a = t0
    t1 = load a
    t2 = access t1, 1 i32
    t2 = 9 i32
    t3 = load a
    t4 = access t3, 1 i32
    t5 = load t4
    return t5
end
```

## 003 — array: index from a variable

```ucg
fn main() i32:
    declare a i32[]
    t0 = array [7 i32, 8 i32, 9 i32]
    a = t0
    declare i i32
    i = 2 i32
    t1 = load a
    t2 = load i
    t3 = access t1, t2
    t4 = load t3
    return t4
end
```

## 004 — array: index from an expression

```ucg
fn main() i32:
    declare a i32[]
    t0 = array [7 i32, 8 i32, 9 i32]
    a = t0
    declare i i32
    i = 2 i32
    t1 = load a
    t2 = load i
    t3 = sub t2, 1 i32
    t4 = access t1, t3
    t5 = load t4
    return t5
end
```

## 005 — array: literal made of variables

```ucg
fn main() i32:
    declare x i32
    x = 10 i32
    declare y i32
    y = 4 i32
    declare a i32[]
    t0 = load x
    t1 = load y
    t2 = array [t0, 2 i32, t1]
    a = t2
    t3 = load a
    t4 = access t3, 0 i32
    t5 = load t4
    t6 = load a
    t7 = access t6, 1 i32
    t8 = load t7
    t9 = add t5, t8
    t10 = load a
    t11 = access t10, 2 i32
    t12 = load t11
    t13 = add t9, t12
    return t13
end
```

## 006 — array: compound assignment on an element

```ucg
fn main() i32:
    declare a i32[]
    t0 = array [1 i32, 2 i32, 3 i32]
    a = t0
    t1 = load a
    t2 = access t1, 0 i32
    t3 = load t2
    t4 = add t3, 4 i32
    t2 = t4
    t5 = load a
    t6 = access t5, 2 i32
    t7 = load t6
    t8 = mul t7, 3 i32
    t6 = t8
    t9 = load a
    t10 = access t9, 0 i32
    t11 = load t10
    t12 = load a
    t13 = access t12, 1 i32
    t14 = load t13
    t15 = add t11, t14
    t16 = load a
    t17 = access t16, 2 i32
    t18 = load t17
    t19 = add t15, t18
    t20 = add t19, 2 i32
    return t20
end
```

## 007 — array: loop over an array

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32[]
    t0 = array [3 i32, 1 i32, 4 i32, 1 i32, 5 i32]
    a = t0
    declare sum i32
    sum = 0 i32
    declare i i32
    i = 0 i32
    while:
        t1 = load i
        t2 = lt t1, 5 i32
    then t2:
        t3 = array "%d"
        t4 = load a
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = call printf(t3, t7)
        if:
            t9 = load i
            t10 = lt t9, 4 i32
        then t10:
            t11 = array " "
            t12 = call printf(t11)
        end
        t13 = load a
        t14 = load i
        t15 = access t13, t14
        t16 = load t15
        t17 = load sum
        t18 = add t17, t16
        sum = t18
        t19 = load i
        t20 = add t19, 1 i32
        i = t20
    end
    t21 = array "\n"
    t22 = call printf(t21)
    t23 = load sum
    return t23
end
```

## 008 — array: an array passed to a function

```ucg
fn sum(a i32[], n i32) i32:
    declare total i32
    total = 0 i32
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
        t6 = load t5
        t7 = load total
        t8 = add t7, t6
        total = t8
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load total
    return t11
end
fn main() i32:
    declare values i32[]
    t0 = array [1 i32, 2 i32, 3 i32]
    values = t0
    t1 = load values
    t2 = call sum(t1, 3 i32)
    return t2
end
```

## 009 — array: a function writes into the caller's array

```ucg
fn set_first(a i32[], v i32) void:
    t0 = load a
    t1 = access t0, 0 i32
    t2 = load v
    t1 = t2
    return
end
fn main() i32:
    declare values i32[]
    t0 = array [1 i32, 2 i32, 3 i32]
    values = t0
    t1 = load values
    call set_first(t1, 7 i32)
    t2 = load values
    t3 = access t2, 0 i32
    t4 = load t3
    return t4
end
```

## 010 — array: a string is a writable i8[]

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare s i8[]
    t0 = array "abc"
    s = t0
    t1 = load s
    t2 = access t1, 0 i32
    t2 = 120 i8
    t3 = array "%s\n"
    t4 = load s
    t5 = call printf(t3, t4)
    if:
        t6 = load s
        t7 = access t6, 1 i32
        t8 = load t7
        t9 = eq t8, 98 i8
    then t9:
        return 1 i32
    end
    return 0 i32
end
```

## 011 — array: an array of bools

```ucg
fn main() i32:
    declare flags u1[]
    t0 = array [1 u1, 0 u1, 1 u1]
    flags = t0
    declare n i32
    n = 0 i32
    declare i i32
    i = 0 i32
    while:
        t1 = load i
        t2 = lt t1, 3 i32
    then t2:
        if:
            t3 = load flags
            t4 = load i
            t5 = access t3, t4
            t6 = load t5
        then t6:
            t7 = load n
            t8 = add t7, 1 i32
            n = t8
        end
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    t11 = load n
    return t11
end
```

## 012 — proto: a string in a variable

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare str i8[]
    t0 = array "abcdef"
    str = t0
    t1 = array "<%s>\n"
    t2 = load str
    t3 = call printf(t1, t2)
    return 0 i32
end
```

## 014 — proto: proto variadic function

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare str i8[]
    t0 = array "abcdef"
    str = t0
    t1 = array "<%s>"
    t2 = load str
    t3 = call printf(t1, t2)
    return 0 i32
end
```

## 015 — proto: chars type

```ucg
fn main() i32:
    declare str i8[]
    t0 = array "abcdef"
    str = t0
    return 0 i32
end
```

## 016 — ref: write through a ref

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    t1 = load p
    t1 = 12 i32
    t2 = array "a = %d\n"
    t3 = load a
    t4 = call printf(t2, t3)
    t5 = load a
    return t5
end
```

## 017 — ref: read through a ref, then write

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    t1 = array "p = %d, "
    t2 = load p
    t3 = load t2
    t4 = call printf(t1, t3)
    t5 = load p
    t6 = load p
    t7 = load t6
    t8 = add t7, 5 i32
    t5 = t8
    t9 = array "a = %d\n"
    t10 = load a
    t11 = call printf(t9, t10)
    t12 = load a
    return t12
end
```

## 018 — ref: compound assignment through a ref

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    t1 = load p
    t2 = load t1
    t3 = add t2, 2 i32
    t1 = t3
    t4 = load p
    t5 = load t4
    t6 = mul t5, 2 i32
    t4 = t6
    t7 = load a
    return t7
end
```

## 019 — ref: swap with ref parameters

```ucg
proto printf(fmt i8[], ...) i32
fn swap(x &i32, y &i32) void:
    declare t i32
    t0 = load x
    t1 = load t0
    t = t1
    t2 = load x
    t3 = load y
    t4 = load t3
    t2 = t4
    t5 = load y
    t6 = load t
    t5 = t6
    return
end
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    t0 = ref a
    t1 = ref b
    call swap(t0, t1)
    t2 = array "a = %d, b = %d\n"
    t3 = load a
    t4 = load b
    t5 = call printf(t2, t3, t4)
    t6 = load a
    t7 = mul t6, 10 i32
    t8 = load b
    t9 = add t7, t8
    return t9
end
```

## 020 — ref: a ref parameter changes the caller

```ucg
fn inc(c &i32) void:
    t0 = load c
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    return
end
fn main() i32:
    declare n i32
    n = 0 i32
    t0 = ref n
    call inc(t0)
    t1 = ref n
    call inc(t1)
    t2 = ref n
    call inc(t2)
    t3 = load n
    return t3
end
```

## 021 — ref: p1 = p2 copies the value

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    declare p1 &i32
    t0 = ref a
    p1 = t0
    declare p2 &i32
    t1 = ref b
    p2 = t1
    t2 = load p1
    t3 = load p2
    t4 = load t3
    t2 = t4
    t5 = array "a = %d, b = %d\n"
    t6 = load a
    t7 = load b
    t8 = call printf(t5, t6, t7)
    t9 = load a
    return t9
end
```

## 022 — ref: p1 = &p2 rebinds

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    declare p1 &i32
    t0 = ref a
    p1 = t0
    declare p2 &i32
    t1 = ref b
    p2 = t1
    t2 = load p2
    t3 = ref t2
    p1 = t3
    t4 = load p1
    t4 = 9 i32
    t5 = array "a = %d, b = %d\n"
    t6 = load a
    t7 = load b
    t8 = call printf(t5, t6, t7)
    t9 = load b
    return t9
end
```

## 023 — ref: pass a ref parameter on to another function

```ucg
fn add_one(p &i32) void:
    t0 = load p
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    return
end
fn add_two(p &i32) void:
    t0 = load p
    t1 = ref t0
    call add_one(t1)
    t2 = load p
    t3 = ref t2
    call add_one(t3)
    return
end
fn main() i32:
    declare a i32
    a = 0 i32
    t0 = ref a
    call add_two(t0)
    t1 = load a
    return t1
end
```

## 024 — ref: a ref to a bool

```ucg
fn main() i32:
    declare b u1
    b = 0 u1
    declare p &u1
    t0 = ref b
    p = t0
    t1 = load p
    t1 = 1 u1
    if:
        t2 = load b
    then t2:
        return 1 i32
    end
    return 0 i32
end
```

## 025 — ref: a ref in a loop

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare total i32
    total = 0 i32
    declare p &i32
    t0 = ref total
    p = t0
    declare i i32
    i = 1 i32
    while:
        t1 = load i
        t2 = le t1, 5 i32
    then t2:
        t3 = array "%d "
        t4 = load i
        t5 = call printf(t3, t4)
        t6 = load p
        t7 = load i
        t8 = load t6
        t9 = add t8, t7
        t6 = t9
        t10 = load i
        t11 = add t10, 1 i32
        i = t11
    end
    t12 = array "\n"
    t13 = call printf(t12)
    t14 = load total
    return t14
end
```

## 026 — ref: take the address of a variable

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    return 0 i32
end
```

## 027 — crazy: fibonacci with a memo array

```ucg
fn fib(n i32, memo i32[]) i32:
    if:
        t0 = load n
        t1 = lt t0, 2 i32
    then t1:
        t2 = load n
        return t2
    end
    if:
        t3 = load memo
        t4 = load n
        t5 = access t3, t4
        t6 = load t5
        t7 = nq t6, 0 i32
    then t7:
        t8 = load memo
        t9 = load n
        t10 = access t8, t9
        t11 = load t10
        return t11
    end
    t12 = load memo
    t13 = load n
    t14 = access t12, t13
    t15 = load n
    t16 = sub t15, 1 i32
    t17 = load memo
    t18 = call fib(t16, t17)
    t19 = load n
    t20 = sub t19, 2 i32
    t21 = load memo
    t22 = call fib(t20, t21)
    t23 = add t18, t22
    t14 = t23
    t24 = load memo
    t25 = load n
    t26 = access t24, t25
    t27 = load t26
    return t27
end
fn main() i32:
    declare memo i32[]
    t0 = array [0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32]
    memo = t0
    t1 = load memo
    t2 = call fib(20 i32, t1)
    t3 = mod t2, 256 i32
    return t3
end
```

## 028 — crazy: upper-case a string in place

```ucg
proto printf(fmt i8[], ...) i32
fn length(s i8[]) i32:
    declare n i32
    n = 0 i32
    while:
        t0 = load s
        t1 = load n
        t2 = access t0, t1
        t3 = load t2
        t4 = nq t3, 0 i8
    then t4:
        t5 = load n
        t6 = add t5, 1 i32
        n = t6
    end
    t7 = load n
    return t7
end
fn upper(s i8[]) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load s
        t1 = load i
        t2 = access t0, t1
        t3 = load t2
        t4 = nq t3, 0 i8
    then t4:
        if:
            t5 = load s
            t6 = load i
            t7 = access t5, t6
            t8 = load t7
            t9 = ge t8, 97 i8
            t10 = load s
            t11 = load i
            t12 = access t10, t11
            t13 = load t12
            t14 = le t13, 122 i8
            t15 = and t9, t14
        then t15:
            t16 = load s
            t17 = load i
            t18 = access t16, t17
            t19 = cast 32 i32 to i8
            t20 = load t18
            t21 = sub t20, t19
            t18 = t21
        end
        t22 = load i
        t23 = add t22, 1 i32
        i = t23
    end
    return
end
fn main() i32:
    declare s i8[]
    t0 = array "hello, ura"
    s = t0
    t1 = load s
    call upper(t1)
    t2 = array "%s\n"
    t3 = load s
    t4 = call printf(t2, t3)
    t5 = load s
    t6 = call length(t5)
    return t6
end
```

## 029 — crazy: not and ! on bools, in a loop

```ucg
fn main() i32:
    declare a u1
    a = 1 u1
    declare b u1
    t0 = load a
    t1 = not t0
    b = t1
    declare n i32
    n = 0 i32
    declare i i32
    i = 0 i32
    while:
        t2 = load i
        t3 = lt t2, 5 i32
    then t3:
        t4 = load a
        t5 = not t4
        a = t5
        if:
            t6 = load a
        then t6:
            t7 = load n
            t8 = add t7, 1 i32
            n = t8
        end
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    if:
        t11 = load b
        t12 = not t11
        t13 = load n
        t14 = eq t13, 3 i32
        t15 = not t14
        t16 = and t12, t15
    then t16:
        t17 = load n
        t18 = add t17, 10 i32
        n = t18
    end
    t19 = load n
    return t19
end
```

## 030 — crazy: count trues with as, then a cast that wraps

```ucg
fn main() i32:
    declare flags u1[]
    t0 = array [1 u1, 0 u1, 1 u1, 1 u1]
    flags = t0
    declare n i32
    n = 0 i32
    declare i i32
    i = 0 i32
    while:
        t1 = load i
        t2 = lt t1, 4 i32
    then t2:
        t3 = load flags
        t4 = load i
        t5 = access t3, t4
        t6 = load t5
        t7 = cast t6 to i32
        t8 = load n
        t9 = add t8, t7
        n = t9
        t10 = load i
        t11 = add t10, 1 i32
        i = t11
    end
    declare big i32
    big = 1000 i32
    t12 = load n
    t13 = mul t12, 10 i32
    t14 = load big
    t15 = cast t14 to i8
    t16 = cast t15 to i32
    t17 = add t13, t16
    return t17
end
```

## 031 — crazy: caesar cipher: char arithmetic with as

```ucg
proto printf(fmt i8[], ...) i32
fn shift(c i8, k i32) i8:
    if:
        t0 = load c
        t1 = lt t0, 97 i8
        t2 = load c
        t3 = gt t2, 122 i8
        t4 = or t1, t3
    then t4:
        t5 = load c
        return t5
    end
    declare n i32
    t6 = load c
    t7 = cast t6 to i32
    t8 = cast 97 i8 to i32
    t9 = sub t7, t8
    n = t9
    t10 = load n
    t11 = load k
    t12 = add t10, t11
    t13 = mod t12, 26 i32
    n = t13
    t14 = load n
    t15 = cast 97 i8 to i32
    t16 = add t14, t15
    t17 = cast t16 to i8
    return t17
end
fn encode(s i8[], k i32) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load s
        t1 = load i
        t2 = access t0, t1
        t3 = load t2
        t4 = nq t3, 0 i8
    then t4:
        t5 = load s
        t6 = load i
        t7 = access t5, t6
        t8 = load s
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = load k
        t13 = call shift(t11, t12)
        t7 = t13
        t14 = load i
        t15 = add t14, 1 i32
        i = t15
    end
    return
end
fn main() i32:
    declare s i8[]
    t0 = array "hello, world"
    s = t0
    t1 = load s
    call encode(t1, 3 i32)
    t2 = array "%s | "
    t3 = load s
    t4 = call printf(t2, t3)
    t5 = load s
    call encode(t5, 23 i32)
    t6 = array "%s\n"
    t7 = load s
    t8 = call printf(t6, t7)
    t9 = load s
    t10 = access t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i32
    return t12
end
```

## 032 — crazy: print the alphabet with a char counter

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare c i8
    c = 97 i8
    while:
        t0 = load c
        t1 = le t0, 101 i8
    then t1:
        t2 = array "%c"
        t3 = load c
        t4 = cast t3 to i32
        t5 = call printf(t2, t4)
        t6 = load c
        t7 = cast t6 to i32
        t8 = add t7, 1 i32
        t9 = cast t8 to i8
        c = t9
    end
    t10 = array "\n"
    t11 = call printf(t10)
    t12 = load c
    t13 = cast t12 to i32
    return t13
end
```

## 034 — crazy: transpose a 3x3 matrix stored flat

```ucg
fn get(m i32[], w i32, r i32, c i32) i32:
    t0 = load m
    t1 = load r
    t2 = load w
    t3 = mul t1, t2
    t4 = load c
    t5 = add t3, t4
    t6 = access t0, t5
    t7 = load t6
    return t7
end
fn main() i32:
    declare m i32[]
    t0 = array [1 i32, 2 i32, 3 i32, 4 i32, 5 i32, 6 i32, 7 i32, 8 i32, 9 i32]
    m = t0
    declare t i32[]
    t1 = array [0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32, 0 i32]
    t = t1
    declare r i32
    r = 0 i32
    while:
        t2 = load r
        t3 = lt t2, 3 i32
    then t3:
        declare c i32
        c = 0 i32
        while:
            t4 = load c
            t5 = lt t4, 3 i32
        then t5:
            t6 = load t
            t7 = load c
            t8 = mul t7, 3 i32
            t9 = load r
            t10 = add t8, t9
            t11 = access t6, t10
            t12 = load m
            t13 = load r
            t14 = load c
            t15 = call get(t12, 3 i32, t13, t14)
            t11 = t15
            t16 = load c
            t17 = add t16, 1 i32
            c = t17
        end
        t18 = load r
        t19 = add t18, 1 i32
        r = t19
    end
    declare trace i32
    trace = 0 i32
    declare i i32
    i = 0 i32
    while:
        t20 = load i
        t21 = lt t20, 3 i32
    then t21:
        t22 = load t
        t23 = load i
        t24 = mul t23, 3 i32
        t25 = load i
        t26 = add t24, t25
        t27 = access t22, t26
        t28 = load t27
        t29 = load trace
        t30 = add t29, t28
        trace = t30
        t31 = load i
        t32 = add t31, 1 i32
        i = t32
    end
    t33 = load trace
    t34 = mul t33, 10 i32
    t35 = load t
    t36 = access t35, 1 i32
    t37 = load t36
    t38 = add t34, t37
    return t38
end
```

## 035 — crazy: a ref to an array element

```ucg
fn inc(p &i32) void:
    t0 = load p
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    return
end
fn main() i32:
    declare a i32[]
    t0 = array [10 i32, 20 i32, 30 i32]
    a = t0
    t1 = load a
    t2 = access t1, 1 i32
    t3 = ref t2
    call inc(t3)
    t4 = load a
    t5 = access t4, 1 i32
    t6 = ref t5
    call inc(t6)
    declare p &i32
    t7 = load a
    t8 = access t7, 2 i32
    t9 = ref t8
    p = t9
    t10 = load p
    t11 = load t10
    t12 = mul t11, 2 i32
    t10 = t12
    t13 = load a
    t14 = access t13, 0 i32
    t15 = load t14
    t16 = load a
    t17 = access t16, 1 i32
    t18 = load t17
    t19 = add t15, t18
    t20 = load a
    t21 = access t20, 2 i32
    t22 = load t21
    t23 = add t19, t22
    return t23
end
```

## 036 — crazy: an array literal made of calls

```ucg
fn sq(x i32) i32:
    t0 = load x
    t1 = load x
    t2 = mul t0, t1
    return t2
end
fn main() i32:
    declare k i32
    k = 2 i32
    declare a i32[]
    t0 = call sq(1 i32)
    t1 = load k
    t2 = call sq(t1)
    t3 = load k
    t4 = add t3, 1 i32
    t5 = call sq(t4)
    t6 = load k
    t7 = mul t6, 10 i32
    t8 = load k
    t9 = call sq(t8)
    t10 = call sq(t9)
    t11 = array [t0, t2, t5, t7, t10]
    a = t11
    t12 = load a
    t13 = access t12, 0 i32
    t14 = load t13
    t15 = load a
    t16 = access t15, 1 i32
    t17 = load t16
    t18 = add t14, t17
    t19 = load a
    t20 = access t19, 2 i32
    t21 = load t20
    t22 = add t18, t21
    t23 = load a
    t24 = access t23, 3 i32
    t25 = load t24
    t26 = add t22, t25
    t27 = load a
    t28 = access t27, 4 i32
    t29 = load t28
    t30 = add t26, t29
    return t30
end
```

## 037 — crazy: elif chain on one line each, with not / and / or

```ucg
fn grade(n i32) i8:
    if:
        t0 = load n
        t1 = ge t0, 90 i32
    then t1:
        return 65 i8
    elif:
        t2 = load n
        t3 = ge t2, 80 i32
        t4 = load n
        t5 = eq t4, 85 i32
        t6 = not t5
        t7 = and t3, t6
    then t7:
        return 66 i8
    elif:
        t8 = load n
        t9 = eq t8, 85 i32
        t10 = load n
        t11 = ge t10, 70 i32
        t12 = or t9, t11
    then t12:
        return 67 i8
    else:
        return 70 i8
    end
    return 0 i8
end
fn main() i32:
    declare r i32
    r = 0 i32
    if:
        t0 = call grade(95 i32)
        t1 = eq t0, 65 i8
    then t1:
        t2 = load r
        t3 = add t2, 1 i32
        r = t3
    end
    if:
        t4 = call grade(82 i32)
        t5 = eq t4, 66 i8
    then t5:
        t6 = load r
        t7 = add t6, 2 i32
        r = t7
    end
    if:
        t8 = call grade(85 i32)
        t9 = eq t8, 67 i8
    then t9:
        t10 = load r
        t11 = add t10, 4 i32
        r = t11
    end
    if:
        t12 = call grade(72 i32)
        t13 = eq t12, 67 i8
    then t13:
        t14 = load r
        t15 = add t14, 8 i32
        r = t15
    end
    if:
        t16 = call grade(50 i32)
        t17 = eq t16, 70 i8
    then t17:
        t18 = load r
        t19 = add t18, 16 i32
        r = t19
    end
    t20 = load r
    return t20
end
```

## 038 — crazy: reverse a string, palindromes, a while on one line

```ucg
fn len(s i8[]) i32:
    declare n i32
    n = 0 i32
    while:
        t0 = load s
        t1 = load n
        t2 = access t0, t1
        t3 = load t2
        t4 = nq t3, 0 i8
    then t4:
        t5 = load n
        t6 = add t5, 1 i32
        n = t6
    end
    t7 = load n
    return t7
end
fn is_palindrome(s i8[]) u1:
    declare i i32
    i = 0 i32
    declare j i32
    t0 = load s
    t1 = call len(t0)
    t2 = sub t1, 1 i32
    j = t2
    while:
        t3 = load i
        t4 = load j
        t5 = lt t3, t4
    then t5:
        if:
            t6 = load s
            t7 = load i
            t8 = access t6, t7
            t9 = load t8
            t10 = load s
            t11 = load j
            t12 = access t10, t11
            t13 = load t12
            t14 = nq t9, t13
        then t14:
            return 0 u1
        end
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
        t17 = load j
        t18 = sub t17, 1 i32
        j = t18
    end
    return 1 u1
end
fn reverse(s i8[]) void:
    declare i i32
    i = 0 i32
    declare j i32
    t0 = load s
    t1 = call len(t0)
    t2 = sub t1, 1 i32
    j = t2
    while:
        t3 = load i
        t4 = load j
        t5 = lt t3, t4
    then t5:
        declare t i8
        t6 = load s
        t7 = load i
        t8 = access t6, t7
        t9 = load t8
        t = t9
        t10 = load s
        t11 = load i
        t12 = access t10, t11
        t13 = load s
        t14 = load j
        t15 = access t13, t14
        t16 = load t15
        t12 = t16
        t17 = load s
        t18 = load j
        t19 = access t17, t18
        t20 = load t
        t19 = t20
        t21 = load i
        t22 = add t21, 1 i32
        i = t22
        t23 = load j
        t24 = sub t23, 1 i32
        j = t24
    end
    return
end
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare a i8[]
    t0 = array "racecar"
    a = t0
    declare b i8[]
    t1 = array "ura lang"
    b = t1
    t2 = load b
    call reverse(t2)
    t3 = array "%s\n"
    t4 = load b
    t5 = call printf(t3, t4)
    declare r i32
    r = 0 i32
    if:
        t6 = load a
        t7 = call is_palindrome(t6)
    then t7:
        t8 = load r
        t9 = add t8, 1 i32
        r = t9
    end
    if:
        t10 = load b
        t11 = call is_palindrome(t10)
        t12 = not t11
    then t12:
        t13 = load r
        t14 = add t13, 2 i32
        r = t14
    end
    t15 = load r
    t16 = load b
    t17 = call len(t16)
    t18 = mul t17, 10 i32
    t19 = add t15, t18
    return t19
end
```

## 039 — crazy: sieve of eratosthenes on a bool array

```ucg
fn main() i32:
    declare composite u1[]
    t0 = array [0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1, 0 u1]
    composite = t0
    declare sum i32
    sum = 0 i32
    declare i i32
    i = 2 i32
    while:
        t1 = load i
        t2 = lt t1, 20 i32
    then t2:
        if:
            t3 = load composite
            t4 = load i
            t5 = access t3, t4
            t6 = load t5
            t7 = not t6
        then t7:
            t8 = load i
            t9 = load sum
            t10 = add t9, t8
            sum = t10
            declare j i32
            t11 = load i
            t12 = load i
            t13 = mul t11, t12
            j = t13
            while:
                t14 = load j
                t15 = lt t14, 20 i32
            then t15:
                t16 = load composite
                t17 = load j
                t18 = access t16, t17
                t18 = 1 u1
                t19 = load i
                t20 = load j
                t21 = add t20, t19
                j = t21
            end
        end
        t22 = load i
        t23 = add t22, 1 i32
        i = t23
    end
    t24 = load sum
    return t24
end
```

## 040 — crazy: atoi: parse numbers from strings

```ucg
fn atoi(s i8[]) i32:
    declare n i32
    n = 0 i32
    declare i i32
    i = 0 i32
    declare neg u1
    neg = 0 u1
    if:
        t0 = load s
        t1 = access t0, 0 i32
        t2 = load t1
        t3 = eq t2, 45 i8
    then t3:
        neg = 1 u1
        i = 1 i32
    end
    while:
        t4 = load s
        t5 = load i
        t6 = access t4, t5
        t7 = load t6
        t8 = ge t7, 48 i8
        t9 = load s
        t10 = load i
        t11 = access t9, t10
        t12 = load t11
        t13 = le t12, 57 i8
        t14 = and t8, t13
    then t14:
        t15 = load n
        t16 = mul t15, 10 i32
        t17 = load s
        t18 = load i
        t19 = access t17, t18
        t20 = load t19
        t21 = cast t20 to i32
        t22 = add t16, t21
        t23 = cast 48 i8 to i32
        t24 = sub t22, t23
        n = t24
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
    end
    if:
        t27 = load neg
    then t27:
        t28 = load n
        t29 = neg t28
        return t29
    end
    t30 = load n
    return t30
end
fn main() i32:
    t0 = array "123"
    t1 = call atoi(t0)
    t2 = array "-45"
    t3 = call atoi(t2)
    t4 = add t1, t3
    t5 = array "7x"
    t6 = call atoi(t5)
    t7 = add t4, t6
    return t7
end
```

## 041 — crazy: itoa: write a number's digits into a buffer

```ucg
proto printf(fmt i8[], ...) i32
fn itoa(n i32, out i8[]) void:
    declare digits i8[]
    t0 = array "0000000000"
    digits = t0
    declare k i32
    k = 0 i32
    if:
        t1 = load n
        t2 = eq t1, 0 i32
    then t2:
        t3 = load out
        t4 = access t3, 0 i32
        t4 = 48 i8
        t5 = load out
        t6 = access t5, 1 i32
        t6 = 0 i8
        return
    end
    while:
        t7 = load n
        t8 = gt t7, 0 i32
    then t8:
        t9 = load digits
        t10 = load k
        t11 = access t9, t10
        t12 = load n
        t13 = mod t12, 10 i32
        t14 = cast 48 i8 to i32
        t15 = add t13, t14
        t16 = cast t15 to i8
        t11 = t16
        t17 = load n
        t18 = div t17, 10 i32
        n = t18
        t19 = load k
        t20 = add t19, 1 i32
        k = t20
    end
    declare i i32
    i = 0 i32
    while:
        t21 = load i
        t22 = load k
        t23 = lt t21, t22
    then t23:
        t24 = load out
        t25 = load i
        t26 = access t24, t25
        t27 = load digits
        t28 = load k
        t29 = sub t28, 1 i32
        t30 = load i
        t31 = sub t29, t30
        t32 = access t27, t31
        t33 = load t32
        t26 = t33
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    t36 = load out
    t37 = load k
    t38 = access t36, t37
    t38 = 0 i8
    return
end
fn main() i32:
    declare buf i8[]
    t0 = array "............"
    buf = t0
    t1 = load buf
    call itoa(9071 i32, t1)
    t2 = array "%s\n"
    t3 = load buf
    t4 = call printf(t2, t3)
    t5 = load buf
    t6 = access t5, 0 i32
    t7 = load t6
    t8 = cast t7 to i32
    return t8
end
```

## 042 — crazy: print a number in hex with as

```ucg
global buf i8[]
proto printf(fmt i8[], ...) i32
fn hex_digit(n i32) i8:
    if:
        t0 = load n
        t1 = lt t0, 10 i32
    then t1:
        t2 = cast 48 i8 to i32
        t3 = load n
        t4 = add t2, t3
        t5 = cast t4 to i8
        return t5
    end
    t6 = cast 97 i8 to i32
    t7 = load n
    t8 = add t6, t7
    t9 = sub t8, 10 i32
    t10 = cast t9 to i8
    return t10
end
fn to_hex(n i32, out i8[]) void:
    declare i i32
    i = 7 i32
    while:
        t0 = load i
        t1 = ge t0, 0 i32
    then t1:
        t2 = load out
        t3 = load i
        t4 = access t2, t3
        t5 = load n
        t6 = mod t5, 16 i32
        t7 = call hex_digit(t6)
        t4 = t7
        t8 = load n
        t9 = div t8, 16 i32
        n = t9
        t10 = load i
        t11 = sub t10, 1 i32
        i = t11
    end
    t12 = load out
    t13 = access t12, 8 i32
    t13 = 0 i8
    return
end
fn main() i32:
    t0 = array "........."
    buf = t0
    t1 = load buf
    call to_hex(48879 i32, t1)
    t2 = array "%s\n"
    t3 = load buf
    t4 = call printf(t2, t3)
    t5 = load buf
    t6 = access t5, 4 i32
    t7 = load t6
    t8 = cast t7 to i32
    return t8
end
```

## 043 — crazy: a string builder on a global buffer

```ucg
global out i8[]
global len i32
proto printf(fmt i8[], ...) i32
fn put(c i8) void:
    t0 = load out
    t1 = load len
    t2 = access t0, t1
    t3 = load c
    t2 = t3
    t4 = load len
    t5 = add t4, 1 i32
    len = t5
    return
end
fn put_num(n i32) void:
    if:
        t0 = load n
        t1 = ge t0, 10 i32
    then t1:
        t2 = load n
        t3 = div t2, 10 i32
        call put_num(t3)
    end
    t4 = cast 48 i8 to i32
    t5 = load n
    t6 = mod t5, 10 i32
    t7 = add t4, t6
    t8 = cast t7 to i8
    call put(t8)
    return
end
fn put_str(s i8[]) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load s
        t1 = load i
        t2 = access t0, t1
        t3 = load t2
        t4 = nq t3, 0 i8
    then t4:
        t5 = load s
        t6 = load i
        t7 = access t5, t6
        t8 = load t7
        call put(t8)
        t9 = load i
        t10 = add t9, 1 i32
        i = t10
    end
    return
end
fn main() i32:
    t0 = array "                                "
    out = t0
    len = 0 i32
    t1 = array "x="
    call put_str(t1)
    call put_num(1234 i32)
    t2 = array ", y="
    call put_str(t2)
    call put_num(7 i32)
    call put(0 i8)
    t3 = array "%s\n"
    t4 = load out
    t5 = call printf(t3, t4)
    t6 = load len
    return t6
end
```

## 044 — parser error: unclosed [ in an array literal

```ucg
```

## 045 — refs: address of a literal

```ucg
```

## 046 — refs: address of an expression

```ucg
```

## 047 — refs: ref to a different type

```ucg
```

## 048 — calls: missing & on a ref argument

```ucg
```

## 049 — arrays: unclosed type

```ucg
```

## 050 — arrays: index a non-array

```ucg
```

## 051 — arrays: index with a string

```ucg
```

## 052 — arrays: mixed element types

```ucg
```

## 053 — arrays: array into a scalar

```ucg
```

## 054 — arrays: unclosed literal

```ucg
```

## 055 — array: string as i8[] is writable

```ucg
fn main() i32:
    declare s i8[]
    t0 = array "abc"
    s = t0
    t1 = load s
    t2 = access t1, 0 i32
    t2 = 120 i8
    declare c i8
    t3 = load s
    t4 = access t3, 1 i32
    t5 = load t4
    c = t5
    if:
        t6 = load c
        t7 = eq t6, 98 i8
    then t7:
        return 1 i32
    end
    return 0 i32
end
```

## 056 — array: array passed to a function

```ucg
fn sum(a i32[]) i32:
    declare total i32
    total = 0 i32
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 3 i32
    then t1:
        t2 = load a
        t3 = load i
        t4 = access t2, t3
        t5 = load t4
        t6 = load total
        t7 = add t6, t5
        total = t7
        t8 = load i
        t9 = add t8, 1 i32
        i = t9
    end
    t10 = load total
    return t10
end
fn main() i32:
    declare values i32[]
    t0 = array [1 i32, 2 i32, 3 i32]
    values = t0
    t1 = load values
    t2 = call sum(t1)
    return t2
end
```

## 057 — ref: write through a ref

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    t1 = load p
    t1 = 12 i32
    t2 = load a
    return t2
end
```

## 058 — ref: ref as parameter

```ucg
fn foo(a &i32) void:
    t0 = load a
    t0 = 2 i32
    return
end
fn main() i32:
    declare a i32
    a = 10 i32
    t0 = ref a
    call foo(t0)
    t1 = load a
    return t1
end
```

## 059 — ref: read through a ref

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    declare b i32
    t1 = load p
    t2 = load t1
    b = t2
    t3 = load b
    return t3
end
```

## 060 — ref: math through a ref

```ucg
fn main() i32:
    declare a i32
    a = 10 i32
    declare p &i32
    t0 = ref a
    p = t0
    t1 = load p
    t2 = load p
    t3 = load t2
    t4 = add t3, 5 i32
    t1 = t4
    t5 = load a
    return t5
end
```

## 061 — ref: copy the pointed value between refs

```ucg
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    declare p1 &i32
    t0 = ref a
    p1 = t0
    declare p2 &i32
    t1 = ref b
    p2 = t1
    t2 = load p1
    t3 = load p2
    t4 = load t3
    t2 = t4
    t5 = load a
    return t5
end
```

## 062 — ref: rebind a ref

```ucg
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    declare p1 &i32
    t0 = ref a
    p1 = t0
    declare p2 &i32
    t1 = ref b
    p2 = t1
    t2 = load p2
    t3 = ref t2
    p1 = t3
    t4 = load p1
    t4 = 9 i32
    t5 = load b
    return t5
end
```

## 063 — function: fn returns ref

```ucg
fn same(p &i32) &i32:
    t0 = load p
    t1 = ref t0
    return t1
end
fn main() i32:
    declare a i32
    a = 6 i32
    declare q &i32
    t0 = ref a
    t1 = call same(t0)
    t2 = load t1
    t3 = ref t1
    q = t3
    t4 = load q
    t5 = load t4
    return t5
end
```

## 064 — function: swap

```ucg
fn swap(x &i32, y &i32) void:
    declare t i32
    t0 = load x
    t1 = load t0
    t = t1
    t2 = load x
    t3 = load y
    t4 = load t3
    t2 = t4
    t5 = load y
    t6 = load t
    t5 = t6
    return
end
fn main() i32:
    declare a i32
    a = 1 i32
    declare b i32
    b = 2 i32
    t0 = ref a
    t1 = ref b
    call swap(t0, t1)
    t2 = load a
    t3 = mul t2, 10 i32
    t4 = load b
    t5 = add t3, t4
    return t5
end
```

## 065 — function: overloaded function

```ucg
proto printf(s i8[], ...) void
fn show(n i32) void:
    t0 = array "int %d\n"
    t1 = load n
    call printf(t0, t1)
    return
end
fn show(s i8[]) void:
    t0 = array "str %s\n"
    t1 = load s
    call printf(t0, t1)
    return
end
fn main() i32:
    call show(42 i32)
    t0 = array "hi"
    call show(t0)
    return 0 i32
end
```

## 066 — array: array literal with mixed element types

```ucg
```

## 067 — array: missing closing bracket on index

```ucg
```

## 068 — function: ref parameter mutates the caller (counter)

```ucg
fn tick(n &i32) i32:
    t0 = load n
    t1 = load n
    t2 = load t1
    t3 = add t2, 1 i32
    t0 = t3
    t4 = load n
    t5 = load t4
    return t5
end
fn main() i32:
    declare n i32
    n = 0 i32
    t0 = ref n
    t1 = call tick(t0)
    t2 = ref n
    t3 = call tick(t2)
    t4 = load n
    return t4
end
```

## 069 — function: a void function with a ref parameter

```ucg
fn bump(n &i32) void:
    t0 = load n
    t1 = load n
    t2 = load t1
    t3 = add t2, 1 i32
    t0 = t3
    return
end
fn main() i32:
    declare n i32
    n = 5 i32
    t0 = ref n
    call bump(t0)
    t1 = load n
    return t1
end
```

## 070 — ref: binding a reference to the wrong type

```ucg
```

## 071 — ref: a ref parameter given a value

```ucg
```

## 072 — ref: taking a reference to a literal

```ucg
```

## 073 — ref: a by-value parameter given a reference

```ucg
```

## 074 — ref: a reference to a name that does not exist

```ucg
```

## 075 — use: an error after a use points at the user's file and line

```ucg
```

## 076 — refs: address of a call

```ucg
```

## 077 — array: an empty literal is no array, safe to compare and free

```ucg
struct Box(data i8[])
proto printf(fmt i8[], ...) i32
proto free(ptr i8[]) void
fn show(box &Box) void:
    if:
        t0 = load box
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = nq t2, t3
    then t4:
        t5 = array "set\n"
        t6 = call printf(t5)
    else:
        t7 = array "empty\n"
        t8 = call printf(t7)
    end
    return
end
fn main() i32:
    declare box Box
    t0 = ref box
    call show(t0)
    t1 = attr box, 0 i32
    t2 = array "text"
    t1 = t2
    t3 = ref box
    call show(t3)
    t4 = attr box, 0 i32
    t5 = array []
    t4 = t5
    t6 = ref box
    call show(t6)
    t7 = attr box, 0 i32
    t8 = load t7
    call free(t8)
    return 0 i32
end
```

## 078 — (was milestone08 001) array: 2D array literal and nested indexing

```ucg
global ura.argc i32
global ura.argv i8[][]
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
global io.reset i8[]
global io.bold i8[]
global io.dim i8[]
global io.red i8[]
global io.green i8[]
global io.yellow i8[]
global io.blue i8[]
global io.mag i8[]
global io.cyan i8[]
global io.white i8[]
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
fn String.grow(self &String, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call String.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<char>.alloc(t19)
        declare alloc.value Mem<char>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<char>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<char>.copy(t32, t35, t38)
                declare copy.value Mem<char>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<char>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<char>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<char>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn Heap.add_chunk(self &Heap, need i32) void:
    declare cap i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    cap = t2
    if:
        t3 = load need
        t4 = load cap
        t5 = gt t3, t4
    then t5:
        t6 = load need
        cap = t6
    end
    t7 = load cap
    t8 = call Raw<i8>.alloc(t7)
    declare alloc.value Mem<i8>
    alloc.value = t8
    t9 = attr alloc.value, 0 i32
    t10 = load t9
    if:
        t11 = eq t10, 0 i32
    then t11:
        t12 = attr alloc.value, 1 i32
        t13 = cast t12 to &Mem<i8>.ok
        declare p &i8[]
        t14 = attr t13, 0 i32
        p = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        declare attr HeapChunk
        t18 = load p
        t19 = load t18
        t20 = attr attr, 0 i32
        t20 = t19
        t21 = load cap
        t22 = attr attr, 1 i32
        t22 = t21
        t23 = attr attr, 2 i32
        t23 = 0 i32
        t24 = load attr
        call Array<HeapChunk>.push(t17, t24)
    elif:
        t25 = eq t10, 1 i32
    then t25:
        return
    end
    return
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    if:
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = not t5
    then t6:
        t7 = load bytes
        t8 = call Raw<i8>.alloc(t7)
        declare alloc.value Mem<i8>
        alloc.value = t8
        t9 = attr alloc.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 0 i32
        then t11:
            t12 = attr alloc.value, 1 i32
            t13 = cast t12 to &Mem<i8>.ok
            declare p &i8[]
            t14 = attr t13, 0 i32
            p = t14
            t15 = load p
            t16 = load t15
            return t16
        elif:
            t17 = eq t10, 1 i32
        then t17:
            t18 = array []
            return t18
        end
    end
    if:
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = eq t22, 0 i32
    then t23:
        t24 = load self
        t25 = ref t24
        t26 = load bytes
        call Heap.add_chunk(t25, t26)
    end
    if:
        t27 = load self
        t28 = attr t27, 0 i32
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = eq t30, 0 i32
    then t31:
        t32 = array []
        return t32
    end
    declare i i32
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = attr t34, 1 i32
    t36 = load t35
    t37 = sub t36, 1 i32
    i = t37
    declare pad i32
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = ref t39
    t41 = load i
    t42 = call operator[](t40, t41)
    t43 = load t42
    t44 = attr t42, 2 i32
    t45 = load t44
    t46 = mod t45, 8 i32
    t47 = sub 8 i32, t46
    t48 = mod t47, 8 i32
    pad = t48
    if:
        t49 = load self
        t50 = attr t49, 0 i32
        t51 = ref t50
        t52 = load i
        t53 = call operator[](t51, t52)
        t54 = load t53
        t55 = attr t53, 2 i32
        t56 = load t55
        t57 = load pad
        t58 = add t56, t57
        t59 = load bytes
        t60 = add t58, t59
        t61 = load self
        t62 = attr t61, 0 i32
        t63 = ref t62
        t64 = load i
        t65 = call operator[](t63, t64)
        t66 = load t65
        t67 = attr t65, 1 i32
        t68 = load t67
        t69 = gt t60, t68
    then t69:
        t70 = load self
        t71 = ref t70
        t72 = load bytes
        call Heap.add_chunk(t71, t72)
        t73 = load self
        t74 = attr t73, 0 i32
        t75 = attr t74, 1 i32
        t76 = load t75
        t77 = sub t76, 1 i32
        i = t77
        pad = 0 i32
        if:
            t78 = load self
            t79 = attr t78, 0 i32
            t80 = attr t79, 1 i32
            t81 = load t80
            t82 = eq t81, 0 i32
        then t82:
            t83 = array []
            return t83
        end
    end
    t84 = load self
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = load i
    t88 = call operator[](t86, t87)
    t89 = load t88
    t90 = attr t88, 2 i32
    t91 = load pad
    t92 = load t90
    t93 = add t92, t91
    t90 = t93
    declare start i32
    t94 = load self
    t95 = attr t94, 0 i32
    t96 = ref t95
    t97 = load i
    t98 = call operator[](t96, t97)
    t99 = load t98
    t100 = attr t98, 2 i32
    t101 = load t100
    start = t101
    t102 = load self
    t103 = attr t102, 0 i32
    t104 = ref t103
    t105 = load i
    t106 = call operator[](t104, t105)
    t107 = load t106
    t108 = attr t106, 2 i32
    t109 = load bytes
    t110 = load t108
    t111 = add t110, t109
    t108 = t111
    t112 = load self
    t113 = attr t112, 0 i32
    t114 = ref t113
    t115 = load i
    t116 = call operator[](t114, t115)
    t117 = load t116
    t118 = attr t116, 0 i32
    t119 = load t118
    t120 = load start
    t121 = access t119, t120
    t122 = ref t121
    t123 = cast t122 to i8[]
    return t123
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
        t6 = or t2, t5
    then t6:
        return
    end
    t7 = load data
    call Raw<i8>.release(t7)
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
    t0 = array "[0m"
    io.reset = t0
    t1 = array "[1m"
    io.bold = t1
    t2 = array "[2m"
    io.dim = t2
    t3 = array "[31m"
    io.red = t3
    t4 = array "[32m"
    io.green = t4
    t5 = array "[33m"
    io.yellow = t5
    t6 = array "[34m"
    io.blue = t6
    t7 = array "[35m"
    io.mag = t7
    t8 = array "[36m"
    io.cyan = t8
    t9 = array "[37m"
    io.white = t9
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare m i32[][]
    t12 = array [1 i32, 2 i32]
    t13 = array [3 i32, 4 i32]
    t14 = array [t12, t13]
    m = t14
    t15 = array "m[0][0]="
    t16 = load m
    t17 = access t16, 0 i32
    t18 = load t17
    t19 = access t18, 0 i32
    t20 = load t19
    t21 = array " m[1][1]="
    t22 = load m
    t23 = access t22, 1 i32
    t24 = load t23
    t25 = access t24, 1 i32
    t26 = load t25
    t27 = array "\n"
    t28 = format "%s%d%s%d%s", t15, t20, t21, t26, t27
    call io.out(t28)
    free t28
    t29 = load m
    t30 = access t29, 0 i32
    t31 = load t30
    t32 = access t31, 1 i32
    t32 = 99 i32
    t33 = array "m[0][1]="
    t34 = load m
    t35 = access t34, 0 i32
    t36 = load t35
    t37 = access t36, 1 i32
    t38 = load t37
    t39 = array "\n"
    t40 = format "%s%d%s", t33, t38, t39
    call io.out(t40)
    free t40
    t41 = ref os.argv
    call operator.clean(t41)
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<i8>.alloc(count i32) Mem<i8>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8>.err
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
        declare attr Mem<i8>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Array<HeapChunk>.push(self &Array<HeapChunk>, value HeapChunk) void:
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
        call Array<HeapChunk>.reserve(t8, t13)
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
fn Array<HeapChunk>.grow(self &Array<HeapChunk>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof HeapChunk
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown HeapChunk[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to HeapChunk[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof HeapChunk
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<HeapChunk>.reserve(self &Array<HeapChunk>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<HeapChunk>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<HeapChunk>.alloc(t19)
        declare alloc.value Mem<HeapChunk>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<HeapChunk>.ok
            declare grown &HeapChunk[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<HeapChunk>.copy(t32, t35, t38)
                declare copy.value Mem<HeapChunk>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<HeapChunk>.ok
                    declare p &HeapChunk[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<HeapChunk>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<HeapChunk>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn operator[](list &Array<HeapChunk>, index i32) &HeapChunk:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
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
fn Array<String>.grow(self &Array<String>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof String
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown String[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof String
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<String>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<String>.alloc(t19)
        declare alloc.value Mem<String>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<String>.ok
            declare grown &String[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<String>.copy(t32, t35, t38)
                declare copy.value Mem<String>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<String>.ok
                    declare p &String[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<String>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<String>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<char>.alloc(count i32) Mem<char>:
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
fn Raw<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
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
fn Raw<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<HeapChunk>.alloc(count i32) Mem<HeapChunk>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<HeapChunk>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<HeapChunk>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof HeapChunk
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<HeapChunk>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<HeapChunk>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<HeapChunk>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<HeapChunk>.ok
    t20 = load raw
    t21 = cast t20 to HeapChunk[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<HeapChunk>.copy(dst HeapChunk[], src HeapChunk[], count i32) Mem<HeapChunk>:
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
        declare attr Mem<HeapChunk>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<HeapChunk>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof HeapChunk
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<HeapChunk>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<HeapChunk>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<HeapChunk>.release(data HeapChunk[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<String>.alloc(count i32) Mem<String>:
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
fn Raw<String>.copy(dst String[], src String[], count i32) Mem<String>:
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
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 079 — lexer: :: must be followed by a name

```ucg
```

## 080 — struct: destructor must take no parameters

```ucg
```

## 081 — array: Array push, insert, pop, first, last, resize, reverse

```ucg
global ura.argc i32
global ura.argv i8[][]
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i8>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
global io.reset i8[]
global io.bold i8[]
global io.dim i8[]
global io.red i8[]
global io.green i8[]
global io.yellow i8[]
global io.blue i8[]
global io.mag i8[]
global io.cyan i8[]
global io.white i8[]
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
fn String.grow(self &String, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call String.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<char>.alloc(t19)
        declare alloc.value Mem<char>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<char>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<char>.copy(t32, t35, t38)
                declare copy.value Mem<char>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<char>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<char>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<char>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn Heap.add_chunk(self &Heap, need i32) void:
    declare cap i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    cap = t2
    if:
        t3 = load need
        t4 = load cap
        t5 = gt t3, t4
    then t5:
        t6 = load need
        cap = t6
    end
    t7 = load cap
    t8 = call Raw<i8>.alloc(t7)
    declare alloc.value Mem<i8>
    alloc.value = t8
    t9 = attr alloc.value, 0 i32
    t10 = load t9
    if:
        t11 = eq t10, 0 i32
    then t11:
        t12 = attr alloc.value, 1 i32
        t13 = cast t12 to &Mem<i8>.ok
        declare p &i8[]
        t14 = attr t13, 0 i32
        p = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        declare attr HeapChunk
        t18 = load p
        t19 = load t18
        t20 = attr attr, 0 i32
        t20 = t19
        t21 = load cap
        t22 = attr attr, 1 i32
        t22 = t21
        t23 = attr attr, 2 i32
        t23 = 0 i32
        t24 = load attr
        call Array<HeapChunk>.push(t17, t24)
    elif:
        t25 = eq t10, 1 i32
    then t25:
        return
    end
    return
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    if:
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = not t5
    then t6:
        t7 = load bytes
        t8 = call Raw<i8>.alloc(t7)
        declare alloc.value Mem<i8>
        alloc.value = t8
        t9 = attr alloc.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 0 i32
        then t11:
            t12 = attr alloc.value, 1 i32
            t13 = cast t12 to &Mem<i8>.ok
            declare p &i8[]
            t14 = attr t13, 0 i32
            p = t14
            t15 = load p
            t16 = load t15
            return t16
        elif:
            t17 = eq t10, 1 i32
        then t17:
            t18 = array []
            return t18
        end
    end
    if:
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = eq t22, 0 i32
    then t23:
        t24 = load self
        t25 = ref t24
        t26 = load bytes
        call Heap.add_chunk(t25, t26)
    end
    if:
        t27 = load self
        t28 = attr t27, 0 i32
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = eq t30, 0 i32
    then t31:
        t32 = array []
        return t32
    end
    declare i i32
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = attr t34, 1 i32
    t36 = load t35
    t37 = sub t36, 1 i32
    i = t37
    declare pad i32
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = ref t39
    t41 = load i
    t42 = call operator[](t40, t41)
    t43 = load t42
    t44 = attr t42, 2 i32
    t45 = load t44
    t46 = mod t45, 8 i32
    t47 = sub 8 i32, t46
    t48 = mod t47, 8 i32
    pad = t48
    if:
        t49 = load self
        t50 = attr t49, 0 i32
        t51 = ref t50
        t52 = load i
        t53 = call operator[](t51, t52)
        t54 = load t53
        t55 = attr t53, 2 i32
        t56 = load t55
        t57 = load pad
        t58 = add t56, t57
        t59 = load bytes
        t60 = add t58, t59
        t61 = load self
        t62 = attr t61, 0 i32
        t63 = ref t62
        t64 = load i
        t65 = call operator[](t63, t64)
        t66 = load t65
        t67 = attr t65, 1 i32
        t68 = load t67
        t69 = gt t60, t68
    then t69:
        t70 = load self
        t71 = ref t70
        t72 = load bytes
        call Heap.add_chunk(t71, t72)
        t73 = load self
        t74 = attr t73, 0 i32
        t75 = attr t74, 1 i32
        t76 = load t75
        t77 = sub t76, 1 i32
        i = t77
        pad = 0 i32
        if:
            t78 = load self
            t79 = attr t78, 0 i32
            t80 = attr t79, 1 i32
            t81 = load t80
            t82 = eq t81, 0 i32
        then t82:
            t83 = array []
            return t83
        end
    end
    t84 = load self
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = load i
    t88 = call operator[](t86, t87)
    t89 = load t88
    t90 = attr t88, 2 i32
    t91 = load pad
    t92 = load t90
    t93 = add t92, t91
    t90 = t93
    declare start i32
    t94 = load self
    t95 = attr t94, 0 i32
    t96 = ref t95
    t97 = load i
    t98 = call operator[](t96, t97)
    t99 = load t98
    t100 = attr t98, 2 i32
    t101 = load t100
    start = t101
    t102 = load self
    t103 = attr t102, 0 i32
    t104 = ref t103
    t105 = load i
    t106 = call operator[](t104, t105)
    t107 = load t106
    t108 = attr t106, 2 i32
    t109 = load bytes
    t110 = load t108
    t111 = add t110, t109
    t108 = t111
    t112 = load self
    t113 = attr t112, 0 i32
    t114 = ref t113
    t115 = load i
    t116 = call operator[](t114, t115)
    t117 = load t116
    t118 = attr t116, 0 i32
    t119 = load t118
    t120 = load start
    t121 = access t119, t120
    t122 = ref t121
    t123 = cast t122 to i8[]
    return t123
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
        t6 = or t2, t5
    then t6:
        return
    end
    t7 = load data
    call Raw<i8>.release(t7)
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
    t0 = array "[0m"
    io.reset = t0
    t1 = array "[1m"
    io.bold = t1
    t2 = array "[2m"
    io.dim = t2
    t3 = array "[31m"
    io.red = t3
    t4 = array "[32m"
    io.green = t4
    t5 = array "[33m"
    io.yellow = t5
    t6 = array "[34m"
    io.blue = t6
    t7 = array "[35m"
    io.mag = t7
    t8 = array "[36m"
    io.cyan = t8
    t9 = array "[37m"
    io.white = t9
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a Array<i32>
    t12 = ref a
    call Array<i32>.push(t12, 1 i32)
    t13 = ref a
    call Array<i32>.push(t13, 2 i32)
    t14 = ref a
    call Array<i32>.push(t14, 3 i32)
    t15 = ref a
    call Array<i32>.insert(t15, 0 i32, 0 i32)
    t16 = ref a
    call Array<i32>.insert(t16, 2 i32, 7 i32)
    t17 = ref a
    t18 = call operator[](t17, 0 i32)
    t19 = load t18
    t18 = 10 i32
    t20 = array ""
    t21 = ref a
    t22 = call operator[](t21, 0 i32)
    t23 = load t22
    t24 = load t22
    t25 = array " "
    t26 = ref a
    t27 = call operator[](t26, 1 i32)
    t28 = load t27
    t29 = load t27
    t30 = array " "
    t31 = ref a
    t32 = call operator[](t31, 2 i32)
    t33 = load t32
    t34 = load t32
    t35 = array " "
    t36 = ref a
    t37 = call operator[](t36, 3 i32)
    t38 = load t37
    t39 = load t37
    t40 = array " "
    t41 = ref a
    t42 = call operator[](t41, 4 i32)
    t43 = load t42
    t44 = load t42
    t45 = array " size "
    t46 = ref a
    t47 = call Array<i32>.size(t46)
    t48 = array "\n"
    t49 = format "%s%d%s%d%s%d%s%d%s%d%s%d%s", t20, t24, t25, t29, t30, t34, t35, t39, t40, t44, t45, t47, t48
    call io.out(t49)
    free t49
    declare x i32
    t50 = ref a
    t51 = call Array<i32>.pop(t50)
    x = t51
    declare y i32
    t52 = ref a
    t53 = call Array<i32>.pop(t52, 0 i32)
    y = t53
    declare z i32
    t54 = ref a
    t55 = call Array<i32>.pop(t54, 1 i32)
    z = t55
    t56 = ref a
    t57 = call Array<i32>.last(t56)
    t58 = load t57
    t57 = 9 i32
    t59 = array ""
    t60 = load x
    t61 = array " "
    t62 = load y
    t63 = array " "
    t64 = load z
    t65 = array " "
    t66 = ref a
    t67 = call Array<i32>.first(t66)
    t68 = load t67
    t69 = array " "
    t70 = ref a
    t71 = call Array<i32>.last(t70)
    t72 = load t71
    t73 = array " "
    t74 = ref a
    t75 = call Array<i32>.size(t74)
    t76 = array " "
    t77 = ref a
    t78 = call Array<i32>.is_empty(t77)
    t79 = array "\n"
    t80 = format "%s%d%s%d%s%d%s%d%s%d%s%d%s%s%s", t59, t60, t61, t62, t63, t64, t65, t68, t69, t72, t73, t75, t76, t78, t79
    call io.out(t80)
    free t80
    t81 = ref a
    call Array<i32>.resize(t81, 4 i32)
    t82 = ref a
    call Array<i32>.reverse(t82)
    t83 = array ""
    t84 = ref a
    t85 = call operator[](t84, 0 i32)
    t86 = load t85
    t87 = load t85
    t88 = array " "
    t89 = ref a
    t90 = call operator[](t89, 1 i32)
    t91 = load t90
    t92 = load t90
    t93 = array " "
    t94 = ref a
    t95 = call operator[](t94, 2 i32)
    t96 = load t95
    t97 = load t95
    t98 = array " "
    t99 = ref a
    t100 = call operator[](t99, 3 i32)
    t101 = load t100
    t102 = load t100
    t103 = array " cap "
    t104 = attr a, 2 i32
    t105 = load t104
    t106 = array "\n"
    t107 = format "%s%d%s%d%s%d%s%d%s%d%s", t83, t87, t88, t92, t93, t97, t98, t102, t103, t105, t106
    call io.out(t107)
    free t107
    t108 = ref a
    call Array<i32>.clear(t108)
    t109 = array ""
    t110 = ref a
    t111 = call Array<i32>.size(t110)
    t112 = array " "
    t113 = ref a
    t114 = call Array<i32>.is_empty(t113)
    t115 = array "\n"
    t116 = format "%s%d%s%s%s", t109, t111, t112, t114, t115
    call io.out(t116)
    free t116
    declare c Array<i8>
    t117 = ref c
    call Array<i8>.push(t117, 104 i8)
    t118 = ref c
    call Array<i8>.push(t118, 105 i8)
    t119 = array ""
    t120 = ref c
    t121 = call operator[](t120, 0 i32)
    t122 = load t121
    t123 = load t121
    t124 = cast t123 to i32
    t125 = array ""
    t126 = ref c
    t127 = call operator[](t126, 1 i32)
    t128 = load t127
    t129 = load t127
    t130 = cast t129 to i32
    t131 = array " "
    t132 = array "Array<i8>"
    t133 = array "\n"
    t134 = format "%s%d%s%d%s%s%s", t119, t124, t125, t130, t131, t132, t133
    call io.out(t134)
    free t134
    t135 = ref c
    call operator.clean(t135)
    t136 = ref a
    call operator.clean(t136)
    t137 = ref os.argv
    call operator.clean(t137)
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<i8>.alloc(count i32) Mem<i8>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8>.err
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
        declare attr Mem<i8>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8>.copy(dst i8[], src i8[], count i32) Mem<i8>:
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
        declare attr Mem<i8>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i8>.err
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
    declare attr Mem<i8>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i8>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<i8>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Array<HeapChunk>.push(self &Array<HeapChunk>, value HeapChunk) void:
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
        call Array<HeapChunk>.reserve(t8, t13)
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
fn Array<HeapChunk>.grow(self &Array<HeapChunk>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof HeapChunk
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown HeapChunk[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to HeapChunk[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof HeapChunk
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<HeapChunk>.reserve(self &Array<HeapChunk>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<HeapChunk>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<HeapChunk>.alloc(t19)
        declare alloc.value Mem<HeapChunk>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<HeapChunk>.ok
            declare grown &HeapChunk[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<HeapChunk>.copy(t32, t35, t38)
                declare copy.value Mem<HeapChunk>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<HeapChunk>.ok
                    declare p &HeapChunk[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<HeapChunk>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<HeapChunk>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn operator[](list &Array<HeapChunk>, index i32) &HeapChunk:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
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
fn Array<String>.grow(self &Array<String>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof String
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown String[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof String
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<String>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<String>.alloc(t19)
        declare alloc.value Mem<String>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<String>.ok
            declare grown &String[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<String>.copy(t32, t35, t38)
                declare copy.value Mem<String>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<String>.ok
                    declare p &String[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<String>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<String>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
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
fn Array<i32>.grow(self &Array<i32>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i32
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i32[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i32[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i32
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<i32>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<i32>.alloc(t19)
        declare alloc.value Mem<i32>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<i32>.ok
            declare grown &i32[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<i32>.copy(t32, t35, t38)
                declare copy.value Mem<i32>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<i32>.ok
                    declare p &i32[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<i32>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<i32>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Array<i8>.push(self &Array<i8>, value i8) void:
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
        call Array<i8>.reserve(t8, t13)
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
fn Array<i8>.grow(self &Array<i8>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<i8>.reserve(self &Array<i8>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<i8>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<i8>.alloc(t19)
        declare alloc.value Mem<i8>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<i8>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<i8>.copy(t32, t35, t38)
                declare copy.value Mem<i8>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<i8>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<i8>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<i8>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn Array<i8>.clear(self &Array<i8>) void:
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
fn operator[](list &Array<i8>, index i32) &i8:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<i8>) void:
    t0 = load list
    t1 = ref t0
    call Array<i8>.clear(t1)
    t2 = load list
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<char>.alloc(count i32) Mem<char>:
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
fn Raw<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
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
fn Raw<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<HeapChunk>.alloc(count i32) Mem<HeapChunk>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<HeapChunk>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<HeapChunk>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof HeapChunk
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<HeapChunk>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<HeapChunk>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<HeapChunk>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<HeapChunk>.ok
    t20 = load raw
    t21 = cast t20 to HeapChunk[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<HeapChunk>.copy(dst HeapChunk[], src HeapChunk[], count i32) Mem<HeapChunk>:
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
        declare attr Mem<HeapChunk>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<HeapChunk>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof HeapChunk
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<HeapChunk>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<HeapChunk>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<HeapChunk>.release(data HeapChunk[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<String>.alloc(count i32) Mem<String>:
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
fn Raw<String>.copy(dst String[], src String[], count i32) Mem<String>:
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
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<i32>.alloc(count i32) Mem<i32>:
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
fn Raw<i32>.copy(dst i32[], src i32[], count i32) Mem<i32>:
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
fn Raw<i32>.release(data i32[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 082 — array: heap array with calloc, zero-init, write, free

```ucg
global ura.argc i32
global ura.argv i8[][]
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
global io.reset i8[]
global io.bold i8[]
global io.dim i8[]
global io.red i8[]
global io.green i8[]
global io.yellow i8[]
global io.blue i8[]
global io.mag i8[]
global io.cyan i8[]
global io.white i8[]
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
fn String.grow(self &String, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call String.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<char>.alloc(t19)
        declare alloc.value Mem<char>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<char>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<char>.copy(t32, t35, t38)
                declare copy.value Mem<char>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<char>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<char>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<char>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn Heap.add_chunk(self &Heap, need i32) void:
    declare cap i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    cap = t2
    if:
        t3 = load need
        t4 = load cap
        t5 = gt t3, t4
    then t5:
        t6 = load need
        cap = t6
    end
    t7 = load cap
    t8 = call Raw<i8>.alloc(t7)
    declare alloc.value Mem<i8>
    alloc.value = t8
    t9 = attr alloc.value, 0 i32
    t10 = load t9
    if:
        t11 = eq t10, 0 i32
    then t11:
        t12 = attr alloc.value, 1 i32
        t13 = cast t12 to &Mem<i8>.ok
        declare p &i8[]
        t14 = attr t13, 0 i32
        p = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        declare attr HeapChunk
        t18 = load p
        t19 = load t18
        t20 = attr attr, 0 i32
        t20 = t19
        t21 = load cap
        t22 = attr attr, 1 i32
        t22 = t21
        t23 = attr attr, 2 i32
        t23 = 0 i32
        t24 = load attr
        call Array<HeapChunk>.push(t17, t24)
    elif:
        t25 = eq t10, 1 i32
    then t25:
        return
    end
    return
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    if:
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = not t5
    then t6:
        t7 = load bytes
        t8 = call Raw<i8>.alloc(t7)
        declare alloc.value Mem<i8>
        alloc.value = t8
        t9 = attr alloc.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 0 i32
        then t11:
            t12 = attr alloc.value, 1 i32
            t13 = cast t12 to &Mem<i8>.ok
            declare p &i8[]
            t14 = attr t13, 0 i32
            p = t14
            t15 = load p
            t16 = load t15
            return t16
        elif:
            t17 = eq t10, 1 i32
        then t17:
            t18 = array []
            return t18
        end
    end
    if:
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = eq t22, 0 i32
    then t23:
        t24 = load self
        t25 = ref t24
        t26 = load bytes
        call Heap.add_chunk(t25, t26)
    end
    if:
        t27 = load self
        t28 = attr t27, 0 i32
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = eq t30, 0 i32
    then t31:
        t32 = array []
        return t32
    end
    declare i i32
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = attr t34, 1 i32
    t36 = load t35
    t37 = sub t36, 1 i32
    i = t37
    declare pad i32
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = ref t39
    t41 = load i
    t42 = call operator[](t40, t41)
    t43 = load t42
    t44 = attr t42, 2 i32
    t45 = load t44
    t46 = mod t45, 8 i32
    t47 = sub 8 i32, t46
    t48 = mod t47, 8 i32
    pad = t48
    if:
        t49 = load self
        t50 = attr t49, 0 i32
        t51 = ref t50
        t52 = load i
        t53 = call operator[](t51, t52)
        t54 = load t53
        t55 = attr t53, 2 i32
        t56 = load t55
        t57 = load pad
        t58 = add t56, t57
        t59 = load bytes
        t60 = add t58, t59
        t61 = load self
        t62 = attr t61, 0 i32
        t63 = ref t62
        t64 = load i
        t65 = call operator[](t63, t64)
        t66 = load t65
        t67 = attr t65, 1 i32
        t68 = load t67
        t69 = gt t60, t68
    then t69:
        t70 = load self
        t71 = ref t70
        t72 = load bytes
        call Heap.add_chunk(t71, t72)
        t73 = load self
        t74 = attr t73, 0 i32
        t75 = attr t74, 1 i32
        t76 = load t75
        t77 = sub t76, 1 i32
        i = t77
        pad = 0 i32
        if:
            t78 = load self
            t79 = attr t78, 0 i32
            t80 = attr t79, 1 i32
            t81 = load t80
            t82 = eq t81, 0 i32
        then t82:
            t83 = array []
            return t83
        end
    end
    t84 = load self
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = load i
    t88 = call operator[](t86, t87)
    t89 = load t88
    t90 = attr t88, 2 i32
    t91 = load pad
    t92 = load t90
    t93 = add t92, t91
    t90 = t93
    declare start i32
    t94 = load self
    t95 = attr t94, 0 i32
    t96 = ref t95
    t97 = load i
    t98 = call operator[](t96, t97)
    t99 = load t98
    t100 = attr t98, 2 i32
    t101 = load t100
    start = t101
    t102 = load self
    t103 = attr t102, 0 i32
    t104 = ref t103
    t105 = load i
    t106 = call operator[](t104, t105)
    t107 = load t106
    t108 = attr t106, 2 i32
    t109 = load bytes
    t110 = load t108
    t111 = add t110, t109
    t108 = t111
    t112 = load self
    t113 = attr t112, 0 i32
    t114 = ref t113
    t115 = load i
    t116 = call operator[](t114, t115)
    t117 = load t116
    t118 = attr t116, 0 i32
    t119 = load t118
    t120 = load start
    t121 = access t119, t120
    t122 = ref t121
    t123 = cast t122 to i8[]
    return t123
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
        t6 = or t2, t5
    then t6:
        return
    end
    t7 = load data
    call Raw<i8>.release(t7)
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
    t0 = array "[0m"
    io.reset = t0
    t1 = array "[1m"
    io.bold = t1
    t2 = array "[2m"
    io.dim = t2
    t3 = array "[31m"
    io.red = t3
    t4 = array "[32m"
    io.green = t4
    t5 = array "[33m"
    io.yellow = t5
    t6 = array "[34m"
    io.blue = t6
    t7 = array "[35m"
    io.mag = t7
    t8 = array "[36m"
    io.cyan = t8
    t9 = array "[37m"
    io.white = t9
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a i32[]
    t12 = cast 5 i32 to u64
    t13 = sizeof i32
    t14 = cast t13 to u64
    t15 = call calloc(t12, t14)
    t16 = cast t15 to i32[]
    a = t16
    t17 = load a
    t18 = access t17, 2 i32
    t18 = 42 i32
    t19 = array "a[0]="
    t20 = load a
    t21 = access t20, 0 i32
    t22 = load t21
    t23 = array " a[2]="
    t24 = load a
    t25 = access t24, 2 i32
    t26 = load t25
    t27 = array "\n"
    t28 = format "%s%d%s%d%s", t19, t22, t23, t26, t27
    call io.out(t28)
    free t28
    t29 = load a
    t30 = cast t29 to i8[]
    call free(t30)
    t31 = ref os.argv
    call operator.clean(t31)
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<i8>.alloc(count i32) Mem<i8>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8>.err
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
        declare attr Mem<i8>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Array<HeapChunk>.push(self &Array<HeapChunk>, value HeapChunk) void:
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
        call Array<HeapChunk>.reserve(t8, t13)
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
fn Array<HeapChunk>.grow(self &Array<HeapChunk>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof HeapChunk
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown HeapChunk[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to HeapChunk[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof HeapChunk
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<HeapChunk>.reserve(self &Array<HeapChunk>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<HeapChunk>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<HeapChunk>.alloc(t19)
        declare alloc.value Mem<HeapChunk>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<HeapChunk>.ok
            declare grown &HeapChunk[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<HeapChunk>.copy(t32, t35, t38)
                declare copy.value Mem<HeapChunk>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<HeapChunk>.ok
                    declare p &HeapChunk[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<HeapChunk>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<HeapChunk>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn operator[](list &Array<HeapChunk>, index i32) &HeapChunk:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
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
fn Array<String>.grow(self &Array<String>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof String
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown String[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof String
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<String>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<String>.alloc(t19)
        declare alloc.value Mem<String>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<String>.ok
            declare grown &String[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<String>.copy(t32, t35, t38)
                declare copy.value Mem<String>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<String>.ok
                    declare p &String[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<String>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<String>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<char>.alloc(count i32) Mem<char>:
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
fn Raw<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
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
fn Raw<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<HeapChunk>.alloc(count i32) Mem<HeapChunk>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<HeapChunk>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<HeapChunk>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof HeapChunk
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<HeapChunk>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<HeapChunk>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<HeapChunk>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<HeapChunk>.ok
    t20 = load raw
    t21 = cast t20 to HeapChunk[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<HeapChunk>.copy(dst HeapChunk[], src HeapChunk[], count i32) Mem<HeapChunk>:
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
        declare attr Mem<HeapChunk>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<HeapChunk>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof HeapChunk
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<HeapChunk>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<HeapChunk>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<HeapChunk>.release(data HeapChunk[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<String>.alloc(count i32) Mem<String>:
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
fn Raw<String>.copy(dst String[], src String[], count i32) Mem<String>:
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
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 083 — array: heap array with a runtime size via calloc

```ucg
global ura.argc i32
global ura.argv i8[][]
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
global io.reset i8[]
global io.bold i8[]
global io.dim i8[]
global io.red i8[]
global io.green i8[]
global io.yellow i8[]
global io.blue i8[]
global io.mag i8[]
global io.cyan i8[]
global io.white i8[]
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
fn String.grow(self &String, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call String.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<char>.alloc(t19)
        declare alloc.value Mem<char>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<char>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<char>.copy(t32, t35, t38)
                declare copy.value Mem<char>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<char>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<char>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<char>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn Heap.add_chunk(self &Heap, need i32) void:
    declare cap i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    cap = t2
    if:
        t3 = load need
        t4 = load cap
        t5 = gt t3, t4
    then t5:
        t6 = load need
        cap = t6
    end
    t7 = load cap
    t8 = call Raw<i8>.alloc(t7)
    declare alloc.value Mem<i8>
    alloc.value = t8
    t9 = attr alloc.value, 0 i32
    t10 = load t9
    if:
        t11 = eq t10, 0 i32
    then t11:
        t12 = attr alloc.value, 1 i32
        t13 = cast t12 to &Mem<i8>.ok
        declare p &i8[]
        t14 = attr t13, 0 i32
        p = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        declare attr HeapChunk
        t18 = load p
        t19 = load t18
        t20 = attr attr, 0 i32
        t20 = t19
        t21 = load cap
        t22 = attr attr, 1 i32
        t22 = t21
        t23 = attr attr, 2 i32
        t23 = 0 i32
        t24 = load attr
        call Array<HeapChunk>.push(t17, t24)
    elif:
        t25 = eq t10, 1 i32
    then t25:
        return
    end
    return
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    if:
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = not t5
    then t6:
        t7 = load bytes
        t8 = call Raw<i8>.alloc(t7)
        declare alloc.value Mem<i8>
        alloc.value = t8
        t9 = attr alloc.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 0 i32
        then t11:
            t12 = attr alloc.value, 1 i32
            t13 = cast t12 to &Mem<i8>.ok
            declare p &i8[]
            t14 = attr t13, 0 i32
            p = t14
            t15 = load p
            t16 = load t15
            return t16
        elif:
            t17 = eq t10, 1 i32
        then t17:
            t18 = array []
            return t18
        end
    end
    if:
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = eq t22, 0 i32
    then t23:
        t24 = load self
        t25 = ref t24
        t26 = load bytes
        call Heap.add_chunk(t25, t26)
    end
    if:
        t27 = load self
        t28 = attr t27, 0 i32
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = eq t30, 0 i32
    then t31:
        t32 = array []
        return t32
    end
    declare i i32
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = attr t34, 1 i32
    t36 = load t35
    t37 = sub t36, 1 i32
    i = t37
    declare pad i32
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = ref t39
    t41 = load i
    t42 = call operator[](t40, t41)
    t43 = load t42
    t44 = attr t42, 2 i32
    t45 = load t44
    t46 = mod t45, 8 i32
    t47 = sub 8 i32, t46
    t48 = mod t47, 8 i32
    pad = t48
    if:
        t49 = load self
        t50 = attr t49, 0 i32
        t51 = ref t50
        t52 = load i
        t53 = call operator[](t51, t52)
        t54 = load t53
        t55 = attr t53, 2 i32
        t56 = load t55
        t57 = load pad
        t58 = add t56, t57
        t59 = load bytes
        t60 = add t58, t59
        t61 = load self
        t62 = attr t61, 0 i32
        t63 = ref t62
        t64 = load i
        t65 = call operator[](t63, t64)
        t66 = load t65
        t67 = attr t65, 1 i32
        t68 = load t67
        t69 = gt t60, t68
    then t69:
        t70 = load self
        t71 = ref t70
        t72 = load bytes
        call Heap.add_chunk(t71, t72)
        t73 = load self
        t74 = attr t73, 0 i32
        t75 = attr t74, 1 i32
        t76 = load t75
        t77 = sub t76, 1 i32
        i = t77
        pad = 0 i32
        if:
            t78 = load self
            t79 = attr t78, 0 i32
            t80 = attr t79, 1 i32
            t81 = load t80
            t82 = eq t81, 0 i32
        then t82:
            t83 = array []
            return t83
        end
    end
    t84 = load self
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = load i
    t88 = call operator[](t86, t87)
    t89 = load t88
    t90 = attr t88, 2 i32
    t91 = load pad
    t92 = load t90
    t93 = add t92, t91
    t90 = t93
    declare start i32
    t94 = load self
    t95 = attr t94, 0 i32
    t96 = ref t95
    t97 = load i
    t98 = call operator[](t96, t97)
    t99 = load t98
    t100 = attr t98, 2 i32
    t101 = load t100
    start = t101
    t102 = load self
    t103 = attr t102, 0 i32
    t104 = ref t103
    t105 = load i
    t106 = call operator[](t104, t105)
    t107 = load t106
    t108 = attr t106, 2 i32
    t109 = load bytes
    t110 = load t108
    t111 = add t110, t109
    t108 = t111
    t112 = load self
    t113 = attr t112, 0 i32
    t114 = ref t113
    t115 = load i
    t116 = call operator[](t114, t115)
    t117 = load t116
    t118 = attr t116, 0 i32
    t119 = load t118
    t120 = load start
    t121 = access t119, t120
    t122 = ref t121
    t123 = cast t122 to i8[]
    return t123
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
        t6 = or t2, t5
    then t6:
        return
    end
    t7 = load data
    call Raw<i8>.release(t7)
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
    t0 = array "[0m"
    io.reset = t0
    t1 = array "[1m"
    io.bold = t1
    t2 = array "[2m"
    io.dim = t2
    t3 = array "[31m"
    io.red = t3
    t4 = array "[32m"
    io.green = t4
    t5 = array "[33m"
    io.yellow = t5
    t6 = array "[34m"
    io.blue = t6
    t7 = array "[35m"
    io.mag = t7
    t8 = array "[36m"
    io.cyan = t8
    t9 = array "[37m"
    io.white = t9
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare n i32
    n = 3 i32
    declare a i32[]
    t12 = load n
    t13 = mul t12, 2 i32
    t14 = cast t13 to u64
    t15 = sizeof i32
    t16 = cast t15 to u64
    t17 = call calloc(t14, t16)
    t18 = cast t17 to i32[]
    a = t18
    t19 = load a
    t20 = access t19, 5 i32
    t20 = 7 i32
    t21 = array "a[5]="
    t22 = load a
    t23 = access t22, 5 i32
    t24 = load t23
    t25 = array " a[0]="
    t26 = load a
    t27 = access t26, 0 i32
    t28 = load t27
    t29 = array "\n"
    t30 = format "%s%d%s%d%s", t21, t24, t25, t28, t29
    call io.out(t30)
    free t30
    t31 = load a
    t32 = cast t31 to i8[]
    call free(t32)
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<i8>.alloc(count i32) Mem<i8>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8>.err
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
        declare attr Mem<i8>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Array<HeapChunk>.push(self &Array<HeapChunk>, value HeapChunk) void:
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
        call Array<HeapChunk>.reserve(t8, t13)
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
fn Array<HeapChunk>.grow(self &Array<HeapChunk>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof HeapChunk
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown HeapChunk[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to HeapChunk[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof HeapChunk
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<HeapChunk>.reserve(self &Array<HeapChunk>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<HeapChunk>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<HeapChunk>.alloc(t19)
        declare alloc.value Mem<HeapChunk>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<HeapChunk>.ok
            declare grown &HeapChunk[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<HeapChunk>.copy(t32, t35, t38)
                declare copy.value Mem<HeapChunk>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<HeapChunk>.ok
                    declare p &HeapChunk[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<HeapChunk>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<HeapChunk>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn operator[](list &Array<HeapChunk>, index i32) &HeapChunk:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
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
fn Array<String>.grow(self &Array<String>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof String
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown String[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof String
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<String>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<String>.alloc(t19)
        declare alloc.value Mem<String>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<String>.ok
            declare grown &String[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<String>.copy(t32, t35, t38)
                declare copy.value Mem<String>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<String>.ok
                    declare p &String[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<String>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<String>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<char>.alloc(count i32) Mem<char>:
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
fn Raw<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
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
fn Raw<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<HeapChunk>.alloc(count i32) Mem<HeapChunk>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<HeapChunk>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<HeapChunk>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof HeapChunk
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<HeapChunk>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<HeapChunk>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<HeapChunk>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<HeapChunk>.ok
    t20 = load raw
    t21 = cast t20 to HeapChunk[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<HeapChunk>.copy(dst HeapChunk[], src HeapChunk[], count i32) Mem<HeapChunk>:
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
        declare attr Mem<HeapChunk>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<HeapChunk>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof HeapChunk
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<HeapChunk>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<HeapChunk>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<HeapChunk>.release(data HeapChunk[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<String>.alloc(count i32) Mem<String>:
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
fn Raw<String>.copy(dst String[], src String[], count i32) Mem<String>:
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
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 084 — array: fill a heap char buffer by index, print it, free it

```ucg
global ura.argc i32
global ura.argv i8[][]
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
global io.reset i8[]
global io.bold i8[]
global io.dim i8[]
global io.red i8[]
global io.green i8[]
global io.yellow i8[]
global io.blue i8[]
global io.mag i8[]
global io.cyan i8[]
global io.white i8[]
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
fn String.grow(self &String, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call String.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<char>.alloc(t19)
        declare alloc.value Mem<char>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<char>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<char>.copy(t32, t35, t38)
                declare copy.value Mem<char>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<char>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<char>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<char>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn Heap.add_chunk(self &Heap, need i32) void:
    declare cap i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    cap = t2
    if:
        t3 = load need
        t4 = load cap
        t5 = gt t3, t4
    then t5:
        t6 = load need
        cap = t6
    end
    t7 = load cap
    t8 = call Raw<i8>.alloc(t7)
    declare alloc.value Mem<i8>
    alloc.value = t8
    t9 = attr alloc.value, 0 i32
    t10 = load t9
    if:
        t11 = eq t10, 0 i32
    then t11:
        t12 = attr alloc.value, 1 i32
        t13 = cast t12 to &Mem<i8>.ok
        declare p &i8[]
        t14 = attr t13, 0 i32
        p = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        declare attr HeapChunk
        t18 = load p
        t19 = load t18
        t20 = attr attr, 0 i32
        t20 = t19
        t21 = load cap
        t22 = attr attr, 1 i32
        t22 = t21
        t23 = attr attr, 2 i32
        t23 = 0 i32
        t24 = load attr
        call Array<HeapChunk>.push(t17, t24)
    elif:
        t25 = eq t10, 1 i32
    then t25:
        return
    end
    return
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    if:
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = not t5
    then t6:
        t7 = load bytes
        t8 = call Raw<i8>.alloc(t7)
        declare alloc.value Mem<i8>
        alloc.value = t8
        t9 = attr alloc.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 0 i32
        then t11:
            t12 = attr alloc.value, 1 i32
            t13 = cast t12 to &Mem<i8>.ok
            declare p &i8[]
            t14 = attr t13, 0 i32
            p = t14
            t15 = load p
            t16 = load t15
            return t16
        elif:
            t17 = eq t10, 1 i32
        then t17:
            t18 = array []
            return t18
        end
    end
    if:
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = eq t22, 0 i32
    then t23:
        t24 = load self
        t25 = ref t24
        t26 = load bytes
        call Heap.add_chunk(t25, t26)
    end
    if:
        t27 = load self
        t28 = attr t27, 0 i32
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = eq t30, 0 i32
    then t31:
        t32 = array []
        return t32
    end
    declare i i32
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = attr t34, 1 i32
    t36 = load t35
    t37 = sub t36, 1 i32
    i = t37
    declare pad i32
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = ref t39
    t41 = load i
    t42 = call operator[](t40, t41)
    t43 = load t42
    t44 = attr t42, 2 i32
    t45 = load t44
    t46 = mod t45, 8 i32
    t47 = sub 8 i32, t46
    t48 = mod t47, 8 i32
    pad = t48
    if:
        t49 = load self
        t50 = attr t49, 0 i32
        t51 = ref t50
        t52 = load i
        t53 = call operator[](t51, t52)
        t54 = load t53
        t55 = attr t53, 2 i32
        t56 = load t55
        t57 = load pad
        t58 = add t56, t57
        t59 = load bytes
        t60 = add t58, t59
        t61 = load self
        t62 = attr t61, 0 i32
        t63 = ref t62
        t64 = load i
        t65 = call operator[](t63, t64)
        t66 = load t65
        t67 = attr t65, 1 i32
        t68 = load t67
        t69 = gt t60, t68
    then t69:
        t70 = load self
        t71 = ref t70
        t72 = load bytes
        call Heap.add_chunk(t71, t72)
        t73 = load self
        t74 = attr t73, 0 i32
        t75 = attr t74, 1 i32
        t76 = load t75
        t77 = sub t76, 1 i32
        i = t77
        pad = 0 i32
        if:
            t78 = load self
            t79 = attr t78, 0 i32
            t80 = attr t79, 1 i32
            t81 = load t80
            t82 = eq t81, 0 i32
        then t82:
            t83 = array []
            return t83
        end
    end
    t84 = load self
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = load i
    t88 = call operator[](t86, t87)
    t89 = load t88
    t90 = attr t88, 2 i32
    t91 = load pad
    t92 = load t90
    t93 = add t92, t91
    t90 = t93
    declare start i32
    t94 = load self
    t95 = attr t94, 0 i32
    t96 = ref t95
    t97 = load i
    t98 = call operator[](t96, t97)
    t99 = load t98
    t100 = attr t98, 2 i32
    t101 = load t100
    start = t101
    t102 = load self
    t103 = attr t102, 0 i32
    t104 = ref t103
    t105 = load i
    t106 = call operator[](t104, t105)
    t107 = load t106
    t108 = attr t106, 2 i32
    t109 = load bytes
    t110 = load t108
    t111 = add t110, t109
    t108 = t111
    t112 = load self
    t113 = attr t112, 0 i32
    t114 = ref t113
    t115 = load i
    t116 = call operator[](t114, t115)
    t117 = load t116
    t118 = attr t116, 0 i32
    t119 = load t118
    t120 = load start
    t121 = access t119, t120
    t122 = ref t121
    t123 = cast t122 to i8[]
    return t123
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
        t6 = or t2, t5
    then t6:
        return
    end
    t7 = load data
    call Raw<i8>.release(t7)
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
    t0 = array "[0m"
    io.reset = t0
    t1 = array "[1m"
    io.bold = t1
    t2 = array "[2m"
    io.dim = t2
    t3 = array "[31m"
    io.red = t3
    t4 = array "[32m"
    io.green = t4
    t5 = array "[33m"
    io.yellow = t5
    t6 = array "[34m"
    io.blue = t6
    t7 = array "[35m"
    io.mag = t7
    t8 = array "[36m"
    io.cyan = t8
    t9 = array "[37m"
    io.white = t9
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare str i8[]
    t12 = cast 8 i32 to u64
    t13 = sizeof i8
    t14 = cast t13 to u64
    t15 = call calloc(t12, t14)
    t16 = cast t15 to i8[]
    str = t16
    t17 = load str
    t18 = access t17, 0 i32
    t18 = 68 i8
    t19 = load str
    t20 = access t19, 1 i32
    t20 = 85 i8
    t21 = load str
    t22 = access t21, 2 i32
    t22 = 78 i8
    t23 = load str
    t24 = access t23, 3 i32
    t24 = 71 i8
    t25 = load str
    t26 = access t25, 4 i32
    t26 = 69 i8
    t27 = load str
    t28 = access t27, 5 i32
    t28 = 79 i8
    t29 = load str
    t30 = access t29, 6 i32
    t30 = 78 i8
    t31 = load str
    t32 = access t31, 7 i32
    t33 = cast 0 i32 to i8
    t32 = t33
    t34 = array ""
    t35 = load str
    t36 = array "\n"
    t37 = format "%s%s%s", t34, t35, t36
    call io.out(t37)
    free t37
    t38 = load str
    t39 = cast t38 to i8[]
    call free(t39)
    t40 = ref os.argv
    call operator.clean(t40)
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<i8>.alloc(count i32) Mem<i8>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8>.err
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
        declare attr Mem<i8>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Array<HeapChunk>.push(self &Array<HeapChunk>, value HeapChunk) void:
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
        call Array<HeapChunk>.reserve(t8, t13)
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
fn Array<HeapChunk>.grow(self &Array<HeapChunk>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof HeapChunk
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown HeapChunk[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to HeapChunk[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof HeapChunk
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<HeapChunk>.reserve(self &Array<HeapChunk>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<HeapChunk>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<HeapChunk>.alloc(t19)
        declare alloc.value Mem<HeapChunk>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<HeapChunk>.ok
            declare grown &HeapChunk[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<HeapChunk>.copy(t32, t35, t38)
                declare copy.value Mem<HeapChunk>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<HeapChunk>.ok
                    declare p &HeapChunk[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<HeapChunk>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<HeapChunk>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn operator[](list &Array<HeapChunk>, index i32) &HeapChunk:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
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
fn Array<String>.grow(self &Array<String>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof String
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown String[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof String
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<String>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<String>.alloc(t19)
        declare alloc.value Mem<String>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<String>.ok
            declare grown &String[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<String>.copy(t32, t35, t38)
                declare copy.value Mem<String>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<String>.ok
                    declare p &String[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<String>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<String>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<char>.alloc(count i32) Mem<char>:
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
fn Raw<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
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
fn Raw<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<HeapChunk>.alloc(count i32) Mem<HeapChunk>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<HeapChunk>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<HeapChunk>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof HeapChunk
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<HeapChunk>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<HeapChunk>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<HeapChunk>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<HeapChunk>.ok
    t20 = load raw
    t21 = cast t20 to HeapChunk[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<HeapChunk>.copy(dst HeapChunk[], src HeapChunk[], count i32) Mem<HeapChunk>:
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
        declare attr Mem<HeapChunk>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<HeapChunk>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof HeapChunk
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<HeapChunk>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<HeapChunk>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<HeapChunk>.release(data HeapChunk[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<String>.alloc(count i32) Mem<String>:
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
fn Raw<String>.copy(dst String[], src String[], count i32) Mem<String>:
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
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 085 — array: array literals: one element, expressions, and strings

```ucg
global ura.argc i32
global ura.argv i8[][]
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i8[]>(data i8[][], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
global io.reset i8[]
global io.bold i8[]
global io.dim i8[]
global io.red i8[]
global io.green i8[]
global io.yellow i8[]
global io.blue i8[]
global io.mag i8[]
global io.cyan i8[]
global io.white i8[]
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<i8[]>.ok(ptr i8[][])
struct Mem<i8[]>.err()
spec Mem<i8[]>(Mem<i8[]>.ok, Mem<i8[]>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
fn String.grow(self &String, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call String.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<char>.alloc(t19)
        declare alloc.value Mem<char>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<char>.ok
            declare grown &i8[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<char>.copy(t32, t35, t38)
                declare copy.value Mem<char>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<char>.ok
                    declare p &i8[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<char>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<char>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn Heap.add_chunk(self &Heap, need i32) void:
    declare cap i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    cap = t2
    if:
        t3 = load need
        t4 = load cap
        t5 = gt t3, t4
    then t5:
        t6 = load need
        cap = t6
    end
    t7 = load cap
    t8 = call Raw<i8>.alloc(t7)
    declare alloc.value Mem<i8>
    alloc.value = t8
    t9 = attr alloc.value, 0 i32
    t10 = load t9
    if:
        t11 = eq t10, 0 i32
    then t11:
        t12 = attr alloc.value, 1 i32
        t13 = cast t12 to &Mem<i8>.ok
        declare p &i8[]
        t14 = attr t13, 0 i32
        p = t14
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        declare attr HeapChunk
        t18 = load p
        t19 = load t18
        t20 = attr attr, 0 i32
        t20 = t19
        t21 = load cap
        t22 = attr attr, 1 i32
        t22 = t21
        t23 = attr attr, 2 i32
        t23 = 0 i32
        t24 = load attr
        call Array<HeapChunk>.push(t17, t24)
    elif:
        t25 = eq t10, 1 i32
    then t25:
        return
    end
    return
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    if:
        t3 = load self
        t4 = attr t3, 2 i32
        t5 = load t4
        t6 = not t5
    then t6:
        t7 = load bytes
        t8 = call Raw<i8>.alloc(t7)
        declare alloc.value Mem<i8>
        alloc.value = t8
        t9 = attr alloc.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 0 i32
        then t11:
            t12 = attr alloc.value, 1 i32
            t13 = cast t12 to &Mem<i8>.ok
            declare p &i8[]
            t14 = attr t13, 0 i32
            p = t14
            t15 = load p
            t16 = load t15
            return t16
        elif:
            t17 = eq t10, 1 i32
        then t17:
            t18 = array []
            return t18
        end
    end
    if:
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = eq t22, 0 i32
    then t23:
        t24 = load self
        t25 = ref t24
        t26 = load bytes
        call Heap.add_chunk(t25, t26)
    end
    if:
        t27 = load self
        t28 = attr t27, 0 i32
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = eq t30, 0 i32
    then t31:
        t32 = array []
        return t32
    end
    declare i i32
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = attr t34, 1 i32
    t36 = load t35
    t37 = sub t36, 1 i32
    i = t37
    declare pad i32
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = ref t39
    t41 = load i
    t42 = call operator[](t40, t41)
    t43 = load t42
    t44 = attr t42, 2 i32
    t45 = load t44
    t46 = mod t45, 8 i32
    t47 = sub 8 i32, t46
    t48 = mod t47, 8 i32
    pad = t48
    if:
        t49 = load self
        t50 = attr t49, 0 i32
        t51 = ref t50
        t52 = load i
        t53 = call operator[](t51, t52)
        t54 = load t53
        t55 = attr t53, 2 i32
        t56 = load t55
        t57 = load pad
        t58 = add t56, t57
        t59 = load bytes
        t60 = add t58, t59
        t61 = load self
        t62 = attr t61, 0 i32
        t63 = ref t62
        t64 = load i
        t65 = call operator[](t63, t64)
        t66 = load t65
        t67 = attr t65, 1 i32
        t68 = load t67
        t69 = gt t60, t68
    then t69:
        t70 = load self
        t71 = ref t70
        t72 = load bytes
        call Heap.add_chunk(t71, t72)
        t73 = load self
        t74 = attr t73, 0 i32
        t75 = attr t74, 1 i32
        t76 = load t75
        t77 = sub t76, 1 i32
        i = t77
        pad = 0 i32
        if:
            t78 = load self
            t79 = attr t78, 0 i32
            t80 = attr t79, 1 i32
            t81 = load t80
            t82 = eq t81, 0 i32
        then t82:
            t83 = array []
            return t83
        end
    end
    t84 = load self
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = load i
    t88 = call operator[](t86, t87)
    t89 = load t88
    t90 = attr t88, 2 i32
    t91 = load pad
    t92 = load t90
    t93 = add t92, t91
    t90 = t93
    declare start i32
    t94 = load self
    t95 = attr t94, 0 i32
    t96 = ref t95
    t97 = load i
    t98 = call operator[](t96, t97)
    t99 = load t98
    t100 = attr t98, 2 i32
    t101 = load t100
    start = t101
    t102 = load self
    t103 = attr t102, 0 i32
    t104 = ref t103
    t105 = load i
    t106 = call operator[](t104, t105)
    t107 = load t106
    t108 = attr t106, 2 i32
    t109 = load bytes
    t110 = load t108
    t111 = add t110, t109
    t108 = t111
    t112 = load self
    t113 = attr t112, 0 i32
    t114 = ref t113
    t115 = load i
    t116 = call operator[](t114, t115)
    t117 = load t116
    t118 = attr t116, 0 i32
    t119 = load t118
    t120 = load start
    t121 = access t119, t120
    t122 = ref t121
    t123 = cast t122 to i8[]
    return t123
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
        t6 = or t2, t5
    then t6:
        return
    end
    t7 = load data
    call Raw<i8>.release(t7)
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
fn twice(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
    t0 = array "[0m"
    io.reset = t0
    t1 = array "[1m"
    io.bold = t1
    t2 = array "[2m"
    io.dim = t2
    t3 = array "[31m"
    io.red = t3
    t4 = array "[32m"
    io.green = t4
    t5 = array "[33m"
    io.yellow = t5
    t6 = array "[34m"
    io.blue = t6
    t7 = array "[35m"
    io.mag = t7
    t8 = array "[36m"
    io.cyan = t8
    t9 = array "[37m"
    io.white = t9
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare one i32[]
    t12 = array [42 i32]
    one = t12
    t13 = array ""
    t14 = load one
    t15 = access t14, 0 i32
    t16 = load t15
    t17 = array "\n"
    t18 = format "%s%d%s", t13, t16, t17
    call io.out(t18)
    free t18
    declare x i32
    x = 5 i32
    declare ex Array<i32>
    t19 = load x
    t20 = load x
    t21 = add t20, 1 i32
    t22 = load x
    t23 = mul t22, 2 i32
    t24 = load x
    t25 = call twice(t24)
    declare list Array<i32>
    t26 = ref list
    call Array<i32>.push(t26, t19)
    t27 = ref list
    call Array<i32>.push(t27, t21)
    t28 = ref list
    call Array<i32>.push(t28, t23)
    t29 = ref list
    call Array<i32>.push(t29, t25)
    t30 = load list
    ex = t30
    declare i i32
    i = 0 i32
    while:
        t31 = load i
        t32 = ref ex
        t33 = call Array<i32>.size(t32)
        t34 = lt t31, t33
    then t34:
        if:
            t35 = load i
            t36 = gt t35, 0 i32
        then t36:
            t37 = array " "
            call io.out(t37)
        end
        t38 = array ""
        t39 = ref ex
        t40 = load i
        t41 = call operator[](t39, t40)
        t42 = load t41
        t43 = load t41
        t44 = array ""
        t45 = format "%s%d%s", t38, t43, t44
        call io.out(t45)
        free t45
        t46 = load i
        t47 = add t46, 1 i32
        i = t47
    end
    t48 = array "\n"
    call io.out(t48)
    declare names Array<i8[]>
    t49 = array "ada"
    t50 = array "grace"
    t51 = array "alan"
    declare list Array<i8[]>
    t52 = ref list
    call Array<i8[]>.push(t52, t49)
    t53 = ref list
    call Array<i8[]>.push(t53, t50)
    t54 = ref list
    call Array<i8[]>.push(t54, t51)
    t55 = load list
    names = t55
    i = 0 i32
    while:
        t56 = load i
        t57 = ref names
        t58 = call Array<i8[]>.size(t57)
        t59 = lt t56, t58
    then t59:
        if:
            t60 = load i
            t61 = gt t60, 0 i32
        then t61:
            t62 = array " "
            call io.out(t62)
        end
        t63 = array ""
        t64 = ref names
        t65 = load i
        t66 = call operator[](t64, t65)
        t67 = load t66
        t68 = load t66
        t69 = array ""
        t70 = format "%s%s%s", t63, t68, t69
        call io.out(t70)
        free t70
        t71 = load i
        t72 = add t71, 1 i32
        i = t72
    end
    t73 = array "\n"
    call io.out(t73)
    t74 = ref names
    call operator.clean(t74)
    t75 = ref ex
    call operator.clean(t75)
    t76 = ref os.argv
    call operator.clean(t76)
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<i8>.alloc(count i32) Mem<i8>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8>.err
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
        declare attr Mem<i8>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8>.ok
    t20 = load raw
    t21 = cast t20 to i8[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Array<HeapChunk>.push(self &Array<HeapChunk>, value HeapChunk) void:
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
        call Array<HeapChunk>.reserve(t8, t13)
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
fn Array<HeapChunk>.grow(self &Array<HeapChunk>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof HeapChunk
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown HeapChunk[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to HeapChunk[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof HeapChunk
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<HeapChunk>.reserve(self &Array<HeapChunk>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<HeapChunk>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<HeapChunk>.alloc(t19)
        declare alloc.value Mem<HeapChunk>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<HeapChunk>.ok
            declare grown &HeapChunk[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<HeapChunk>.copy(t32, t35, t38)
                declare copy.value Mem<HeapChunk>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<HeapChunk>.ok
                    declare p &HeapChunk[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<HeapChunk>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<HeapChunk>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn operator[](list &Array<HeapChunk>, index i32) &HeapChunk:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn Array<i8[]>.push(self &Array<i8[]>, value i8[]) void:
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
        call Array<i8[]>.reserve(t8, t13)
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
fn Array<i8[]>.grow(self &Array<i8[]>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8[]
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[][]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[][]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i8[]
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
    return
end
fn Array<i8[]>.reserve(self &Array<i8[]>, capacity i32) void:
    if:
        t0 = load capacity
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<i8[]>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<i8[]>.alloc(t19)
        declare alloc.value Mem<i8[]>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<i8[]>.ok
            declare grown &i8[][]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<i8[]>.copy(t32, t35, t38)
                declare copy.value Mem<i8[]>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<i8[]>.ok
                    declare p &i8[][]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<i8[]>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<i8[]>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
    end
    return
end
fn Array<i8[]>.clear(self &Array<i8[]>) void:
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
fn Array<i8[]>.size(self &Array<i8[]>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator[](list &Array<i8[]>, index i32) &i8[]:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<i8[]>) void:
    t0 = load list
    t1 = ref t0
    call Array<i8[]>.clear(t1)
    t2 = load list
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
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
fn Array<String>.grow(self &Array<String>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof String
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown String[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to String[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof String
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<String>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<String>.alloc(t19)
        declare alloc.value Mem<String>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<String>.ok
            declare grown &String[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<String>.copy(t32, t35, t38)
                declare copy.value Mem<String>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<String>.ok
                    declare p &String[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<String>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<String>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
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
fn Array<i32>.grow(self &Array<i32>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i32
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i32[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i32[]
    grown = t9
    if:
        t10 = load grown
        t11 = array []
        t12 = eq t10, t11
    then t12:
        return
    end
    if:
        t13 = load self
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = gt t15, 0 i32
    then t16:
        t17 = load grown
        t18 = cast t17 to i8[]
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = cast t21 to i8[]
        t23 = load self
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = cast t25 to u64
        t27 = sizeof i32
        t28 = mul t26, t27
        t29 = call memcpy(t18, t22, t28)
    end
    t30 = load h
    t31 = ref t30
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = cast t34 to i8[]
    call Heap.free(t31, t35)
    t36 = load self
    t37 = attr t36, 0 i32
    t38 = load grown
    t37 = t38
    t39 = load self
    t40 = attr t39, 2 i32
    t41 = load capacity
    t40 = t41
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
    t5 = load self
    t6 = attr t5, 3 i32
    t7 = attr t6, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr t6, 1 i32
        t11 = cast t10 to &Maybe<&Heap>.some
        declare h &&Heap
        t12 = attr t11, 0 i32
        h = t12
        t13 = load self
        t14 = ref t13
        t15 = load h
        t16 = load t15
        t17 = load capacity
        call Array<i32>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<i32>.alloc(t19)
        declare alloc.value Mem<i32>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<i32>.ok
            declare grown &i32[]
            t26 = attr t25, 0 i32
            grown = t26
            if:
                t27 = load self
                t28 = attr t27, 1 i32
                t29 = load t28
                t30 = gt t29, 0 i32
            then t30:
                t31 = load grown
                t32 = load t31
                t33 = load self
                t34 = attr t33, 0 i32
                t35 = load t34
                t36 = load self
                t37 = attr t36, 1 i32
                t38 = load t37
                t39 = call Raw<i32>.copy(t32, t35, t38)
                declare copy.value Mem<i32>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<i32>.ok
                    declare p &i32[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<i32>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<i32>.release(t51)
            t52 = load self
            t53 = attr t52, 0 i32
            t54 = load grown
            t55 = load t54
            t53 = t55
            t56 = load self
            t57 = attr t56, 2 i32
            t58 = load capacity
            t57 = t58
        elif:
            t59 = eq t22, 1 i32
        then t59:
            return
        end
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
fn operator.clean(list &Array<i32>) void:
    t0 = load list
    t1 = ref t0
    call Array<i32>.clear(t1)
    t2 = load list
    t3 = attr t2, 3 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr t3, 1 i32
        t8 = cast t7 to &Maybe<&Heap>.some
        declare h &&Heap
        t9 = attr t8, 0 i32
        h = t9
        t10 = load h
        t11 = load t10
        t12 = load list
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = cast t14 to i8[]
        call Heap.free(t11, t15)
    elif:
        t16 = eq t5, 0 i32
    then t16:
        t17 = load list
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = cast t19 to i8[]
        call free(t20)
    end
    return
end
fn Raw<char>.alloc(count i32) Mem<char>:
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
fn Raw<char>.copy(dst i8[], src i8[], count i32) Mem<char>:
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
fn Raw<char>.release(data i8[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<HeapChunk>.alloc(count i32) Mem<HeapChunk>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<HeapChunk>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<HeapChunk>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof HeapChunk
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<HeapChunk>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<HeapChunk>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<HeapChunk>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<HeapChunk>.ok
    t20 = load raw
    t21 = cast t20 to HeapChunk[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<HeapChunk>.copy(dst HeapChunk[], src HeapChunk[], count i32) Mem<HeapChunk>:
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
        declare attr Mem<HeapChunk>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<HeapChunk>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof HeapChunk
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<HeapChunk>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<HeapChunk>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<HeapChunk>.release(data HeapChunk[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<i8[]>.alloc(count i32) Mem<i8[]>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8[]>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8[]>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8[]
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<i8[]>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8[]>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8[]>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8[]>.ok
    t20 = load raw
    t21 = cast t20 to i8[][]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8[]>.copy(dst i8[][], src i8[][], count i32) Mem<i8[]>:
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
        declare attr Mem<i8[]>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i8[]>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8[]
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<i8[]>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i8[]>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<i8[]>.release(data i8[][]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<String>.alloc(count i32) Mem<String>:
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
fn Raw<String>.copy(dst String[], src String[], count i32) Mem<String>:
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
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<i32>.alloc(count i32) Mem<i32>:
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
fn Raw<i32>.copy(dst i32[], src i32[], count i32) Mem<i32>:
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
fn Raw<i32>.release(data i32[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

