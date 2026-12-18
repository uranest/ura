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
proto dprintf(fd i32, fmt i8[], ...) i32
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare m i32[][]
    t0 = array [1 i32, 2 i32]
    t1 = array [3 i32, 4 i32]
    t2 = array [t0, t1]
    m = t2
    t3 = array "m[0][0]="
    t4 = load m
    t5 = access t4, 0 i32
    t6 = load t5
    t7 = access t6, 0 i32
    t8 = load t7
    t9 = array " m[1][1]="
    t10 = load m
    t11 = access t10, 1 i32
    t12 = load t11
    t13 = access t12, 1 i32
    t14 = load t13
    t15 = array "\n"
    t16 = format "%s%d%s%d%s", t3, t8, t9, t14, t15
    call io.out(t16)
    free t16
    t17 = load m
    t18 = access t17, 0 i32
    t19 = load t18
    t20 = access t19, 1 i32
    t20 = 99 i32
    t21 = array "m[0][1]="
    t22 = load m
    t23 = access t22, 0 i32
    t24 = load t23
    t25 = access t24, 1 i32
    t26 = load t25
    t27 = array "\n"
    t28 = format "%s%d%s", t21, t26, t27
    call io.out(t28)
    free t28
    return 0 i32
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
struct Array<i32>(data i32[], size i32, capacity i32)
struct Array<i8>(data i8[], size i32, capacity i32)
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
    declare a Array<i32>
    t0 = ref a
    call Array<i32>.push(t0, 1 i32)
    t1 = ref a
    call Array<i32>.push(t1, 2 i32)
    t2 = ref a
    call Array<i32>.push(t2, 3 i32)
    t3 = ref a
    call Array<i32>.insert(t3, 0 i32, 0 i32)
    t4 = ref a
    call Array<i32>.insert(t4, 2 i32, 7 i32)
    t5 = ref a
    t6 = call operator[](t5, 0 i32)
    t7 = load t6
    t6 = 10 i32
    t8 = array ""
    t9 = ref a
    t10 = call operator[](t9, 0 i32)
    t11 = load t10
    t12 = load t10
    t13 = array " "
    t14 = ref a
    t15 = call operator[](t14, 1 i32)
    t16 = load t15
    t17 = load t15
    t18 = array " "
    t19 = ref a
    t20 = call operator[](t19, 2 i32)
    t21 = load t20
    t22 = load t20
    t23 = array " "
    t24 = ref a
    t25 = call operator[](t24, 3 i32)
    t26 = load t25
    t27 = load t25
    t28 = array " "
    t29 = ref a
    t30 = call operator[](t29, 4 i32)
    t31 = load t30
    t32 = load t30
    t33 = array " size "
    t34 = ref a
    t35 = call Array<i32>.size(t34)
    t36 = array "\n"
    t37 = format "%s%d%s%d%s%d%s%d%s%d%s%d%s", t8, t12, t13, t17, t18, t22, t23, t27, t28, t32, t33, t35, t36
    call io.out(t37)
    free t37
    declare x i32
    t38 = ref a
    t39 = call Array<i32>.pop(t38)
    x = t39
    declare y i32
    t40 = ref a
    t41 = call Array<i32>.pop(t40, 0 i32)
    y = t41
    declare z i32
    t42 = ref a
    t43 = call Array<i32>.pop(t42, 1 i32)
    z = t43
    t44 = ref a
    t45 = call Array<i32>.last(t44)
    t46 = load t45
    t45 = 9 i32
    t47 = array ""
    t48 = load x
    t49 = array " "
    t50 = load y
    t51 = array " "
    t52 = load z
    t53 = array " "
    t54 = ref a
    t55 = call Array<i32>.first(t54)
    t56 = load t55
    t57 = array " "
    t58 = ref a
    t59 = call Array<i32>.last(t58)
    t60 = load t59
    t61 = array " "
    t62 = ref a
    t63 = call Array<i32>.size(t62)
    t64 = array " "
    t65 = ref a
    t66 = call Array<i32>.is_empty(t65)
    t67 = array "\n"
    t68 = format "%s%d%s%d%s%d%s%d%s%d%s%d%s%s%s", t47, t48, t49, t50, t51, t52, t53, t56, t57, t60, t61, t63, t64, t66, t67
    call io.out(t68)
    free t68
    t69 = ref a
    call Array<i32>.resize(t69, 4 i32)
    t70 = ref a
    call Array<i32>.reverse(t70)
    t71 = array ""
    t72 = ref a
    t73 = call operator[](t72, 0 i32)
    t74 = load t73
    t75 = load t73
    t76 = array " "
    t77 = ref a
    t78 = call operator[](t77, 1 i32)
    t79 = load t78
    t80 = load t78
    t81 = array " "
    t82 = ref a
    t83 = call operator[](t82, 2 i32)
    t84 = load t83
    t85 = load t83
    t86 = array " "
    t87 = ref a
    t88 = call operator[](t87, 3 i32)
    t89 = load t88
    t90 = load t88
    t91 = array " cap "
    t92 = attr a, 2 i32
    t93 = load t92
    t94 = array "\n"
    t95 = format "%s%d%s%d%s%d%s%d%s%d%s", t71, t75, t76, t80, t81, t85, t86, t90, t91, t93, t94
    call io.out(t95)
    free t95
    t96 = ref a
    call Array<i32>.clear(t96)
    t97 = array ""
    t98 = ref a
    t99 = call Array<i32>.size(t98)
    t100 = array " "
    t101 = ref a
    t102 = call Array<i32>.is_empty(t101)
    t103 = array "\n"
    t104 = format "%s%d%s%s%s", t97, t99, t100, t102, t103
    call io.out(t104)
    free t104
    declare c Array<i8>
    t105 = ref c
    call Array<i8>.push(t105, 104 i8)
    t106 = ref c
    call Array<i8>.push(t106, 105 i8)
    t107 = array ""
    t108 = ref c
    t109 = call operator[](t108, 0 i32)
    t110 = load t109
    t111 = load t109
    t112 = cast t111 to i32
    t113 = array ""
    t114 = ref c
    t115 = call operator[](t114, 1 i32)
    t116 = load t115
    t117 = load t115
    t118 = cast t117 to i32
    t119 = array " "
    t120 = array "Array<i8>"
    t121 = array "\n"
    t122 = format "%s%d%s%d%s%s%s", t107, t112, t113, t118, t119, t120, t121
    call io.out(t122)
    free t122
    t123 = ref c
    call operator.clean(t123)
    t124 = ref a
    call operator.clean(t124)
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
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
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
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

