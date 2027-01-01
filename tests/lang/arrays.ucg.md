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
    q = t1
    t2 = load q
    t3 = load t2
    return t3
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
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1472 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1472 = t29
    end
    t30 = load match.1472
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare m i32[][]
    t17 = array [1 i32, 2 i32]
    t18 = array [3 i32, 4 i32]
    t19 = array [t17, t18]
    m = t19
    t20 = array "m[0][0]="
    t21 = load m
    t22 = access t21, 0 i32
    t23 = load t22
    t24 = access t23, 0 i32
    t25 = load t24
    t26 = array " m[1][1]="
    t27 = load m
    t28 = access t27, 1 i32
    t29 = load t28
    t30 = access t29, 1 i32
    t31 = load t30
    t32 = array "\n"
    t33 = format "%s%d%s%d%s", t20, t25, t26, t31, t32
    call io.out(t33)
    free t33
    t34 = load m
    t35 = access t34, 0 i32
    t36 = load t35
    t37 = access t36, 1 i32
    t37 = 99 i32
    t38 = array "m[0][1]="
    t39 = load m
    t40 = access t39, 0 i32
    t41 = load t40
    t42 = access t41, 1 i32
    t43 = load t42
    t44 = array "\n"
    t45 = format "%s%d%s", t38, t43, t44
    call io.out(t45)
    free t45
    t46 = ref os.argv
    call operator.clean(t46)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.9974 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.9974 = t29
    end
    t30 = load match.9974
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11724 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11724 = t29
    end
    t30 = load match.11724
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Mutex>.pending()
struct Promise<Mutex>.ok(value Mutex)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Mutex>.fail(text String)
spec Promise<Mutex>(Promise<Mutex>.pending, Promise<Mutex>.ok, Promise<Mutex>.fail)
struct Status.pending()
struct Status.ok()
struct Status.fail(text String)
spec Status(Status.pending, Status.ok, Status.fail)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct Range(start i32, stop i32, step i32)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i8>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
proto strerror(code i32) i8[]
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = call Mutex.new()
        declare new.value Promise<Mutex>
        new.value = t8
        t9 = attr new.value, 0 i32
        t10 = load t9
        if:
            t11 = eq t10, 1 i32
        then t11:
            t12 = attr new.value, 1 i32
            t13 = cast t12 to &Promise<Mutex>.ok
            declare got &Mutex
            t14 = attr t13, 0 i32
            got = t14
            t15 = load self
            t16 = attr t15, 6 i32
            t17 = load got
            t18 = ref t17
            declare copy Mutex
            t19 = ref copy
            call operator=(t19, t18)
            t20 = load copy
            t21 = load self
            t22 = attr t21, 6 i32
            t23 = ref t22
            call operator.clean(t23)
            t16 = t20
        elif:
            t24 = eq t10, 2 i32
        then t24:
            t25 = attr new.value, 1 i32
            t26 = cast t25 to &Promise<Mutex>.fail
            declare _ &String
            t27 = attr t26, 0 i32
            _ = t27
            t28 = attr new.value, 0 i32
            t29 = load t28
            if:
                t30 = eq t29, 1 i32
            then t30:
                t31 = attr new.value, 1 i32
                t32 = cast t31 to &Promise<Mutex>.ok
                t33 = attr t32, 0 i32
                t34 = ref t33
                call operator.clean(t34)
            elif:
                t35 = eq t29, 2 i32
            then t35:
                t36 = attr new.value, 1 i32
                t37 = cast t36 to &Promise<Mutex>.fail
                t38 = attr t37, 0 i32
                t39 = ref t38
                t40 = cast t39 to &Array<char>
                call operator.clean(t40)
            end
            return
        elif:
            t41 = eq t10, 0 i32
        then t41:
            t42 = attr new.value, 0 i32
            t43 = load t42
            if:
                t44 = eq t43, 1 i32
            then t44:
                t45 = attr new.value, 1 i32
                t46 = cast t45 to &Promise<Mutex>.ok
                t47 = attr t46, 0 i32
                t48 = ref t47
                call operator.clean(t48)
            elif:
                t49 = eq t43, 2 i32
            then t49:
                t50 = attr new.value, 1 i32
                t51 = cast t50 to &Promise<Mutex>.fail
                t52 = attr t51, 0 i32
                t53 = ref t52
                t54 = cast t53 to &Array<char>
                call operator.clean(t54)
            end
            return
        end
        t55 = attr new.value, 0 i32
        t56 = load t55
        if:
            t57 = eq t56, 1 i32
        then t57:
            t58 = attr new.value, 1 i32
            t59 = cast t58 to &Promise<Mutex>.ok
            t60 = attr t59, 0 i32
            t61 = ref t60
            call operator.clean(t61)
        elif:
            t62 = eq t56, 2 i32
        then t62:
            t63 = attr new.value, 1 i32
            t64 = cast t63 to &Promise<Mutex>.fail
            t65 = attr t64, 0 i32
            t66 = ref t65
            t67 = cast t66 to &Array<char>
            call operator.clean(t67)
        end
    end
    t68 = load self
    t69 = attr t68, 6 i32
    t70 = ref t69
    t71 = call Mutex.lock(t70)
    declare lock.value Status
    lock.value = t71
    t72 = attr lock.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr lock.value, 1 i32
        t76 = cast t75 to &Status.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    t6 = call Mutex.unlock(t5)
    declare unlock.value Status
    unlock.value = t6
    t7 = attr unlock.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 2 i32
    then t9:
        t10 = attr unlock.value, 1 i32
        t11 = cast t10 to &Status.fail
        t12 = attr t11, 0 i32
        t13 = ref t12
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
    end
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1739 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1739 = t29
    end
    t30 = load match.1739
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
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
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Promise<Mutex>:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        declare attr Promise<Mutex>
        t6 = attr attr, 0 i32
        t6 = 2 i32
        t7 = attr attr, 1 i32
        t8 = cast t7 to &Promise<Mutex>.fail
        t9 = array "mutex: out of memory"
        declare copy String
        t10 = ref copy
        call operator=(t10, t9)
        t11 = load copy
        t12 = attr t8, 0 i32
        t12 = t11
        t13 = load attr
        t14 = ref empty
        call operator.clean(t14)
        return t13
    end
    declare code i32
    t15 = load data
    t16 = array []
    t17 = call pthread_mutex_init(t15, t16)
    code = t17
    if:
        t18 = load code
        t19 = nq t18, 0 i32
    then t19:
        t20 = load data
        call free(t20)
        declare attr Promise<Mutex>
        t21 = attr attr, 0 i32
        t21 = 2 i32
        t22 = attr attr, 1 i32
        t23 = cast t22 to &Promise<Mutex>.fail
        t24 = array "mutex: "
        t25 = load code
        t26 = call strerror(t25)
        t27 = call String.new(t26)
        declare new.value String
        new.value = t27
        t28 = ref new.value
        t29 = call operator$(t28)
        t30 = array ""
        t31 = format "%s%s%s", t24, t29, t30
        declare copy String
        t32 = ref copy
        call operator=(t32, t31)
        t33 = load copy
        t34 = attr t23, 0 i32
        t34 = t33
        t35 = load attr
        free t31
        t36 = ref new.value
        t37 = cast t36 to &Array<char>
        call operator.clean(t37)
        t38 = ref empty
        call operator.clean(t38)
        return t35
    end
    declare attr Promise<Mutex>
    t39 = attr attr, 0 i32
    t39 = 1 i32
    t40 = attr attr, 1 i32
    t41 = cast t40 to &Promise<Mutex>.ok
    declare attr Mutex
    t42 = load data
    t43 = attr attr, 0 i32
    t43 = t42
    t44 = attr attr, 1 i32
    t44 = 1 u1
    t45 = load attr
    t46 = attr t41, 0 i32
    t46 = t45
    t47 = load attr
    t48 = ref empty
    call operator.clean(t48)
    return t47
