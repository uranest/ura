# builtins ucg

## 001 — sizeof: types, values, structs and template parameters

```ucg
struct P(a i32, b i64)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare x i16
    t0 = array "%lu %lu %lu %lu\n"
    t1 = sizeof i8
    t2 = sizeof i64
    t3 = sizeof P
    t4 = sizeof i16
    t5 = call printf(t0, t1, t2, t3, t4)
    t6 = array "%lu %lu %lu\n"
    t7 = call size<i16>()
    t8 = call size<P>()
    t9 = call size<i32[]>()
    t10 = call printf(t6, t7, t8, t9)
    return 0 i32
end
fn size<i16>() u64:
    t0 = sizeof i16
    return t0
end
fn size<P>() u64:
    t0 = sizeof P
    return t0
end
fn size<i32[]>() u64:
    t0 = sizeof i32[]
    return t0
end
```

## 002 — typeof: the type name as text, also in a template

```ucg
struct P(a i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare x i16
    declare p P
    declare ps P[]
    t0 = array "%s %s %s %s\n"
    t1 = array "i16"
    t2 = array "P"
    t3 = array "P"
    t4 = array "P[]"
    t5 = call printf(t0, t1, t2, t3, t4)
    t6 = array "%s %s %s\n"
    t7 = array "i32[]"
    t8 = array "u8"
    t9 = call name<f64>()
    t10 = call printf(t6, t7, t8, t9)
    return 0 i32
end
fn name<f64>() i8[]:
    t0 = array "f64"
    return t0
end
```

## 003 — builtin: output picks the spec from each argument

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare n i32
    n = 42 i32
    declare c i8
    c = 122 i8
    declare s i8[]
    t0 = array "hi"
    s = t0
    declare flag u1
    t1 = load n
    t2 = gt t1, 1 i32
    flag = t2
    t3 = array ""
    t4 = load n
    t5 = array " "
    t6 = load c
    t7 = cast t6 to i32
    t8 = array " "
    t9 = load s
    t10 = array " "
    t11 = load flag
    t12 = array "\n"
    t13 = format "%s%d%s%d%s%s%s%s%s", t3, t4, t5, t7, t8, t9, t10, t11, t12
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 004 — builtin: output with literals and escapes

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare n i32
    n = 3 i32
    t0 = array "n="
    t1 = load n
    t2 = array "\ttab\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
    t4 = array "no newline"
    call io.out(t4)
    t5 = array "\n"
    call io.out(t5)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 005 — output: basic output: strings, ints, floats, bools

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    t0 = array "=== Aldric enters the dungeon ===\n"
    call io.out(t0)
    t1 = array "Floor: "
    t2 = array "\n"
    t3 = format "%s%d%s", t1, 1 i32, t2
    call io.out(t3)
    free t3
    t4 = array "Alive: "
    t5 = array "\n"
    t6 = format "%s%s%s", t4, 1 u1, t5
    call io.out(t6)
    free t6
    t7 = array "Speed: "
    t8 = array "\n"
    t9 = format "%s%f%s", t7, 1.5 f64, t8
    call io.out(t9)
    free t9
    t10 = array "Ready to fight!\n"
    call io.out(t10)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 006 — output: output with expressions: arithmetic inline

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    t0 = array "Damage dealt: "
    t1 = sub 25 i32, 8 i32
    t2 = array "\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
    t4 = array "XP gained:    "
    t5 = mul 3 i32, 50 i32
    t6 = array "\n"
    t7 = format "%s%d%s", t4, t5, t6
    call io.out(t7)
    free t7
    t8 = array "Gold split:   "
    t9 = div 120 i32, 4 i32
    t10 = array "\n"
    t11 = format "%s%d%s", t8, t9, t10
    call io.out(t11)
    free t11
    t12 = array "Bonus:        "
    t13 = mul 3 i32, 10 i32
    t14 = add 7 i32, t13
    t15 = array "\n"
    t16 = format "%s%d%s", t12, t14, t15
    call io.out(t16)
    free t16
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 007 — output: output all supported types in one block

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare name i8[]
    t0 = array "Aldric"
    name = t0
    declare hp i32
    hp = 100 i32
    declare grade i8
    grade = 83 i8
    declare alive u1
    alive = 1 u1
    declare speed f32
    speed = 1.75 f32
    t1 = array "Name:  "
    t2 = load name
    t3 = array "\n"
    t4 = format "%s%s%s", t1, t2, t3
    call io.out(t4)
    free t4
    t5 = array "HP:    "
    t6 = load hp
    t7 = array "\n"
    t8 = format "%s%d%s", t5, t6, t7
    call io.out(t8)
    free t8
    t9 = array "Grade: "
    t10 = load grade
    t11 = cast t10 to i32
    t12 = array "\n"
    t13 = format "%s%c%s", t9, t11, t12
    call io.out(t13)
    free t13
    t14 = array "Alive: "
    t15 = load alive
    t16 = array "\n"
    t17 = format "%s%s%s", t14, t15, t16
    call io.out(t17)
    free t17
    t18 = array "Speed: "
    t19 = load speed
    t20 = cast t19 to f64
    t21 = array "\n"
    t22 = format "%s%f%s", t18, t20, t21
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 008 — output: output() auto-formats each argument by its type

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare name i8[]
    t0 = array "ura"
    name = t0
    declare n i32
    n = 42 i32
    declare ok u1
    ok = 1 u1
    t1 = array "hello "
    t2 = load name
    t3 = array " "
    t4 = load n
    t5 = array " "
    t6 = load ok
    t7 = array "\n"
    t8 = format "%s%s%s%d%s%s%s", t1, t2, t3, t4, t5, t6, t7
    call io.out(t8)
    free t8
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 009 — builtin: typeof on a value, a string and a struct