## 082 — array: heap array with calloc, zero-init, write, free

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare a i32[]
    t0 = cast 5 i32 to u64
    t1 = sizeof i32
    t2 = call calloc(t0, t1)
    t3 = cast t2 to i32[]
    a = t3
    t4 = load a
    t5 = access t4, 2 i32
    t5 = 42 i32
    t6 = array "a[0]="
    t7 = load a
    t8 = access t7, 0 i32
    t9 = load t8
    t10 = array " a[2]="
    t11 = load a
    t12 = access t11, 2 i32
    t13 = load t12
    t14 = array "\n"
    t15 = format "%s%d%s%d%s", t6, t9, t10, t13, t14
    call io.out(t15)
    free t15
    t16 = load a
    t17 = cast t16 to i8[]
    call free(t17)
    return 0 i32
end
```

## 083 — array: heap array with a runtime size via calloc

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare n i32
    n = 3 i32
    declare a i32[]
    t0 = load n
    t1 = mul t0, 2 i32
    t2 = cast t1 to u64
    t3 = sizeof i32
    t4 = call calloc(t2, t3)
    t5 = cast t4 to i32[]
    a = t5
    t6 = load a
    t7 = access t6, 5 i32
    t7 = 7 i32
    t8 = array "a[5]="
    t9 = load a
    t10 = access t9, 5 i32
    t11 = load t10
    t12 = array " a[0]="
    t13 = load a
    t14 = access t13, 0 i32
    t15 = load t14
    t16 = array "\n"
    t17 = format "%s%d%s%d%s", t8, t11, t12, t15, t16
    call io.out(t17)
    free t17
    t18 = load a
    t19 = cast t18 to i8[]
    call free(t19)
    return 0 i32
end
```

## 084 — array: fill a heap char buffer by index, print it, free it