end
fn Mutex.lock(self &Mutex) Status:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Status
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Status.fail
        t7 = array "mutex: not ready"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        return t11
    end
    declare code i32
    t12 = load self
    t13 = attr t12, 0 i32
    t14 = load t13
    t15 = call pthread_mutex_lock(t14)
    code = t15
    if:
        t16 = load code
        t17 = nq t16, 0 i32
    then t17:
        declare attr Status
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Status.fail
        t21 = array "mutex lock: "
        t22 = load code
        t23 = call strerror(t22)
        t24 = call String.new(t23)
        declare new.value String
        new.value = t24
        t25 = ref new.value
        t26 = call operator$(t25)
        t27 = array ""
        t28 = format "%s%s%s", t21, t26, t27
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t20, 0 i32
        t31 = t30
        t32 = load attr
        free t28
        t33 = ref new.value
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        return t32
    end
    declare attr Status
    t35 = attr attr, 0 i32
    t35 = 1 i32
    t36 = attr attr, 1 i32
    t37 = cast t36 to &Status.ok
    t38 = load attr
    return t38
end
fn Mutex.unlock(self &Mutex) Status:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Status
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Status.fail
        t7 = array "mutex: not ready"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        return t11
    end
    declare code i32
    t12 = load self
    t13 = attr t12, 0 i32
    t14 = load t13
    t15 = call pthread_mutex_unlock(t14)
    code = t15
    if:
        t16 = load code
        t17 = nq t16, 0 i32
    then t17:
        declare attr Status
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Status.fail
        t21 = array "mutex unlock: "
        t22 = load code
        t23 = call strerror(t22)
        t24 = call String.new(t23)
        declare new.value String
        new.value = t24
        t25 = ref new.value
        t26 = call operator$(t25)
        t27 = array ""
        t28 = format "%s%s%s", t21, t26, t27
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t20, 0 i32
        t31 = t30
        t32 = load attr
        free t28
        t33 = ref new.value
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        return t32
    end
    declare attr Status
    t35 = attr attr, 0 i32
    t35 = 1 i32
    t36 = attr attr, 1 i32
    t37 = cast t36 to &Status.ok
    t38 = load attr
    return t38
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator=(left &Mutex, right &Mutex) void:
    declare same u1
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    same = t6
    if:
        t7 = load same
    then t7:
        return
    end
    if:
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
    then t10:
        t11 = load left
        t12 = ref t11
        call Mutex.close(t12)
    end
    t13 = load left
    t14 = attr t13, 0 i32
    t15 = load right
    t16 = attr t15, 0 i32
    t17 = load t16
    t14 = t17
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = load right
    t21 = attr t20, 1 i32
    t22 = load t21
    t19 = t22
    t23 = load right
    t24 = attr t23, 0 i32
    t25 = array []
    t24 = t25
    t26 = load right
    t27 = attr t26, 1 i32
    t27 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare a Array<i32>
    t17 = ref a
    declare list Array<i32>
    t18 = ref list
    call Array<i32>.push(t18, 1 i32)
    t19 = ref list
    call Array<i32>.push(t19, 2 i32)
    t20 = ref list
    call Array<i32>.push(t20, 3 i32)
    t21 = load list
    call Array<i32>.push(t17, t21)
    t22 = ref a
    call Array<i32>.insert(t22, 0 i32, 0 i32)
    t23 = ref a
    call Array<i32>.insert(t23, 2 i32, 7 i32)
    t24 = ref a
    t25 = call operator[](t24, 0 i32)
    t26 = load t25
    t25 = 10 i32
    t27 = array ""
    t28 = ref a
    t29 = call operator[](t28, 0 i32)
    t30 = load t29
    t31 = load t29
    t32 = array " "
    t33 = ref a
    t34 = call operator[](t33, 1 i32)
    t35 = load t34
    t36 = load t34
    t37 = array " "
    t38 = ref a
    t39 = call operator[](t38, 2 i32)
    t40 = load t39
    t41 = load t39
    t42 = array " "
    t43 = ref a
    t44 = call operator[](t43, 3 i32)
    t45 = load t44
    t46 = load t44
    t47 = array " "
    t48 = ref a
    t49 = call operator[](t48, 4 i32)
    t50 = load t49
    t51 = load t49
    t52 = array " size "
    t53 = ref a
    t54 = call Array<i32>.size(t53)
    t55 = array "\n"
    t56 = format "%s%d%s%d%s%d%s%d%s%d%s%d%s", t27, t31, t32, t36, t37, t41, t42, t46, t47, t51, t52, t54, t55
    call io.out(t56)
    free t56
    declare x i32
    t57 = ref a
    t58 = call Array<i32>.pop(t57)
    x = t58
    declare y i32
    t59 = ref a
    t60 = call Array<i32>.pop(t59, 0 i32)
    y = t60
    declare z i32
    t61 = ref a
    t62 = call Array<i32>.pop(t61, 1 i32)
    z = t62
    t63 = ref a
    t64 = call Array<i32>.last(t63)
    t65 = load t64
    t64 = 9 i32
    t66 = array ""
    t67 = load x
    t68 = array " "
    t69 = load y
    t70 = array " "
    t71 = load z
    t72 = array " "
    t73 = ref a
    t74 = call Array<i32>.first(t73)
    t75 = load t74
    t76 = array " "
    t77 = ref a
    t78 = call Array<i32>.last(t77)
    t79 = load t78
    t80 = array " "
    t81 = ref a
    t82 = call Array<i32>.size(t81)
    t83 = array " "
    t84 = ref a
    t85 = call Array<i32>.isEmpty(t84)
    t86 = array "\n"
    t87 = format "%s%d%s%d%s%d%s%d%s%d%s%d%s%s%s", t66, t67, t68, t69, t70, t71, t72, t75, t76, t79, t80, t82, t83, t85, t86
    call io.out(t87)
    free t87
    t88 = ref a
    call Array<i32>.resize(t88, 4 i32)
    t89 = ref a
    call Array<i32>.reverse(t89)
    t90 = array ""
    t91 = ref a
    t92 = call operator[](t91, 0 i32)
    t93 = load t92
    t94 = load t92
    t95 = array " "
    t96 = ref a
    t97 = call operator[](t96, 1 i32)
    t98 = load t97
    t99 = load t97
    t100 = array " "
    t101 = ref a
    t102 = call operator[](t101, 2 i32)
    t103 = load t102
    t104 = load t102
    t105 = array " "
    t106 = ref a
    t107 = call operator[](t106, 3 i32)
    t108 = load t107
    t109 = load t107
    t110 = array " cap "
    t111 = attr a, 2 i32
    t112 = load t111
    t113 = array "\n"
    t114 = format "%s%d%s%d%s%d%s%d%s%d%s", t90, t94, t95, t99, t100, t104, t105, t109, t110, t112, t113
    call io.out(t114)
    free t114
    t115 = ref a
    call Array<i32>.clear(t115)
    t116 = array ""
    t117 = ref a
    t118 = call Array<i32>.size(t117)
    t119 = array " "
    t120 = ref a
    t121 = call Array<i32>.isEmpty(t120)
    t122 = array "\n"
    t123 = format "%s%d%s%s%s", t116, t118, t119, t121, t122
    call io.out(t123)
    free t123
    declare c Array<i8>
    t124 = ref c
    declare list Array<i8>
    t125 = ref list
    call Array<i8>.push(t125, 104 i8)
    t126 = ref list
    call Array<i8>.push(t126, 105 i8)
    t127 = load list
    call Array<i8>.push(t124, t127)
    t128 = array ""
    t129 = ref c
    t130 = call operator[](t129, 0 i32)
    t131 = load t130
    t132 = load t130
    t133 = cast t132 to i32
    t134 = array ""
    t135 = ref c
    t136 = call operator[](t135, 1 i32)
    t137 = load t136
    t138 = load t136
    t139 = cast t138 to i32
    t140 = array " "
    t141 = array "Array<i8>"
    t142 = array "\n"
    t143 = format "%s%d%s%d%s%s%s", t128, t133, t134, t139, t140, t141, t142
    call io.out(t143)
    free t143
    t144 = ref c
    call operator.clean(t144)
    t145 = ref a
    call operator.clean(t145)
    t146 = ref os.argv
    call operator.clean(t146)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.13381 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.13381 = t29
    end
    t30 = load match.13381
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.15193 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.15193 = t29
    end
    t30 = load match.15193
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i32[]
    declare match.17968 i32[]
    t19 = load capacity
    t20 = call Raw<i32>.alloc(t19)
    declare alloc.value Mem<i32>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<i32>.ok
        declare ptr &i32[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.17968 = t29
    end
    t30 = load match.17968
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<i32>.copy(t35, t38, t41)
        declare copy.value Mem<i32>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i32>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i32>.ok
            declare p &i32[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i32>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
    return
end
fn Array<i32>.push(self &Array<i32>, args Array<i32>) void:
    t0 = ref args
    declare value.index i32
    value.index = 0 i32
    declare value i32
    while:
        t1 = ref value.index
        t2 = ref value
        t3 = call operator.in(t0, t1, t2)
    then t3:
        t4 = load self
        t5 = ref t4
        t6 = load value
        call Array<i32>.push(t5, t6)
    end
    t7 = ref args
    call operator.clean(t7)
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 1 i32
    t23 = load t22
    t24 = load index
    t25 = call Range.new(t23, t24)
    declare new.value Range
    new.value = t25
    t26 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t27 = ref i.index
        t28 = ref i
        t29 = call operator.in(t26, t27, t28)
    then t29:
        if:
            t30 = load i
            t31 = load self
            t32 = attr t31, 1 i32
            t33 = load t32
            t34 = lt t30, t33
        then t34:
        end
        t35 = load self
        t36 = attr t35, 0 i32
        t37 = load t36
        t38 = load i
        t39 = access t37, t38
        t40 = load self
        t41 = attr t40, 0 i32
        t42 = load t41
        t43 = load i
        t44 = sub t43, 1 i32
        t45 = access t42, t44
        t46 = load t45
        t39 = t46
    end
    if:
        t47 = load index
        t48 = load self
        t49 = attr t48, 1 i32
        t50 = load t49
        t51 = lt t47, t50
    then t51:
    end
    t52 = load self
    t53 = attr t52, 0 i32
    t54 = load t53
    t55 = load index
    t56 = access t54, t55
    t57 = load value
    t56 = t57
    t58 = load self
    t59 = attr t58, 1 i32
    t60 = load t59
    t61 = add t60, 1 i32
    t59 = t61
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
    t8 = load index
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = sub t11, 1 i32
    t13 = call Range.new(t8, t12)
    declare new.value Range
    new.value = t13
    t14 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t15 = ref i.index
        t16 = ref i
        t17 = call operator.in(t14, t15, t16)
    then t17:
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load i
        t22 = access t20, t21
        t23 = load self
        t24 = attr t23, 0 i32
        t25 = load t24
        t26 = load i
        t27 = add t26, 1 i32
        t28 = access t25, t27
        t29 = load t28
        t22 = t29
    end
    t30 = load self
    t31 = attr t30, 1 i32
    t32 = load t31
    t33 = sub t32, 1 i32
    t31 = t33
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
    if:
        t0 = load size
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = load size
        call Array<i32>.reserve(t6, t7)
    end
    if:
        t8 = load size
        t9 = load self
        t10 = attr t9, 2 i32
        t11 = load t10
        t12 = gt t8, t11
    then t12:
        t13 = load self
        t14 = attr t13, 2 i32
        t15 = load t14
        size = t15
    end
    while:
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = load size
        t20 = gt t18, t19
    then t20:
        t21 = load self
        t22 = attr t21, 1 i32
        t23 = load t22
        t24 = sub t23, 1 i32
        t22 = t24
    end
    t25 = load self
    t26 = attr t25, 1 i32
    t27 = load size
    t26 = t27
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
fn Array<i32>.isEmpty(self &Array<i32>) u1:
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.20899 i8[]
    t19 = load capacity
    t20 = call Raw<i8>.alloc(t19)
    declare alloc.value Mem<i8>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<i8>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.20899 = t29
    end
    t30 = load match.20899
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<i8>.copy(t35, t38, t41)
        declare copy.value Mem<i8>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i8>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i8>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i8>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
    return
end
fn Array<i8>.push(self &Array<i8>, args Array<i8>) void:
    t0 = ref args
    declare value.index i32
    value.index = 0 i32
    declare value i8
    while:
        t1 = ref value.index
        t2 = ref value
        t3 = call operator.in(t0, t1, t2)
    then t3:
        t4 = load self
        t5 = ref t4
        t6 = load value
        call Array<i8>.push(t5, t6)
    end
    t7 = ref args
    call operator.clean(t7)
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
fn operator.in(list &Array<i8>, i &i32, item &i8) u1:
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
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1472 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1472 = t29
    end
    t30 = load match.1472
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare a i32[]
    t17 = cast 5 i32 to u64
    t18 = sizeof i32
    t19 = cast t18 to u64
    t20 = call calloc(t17, t19)
    t21 = cast t20 to i32[]
    a = t21
    t22 = load a
    t23 = access t22, 2 i32
    t23 = 42 i32
    t24 = array "a[0]="
    t25 = load a
    t26 = access t25, 0 i32
    t27 = load t26
    t28 = array " a[2]="
    t29 = load a
    t30 = access t29, 2 i32
    t31 = load t30
    t32 = array "\n"
    t33 = format "%s%d%s%d%s", t24, t27, t28, t31, t32
    call io.out(t33)
    free t33
    t34 = load a
    t35 = cast t34 to i8[]
    call free(t35)
    t36 = ref os.argv
    call operator.clean(t36)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.9963 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.9963 = t29
    end
    t30 = load match.9963
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11713 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11713 = t29
    end
    t30 = load match.11713
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1472 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1472 = t29
    end
    t30 = load match.1472
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare n i32
    n = 3 i32
    declare a i32[]
    t17 = load n
    t18 = mul t17, 2 i32
    t19 = cast t18 to u64
    t20 = sizeof i32
    t21 = cast t20 to u64
    t22 = call calloc(t19, t21)
    t23 = cast t22 to i32[]
    a = t23
    t24 = load a
    t25 = access t24, 5 i32
    t25 = 7 i32
    t26 = array "a[5]="
    t27 = load a
    t28 = access t27, 5 i32
    t29 = load t28
    t30 = array " a[0]="
    t31 = load a
    t32 = access t31, 0 i32
    t33 = load t32
    t34 = array "\n"
    t35 = format "%s%d%s%d%s", t26, t29, t30, t33, t34
    call io.out(t35)
    free t35
    t36 = load a
    t37 = cast t36 to i8[]
    call free(t37)
    t38 = ref os.argv
    call operator.clean(t38)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.9967 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.9967 = t29
    end
    t30 = load match.9967
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11717 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11717 = t29
    end
    t30 = load match.11717
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1472 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1472 = t29
    end
    t30 = load match.1472
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare str i8[]
    t17 = cast 8 i32 to u64
    t18 = sizeof i8
    t19 = cast t18 to u64
    t20 = call calloc(t17, t19)
    t21 = cast t20 to i8[]
    str = t21
    t22 = load str
    t23 = access t22, 0 i32
    t23 = 68 i8
    t24 = load str
    t25 = access t24, 1 i32
    t25 = 85 i8
    t26 = load str
    t27 = access t26, 2 i32
    t27 = 78 i8
    t28 = load str
    t29 = access t28, 3 i32
    t29 = 71 i8
    t30 = load str
    t31 = access t30, 4 i32
    t31 = 69 i8
    t32 = load str
    t33 = access t32, 5 i32
    t33 = 79 i8
    t34 = load str
    t35 = access t34, 6 i32
    t35 = 78 i8
    t36 = load str
    t37 = access t36, 7 i32
    t38 = cast 0 i32 to i8
    t37 = t38
    t39 = array ""
    t40 = load str
    t41 = array "\n"
    t42 = format "%s%s%s", t39, t40, t41
    call io.out(t42)
    free t42
    t43 = load str
    t44 = cast t43 to i8[]
    call free(t44)
    t45 = ref os.argv
    call operator.clean(t45)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.9979 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.9979 = t29
    end
    t30 = load match.9979
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11729 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11729 = t29
    end
    t30 = load match.11729
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i8[]>(data i8[][], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
struct Mem<i8[]>.ok(ptr i8[][])
struct Mem<i8[]>.err()
spec Mem<i8[]>(Mem<i8[]>.ok, Mem<i8[]>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1479 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1479 = t29
    end
    t30 = load match.1479
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn twice(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare one i32[]
    t17 = array [42 i32]
    one = t17
    t18 = array ""
    t19 = load one
    t20 = access t19, 0 i32
    t21 = load t20
    t22 = array "\n"
    t23 = format "%s%d%s", t18, t21, t22
    call io.out(t23)
    free t23
    declare x i32
    x = 5 i32
    declare ex Array<i32>
    declare list Array<i32>
    t24 = load x
    t25 = ref list
    call Array<i32>.push(t25, t24)
    t26 = load x
    t27 = add t26, 1 i32
    t28 = ref list
    call Array<i32>.push(t28, t27)
    t29 = load x
    t30 = mul t29, 2 i32
    t31 = ref list
    call Array<i32>.push(t31, t30)
    t32 = load x
    t33 = call twice(t32)
    t34 = ref list
    call Array<i32>.push(t34, t33)
    t35 = load list
    ex = t35
    declare i i32
    i = 0 i32
    while:
        t36 = load i
        t37 = ref ex
        t38 = call Array<i32>.size(t37)
        t39 = lt t36, t38
    then t39:
        if:
            t40 = load i
            t41 = gt t40, 0 i32
        then t41:
            t42 = array " "
            call io.out(t42)
        end
        t43 = array ""
        t44 = ref ex
        t45 = load i
        t46 = call operator[](t44, t45)
        t47 = load t46
        t48 = load t46
        t49 = array ""
        t50 = format "%s%d%s", t43, t48, t49
        call io.out(t50)
        free t50
        t51 = load i
        t52 = add t51, 1 i32
        i = t52
    end
    t53 = array "\n"
    call io.out(t53)
    declare names Array<i8[]>
    declare list Array<i8[]>
    t54 = array "ada"
    t55 = ref list
    call Array<i8[]>.push(t55, t54)
    t56 = array "grace"
    t57 = ref list
    call Array<i8[]>.push(t57, t56)
    t58 = array "alan"
    t59 = ref list
    call Array<i8[]>.push(t59, t58)
    t60 = load list
    names = t60
    i = 0 i32
    while:
        t61 = load i
        t62 = ref names
        t63 = call Array<i8[]>.size(t62)
        t64 = lt t61, t63
    then t64:
        if:
            t65 = load i
            t66 = gt t65, 0 i32
        then t66:
            t67 = array " "
            call io.out(t67)
        end
        t68 = array ""
        t69 = ref names
        t70 = load i
        t71 = call operator[](t69, t70)
        t72 = load t71
        t73 = load t71
        t74 = array ""
        t75 = format "%s%s%s", t68, t73, t74
        call io.out(t75)
        free t75
        t76 = load i
        t77 = add t76, 1 i32
        i = t77
    end
    t78 = array "\n"
    call io.out(t78)
    t79 = ref names
    call operator.clean(t79)
    t80 = ref ex
    call operator.clean(t80)
    t81 = ref os.argv
    call operator.clean(t81)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.10060 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.10060 = t29
    end
    t30 = load match.10060
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11810 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11810 = t29
    end
    t30 = load match.11810
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i32[]
    declare match.14481 i32[]
    t19 = load capacity
    t20 = call Raw<i32>.alloc(t19)
    declare alloc.value Mem<i32>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<i32>.ok
        declare ptr &i32[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.14481 = t29
    end
    t30 = load match.14481
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<i32>.copy(t35, t38, t41)
        declare copy.value Mem<i32>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i32>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i32>.ok
            declare p &i32[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i32>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[][]
    declare match.16515 i8[][]
    t19 = load capacity
    t20 = call Raw<i8[]>.alloc(t19)
    declare alloc.value Mem<i8[]>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<i8[]>.ok
        declare ptr &i8[][]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.16515 = t29
    end
    t30 = load match.16515
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<i8[]>.copy(t35, t38, t41)
        declare copy.value Mem<i8[]>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i8[]>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i8[]>.ok
            declare p &i8[][]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i8[]>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
```

## 086 — array: indexed literal with holes, an enum index, and a u32 index

```ucg
global ura.argc i32
global ura.argv i8[][]
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i32Type i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1472 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1472 = t29
    end
    t30 = load match.1472
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
    return t3
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i32Type = 2147483647 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    declare nums Array<i32>
    declare list Array<i32>
    t17 = ref list
    call operator[]=(t17, 1 i32, 10 i32)
    t18 = ref list
    call operator[]=(t18, 3 i32, 40 i32)
    t19 = load list
    nums = t19
    t20 = array ""
    t21 = ref nums
    t22 = call Array<i32>.size(t21)
    t23 = array " "
    t24 = ref nums
    t25 = call operator[](t24, 0 i32)
    t26 = load t25
    t27 = load t25
    t28 = array " "
    t29 = ref nums
    t30 = call operator[](t29, 1 i32)
    t31 = load t30
    t32 = load t30
    t33 = array " "
    t34 = ref nums
    t35 = call operator[](t34, 2 i32)
    t36 = load t35
    t37 = load t35
    t38 = array " "
    t39 = ref nums
    t40 = call operator[](t39, 3 i32)
    t41 = load t40
    t42 = load t40
    t43 = array "\n"
    t44 = format "%s%d%s%d%s%d%s%d%s%d%s", t20, t22, t23, t27, t28, t32, t33, t37, t38, t42, t43
    call io.out(t44)
    free t44
    declare words Array<String>
    declare list Array<String>
    t45 = cast 0 i32 to i32
    t46 = array "add"
    declare copy String
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    t49 = ref list
    call operator[]=(t49, t45, t48)
    t50 = cast 2 i32 to i32
    t51 = array "mul"
    declare copy String
    t52 = ref copy
    call operator=(t52, t51)
    t53 = load copy
    t54 = ref list
    call operator[]=(t54, t50, t53)
    t55 = load list
    words = t55
    t56 = array ""
    t57 = ref words
    t58 = call Array<String>.size(t57)
    t59 = array " "
    t60 = ref words
    t61 = call operator[](t60, 0 i32)
    t62 = load t61
    t63 = ref t61
    t64 = call String.chars(t63)
    t65 = array " "
    t66 = ref words
    t67 = call operator[](t66, 1 i32)
    t68 = load t67
    t69 = ref t67
    t70 = call String.chars(t69)
    t71 = array " "
    t72 = ref words
    t73 = call operator[](t72, 2 i32)
    t74 = load t73
    t75 = ref t73
    t76 = call String.chars(t75)
    t77 = array "\n"
    t78 = format "%s%d%s%s%s%s%s%s%s", t56, t58, t59, t64, t65, t70, t71, t76, t77
    call io.out(t78)
    free t78
    declare wide Array<i32>
    declare list Array<i32>
    t79 = cast 2 i32 to u32
    t80 = cast t79 to i64
    t81 = ref list
    call operator[]=(t81, t80, 7 i32)
    t82 = load list
    wide = t82
    t83 = array ""
    t84 = ref wide
    t85 = call Array<i32>.size(t84)
    t86 = array " "
    t87 = ref wide
    t88 = call operator[](t87, 2 i32)
    t89 = load t88
    t90 = load t88
    t91 = array "\n"
    t92 = format "%s%d%s%d%s", t83, t85, t86, t90, t91
    call io.out(t92)
    free t92
    t93 = ref wide
    call operator.clean(t93)
    t94 = ref words
    call operator.clean(t94)
    t95 = ref nums
    call operator.clean(t95)
    t96 = ref os.argv
    call operator.clean(t96)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.10044 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.10044 = t29
    end
    t30 = load match.10044
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11794 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11794 = t29
    end
    t30 = load match.11794
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    return
end
fn Array<String>.resize(self &Array<String>, size i32) void:
    if:
        t0 = load size
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = load size
        call Array<String>.reserve(t6, t7)
    end
    if:
        t8 = load size
        t9 = load self
        t10 = attr t9, 2 i32
        t11 = load t10
        t12 = gt t8, t11
    then t12:
        t13 = load self
        t14 = attr t13, 2 i32
        t15 = load t14
        size = t15
    end
    while:
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = load size
        t20 = gt t18, t19
    then t20:
        t21 = load self
        t22 = attr t21, 1 i32
        t23 = load t22
        t24 = sub t23, 1 i32
        t22 = t24
        t25 = load self
        t26 = attr t25, 0 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 1 i32
        t30 = load t29
        t31 = access t27, t30
        t32 = ref t31
        t33 = cast t32 to &Array<char>
        call operator.clean(t33)
        t31 = 0 String
    end
    t34 = load self
    t35 = attr t34, 1 i32
    t36 = load size
    t35 = t36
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
fn Array<String>.size(self &Array<String>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator[](list &Array<String>, index i32) &String:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator[]=(list &Array<String>, index i32, value String) void:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
    then t1:
        t2 = ref value
        t3 = cast t2 to &Array<char>
        call operator.clean(t3)
        return
    end
    declare held i32
    t4 = load list
    t5 = attr t4, 1 i32
    t6 = load t5
    held = t6
    if:
        t7 = load index
        t8 = load list
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = ge t7, t10
    then t11:
        t12 = load list
        t13 = ref t12
        t14 = load index
        t15 = add t14, 1 i32
        call Array<String>.resize(t13, t15)
    end
    if:
        t16 = load index
        t17 = load list
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = ge t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    if:
        t23 = load index
        t24 = load held
        t25 = lt t23, t24
    then t25:
        t26 = load list
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = load index
        t30 = access t28, t29
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t30 = 0 String
    end
    t33 = load list
    t34 = attr t33, 0 i32
    t35 = load t34
    t36 = load index
    t37 = access t35, t36
    t38 = ref value
    declare copy String
    t39 = ref copy
    call operator=(t39, t38)
    t40 = load copy
    t37 = t40
    t41 = ref value
    t42 = cast t41 to &Array<char>
    call operator.clean(t42)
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i32[]
    declare match.14465 i32[]
    t19 = load capacity
    t20 = call Raw<i32>.alloc(t19)
    declare alloc.value Mem<i32>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<i32>.ok
        declare ptr &i32[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.14465 = t29
    end
    t30 = load match.14465
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<i32>.copy(t35, t38, t41)
        declare copy.value Mem<i32>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i32>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i32>.ok
            declare p &i32[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i32>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn Array<i32>.resize(self &Array<i32>, size i32) void:
    if:
        t0 = load size
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = load size
        call Array<i32>.reserve(t6, t7)
    end
    if:
        t8 = load size
        t9 = load self
        t10 = attr t9, 2 i32
        t11 = load t10
        t12 = gt t8, t11
    then t12:
        t13 = load self
        t14 = attr t13, 2 i32
        t15 = load t14
        size = t15
    end
    while:
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = load size
        t20 = gt t18, t19
    then t20:
        t21 = load self
        t22 = attr t21, 1 i32
        t23 = load t22
        t24 = sub t23, 1 i32
        t22 = t24
    end
    t25 = load self
    t26 = attr t25, 1 i32
    t27 = load size
    t26 = t27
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
fn operator[]=(list &Array<i32>, index i32, value i32) void:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
    then t1:
        return
    end
    declare held i32
    t2 = load list
    t3 = attr t2, 1 i32
    t4 = load t3
    held = t4
    if:
        t5 = load index
        t6 = load list
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        t10 = load list
        t11 = ref t10
        t12 = load index
        t13 = add t12, 1 i32
        call Array<i32>.resize(t11, t13)
    end
    if:
        t14 = load index
        t15 = load list
        t16 = attr t15, 1 i32
        t17 = load t16
        t18 = ge t14, t17
    then t18:
        return
    end
    if:
        t19 = load index
        t20 = load held
        t21 = lt t19, t20
    then t21:
    end
    t22 = load list
    t23 = attr t22, 0 i32
    t24 = load t23
    t25 = load index
    t26 = access t24, t25
    t27 = load value
    t26 = t27
    return
end
fn operator[]=(list &Array<i32>, index i64, value i32) void:
    if:
        t0 = load index
        t1 = lt t0, 0 i64
        t2 = load index
        t3 = load max.i32Type
        t4 = cast t3 to i64
        t5 = gt t2, t4
        t6 = or t1, t5
    then t6:
        return
    end
    declare at i32
    t7 = load index
    t8 = cast t7 to i32
    at = t8
    declare held i32
    t9 = load list
    t10 = attr t9, 1 i32
    t11 = load t10
    held = t11
    if:
        t12 = load at
        t13 = load list
        t14 = attr t13, 1 i32
        t15 = load t14
        t16 = ge t12, t15
    then t16:
        t17 = load list
        t18 = ref t17
        t19 = load at
        t20 = add t19, 1 i32
        call Array<i32>.resize(t18, t20)
    end
    if:
        t21 = load at
        t22 = load list
        t23 = attr t22, 1 i32
        t24 = load t23
        t25 = ge t21, t24
    then t25:
        return
    end
    if:
        t26 = load at
        t27 = load held
        t28 = lt t26, t27
    then t28:
    end
    t29 = load list
    t30 = attr t29, 0 i32
    t31 = load t30
    t32 = load at
    t33 = access t31, t32
    t34 = load value
    t33 = t34
    return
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

## 087 — array: indexed literal as an argument, a return, and an assignment

```ucg
global ura.argc i32
global ura.argv i8[][]
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Mutex(data i8[], ready u1)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1, cursor i32, held i32, limit i32, lock Mutex, bare u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<HeapChunk>.ok(ptr HeapChunk[])
struct Mem<HeapChunk>.err()
spec Mem<HeapChunk>(Mem<HeapChunk>.ok, Mem<HeapChunk>.err)
struct Mem<char>.ok(ptr i8[])
struct Mem<char>.err()
spec Mem<char>(Mem<char>.ok, Mem<char>.err)
struct Mem<String>.ok(ptr String[])
struct Mem<String>.err()
spec Mem<String>(Mem<String>.ok, Mem<String>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn Heap.hold(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    if:
        t3 = load self
        t4 = attr t3, 6 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = not t6
    then t7:
        t8 = load self
        t9 = attr t8, 6 i32
        t10 = call Mutex.new()
        t11 = load self
        t12 = attr t11, 6 i32
        t13 = ref t12
        call operator.clean(t13)
        t9 = t10
    end
    t14 = load self
    t15 = attr t14, 6 i32
    t16 = ref t15
    call Mutex.lock(t16)
    return
end
fn Heap.drop(self &Heap) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = load t1
    then t2:
        return
    end
    t3 = load self
    t4 = attr t3, 6 i32
    t5 = ref t4
    call Mutex.unlock(t5)
    return
end
fn Heap.addChunk(self &Heap, need i32) void:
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
    if:
        t7 = load self
        t8 = attr t7, 5 i32
        t9 = load t8
        t10 = gt t9, 0 i32
        t11 = load self
        t12 = attr t11, 4 i32
        t13 = load t12
        t14 = load cap
        t15 = add t13, t14
        t16 = load self
        t17 = attr t16, 5 i32
        t18 = load t17
        t19 = gt t15, t18
        t20 = and t10, t19
    then t20:
        return
    end
    t21 = load cap
    t22 = call Raw<i8>.alloc(t21)
    declare alloc.value Mem<i8>
    alloc.value = t22
    t23 = attr alloc.value, 0 i32
    t24 = load t23
    if:
        t25 = eq t24, 0 i32
    then t25:
        t26 = attr alloc.value, 1 i32
        t27 = cast t26 to &Mem<i8>.ok
        declare p &i8[]
        t28 = attr t27, 0 i32
        p = t28
        t29 = load self
        t30 = attr t29, 0 i32
        t31 = ref t30
        declare attr HeapChunk
        t32 = load p
        t33 = load t32
        t34 = attr attr, 0 i32
        t34 = t33
        t35 = load cap
        t36 = attr attr, 1 i32
        t36 = t35
        t37 = attr attr, 2 i32
        t37 = 0 i32
        t38 = load attr
        call Array<HeapChunk>.push(t31, t38)
        t39 = load self
        t40 = attr t39, 4 i32
        t41 = load cap
        t42 = load t40
        t43 = add t42, t41
        t40 = t43
    elif:
        t44 = eq t24, 1 i32
    then t44:
        return
    end
    return
end
fn Heap.bump(self &Heap, index i32, bytes i32) i8[]:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
        t2 = load index
        t3 = load self
        t4 = attr t3, 0 i32
        t5 = attr t4, 1 i32
        t6 = load t5
        t7 = ge t2, t6
        t8 = or t1, t7
    then t8:
        declare empty i8[]
        t9 = array []
        empty = t9
        t10 = load empty
        return t10
    end
    declare pad i32
    t11 = load self
    t12 = attr t11, 0 i32
    t13 = ref t12
    t14 = load index
    t15 = call operator[](t13, t14)
    t16 = load t15
    t17 = attr t15, 2 i32
    t18 = load t17
    t19 = mod t18, 8 i32
    t20 = sub 8 i32, t19
    t21 = mod t20, 8 i32
    pad = t21
    if:
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = load index
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = attr t26, 2 i32
        t29 = load t28
        t30 = load pad
        t31 = add t29, t30
        t32 = load bytes
        t33 = add t31, t32
        t34 = load self
        t35 = attr t34, 0 i32
        t36 = ref t35
        t37 = load index
        t38 = call operator[](t36, t37)
        t39 = load t38
        t40 = attr t38, 1 i32
        t41 = load t40
        t42 = gt t33, t41
    then t42:
        declare empty i8[]
        t43 = array []
        empty = t43
        t44 = load empty
        return t44
    end
    t45 = load self
    t46 = attr t45, 0 i32
    t47 = ref t46
    t48 = load index
    t49 = call operator[](t47, t48)
    t50 = load t49
    t51 = attr t49, 2 i32
    t52 = load pad
    t53 = load t51
    t54 = add t53, t52
    t51 = t54
    declare start i32
    t55 = load self
    t56 = attr t55, 0 i32
    t57 = ref t56
    t58 = load index
    t59 = call operator[](t57, t58)
    t60 = load t59
    t61 = attr t59, 2 i32
    t62 = load t61
    start = t62
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = ref t64
    t66 = load index
    t67 = call operator[](t65, t66)
    t68 = load t67
    t69 = attr t67, 2 i32
    t70 = load bytes
    t71 = load t69
    t72 = add t71, t70
    t69 = t72
    declare got i8[]
    t73 = load self
    t74 = attr t73, 0 i32
    t75 = ref t74
    t76 = load index
    t77 = call operator[](t75, t76)
    t78 = load t77
    t79 = attr t77, 0 i32
    t80 = load t79
    t81 = load start
    t82 = access t80, t81
    t83 = ref t82
    t84 = cast t83 to i8[]
    got = t84
    t85 = load got
    t86 = load bytes
    t87 = cast t86 to u64
    t88 = call memset(t85, 0 i32, t87)
    t89 = load got
    return t89
end
fn Heap.alloc(self &Heap, bytes i32) i8[]:
    if:
        t0 = load bytes
        t1 = le t0, 0 i32
    then t1:
        t2 = array []
        return t2
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = not t7
    then t8:
        t9 = load bytes
        t10 = call Raw<i8>.alloc(t9)
        declare alloc.value Mem<i8>
        alloc.value = t10
        t11 = attr alloc.value, 0 i32
        t12 = load t11
        if:
            t13 = eq t12, 0 i32
        then t13:
            t14 = attr alloc.value, 1 i32
            t15 = cast t14 to &Mem<i8>.ok
            declare p &i8[]
            t16 = attr t15, 0 i32
            p = t16
            t17 = load self
            t18 = ref t17
            call Heap.drop(t18)
            t19 = load p
            t20 = load t19
            return t20
        elif:
            t21 = eq t12, 1 i32
        then t21:
            t22 = load self
            t23 = ref t22
            call Heap.drop(t23)
            t24 = array []
            return t24
        end
    end
    while:
        t25 = load self
        t26 = attr t25, 3 i32
        t27 = load t26
        t28 = load self
        t29 = attr t28, 0 i32
        t30 = attr t29, 1 i32
        t31 = load t30
        t32 = lt t27, t31
    then t32:
        declare got i8[]
        t33 = load self
        t34 = ref t33
        t35 = load self
        t36 = attr t35, 3 i32
        t37 = load t36
        t38 = load bytes
        t39 = call Heap.bump(t34, t37, t38)
        got = t39
        if:
            t40 = load got
            t41 = array []
            t42 = nq t40, t41
        then t42:
            t43 = load self
            t44 = ref t43
            call Heap.drop(t44)
            t45 = load got
            return t45
        end
        t46 = load self
        t47 = attr t46, 3 i32
        t48 = load t47
        t49 = add t48, 1 i32
        t47 = t49
    end
    t50 = load self
    t51 = ref t50
    t52 = load bytes
    call Heap.addChunk(t51, t52)
    if:
        t53 = load self
        t54 = attr t53, 0 i32
        t55 = attr t54, 1 i32
        t56 = load t55
        t57 = eq t56, 0 i32
    then t57:
        t58 = load self
        t59 = ref t58
        call Heap.drop(t59)
        t60 = array []
        return t60
    end
    t61 = load self
    t62 = attr t61, 3 i32
    t63 = load self
    t64 = attr t63, 0 i32
    t65 = attr t64, 1 i32
    t66 = load t65
    t67 = sub t66, 1 i32
    t62 = t67
    declare grown i8[]
    t68 = load self
    t69 = ref t68
    t70 = load self
    t71 = attr t70, 3 i32
    t72 = load t71
    t73 = load bytes
    t74 = call Heap.bump(t69, t72, t73)
    grown = t74
    t75 = load self
    t76 = ref t75
    call Heap.drop(t76)
    t77 = load grown
    return t77
end
fn Heap.free(self &Heap, data i8[]) void:
    if:
        t0 = load data
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    t3 = load self
    t4 = ref t3
    call Heap.hold(t4)
    if:
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
    then t7:
        t8 = load self
        t9 = ref t8
        call Heap.drop(t9)
        return
    end
    t10 = load self
    t11 = ref t10
    call Heap.drop(t11)
    t12 = load data
    call Raw<i8>.release(t12)
    return
end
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.1472 i8[]
    t19 = load capacity
    t20 = call Raw<char>.alloc(t19)
    declare alloc.value Mem<char>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<char>.ok
        declare ptr &i8[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.1472 = t29
    end
    t30 = load match.1472
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<char>.copy(t35, t38, t41)
        declare copy.value Mem<char>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<char>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<char>.ok
            declare p &i8[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<char>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn String.new(text i8[]) String:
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
fn String.room(self &String, need i32) u1:
    if:
        t0 = load need
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        declare want i32
        t5 = load self
        t6 = attr t5, 2 i32
        t7 = load t6
        t8 = mul t7, 2 i32
        want = t8
        if:
            t9 = load want
            t10 = lt t9, 8 i32
        then t10:
            want = 8 i32
        end
        if:
            t11 = load want
            t12 = load need
            t13 = lt t11, t12
        then t13:
            t14 = load need
            want = t14
        end
        t15 = load self
        t16 = ref t15
        t17 = load want
        call String.reserve(t16, t17)
    end
    t18 = load need
    t19 = load self
    t20 = attr t19, 2 i32
    t21 = load t20
    t22 = le t18, t21
    return t22
end
fn String.endText(self &String) void:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = gt t2, 0 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = load self
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = access t6, t9
        t11 = cast 0 i32 to i8
        t10 = t11
    end
    return
end
fn String.putBytes(self &String, src i8[], count i32) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    if:
        t2 = load count
        t3 = le t2, 0 i32
        t4 = load src
        t5 = array []
        t6 = eq t4, t5
        t7 = or t3, t6
    then t7:
        t8 = load self
        t9 = ref t8
        call String.endText(t9)
        return
    end
    if:
        t10 = load self
        t11 = ref t10
        t12 = load count
        t13 = add t12, 1 i32
        t14 = call String.room(t11, t13)
        t15 = not t14
    then t15:
        return
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = cast t18 to i8[]
    t20 = load src
    t21 = load count
    t22 = cast t21 to u64
    t23 = call memcpy(t19, t20, t22)
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load count
    t25 = t26
    t27 = load self
    t28 = ref t27
    call String.endText(t28)
    return
end
fn operator=(left &String, right i8[]) void:
    declare count i32
    count = 0 i32
    if:
        t0 = load right
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load right
        t4 = call strlen(t3)
        t5 = cast t4 to i32
        count = t5
    end
    t6 = load left
    t7 = ref t6
    t8 = load right
    t9 = load count
    call String.putBytes(t7, t8, t9)
    return
end
fn operator=(left &String, right &String) void:
    if:
        t0 = load left
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 0 i32
        t5 = load t4
        t6 = eq t2, t5
    then t6:
        return
    end
    t7 = load left
    t8 = ref t7
    t9 = load right
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = cast t11 to i8[]
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = load t14
    call String.putBytes(t8, t12, t15)
    return
end
fn Range.new(start i32, stop i32) Range:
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
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load ura.argc
    t1 = call Range.new(0 i32, t0)
    declare new.value Range
    new.value = t1
    t2 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t3 = ref i.index
        t4 = ref i
        t5 = call operator.in(t2, t3, t4)
    then t5:
        t6 = ref res
        t7 = load ura.argv
        t8 = load i
        t9 = access t7, t8
        t10 = load t9
        t11 = call String.new(t10)
        call Array<String>.push(t6, t11)
    end
    t12 = load res
    return t12
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 40 i32 to u64
    t2 = call calloc(t0, t1)
    data = t2
    if:
        t3 = load data
        t4 = array []
        t5 = eq t3, t4
    then t5:
        t6 = load empty
        return t6
    end
    if:
        t7 = load data
        t8 = array []
        t9 = call pthread_mutex_init(t7, t8)
        t10 = nq t9, 0 i32
    then t10:
        t11 = load data
        call free(t11)
        t12 = load empty
        return t12
    end
    declare attr Mutex
    t13 = load data
    t14 = attr attr, 0 i32
    t14 = t13
    t15 = attr attr, 1 i32
    t15 = 1 u1
    t16 = load attr
    t17 = ref empty
    call operator.clean(t17)
    return t16
end
fn Mutex.lock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_lock(t6)
    return
end
fn Mutex.unlock(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    t4 = load self
    t5 = attr t4, 0 i32
    t6 = load t5
    t7 = call pthread_mutex_unlock(t6)
    return
end
fn Mutex.close(self &Mutex) void:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = not t2
    then t3:
        return
    end
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = array []
        t8 = nq t6, t7
    then t8:
        t9 = load self
        t10 = attr t9, 0 i32
        t11 = load t10
        t12 = call pthread_mutex_destroy(t11)
        t13 = load self
        t14 = attr t13, 0 i32
        t15 = load t14
        call free(t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = array []
    t17 = t18
    t19 = load self
    t20 = attr t19, 1 i32
    t20 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn show(nums Array<i32>) void:
    t0 = array ""
    t1 = ref nums
    t2 = call Array<i32>.size(t1)
    t3 = array " "
    t4 = ref nums
    t5 = call operator[](t4, 0 i32)
    t6 = load t5
    t7 = load t5
    t8 = array " "
    t9 = ref nums
    t10 = call operator[](t9, 2 i32)
    t11 = load t10
    t12 = load t10
    t13 = array "\n"
    t14 = format "%s%d%s%d%s%d%s", t0, t2, t3, t7, t8, t12, t13
    call io.out(t14)
    free t14
    t15 = ref nums
    call operator.clean(t15)
    return
end
fn make() Array<i32>:
    declare list Array<i32>
    t0 = ref list
    call operator[]=(t0, 0 i32, 4 i32)
    t1 = ref list
    call operator[]=(t1, 2 i32, 9 i32)
    t2 = load list
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    t17 = call make()
    call show(t17)
    declare nums Array<i32>
    declare list Array<i32>
    t18 = ref list
    call operator[]=(t18, 1 i32, 8 i32)
    t19 = load list
    t20 = ref nums
    call operator.clean(t20)
    nums = t19
    t21 = array ""
    t22 = ref nums
    t23 = call Array<i32>.size(t22)
    t24 = array " "
    t25 = ref nums
    t26 = call operator[](t25, 0 i32)
    t27 = load t26
    t28 = load t26
    t29 = array " "
    t30 = ref nums
    t31 = call operator[](t30, 1 i32)
    t32 = load t31
    t33 = load t31
    t34 = array "\n"
    t35 = format "%s%d%s%d%s%d%s", t21, t23, t24, t28, t29, t33, t34
    call io.out(t35)
    free t35
    t36 = ref nums
    call operator.clean(t36)
    t37 = ref os.argv
    call operator.clean(t37)
    return 0 i32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown HeapChunk[]
    declare match.9998 HeapChunk[]
    t19 = load capacity
    t20 = call Raw<HeapChunk>.alloc(t19)
    declare alloc.value Mem<HeapChunk>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<HeapChunk>.ok
        declare ptr &HeapChunk[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.9998 = t29
    end
    t30 = load match.9998
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<HeapChunk>.copy(t35, t38, t41)
        declare copy.value Mem<HeapChunk>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<HeapChunk>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<HeapChunk>.ok
            declare p &HeapChunk[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<HeapChunk>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        return
    end
    t21 = load self
    t22 = attr t21, 0 i32
    t23 = load t22
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = access t23, t26
    t28 = load value
    t27 = t28
    t29 = load self
    t30 = attr t29, 1 i32
    t31 = load t30
    t32 = add t31, 1 i32
    t30 = t32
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown String[]
    declare match.11748 String[]
    t19 = load capacity
    t20 = call Raw<String>.alloc(t19)
    declare alloc.value Mem<String>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<String>.ok
        declare ptr &String[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.11748 = t29
    end
    t30 = load match.11748
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<String>.copy(t35, t38, t41)
        declare copy.value Mem<String>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<String>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<String>.ok
            declare p &String[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<String>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = ref value
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return
    end
    t23 = load self
    t24 = attr t23, 0 i32
    t25 = load t24
    t26 = load self
    t27 = attr t26, 1 i32
    t28 = load t27
    t29 = access t25, t28
    t30 = ref value
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t29 = t32
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = add t35, 1 i32
    t34 = t36
    t37 = ref value
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i32[]
    declare match.14419 i32[]
    t19 = load capacity
    t20 = call Raw<i32>.alloc(t19)
    declare alloc.value Mem<i32>
    alloc.value = t20
    t21 = attr alloc.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 1 i32
    then t23:
        return
    elif:
        t24 = eq t22, 0 i32
    then t24:
        t25 = attr alloc.value, 1 i32
        t26 = cast t25 to &Mem<i32>.ok
        declare ptr &i32[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.14419 = t29
    end
    t30 = load match.14419
    grown = t30
    if:
        t31 = load self
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = load grown
        t36 = load self
        t37 = attr t36, 0 i32
        t38 = load t37
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = load t40
        t42 = call Raw<i32>.copy(t35, t38, t41)
        declare copy.value Mem<i32>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i32>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i32>.ok
            declare p &i32[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i32>.release(t53)
    t54 = load self
    t55 = attr t54, 0 i32
    t56 = load grown
    t55 = t56
    t57 = load self
    t58 = attr t57, 2 i32
    t59 = load capacity
    t58 = t59
    return
end
fn Array<i32>.resize(self &Array<i32>, size i32) void:
    if:
        t0 = load size
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = gt t0, t3
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = load size
        call Array<i32>.reserve(t6, t7)
    end
    if:
        t8 = load size
        t9 = load self
        t10 = attr t9, 2 i32
        t11 = load t10
        t12 = gt t8, t11
    then t12:
        t13 = load self
        t14 = attr t13, 2 i32
        t15 = load t14
        size = t15
    end
    while:
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = load size
        t20 = gt t18, t19
    then t20:
        t21 = load self
        t22 = attr t21, 1 i32
        t23 = load t22
        t24 = sub t23, 1 i32
        t22 = t24
    end
    t25 = load self
    t26 = attr t25, 1 i32
    t27 = load size
    t26 = t27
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
fn operator[]=(list &Array<i32>, index i32, value i32) void:
    if:
        t0 = load index
        t1 = lt t0, 0 i32
    then t1:
        return
    end
    declare held i32
    t2 = load list
    t3 = attr t2, 1 i32
    t4 = load t3
    held = t4
    if:
        t5 = load index
        t6 = load list
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
    then t9:
        t10 = load list
        t11 = ref t10
        t12 = load index
        t13 = add t12, 1 i32
        call Array<i32>.resize(t11, t13)
    end
    if:
        t14 = load index
        t15 = load list
        t16 = attr t15, 1 i32
        t17 = load t16
        t18 = ge t14, t17
    then t18:
        return
    end
    if:
        t19 = load index
        t20 = load held
        t21 = lt t19, t20
    then t21:
    end
    t22 = load list
    t23 = attr t22, 0 i32
    t24 = load t23
    t25 = load index
    t26 = access t24, t25
    t27 = load value
    t26 = t27
    return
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