```ucg
struct String(data i8[], size i32, room i32)
struct User(count i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare x i32
    x = 1 i32
    declare s i8[]
    t0 = array "abc"
    s = t0
    declare u User
    t1 = array ""
    t2 = array "i32"
    t3 = array " "
    t4 = array "i8[]"
    t5 = array " "
    t6 = array "User"
    t7 = array "\n"
    t8 = format "%s%s%s%s%s%s%s", t1, t2, t3, t4, t5, t6, t7
    call io.out(t8)
    free t8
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 010 — builtin: typeof on a ref and on a type name

```ucg
struct String(data i8[], size i32, room i32)
struct User(count i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare u User
    declare p &User
    t0 = ref u
    p = t0
    t1 = array ""
    t2 = array "&User"
    t3 = array " "
    t4 = array "i32"
    t5 = array "\n"
    t6 = format "%s%s%s%s%s", t1, t2, t3, t4, t5
    call io.out(t6)
    free t6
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 011 — builtin: typeof / sizeof on scalars

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare x i32
    x = 5 i32
    declare f f32
    f = 1.5 f32
    t0 = array "typeof x = "
    t1 = array "i32"
    t2 = array ", sizeof x = "
    t3 = sizeof i32
    t4 = array "\n"
    t5 = format "%s%s%s%llu%s", t0, t1, t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array "typeof f = "
    t7 = array "f32"
    t8 = array ", sizeof f = "
    t9 = sizeof f32
    t10 = array "\n"
    t11 = format "%s%s%s%llu%s", t6, t7, t8, t9, t10
    call io.out(t11)
    free t11
    t12 = array "sizeof i64 = "
    t13 = sizeof i64
    t14 = array "\n"
    t15 = format "%s%llu%s", t12, t13, t14
    call io.out(t15)
    free t15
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 012 — builtin: typeof / sizeof on an array

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i32[]
    t0 = array [1 i32, 2 i32, 3 i32]
    a = t0
    t1 = array "typeof a = "
    t2 = array "i32[]"
    t3 = array ", sizeof a = "
    t4 = sizeof i32[]
    t5 = array "\n"
    t6 = format "%s%s%s%llu%s", t1, t2, t3, t4, t5
    call io.out(t6)
    free t6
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 013 — builtin: sizeof of every scalar type

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    t0 = array ""
    t1 = sizeof i8
    t2 = array " "
    t3 = sizeof i16
    t4 = array " "
    t5 = sizeof i32
    t6 = array " "
    t7 = sizeof i64
    t8 = array "\n"
    t9 = format "%s%llu%s%llu%s%llu%s%llu%s", t0, t1, t2, t3, t4, t5, t6, t7, t8
    call io.out(t9)
    free t9
    t10 = array ""
    t11 = sizeof u8
    t12 = array " "
    t13 = sizeof u32
    t14 = array " "
    t15 = sizeof f32
    t16 = array " "
    t17 = sizeof f64
    t18 = array "\n"
    t19 = format "%s%llu%s%llu%s%llu%s%llu%s", t10, t11, t12, t13, t14, t15, t16, t17, t18
    call io.out(t19)
    free t19
    t20 = array ""
    t21 = sizeof u1
    t22 = array " "
    t23 = sizeof i8
    t24 = array "\n"
    t25 = format "%s%llu%s%llu%s", t20, t21, t22, t23, t24
    call io.out(t25)
    free t25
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 014 — builtin: sizeof of a struct honours ABI padding

```ucg
struct String(data i8[], size i32, room i32)
struct Point(x i32, y i64)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare p Point
    t0 = array ""
    t1 = sizeof Point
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 015 — builtin: typeof of a struct gives its name

```ucg
struct String(data i8[], size i32, room i32)
struct Point(x i32, y i64)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare p Point
    t0 = array ""
    t1 = array "Point"
    t2 = array "\n"
    t3 = format "%s%s%s", t0, t1, t2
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 016 — cast: as casting + i64 / i16 via explicit cast

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i32
    a = 300 i32
    declare big i64
    t0 = load a
    t1 = cast t0 to i64
    big = t1
    declare small i16
    t2 = load a
    t3 = cast t2 to i16
    small = t3
    declare c i32
    t4 = load big
    t5 = cast t4 to i32
    c = t5
    t6 = array ""
    t7 = load big
    t8 = array "\n"
    t9 = format "%s%lld%s", t6, t7, t8
    call io.out(t9)
    free t9
    t10 = array ""
    t11 = load small
    t12 = cast t11 to i32
    t13 = array "\n"
    t14 = format "%s%d%s", t10, t12, t13
    call io.out(t14)
    free t14
    t15 = array ""
    t16 = load c
    t17 = array "\n"
    t18 = format "%s%d%s", t15, t16, t17
    call io.out(t18)
    free t18
    t19 = array ""
    t20 = cast 5 i32 to i64
    t21 = array "\n"
    t22 = format "%s%lld%s", t19, t20, t21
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 017 — cast: as converts between f32 and the integer types

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare i i32
    i = 300 i32
    declare f f32
    t0 = load i
    t1 = cast t0 to f32
    f = t1
    t2 = array "i32->f32 "
    t3 = load f
    t4 = cast t3 to f64
    t5 = array "\n"
    t6 = format "%s%f%s", t2, t4, t5
    call io.out(t6)
    free t6
    t7 = array "f32->i32 "
    t8 = cast 2.9 f64 to i32
    t9 = array " "
    t10 = sub 0.0 f64, 2.9 f64
    t11 = cast t10 to i32
    t12 = array "\n"
    t13 = format "%s%d%s%d%s", t7, t8, t9, t11, t12
    call io.out(t13)
    free t13
    declare l i64
    t14 = cast 7 i32 to i64
    l = t14
    t15 = array "i64->f32 "
    t16 = load l
    t17 = cast t16 to f32
    t18 = cast t17 to f64
    t19 = array "\n"
    t20 = format "%s%f%s", t15, t18, t19
    call io.out(t20)
    free t20
    declare s i16
    t21 = cast 5 i32 to i16
    s = t21
    t22 = array "i16->f32 "
    t23 = load s
    t24 = cast t23 to f32
    t25 = cast t24 to f64
    t26 = array "\n"
    t27 = format "%s%f%s", t22, t25, t26
    call io.out(t27)
    free t27
    declare c i8
    c = 65 i8
    t28 = array "char->f32 "
    t29 = load c
    t30 = cast t29 to f32
    t31 = cast t30 to f64
    t32 = array " char->i32 "
    t33 = load c
    t34 = cast t33 to i32
    t35 = array "\n"
    t36 = format "%s%f%s%d%s", t28, t31, t32, t34, t35
    call io.out(t36)
    free t36
    declare b u1
    b = 1 u1
    t37 = array "bool->f32 "
    t38 = load b
    t39 = cast t38 to f32
    t40 = cast t39 to f64
    t41 = array " bool->i32 "
    t42 = load b
    t43 = cast t42 to i32
    t44 = array "\n"
    t45 = format "%s%f%s%d%s", t37, t40, t41, t43, t44
    call io.out(t45)
    free t45
    t46 = array "f32->i64 "
    t47 = cast 9.75 f64 to i64
    t48 = array "\n"
    t49 = format "%s%lld%s", t46, t47, t48
    call io.out(t49)
    free t49
    t50 = array "round trip "
    t51 = cast 4.9 f64 to i32
    t52 = cast t51 to f32
    t53 = cast t52 to f64
    t54 = array "\n"
    t55 = format "%s%f%s", t50, t53, t54
    call io.out(t55)
    free t55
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 018 — cast: char arithmetic and an expression cast back to char

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare grade i8
    grade = 65 i8
    declare code i32
    t0 = load grade
    t1 = cast t0 to i32
    code = t1
    declare back i8
    t2 = load code
    t3 = add t2, 1 i32
    t4 = cast t3 to i8
    back = t4
    t5 = array ""
    t6 = load grade
    t7 = cast t6 to i32
    t8 = array " "
    t9 = load code
    t10 = array " "
    t11 = load back
    t12 = cast t11 to i32
    t13 = array "\n"
    t14 = format "%s%c%s%d%s%c%s", t5, t7, t8, t9, t10, t12, t13
    call io.out(t14)
    free t14
    declare diff i32
    t15 = cast 100 i8 to i32
    t16 = cast 97 i8 to i32
    t17 = sub t15, t16
    diff = t17
    t18 = array "'d' - 'a' = "
    t19 = load diff
    t20 = array "\n"
    t21 = format "%s%d%s", t18, t19, t20
    call io.out(t21)
    free t21
    declare roll i32
    roll = 7 i32
    declare names i8[][]
    t22 = array "orc"
    t23 = array "spider"
    t24 = array "dragon"
    t25 = array [t22, t23, t24]
    names = t25
    t26 = array ""
    t27 = load names
    t28 = load roll
    t29 = mod t28, 3 i32
    t30 = access t27, t29
    t31 = load t30
    t32 = array "\n"
    t33 = format "%s%s%s", t26, t31, t32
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 019 — literal: f32 literals: declare, print, zero-init, in a function

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn half() f32:
    return 0.5 f32
end
fn main() i32:
    declare x f32
    x = 3.14 f32
    t0 = array ""
    t1 = load x
    t2 = cast t1 to f64
    t3 = array "\n"
    t4 = format "%s%f%s", t0, t2, t3
    call io.out(t4)
    free t4
    t5 = array ""
    t6 = array "\n"
    t7 = format "%s%f%s", t5, 2.71 f64, t6
    call io.out(t7)
    free t7
    t8 = array ""
    t9 = call half()
    t10 = cast t9 to f64
    t11 = array "\n"
    t12 = format "%s%f%s", t8, t10, t11
    call io.out(t12)
    free t12
    declare y f32
    t13 = array ""
    t14 = load y
    t15 = cast t14 to f64
    t16 = array "\n"
    t17 = format "%s%f%s", t13, t15, t16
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 020 — literal: f32 arithmetic + comparison, compound assignment

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a f32
    a = 3.0 f32
    declare b f32
    b = 2.0 f32
    t0 = array ""
    t1 = load a
    t2 = load b
    t3 = add t1, t2
    t4 = cast t3 to f64
    t5 = array "\n"
    t6 = format "%s%f%s", t0, t4, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = load a
    t9 = load b
    t10 = sub t8, t9
    t11 = cast t10 to f64
    t12 = array "\n"
    t13 = format "%s%f%s", t7, t11, t12
    call io.out(t13)
    free t13
    t14 = array ""
    t15 = load a
    t16 = load b
    t17 = mul t15, t16
    t18 = cast t17 to f64
    t19 = array "\n"
    t20 = format "%s%f%s", t14, t18, t19
    call io.out(t20)
    free t20
    t21 = array ""
    t22 = load a
    t23 = load b
    t24 = div t22, t23
    t25 = cast t24 to f64
    t26 = array "\n"
    t27 = format "%s%f%s", t21, t25, t26
    call io.out(t27)
    free t27
    t28 = array ""
    t29 = load a
    t30 = load b
    t31 = gt t29, t30
    t32 = array "\n"
    t33 = format "%s%s%s", t28, t31, t32
    call io.out(t33)
    free t33
    t34 = array ""
    t35 = load a
    t36 = load b
    t37 = eq t35, t36
    t38 = array "\n"
    t39 = format "%s%s%s", t34, t37, t38
    call io.out(t39)
    free t39
    t40 = load a
    t41 = add t40, 1.5 f32
    a = t41
    t42 = array ""
    t43 = load a
    t44 = cast t43 to f64
    t45 = array "\n"
    t46 = format "%s%f%s", t42, t44, t45
    call io.out(t46)
    free t46
    t47 = load a
    t48 = mul t47, 2.0 f32
    a = t48
    t49 = array ""
    t50 = load a
    t51 = cast t50 to f64
    t52 = array "\n"
    t53 = format "%s%f%s", t49, t51, t52
    call io.out(t53)
    free t53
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 021 — literal: f64 declaration, arithmetic and compound assignment

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare d f64
    d = 3.141592653589793 f64
    declare e f64
    e = 2.0 f64
    t0 = array ""
    t1 = load d
    t2 = array " "
    t3 = load e
    t4 = array "\n"
    t5 = format "%s%f%s%f%s", t0, t1, t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array ""
    t7 = load d
    t8 = load e
    t9 = add t7, t8
    t10 = array " "
    t11 = load d
    t12 = load e
    t13 = sub t11, t12
    t14 = array " "
    t15 = load d
    t16 = load e
    t17 = mul t15, t16
    t18 = array " "
    t19 = load d
    t20 = load e
    t21 = div t19, t20
    t22 = array "\n"
    t23 = format "%s%f%s%f%s%f%s%f%s", t6, t9, t10, t13, t14, t17, t18, t21, t22
    call io.out(t23)
    free t23
    t24 = array ""
    t25 = load d
    t26 = load e
    t27 = gt t25, t26
    t28 = array " "
    t29 = load d
    t30 = load d
    t31 = eq t29, t30
    t32 = array " "
    t33 = load d
    t34 = load e
    t35 = nq t33, t34
    t36 = array "\n"
    t37 = format "%s%s%s%s%s%s%s", t24, t27, t28, t31, t32, t35, t36
    call io.out(t37)
    free t37
    declare c f64
    c = 10.0 f64
    t38 = load c
    t39 = add t38, 2.5 f64
    c = t39
    t40 = load c
    t41 = sub t40, 0.5 f64
    c = t41
    t42 = load c
    t43 = mul t42, 2.0 f64
    c = t43
    t44 = load c
    t45 = div t44, 4.0 f64
    c = t45
    t46 = array ""
    t47 = load c
    t48 = array "\n"
    t49 = format "%s%f%s", t46, t47, t48
    call io.out(t49)
    free t49
    declare z f64
    t50 = array ""
    t51 = load z
    t52 = array "\n"
    t53 = format "%s%f%s", t50, t51, t52
    call io.out(t53)
    free t53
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 022 — literal: a f32 literal takes the type of its target

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn half() f64:
    return 0.5 f64
end
fn scale(x f64) f64:
    t0 = load x
    t1 = mul t0, 2.0 f64
    return t1
end
fn main() i32:
    declare d f64
    d = 3.141592653589793 f64
    declare f f32
    f = 3.141592653589793 f32
    t0 = array ""
    t1 = load f
    t2 = cast t1 to f64
    t3 = load d
    t4 = eq t2, t3
    t5 = array "\n"
    t6 = format "%s%s%s", t0, t4, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = neg 2.5 f64
    t9 = call scale(t8)
    t10 = array " "
    t11 = add 1.0 f64, 0.5 f64
    t12 = call scale(t11)
    t13 = array "\n"
    t14 = format "%s%f%s%f%s", t7, t9, t10, t12, t13
    call io.out(t14)
    free t14
    t15 = array ""
    t16 = call half()
    t17 = array "\n"
    t18 = format "%s%f%s", t15, t16, t17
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 023 — literal: casts between f64, f32 and the integer types

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare d f64
    d = 3.75 f64
    declare f f32
    f = 1.5 f32
    t0 = array "d->f32 "
    t1 = load d
    t2 = cast t1 to f32
    t3 = cast t2 to f64
    t4 = array "  f->f64 "
    t5 = load f
    t6 = cast t5 to f64
    t7 = array "\n"
    t8 = format "%s%f%s%f%s", t0, t3, t4, t6, t7
    call io.out(t8)
    free t8
    t9 = array "d->i32 "
    t10 = load d
    t11 = cast t10 to i32
    t12 = array "  d->i64 "
    t13 = load d
    t14 = cast t13 to i64
    t15 = array "\n"
    t16 = format "%s%d%s%lld%s", t9, t11, t12, t14, t15
    call io.out(t16)
    free t16
    t17 = array "d->i16 "
    t18 = load d
    t19 = cast t18 to i16
    t20 = cast t19 to i32
    t21 = array "  d->char "
    t22 = load d
    t23 = cast t22 to i8
    t24 = cast t23 to i32
    t25 = array "\n"
    t26 = format "%s%d%s%c%s", t17, t20, t21, t24, t25
    call io.out(t26)
    free t26
    t27 = array "i32->d "
    t28 = cast 7 i32 to f64
    t29 = array "  bool->d "
    t30 = cast 1 u1 to f64
    t31 = array "\n"
    t32 = format "%s%f%s%f%s", t27, t28, t29, t30, t31
    call io.out(t32)
    free t32
    t33 = array "round trip "
    t34 = load d
    t35 = cast t34 to i32
    t36 = cast t35 to f64
    t37 = array "\n"
    t38 = format "%s%f%s", t33, t36, t37
    call io.out(t38)
    free t38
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 024 — literal: integer literals at the edge of each type's range

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare i64_max i64
    i64_max = 9223372036854775807 i64
    declare i64_min i64
    i64_min = -9223372036854775807 i64
    declare i32_max i32
    i32_max = 2147483647 i32
    declare i32_min i32
    i32_min = -2147483647 i32
    declare exact i64
    exact = 9007199254740993 i64
    t0 = array ""
    t1 = load i64_max
    t2 = array " "
    t3 = load i64_min
    t4 = array "\n"
    t5 = format "%s%lld%s%lld%s", t0, t1, t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array ""
    t7 = load i32_max
    t8 = array " "
    t9 = load i32_min
    t10 = array "\n"
    t11 = format "%s%d%s%d%s", t6, t7, t8, t9, t10
    call io.out(t11)
    free t11
    t12 = array ""
    t13 = load exact
    t14 = array "\n"
    t15 = format "%s%lld%s", t12, t13, t14
    call io.out(t15)
    free t15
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 025 — literal: a negative literal at the low edge still fits

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i8
    a = -128 i8
    declare b i16
    b = -32768 i16
    declare c u8
    c = 255 u8
    declare d u16
    d = 65535 u16
    t0 = array ""
    t1 = load a
    t2 = cast t1 to i32
    t3 = array " "
    t4 = load b
    t5 = cast t4 to i32
    t6 = array " "
    t7 = load c
    t8 = cast t7 to i32
    t9 = array " "
    t10 = load d
    t11 = cast t10 to i32
    t12 = array "\n"
    t13 = format "%s%d%s%d%s%u%s%u%s", t0, t2, t3, t5, t6, t8, t9, t11, t12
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 026 — operator: bitwise & | ^ << >>

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i32
    a = 12 i32
    declare b i32
    b = 10 i32
    t0 = array ""
    t1 = load a
    t2 = load b
    t3 = and t1, t2
    t4 = array "\n"
    t5 = format "%s%d%s", t0, t3, t4
    call io.out(t5)
    free t5
    t6 = array ""
    t7 = load a
    t8 = load b
    t9 = or t7, t8
    t10 = array "\n"
    t11 = format "%s%d%s", t6, t9, t10
    call io.out(t11)
    free t11
    t12 = array ""
    t13 = load a
    t14 = load b
    t15 = xor t13, t14
    t16 = array "\n"
    t17 = format "%s%d%s", t12, t15, t16
    call io.out(t17)
    free t17
    t18 = array ""
    t19 = load a
    t20 = shl t19, 2 i32
    t21 = array "\n"
    t22 = format "%s%d%s", t18, t20, t21
    call io.out(t22)
    free t22
    t23 = array ""
    t24 = load a
    t25 = shr t24, 1 i32
    t26 = array "\n"
    t27 = format "%s%d%s", t23, t25, t26
    call io.out(t27)
    free t27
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 027 — operator: unary not / minus / bitwise-not

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i32
    a = 5 i32
    declare t u1
    t = 1 u1
    t0 = array ""
    t1 = load a
    t2 = neg t1
    t3 = array "\n"
    t4 = format "%s%d%s", t0, t2, t3
    call io.out(t4)
    free t4
    t5 = array ""
    t6 = load t
    t7 = not t6
    t8 = array "\n"
    t9 = format "%s%s%s", t5, t7, t8
    call io.out(t9)
    free t9
    t10 = array ""
    t11 = load a
    t12 = not t11
    t13 = array "\n"
    t14 = format "%s%d%s", t10, t12, t13
    call io.out(t14)
    free t14
    t15 = array ""
    t16 = load a
    t17 = lt t16, 3 i32
    t18 = not t17
    t19 = array "\n"
    t20 = format "%s%s%s", t15, t18, t19
    call io.out(t20)
    free t20
    t21 = array ""
    t22 = load a
    t23 = neg t22
    t24 = add t23, 10 i32
    t25 = array "\n"
    t26 = format "%s%d%s", t21, t24, t25
    call io.out(t26)
    free t26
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 028 — operator: compound bitwise assignment

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i32
    a = 12 i32
    t0 = load a
    t1 = and t0, 10 i32
    a = t1
    declare b i32
    b = 12 i32
    t2 = load b
    t3 = or t2, 3 i32
    b = t3
    declare c i32
    c = 12 i32
    t4 = load c
    t5 = xor t4, 10 i32
    c = t5
    t6 = array "and "
    t7 = load a
    t8 = array "  or "
    t9 = load b
    t10 = array "  xor "
    t11 = load c
    t12 = array "\n"
    t13 = format "%s%d%s%d%s%d%s", t6, t7, t8, t9, t10, t11, t12
    call io.out(t13)
    free t13
    declare d i32
    d = 3 i32
    t14 = load d
    t15 = shl t14, 4 i32
    d = t15
    declare e i32
    e = 48 i32
    t16 = load e
    t17 = shr t16, 2 i32
    e = t17
    t18 = array "shl "
    t19 = load d
    t20 = array "  shr "
    t21 = load e
    t22 = array "\n"
    t23 = format "%s%d%s%d%s", t18, t19, t20, t21, t22
    call io.out(t23)
    free t23
    declare u u32
    t24 = cast 4000000000 i64 to u32
    u = t24
    t25 = load u
    t26 = shr t25, 1 u32
    u = t26
    t27 = array "unsigned shr "
    t28 = load u
    t29 = array "\n"
    t30 = format "%s%u%s", t27, t28, t29
    call io.out(t30)
    free t30
    declare s i32
    t31 = sub 0 i32, 16 i32
    s = t31
    t32 = load s
    t33 = shr t32, 2 i32
    s = t33
    t34 = array "signed shr "
    t35 = load s
    t36 = array "\n"
    t37 = format "%s%d%s", t34, t35, t36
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 029 — directive: a platform-gated top-level proto

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
proto getpid() i32
fn main() i32:
    t0 = array ""
    t1 = call getpid()
    t2 = gt t1, 0 i32
    t3 = array "\n"
    t4 = format "%s%s%s", t0, t2, t3
    call io.out(t4)
    free t4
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 030 — function: nested non-capturing helper function

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    t0 = call main.dbl(21 i32)
    return t0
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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
fn main.dbl(k i32) i32:
    t0 = load k
    t1 = load k
    t2 = add t0, t1
    return t2
end
```

## 031 — function: infinite recursion overflows the stack

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn recurse(n i32) i32:
    t0 = load n
    t1 = call recurse(t0)
    return t1
end
fn main() i32:
    t0 = call recurse(1 i32)
    return t0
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 032 — dungeon: floor04

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn clamp(val i32, lo i32, hi i32) i32:
    if:
        t0 = load val
        t1 = load lo
        t2 = lt t0, t1
    then t2:
        t3 = load lo
        return t3
    end
    if:
        t4 = load val
        t5 = load hi
        t6 = gt t4, t5
    then t6:
        t7 = load hi
        return t7
    end
    t8 = load val
    return t8
end
fn damage(atk i32, def i32) i32:
    t0 = load atk
    t1 = load def
    t2 = sub t0, t1
    t3 = call clamp(t2, 0 i32, 999 i32)
    return t3
end
fn is_dead(hp i32) u1:
    t0 = load hp
    t1 = le t0, 0 i32
    return t1
end
fn square(n i32) i32:
    t0 = load n
    t1 = load n
    t2 = mul t0, t1
    return t2
end
fn is_digit(c i8) u1:
    t0 = load c
    t1 = ge t0, 48 i8
    t2 = load c
    t3 = le t2, 57 i8
    t4 = and t1, t3
    return t4
end
fn main() i32:
    declare d i32
    t0 = call damage(25 i32, 8 i32)
    d = t0
    t1 = array "Orc takes "
    t2 = load d
    t3 = array " damage — dead: "
    t4 = load d
    t5 = sub t4, 60 i32
    t6 = call is_dead(t5)
    t7 = array "\n"
    t8 = format "%s%d%s%s%s", t1, t2, t3, t6, t7
    call io.out(t8)
    free t8
    t9 = array "4 squared: "
    t10 = call square(4 i32)
    t11 = array "\n"
    t12 = format "%s%d%s", t9, t10, t11
    call io.out(t12)
    free t12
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 033 — dungeon: floor09b

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare hp i32
    hp = 80 i32
    declare r &i32
    t0 = ref hp
    r = t0
    t1 = load r
    t1 = 100 i32
    t2 = array ""
    t3 = load hp
    t4 = array "\n"
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 034 — libft: isalnum

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn isalpha(c i8) u1:
    t0 = load c
    t1 = ge t0, 97 i8
    t2 = load c
    t3 = le t2, 122 i8
    t4 = and t1, t3
    return t4
end
fn isdigit(c i8) u1:
    t0 = load c
    t1 = ge t0, 49 i8
    t2 = load c
    t3 = le t2, 57 i8
    t4 = and t1, t3
    return t4
end
fn isalnum(c i8) u1:
    t0 = load c
    t1 = call isalpha(t0)
    t2 = load c
    t3 = call isdigit(t2)
    t4 = or t1, t3
    return t4
end
fn main() i32:
    if:
        t0 = call isalnum(49 i8)
    then t0:
        t1 = array "is alnum\n"
        call io.out(t1)
    else:
        t2 = array "is not alnum\n"
        call io.out(t2)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 035 — libft: isalpha

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn isalpha(c i8) u1:
    t0 = load c
    t1 = ge t0, 97 i8
    t2 = load c
    t3 = le t2, 122 i8
    t4 = and t1, t3
    return t4
end
fn main() i32:
    if:
        t0 = call isalpha(49 i8)
    then t0:
        t1 = array "is alpha\n"
        call io.out(t1)
    else:
        t2 = array "is not alpha\n"
        call io.out(t2)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 036 — libft: isdigit

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn isdigit(c i8) u1:
    t0 = load c
    t1 = ge t0, 49 i8
    t2 = load c
    t3 = le t2, 57 i8
    t4 = and t1, t3
    return t4
end
fn main() i32:
    if:
        t0 = call isdigit(49 i8)
    then t0:
        t1 = array "is alnum\n"
        call io.out(t1)
    else:
        t2 = array "is not alnum\n"
        call io.out(t2)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 037 — builtin: sizeof without parentheses

```ucg
```

## 038 — builtin: typeof without parentheses

```ucg
```

## 039 — literal: a return that does not match the function's type

```ucg
```

## 040 — operator: bitwise operator on f32 operands is rejected

```ucg
```

## 041 — joined strings: three pieces, one of them a space

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare a i32
    a = 12 i32
    declare text String
    t0 = array "hello world"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    text = t2
    t3 = array ""
    t4 = ref text
    t5 = call operator$(t4)
    t6 = array " "
    t7 = load a
    t8 = array "\n"
    t9 = format "%s%s%s%d%s", t3, t5, t6, t7, t8
    call io.out(t9)
    free t9
    t10 = ref text
    t11 = cast t10 to &Array<char>
    call operator.clean(t11)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 042 — literal: an integer literal too wide for i32 keeps its width

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn twice(n i64) i64:
    t0 = load n
    t1 = mul t0, 2 i64
    return t1
end
fn main() i32:
    declare with_target i64
    with_target = 9000000000 i64
    t0 = array ""
    t1 = load with_target
    t2 = array "\n"
    t3 = format "%s%lld%s", t0, t1, t2
    call io.out(t3)
    free t3
    t4 = array ""
    t5 = array "\n"
    t6 = format "%s%lld%s", t4, 9000000000 i64, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = add 9000000000 i64, 1 i64
    t9 = array "\n"
    t10 = format "%s%lld%s", t7, t8, t9
    call io.out(t10)
    free t10
    t11 = array ""
    t12 = add 1 i64, 9000000000 i64
    t13 = array "\n"
    t14 = format "%s%lld%s", t11, t12, t13
    call io.out(t14)
    free t14
    t15 = array ""
    t16 = call twice(9000000000 i64)
    t17 = array "\n"
    t18 = format "%s%lld%s", t15, t16, t17
    call io.out(t18)
    free t18
    t19 = array ""
    t20 = array " "
    t21 = array "\n"
    t22 = format "%s%d%s%d%s", t19, 42 i32, t20, 2147483647 i32, t21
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 043 — builtin: sizeof folds to a constant

```ucg
struct String(data i8[], size i32, room i32)
struct Pad(flag i8, count i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare x i32
    declare s i8[]
    declare p Pad
    t0 = sizeof i32
    t1 = sizeof i8[]
    t2 = add t0, t1
    t3 = sizeof Pad
    t4 = add t2, t3
    t5 = cast t4 to i32
    return t5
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 044 — literal: f32 and f64 math, casts and printf

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn half() f32:
    return 0.5 f32
end
fn main() i32:
    declare a f32
    a = 3.0 f32
    declare b f32
    b = 2.0 f32
    t0 = array "%f %f %f %f\n"
    t1 = load a
    t2 = load b
    t3 = add t1, t2
    t4 = cast t3 to f64
    t5 = load a
    t6 = load b
    t7 = sub t5, t6
    t8 = cast t7 to f64
    t9 = load a
    t10 = load b
    t11 = mul t9, t10
    t12 = cast t11 to f64
    t13 = load a
    t14 = load b
    t15 = div t13, t14
    t16 = cast t15 to f64
    t17 = call printf(t0, t4, t8, t12, t16)
    t18 = load a
    t19 = add t18, 1.5 f32
    a = t19
    declare c f64
    c = 4.5 f64
    t20 = load c
    t21 = mul t20, 2.0 f64
    c = t21
    t22 = array "%f %f %f\n"
    t23 = load a
    t24 = cast t23 to f64
    t25 = load c
    t26 = load c
    t27 = neg t26
    t28 = call printf(t22, t24, t25, t27)
    declare d f64
    d = 3.75 f64
    t29 = array "%f %d %f %f\n"
    t30 = load d
    t31 = load d
    t32 = cast t31 to i32
    t33 = cast 7 i32 to f64
    t34 = cast 1 u1 to f64
    t35 = call printf(t29, t30, t32, t33, t34)
    if:
        t36 = load a
        t37 = load b
        t38 = gt t36, t37
        t39 = call half()
        t40 = eq t39, 0.5 f32
        t41 = and t38, t40
    then t41:
        return 7 i32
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

## 045 — builtin: default argument promotion in a user variadic call

```ucg
struct String(data i8[], size i32, room i32)
struct Array<char>(data i8[], size i32, room i32)
proto printf(fmt i8[], ...) i32
proto dprintf(fd i32, fmt i8[], ...) i32
proto malloc(size u64) i8[]
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto strlen(s i8[]) u64
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn String.reserve(self &String, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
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
        t5 = ref t4
        call String.pop(t5)
    end
    return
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
fn main() i32:
    declare f f32
    f = 3.5 f32
    declare c i8
    c = 65 i8
    declare s i16
    t0 = cast 7 i32 to i16
    s = t0
    declare b u1
    b = 1 u1
    declare l i64
    t1 = cast 123456789 i32 to i64
    l = t1
    declare i i32
    i = 42 i32
    t2 = array "%.2f %c %d %d %d\n"
    t3 = load f
    t4 = cast t3 to f64
    t5 = load c
    t6 = cast t5 to i32
    t7 = load s
    t8 = cast t7 to i32
    t9 = load b
    t10 = cast t9 to i32
    t11 = load i
    t12 = call printf(t2, t4, t6, t8, t10, t11)
    t13 = array "%ld\n"
    t14 = load l
    t15 = call printf(t13, t14)
    t16 = array "%.2f %c %d\n"
    t17 = cast 90 i8 to i32
    t18 = call printf(t16, 2.5 f64, t17, 9 i32)
    t19 = array "%.2f %d\n"
    t20 = load f
    t21 = load f
    t22 = add t20, t21
    t23 = cast t22 to f64
    t24 = load i
    t25 = add t24, 1 i32
    t26 = call printf(t19, t23, t25)
    t27 = array "%d %d\n"
    t28 = lt 1 i32, 2 i32
    t29 = cast t28 to i32
    t30 = eq 3 i32, 4 i32
    t31 = cast t30 to i32
    t32 = call printf(t27, t29, t31)
    t33 = array "none\n"
    t34 = call printf(t33)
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
        declare more i32
        t7 = load self
        t8 = attr t7, 2 i32
        t9 = load t8
        t10 = mul t9, 2 i32
        more = t10
        if:
            t11 = load more
            t12 = eq t11, 0 i32
        then t12:
            more = 2 i32
        end
        t13 = load self
        t14 = ref t13
        t15 = load more
        call Array<char>.reserve(t14, t15)
    end
    t16 = load self
    t17 = attr t16, 0 i32
    t18 = load t17
    t19 = load self
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = access t18, t21
    t23 = load value
    t22 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    return
end
fn Array<char>.reserve(self &Array<char>, room i32) void:
    if:
        t0 = load room
        t1 = load self
        t2 = attr t1, 2 i32
        t3 = load t2
        t4 = le t0, t3
    then t4:
        return
    end
    declare grown i8[]
    t5 = load room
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
    t37 = load room
    t36 = t37
    return
end
fn Array<char>.pop(self &Array<char>) void:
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
        t5 = ref t4
        call Array<char>.pop(t5)
    end
    return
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