```ucg
proto dprintf(fd i32, fmt i8[], ...) i32
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn main() i32:
    declare str i8[]
    t0 = cast 8 i32 to u64
    t1 = sizeof i8
    t2 = call calloc(t0, t1)
    t3 = cast t2 to i8[]
    str = t3
    t4 = load str
    t5 = access t4, 0 i32
    t5 = 68 i8
    t6 = load str
    t7 = access t6, 1 i32
    t7 = 85 i8
    t8 = load str
    t9 = access t8, 2 i32
    t9 = 78 i8
    t10 = load str
    t11 = access t10, 3 i32
    t11 = 71 i8
    t12 = load str
    t13 = access t12, 4 i32
    t13 = 69 i8
    t14 = load str
    t15 = access t14, 5 i32
    t15 = 79 i8
    t16 = load str
    t17 = access t16, 6 i32
    t17 = 78 i8
    t18 = load str
    t19 = access t18, 7 i32
    t20 = cast 0 i32 to i8
    t19 = t20
    t21 = array ""
    t22 = load str
    t23 = array "\n"
    t24 = format "%s%s%s", t21, t22, t23
    call io.out(t24)
    free t24
    t25 = load str
    t26 = cast t25 to i8[]
    call free(t26)
    return 0 i32
end
```

## 085 — array: array literals: one element, expressions, and strings

```ucg
struct Array<i32>(data i32[], size i32, capacity i32)
struct Array<i8[]>(data i8[][], size i32, capacity i32)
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
fn twice(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    declare one i32[]
    t0 = array [42 i32]
    one = t0
    t1 = array ""
    t2 = load one
    t3 = access t2, 0 i32
    t4 = load t3
    t5 = array "\n"
    t6 = format "%s%d%s", t1, t4, t5
    call io.out(t6)
    free t6
    declare x i32
    x = 5 i32
    declare ex Array<i32>
    t7 = load x
    t8 = load x
    t9 = add t8, 1 i32
    t10 = load x
    t11 = mul t10, 2 i32
    t12 = load x
    t13 = call twice(t12)
    declare list Array<i32>
    t14 = ref list
    call Array<i32>.push(t14, t7)
    t15 = ref list
    call Array<i32>.push(t15, t9)
    t16 = ref list
    call Array<i32>.push(t16, t11)
    t17 = ref list
    call Array<i32>.push(t17, t13)
    t18 = load list
    ex = t18
    declare i i32
    i = 0 i32
    while:
        t19 = load i
        t20 = ref ex
        t21 = call Array<i32>.size(t20)
        t22 = lt t19, t21
    then t22:
        if:
            t23 = load i
            t24 = gt t23, 0 i32
        then t24:
            t25 = array " "
            call io.out(t25)
        end
        t26 = array ""
        t27 = ref ex
        t28 = load i
        t29 = call operator[](t27, t28)
        t30 = load t29
        t31 = load t29
        t32 = array ""
        t33 = format "%s%d%s", t26, t31, t32
        call io.out(t33)
        free t33
        t34 = load i
        t35 = add t34, 1 i32
        i = t35
    end
    t36 = array "\n"
    call io.out(t36)
    declare names Array<i8[]>
    t37 = array "ada"
    t38 = array "grace"
    t39 = array "alan"
    declare list Array<i8[]>
    t40 = ref list
    call Array<i8[]>.push(t40, t37)
    t41 = ref list
    call Array<i8[]>.push(t41, t38)
    t42 = ref list
    call Array<i8[]>.push(t42, t39)
    t43 = load list
    names = t43
    i = 0 i32
    while:
        t44 = load i
        t45 = ref names
        t46 = call Array<i8[]>.size(t45)
        t47 = lt t44, t46
    then t47:
        if:
            t48 = load i
            t49 = gt t48, 0 i32
        then t49:
            t50 = array " "
            call io.out(t50)
        end
        t51 = array ""
        t52 = ref names
        t53 = load i
        t54 = call operator[](t52, t53)
        t55 = load t54
        t56 = load t54
        t57 = array ""
        t58 = format "%s%s%s", t51, t56, t57
        call io.out(t58)
        free t58
        t59 = load i
        t60 = add t59, 1 i32
        i = t60
    end
    t61 = array "\n"
    call io.out(t61)
    t62 = ref names
    call operator.clean(t62)
    t63 = ref ex
    call operator.clean(t63)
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
    declare grown i8[][]
    t5 = load capacity
    t6 = cast t5 to u64
    t7 = sizeof i8[]
    t8 = call calloc(t6, t7)
    t9 = cast t8 to i8[][]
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
        t18 = sizeof i8[]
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
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    call free(t5)
    return
end
```

