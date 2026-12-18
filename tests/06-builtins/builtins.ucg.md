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
    declare n i32
    n = 42 i32
    declare c i8
    c = 122 i8
    declare s i8[]
    t2 = array "hi"
    s = t2
    declare flag u1
    t3 = load n
    t4 = gt t3, 1 i32
    flag = t4
    t5 = array ""
    t6 = load n
    t7 = array " "
    t8 = load c
    t9 = cast t8 to i32
    t10 = array " "
    t11 = load s
    t12 = array " "
    t13 = load flag
    t14 = array "\n"
    t15 = format "%s%d%s%d%s%s%s%s%s", t5, t6, t7, t9, t10, t11, t12, t13, t14
    call io.out(t15)
    free t15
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

## 004 — builtin: output with literals and escapes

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
    declare n i32
    n = 3 i32
    t2 = array "n="
    t3 = load n
    t4 = array "\ttab\n"
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array "no newline"
    call io.out(t6)
    t7 = array "\n"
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

## 005 — output: basic output: strings, ints, floats, bools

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
    t2 = array "=== Aldric enters the dungeon ===\n"
    call io.out(t2)
    t3 = array "Floor: "
    t4 = array "\n"
    t5 = format "%s%d%s", t3, 1 i32, t4
    call io.out(t5)
    free t5
    t6 = array "Alive: "
    t7 = array "\n"
    t8 = format "%s%s%s", t6, 1 u1, t7
    call io.out(t8)
    free t8
    t9 = array "Speed: "
    t10 = array "\n"
    t11 = format "%s%f%s", t9, 1.5 f64, t10
    call io.out(t11)
    free t11
    t12 = array "Ready to fight!\n"
    call io.out(t12)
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

## 006 — output: output with expressions: arithmetic inline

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
    t2 = array "Damage dealt: "
    t3 = sub 25 i32, 8 i32
    t4 = array "\n"
    t5 = format "%s%d%s", t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array "XP gained:    "
    t7 = mul 3 i32, 50 i32
    t8 = array "\n"
    t9 = format "%s%d%s", t6, t7, t8
    call io.out(t9)
    free t9
    t10 = array "Gold split:   "
    t11 = div 120 i32, 4 i32
    t12 = array "\n"
    t13 = format "%s%d%s", t10, t11, t12
    call io.out(t13)
    free t13
    t14 = array "Bonus:        "
    t15 = mul 3 i32, 10 i32
    t16 = add 7 i32, t15
    t17 = array "\n"
    t18 = format "%s%d%s", t14, t16, t17
    call io.out(t18)
    free t18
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

## 007 — output: output all supported types in one block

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
    declare name i8[]
    t2 = array "Aldric"
    name = t2
    declare hp i32
    hp = 100 i32
    declare grade i8
    grade = 83 i8
    declare alive u1
    alive = 1 u1
    declare speed f32
    speed = 1.75 f32
    t3 = array "Name:  "
    t4 = load name
    t5 = array "\n"
    t6 = format "%s%s%s", t3, t4, t5
    call io.out(t6)
    free t6
    t7 = array "HP:    "
    t8 = load hp
    t9 = array "\n"
    t10 = format "%s%d%s", t7, t8, t9
    call io.out(t10)
    free t10
    t11 = array "Grade: "
    t12 = load grade
    t13 = cast t12 to i32
    t14 = array "\n"
    t15 = format "%s%c%s", t11, t13, t14
    call io.out(t15)
    free t15
    t16 = array "Alive: "
    t17 = load alive
    t18 = array "\n"
    t19 = format "%s%s%s", t16, t17, t18
    call io.out(t19)
    free t19
    t20 = array "Speed: "
    t21 = load speed
    t22 = cast t21 to f64
    t23 = array "\n"
    t24 = format "%s%f%s", t20, t22, t23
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

## 008 — output: output() auto-formats each argument by its type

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
    declare name i8[]
    t2 = array "ura"
    name = t2
    declare n i32
    n = 42 i32
    declare ok u1
    ok = 1 u1
    t3 = array "hello "
    t4 = load name
    t5 = array " "
    t6 = load n
    t7 = array " "
    t8 = load ok
    t9 = array "\n"
    t10 = format "%s%s%s%d%s%s%s", t3, t4, t5, t6, t7, t8, t9
    call io.out(t10)
    free t10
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

## 009 — builtin: typeof on a value, a string and a struct

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct User(count i32)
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
    x = 1 i32
    declare s i8[]
    t2 = array "abc"
    s = t2
    declare u User
    t3 = array ""
    t4 = array "i32"
    t5 = array " "
    t6 = array "i8[]"
    t7 = array " "
    t8 = array "User"
    t9 = array "\n"
    t10 = format "%s%s%s%s%s%s%s", t3, t4, t5, t6, t7, t8, t9
    call io.out(t10)
    free t10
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

## 010 — builtin: typeof on a ref and on a type name

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct User(count i32)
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
    declare u User
    declare p &User
    t2 = ref u
    p = t2
    t3 = array ""
    t4 = array "&User"
    t5 = array " "
    t6 = array "i32"
    t7 = array "\n"
    t8 = format "%s%s%s%s%s", t3, t4, t5, t6, t7
    call io.out(t8)
    free t8
    t9 = ref os.argv
    call operator.clean(t9)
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

## 011 — builtin: typeof / sizeof on scalars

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
    declare f f32
    f = 1.5 f32
    t2 = array "typeof x = "
    t3 = array "i32"
    t4 = array ", sizeof x = "
    t5 = sizeof i32
    t6 = array "\n"
    t7 = format "%s%s%s%llu%s", t2, t3, t4, t5, t6
    call io.out(t7)
    free t7
    t8 = array "typeof f = "
    t9 = array "f32"
    t10 = array ", sizeof f = "
    t11 = sizeof f32
    t12 = array "\n"
    t13 = format "%s%s%s%llu%s", t8, t9, t10, t11, t12
    call io.out(t13)
    free t13
    t14 = array "sizeof i64 = "
    t15 = sizeof i64
    t16 = array "\n"
    t17 = format "%s%llu%s", t14, t15, t16
    call io.out(t17)
    free t17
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

## 012 — builtin: typeof / sizeof on an array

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
    declare a i32[]
    t2 = array [1 i32, 2 i32, 3 i32]
    a = t2
    t3 = array "typeof a = "
    t4 = array "i32[]"
    t5 = array ", sizeof a = "
    t6 = sizeof i32[]
    t7 = array "\n"
    t8 = format "%s%s%s%llu%s", t3, t4, t5, t6, t7
    call io.out(t8)
    free t8
    t9 = ref os.argv
    call operator.clean(t9)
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

## 013 — builtin: sizeof of every scalar type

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
    t3 = sizeof i8
    t4 = array " "
    t5 = sizeof i16
    t6 = array " "
    t7 = sizeof i32
    t8 = array " "
    t9 = sizeof i64
    t10 = array "\n"
    t11 = format "%s%llu%s%llu%s%llu%s%llu%s", t2, t3, t4, t5, t6, t7, t8, t9, t10
    call io.out(t11)
    free t11
    t12 = array ""
    t13 = sizeof u8
    t14 = array " "
    t15 = sizeof u32
    t16 = array " "
    t17 = sizeof f32
    t18 = array " "
    t19 = sizeof f64
    t20 = array "\n"
    t21 = format "%s%llu%s%llu%s%llu%s%llu%s", t12, t13, t14, t15, t16, t17, t18, t19, t20
    call io.out(t21)
    free t21
    t22 = array ""
    t23 = sizeof u1
    t24 = array " "
    t25 = sizeof i8
    t26 = array "\n"
    t27 = format "%s%llu%s%llu%s", t22, t23, t24, t25, t26
    call io.out(t27)
    free t27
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

## 014 — builtin: sizeof of a struct honours ABI padding

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i64)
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
    t2 = array ""
    t3 = sizeof Point
    t4 = array "\n"
    t5 = format "%s%llu%s", t2, t3, t4
    call io.out(t5)
    free t5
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

## 015 — builtin: typeof of a struct gives its name

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Point(x i32, y i64)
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
    t2 = array ""
    t3 = array "Point"
    t4 = array "\n"
    t5 = format "%s%s%s", t2, t3, t4
    call io.out(t5)
    free t5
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

## 016 — cast: as casting + i64 / i16 via explicit cast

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
    declare a i32
    a = 300 i32
    declare big i64
    t2 = load a
    t3 = cast t2 to i64
    big = t3
    declare small i16
    t4 = load a
    t5 = cast t4 to i16
    small = t5
    declare c i32
    t6 = load big
    t7 = cast t6 to i32
    c = t7
    t8 = array ""
    t9 = load big
    t10 = array "\n"
    t11 = format "%s%lld%s", t8, t9, t10
    call io.out(t11)
    free t11
    t12 = array ""
    t13 = load small
    t14 = cast t13 to i32
    t15 = array "\n"
    t16 = format "%s%d%s", t12, t14, t15
    call io.out(t16)
    free t16
    t17 = array ""
    t18 = load c
    t19 = array "\n"
    t20 = format "%s%d%s", t17, t18, t19
    call io.out(t20)
    free t20
    t21 = array ""
    t22 = cast 5 i32 to i64
    t23 = array "\n"
    t24 = format "%s%lld%s", t21, t22, t23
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

## 017 — cast: as converts between f32 and the integer types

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
    declare i i32
    i = 300 i32
    declare f f32
    t2 = load i
    t3 = cast t2 to f32
    f = t3
    t4 = array "i32->f32 "
    t5 = load f
    t6 = cast t5 to f64
    t7 = array "\n"
    t8 = format "%s%f%s", t4, t6, t7
    call io.out(t8)
    free t8
    t9 = array "f32->i32 "
    t10 = cast 2.9 f64 to i32
    t11 = array " "
    t12 = sub 0.0 f64, 2.9 f64
    t13 = cast t12 to i32
    t14 = array "\n"
    t15 = format "%s%d%s%d%s", t9, t10, t11, t13, t14
    call io.out(t15)
    free t15
    declare l i64
    t16 = cast 7 i32 to i64
    l = t16
    t17 = array "i64->f32 "
    t18 = load l
    t19 = cast t18 to f32
    t20 = cast t19 to f64
    t21 = array "\n"
    t22 = format "%s%f%s", t17, t20, t21
    call io.out(t22)
    free t22
    declare s i16
    t23 = cast 5 i32 to i16
    s = t23
    t24 = array "i16->f32 "
    t25 = load s
    t26 = cast t25 to f32
    t27 = cast t26 to f64
    t28 = array "\n"
    t29 = format "%s%f%s", t24, t27, t28
    call io.out(t29)
    free t29
    declare c i8
    c = 65 i8
    t30 = array "char->f32 "
    t31 = load c
    t32 = cast t31 to f32
    t33 = cast t32 to f64
    t34 = array " char->i32 "
    t35 = load c
    t36 = cast t35 to i32
    t37 = array "\n"
    t38 = format "%s%f%s%d%s", t30, t33, t34, t36, t37
    call io.out(t38)
    free t38
    declare b u1
    b = 1 u1
    t39 = array "bool->f32 "
    t40 = load b
    t41 = cast t40 to f32
    t42 = cast t41 to f64
    t43 = array " bool->i32 "
    t44 = load b
    t45 = cast t44 to i32
    t46 = array "\n"
    t47 = format "%s%f%s%d%s", t39, t42, t43, t45, t46
    call io.out(t47)
    free t47
    t48 = array "f32->i64 "
    t49 = cast 9.75 f64 to i64
    t50 = array "\n"
    t51 = format "%s%lld%s", t48, t49, t50
    call io.out(t51)
    free t51
    t52 = array "round trip "
    t53 = cast 4.9 f64 to i32
    t54 = cast t53 to f32
    t55 = cast t54 to f64
    t56 = array "\n"
    t57 = format "%s%f%s", t52, t55, t56
    call io.out(t57)
    free t57
    t58 = ref os.argv
    call operator.clean(t58)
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

## 018 — cast: char arithmetic and an expression cast back to char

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
    declare grade i8
    grade = 65 i8
    declare code i32
    t2 = load grade
    t3 = cast t2 to i32
    code = t3
    declare back i8
    t4 = load code
    t5 = add t4, 1 i32
    t6 = cast t5 to i8
    back = t6
    t7 = array ""
    t8 = load grade
    t9 = cast t8 to i32
    t10 = array " "
    t11 = load code
    t12 = array " "
    t13 = load back
    t14 = cast t13 to i32
    t15 = array "\n"
    t16 = format "%s%c%s%d%s%c%s", t7, t9, t10, t11, t12, t14, t15
    call io.out(t16)
    free t16
    declare diff i32
    t17 = cast 100 i8 to i32
    t18 = cast 97 i8 to i32
    t19 = sub t17, t18
    diff = t19
    t20 = array "'d' - 'a' = "
    t21 = load diff
    t22 = array "\n"
    t23 = format "%s%d%s", t20, t21, t22
    call io.out(t23)
    free t23
    declare roll i32
    roll = 7 i32
    declare names i8[][]
    t24 = array "orc"
    t25 = array "spider"
    t26 = array "dragon"
    t27 = array [t24, t25, t26]
    names = t27
    t28 = array ""
    t29 = load names
    t30 = load roll
    t31 = mod t30, 3 i32
    t32 = access t29, t31
    t33 = load t32
    t34 = array "\n"
    t35 = format "%s%s%s", t28, t33, t34
    call io.out(t35)
    free t35
    t36 = ref os.argv
    call operator.clean(t36)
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

## 019 — literal: f32 literals: declare, print, zero-init, in a function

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
fn half() f32:
    return 0.5 f32
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare x f32
    x = 3.14 f32
    t2 = array ""
    t3 = load x
    t4 = cast t3 to f64
    t5 = array "\n"
    t6 = format "%s%f%s", t2, t4, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = array "\n"
    t9 = format "%s%f%s", t7, 2.71 f64, t8
    call io.out(t9)
    free t9
    t10 = array ""
    t11 = call half()
    t12 = cast t11 to f64
    t13 = array "\n"
    t14 = format "%s%f%s", t10, t12, t13
    call io.out(t14)
    free t14
    declare y f32
    t15 = array ""
    t16 = load y
    t17 = cast t16 to f64
    t18 = array "\n"
    t19 = format "%s%f%s", t15, t17, t18
    call io.out(t19)
    free t19
    t20 = ref os.argv
    call operator.clean(t20)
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

## 020 — literal: f32 arithmetic + comparison, compound assignment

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
    declare a f32
    a = 3.0 f32
    declare b f32
    b = 2.0 f32
    t2 = array ""
    t3 = load a
    t4 = load b
    t5 = add t3, t4
    t6 = cast t5 to f64
    t7 = array "\n"
    t8 = format "%s%f%s", t2, t6, t7
    call io.out(t8)
    free t8
    t9 = array ""
    t10 = load a
    t11 = load b
    t12 = sub t10, t11
    t13 = cast t12 to f64
    t14 = array "\n"
    t15 = format "%s%f%s", t9, t13, t14
    call io.out(t15)
    free t15
    t16 = array ""
    t17 = load a
    t18 = load b
    t19 = mul t17, t18
    t20 = cast t19 to f64
    t21 = array "\n"
    t22 = format "%s%f%s", t16, t20, t21
    call io.out(t22)
    free t22
    t23 = array ""
    t24 = load a
    t25 = load b
    t26 = div t24, t25
    t27 = cast t26 to f64
    t28 = array "\n"
    t29 = format "%s%f%s", t23, t27, t28
    call io.out(t29)
    free t29
    t30 = array ""
    t31 = load a
    t32 = load b
    t33 = gt t31, t32
    t34 = array "\n"
    t35 = format "%s%s%s", t30, t33, t34
    call io.out(t35)
    free t35
    t36 = array ""
    t37 = load a
    t38 = load b
    t39 = eq t37, t38
    t40 = array "\n"
    t41 = format "%s%s%s", t36, t39, t40
    call io.out(t41)
    free t41
    t42 = load a
    t43 = add t42, 1.5 f32
    a = t43
    t44 = array ""
    t45 = load a
    t46 = cast t45 to f64
    t47 = array "\n"
    t48 = format "%s%f%s", t44, t46, t47
    call io.out(t48)
    free t48
    t49 = load a
    t50 = mul t49, 2.0 f32
    a = t50
    t51 = array ""
    t52 = load a
    t53 = cast t52 to f64
    t54 = array "\n"
    t55 = format "%s%f%s", t51, t53, t54
    call io.out(t55)
    free t55
    t56 = ref os.argv
    call operator.clean(t56)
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

## 021 — literal: f64 declaration, arithmetic and compound assignment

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
    declare d f64
    d = 3.141592653589793 f64
    declare e f64
    e = 2.0 f64
    t2 = array ""
    t3 = load d
    t4 = array " "
    t5 = load e
    t6 = array "\n"
    t7 = format "%s%f%s%f%s", t2, t3, t4, t5, t6
    call io.out(t7)
    free t7
    t8 = array ""
    t9 = load d
    t10 = load e
    t11 = add t9, t10
    t12 = array " "
    t13 = load d
    t14 = load e
    t15 = sub t13, t14
    t16 = array " "
    t17 = load d
    t18 = load e
    t19 = mul t17, t18
    t20 = array " "
    t21 = load d
    t22 = load e
    t23 = div t21, t22
    t24 = array "\n"
    t25 = format "%s%f%s%f%s%f%s%f%s", t8, t11, t12, t15, t16, t19, t20, t23, t24
    call io.out(t25)
    free t25
    t26 = array ""
    t27 = load d
    t28 = load e
    t29 = gt t27, t28
    t30 = array " "
    t31 = load d
    t32 = load d
    t33 = eq t31, t32
    t34 = array " "
    t35 = load d
    t36 = load e
    t37 = nq t35, t36
    t38 = array "\n"
    t39 = format "%s%s%s%s%s%s%s", t26, t29, t30, t33, t34, t37, t38
    call io.out(t39)
    free t39
    declare c f64
    c = 10.0 f64
    t40 = load c
    t41 = add t40, 2.5 f64
    c = t41
    t42 = load c
    t43 = sub t42, 0.5 f64
    c = t43
    t44 = load c
    t45 = mul t44, 2.0 f64
    c = t45
    t46 = load c
    t47 = div t46, 4.0 f64
    c = t47
    t48 = array ""
    t49 = load c
    t50 = array "\n"
    t51 = format "%s%f%s", t48, t49, t50
    call io.out(t51)
    free t51
    declare z f64
    t52 = array ""
    t53 = load z
    t54 = array "\n"
    t55 = format "%s%f%s", t52, t53, t54
    call io.out(t55)
    free t55
    t56 = ref os.argv
    call operator.clean(t56)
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

## 022 — literal: a f32 literal takes the type of its target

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
fn half() f64:
    return 0.5 f64
end
fn scale(x f64) f64:
    t0 = load x
    t1 = mul t0, 2.0 f64
    return t1
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare d f64
    d = 3.141592653589793 f64
    declare f f32
    f = 3.141592653589793 f32
    t2 = array ""
    t3 = load f
    t4 = cast t3 to f64
    t5 = load d
    t6 = eq t4, t5
    t7 = array "\n"
    t8 = format "%s%s%s", t2, t6, t7
    call io.out(t8)
    free t8
    t9 = array ""
    t10 = neg 2.5 f64
    t11 = call scale(t10)
    t12 = array " "
    t13 = add 1.0 f64, 0.5 f64
    t14 = call scale(t13)
    t15 = array "\n"
    t16 = format "%s%f%s%f%s", t9, t11, t12, t14, t15
    call io.out(t16)
    free t16
    t17 = array ""
    t18 = call half()
    t19 = array "\n"
    t20 = format "%s%f%s", t17, t18, t19
    call io.out(t20)
    free t20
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

## 023 — literal: casts between f64, f32 and the integer types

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
    declare d f64
    d = 3.75 f64
    declare f f32
    f = 1.5 f32
    t2 = array "d->f32 "
    t3 = load d
    t4 = cast t3 to f32
    t5 = cast t4 to f64
    t6 = array "  f->f64 "
    t7 = load f
    t8 = cast t7 to f64
    t9 = array "\n"
    t10 = format "%s%f%s%f%s", t2, t5, t6, t8, t9
    call io.out(t10)
    free t10
    t11 = array "d->i32 "
    t12 = load d
    t13 = cast t12 to i32
    t14 = array "  d->i64 "
    t15 = load d
    t16 = cast t15 to i64
    t17 = array "\n"
    t18 = format "%s%d%s%lld%s", t11, t13, t14, t16, t17
    call io.out(t18)
    free t18
    t19 = array "d->i16 "
    t20 = load d
    t21 = cast t20 to i16
    t22 = cast t21 to i32
    t23 = array "  d->char "
    t24 = load d
    t25 = cast t24 to i8
    t26 = cast t25 to i32
    t27 = array "\n"
    t28 = format "%s%d%s%c%s", t19, t22, t23, t26, t27
    call io.out(t28)
    free t28
    t29 = array "i32->d "
    t30 = cast 7 i32 to f64
    t31 = array "  bool->d "
    t32 = cast 1 u1 to f64
    t33 = array "\n"
    t34 = format "%s%f%s%f%s", t29, t30, t31, t32, t33
    call io.out(t34)
    free t34
    t35 = array "round trip "
    t36 = load d
    t37 = cast t36 to i32
    t38 = cast t37 to f64
    t39 = array "\n"
    t40 = format "%s%f%s", t35, t38, t39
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

## 024 — literal: integer literals at the edge of each type's range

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
    t2 = array ""
    t3 = load i64_max
    t4 = array " "
    t5 = load i64_min
    t6 = array "\n"
    t7 = format "%s%lld%s%lld%s", t2, t3, t4, t5, t6
    call io.out(t7)
    free t7
    t8 = array ""
    t9 = load i32_max
    t10 = array " "
    t11 = load i32_min
    t12 = array "\n"
    t13 = format "%s%d%s%d%s", t8, t9, t10, t11, t12
    call io.out(t13)
    free t13
    t14 = array ""
    t15 = load exact
    t16 = array "\n"
    t17 = format "%s%lld%s", t14, t15, t16
    call io.out(t17)
    free t17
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

## 025 — literal: a negative literal at the low edge still fits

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
    declare a i8
    a = -128 i8
    declare b i16
    b = -32768 i16
    declare c u8
    c = 255 u8
    declare d u16
    d = 65535 u16
    t2 = array ""
    t3 = load a
    t4 = cast t3 to i32
    t5 = array " "
    t6 = load b
    t7 = cast t6 to i32
    t8 = array " "
    t9 = load c
    t10 = cast t9 to i32
    t11 = array " "
    t12 = load d
    t13 = cast t12 to i32
    t14 = array "\n"
    t15 = format "%s%d%s%d%s%u%s%u%s", t2, t4, t5, t7, t8, t10, t11, t13, t14
    call io.out(t15)
    free t15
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

## 026 — operator: bitwise & | ^ << >>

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
    declare a i32
    a = 12 i32
    declare b i32
    b = 10 i32
    t2 = array ""
    t3 = load a
    t4 = load b
    t5 = and t3, t4
    t6 = array "\n"
    t7 = format "%s%d%s", t2, t5, t6
    call io.out(t7)
    free t7
    t8 = array ""
    t9 = load a
    t10 = load b
    t11 = or t9, t10
    t12 = array "\n"
    t13 = format "%s%d%s", t8, t11, t12
    call io.out(t13)
    free t13
    t14 = array ""
    t15 = load a
    t16 = load b
    t17 = xor t15, t16
    t18 = array "\n"
    t19 = format "%s%d%s", t14, t17, t18
    call io.out(t19)
    free t19
    t20 = array ""
    t21 = load a
    t22 = shl t21, 2 i32
    t23 = array "\n"
    t24 = format "%s%d%s", t20, t22, t23
    call io.out(t24)
    free t24
    t25 = array ""
    t26 = load a
    t27 = shr t26, 1 i32
    t28 = array "\n"
    t29 = format "%s%d%s", t25, t27, t28
    call io.out(t29)
    free t29
    t30 = ref os.argv
    call operator.clean(t30)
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

## 027 — operator: unary not / minus / bitwise-not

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
    declare a i32
    a = 5 i32
    declare t u1
    t = 1 u1
    t2 = array ""
    t3 = load a
    t4 = neg t3
    t5 = array "\n"
    t6 = format "%s%d%s", t2, t4, t5
    call io.out(t6)
    free t6
    t7 = array ""
    t8 = load t
    t9 = not t8
    t10 = array "\n"
    t11 = format "%s%s%s", t7, t9, t10
    call io.out(t11)
    free t11
    t12 = array ""
    t13 = load a
    t14 = not t13
    t15 = array "\n"
    t16 = format "%s%d%s", t12, t14, t15
    call io.out(t16)
    free t16
    t17 = array ""
    t18 = load a
    t19 = lt t18, 3 i32
    t20 = not t19
    t21 = array "\n"
    t22 = format "%s%s%s", t17, t20, t21
    call io.out(t22)
    free t22
    t23 = array ""
    t24 = load a
    t25 = neg t24
    t26 = add t25, 10 i32
    t27 = array "\n"
    t28 = format "%s%d%s", t23, t26, t27
    call io.out(t28)
    free t28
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

## 028 — operator: compound bitwise assignment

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
    declare a i32
    a = 12 i32
    t2 = load a
    t3 = and t2, 10 i32
    a = t3
    declare b i32
    b = 12 i32
    t4 = load b
    t5 = or t4, 3 i32
    b = t5
    declare c i32
    c = 12 i32
    t6 = load c
    t7 = xor t6, 10 i32
    c = t7
    t8 = array "and "
    t9 = load a
    t10 = array "  or "
    t11 = load b
    t12 = array "  xor "
    t13 = load c
    t14 = array "\n"
    t15 = format "%s%d%s%d%s%d%s", t8, t9, t10, t11, t12, t13, t14
    call io.out(t15)
    free t15
    declare d i32
    d = 3 i32
    t16 = load d
    t17 = shl t16, 4 i32
    d = t17
    declare e i32
    e = 48 i32
    t18 = load e
    t19 = shr t18, 2 i32
    e = t19
    t20 = array "shl "
    t21 = load d
    t22 = array "  shr "
    t23 = load e
    t24 = array "\n"
    t25 = format "%s%d%s%d%s", t20, t21, t22, t23, t24
    call io.out(t25)
    free t25
    declare u u32
    t26 = cast 4000000000 i64 to u32
    u = t26
    t27 = load u
    t28 = shr t27, 1 u32
    u = t28
    t29 = array "unsigned shr "
    t30 = load u
    t31 = array "\n"
    t32 = format "%s%u%s", t29, t30, t31
    call io.out(t32)
    free t32
    declare s i32
    t33 = sub 0 i32, 16 i32
    s = t33
    t34 = load s
    t35 = shr t34, 2 i32
    s = t35
    t36 = array "signed shr "
    t37 = load s
    t38 = array "\n"
    t39 = format "%s%d%s", t36, t37, t38
    call io.out(t39)
    free t39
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

## 029 — directive: a platform-gated top-level proto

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
proto getpid() i32
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = array ""
    t3 = call getpid()
    t4 = gt t3, 0 i32
    t5 = array "\n"
    t6 = format "%s%s%s", t2, t4, t5
    call io.out(t6)
    free t6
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

## 030 — function: nested non-capturing helper function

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
    t2 = call main.dbl(21 i32)
    t3 = ref os.argv
    call operator.clean(t3)
    return t2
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
fn main.dbl(k i32) i32:
    t0 = load k
    t1 = load k
    t2 = add t0, t1
    return t2
end
```

## 031 — function: infinite recursion overflows the stack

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
fn recurse(n i32) i32:
    t0 = load n
    t1 = call recurse(t0)
    return t1
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    t2 = call recurse(1 i32)
    t3 = ref os.argv
    call operator.clean(t3)
    return t2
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

## 032 — dungeon: floor04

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
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare d i32
    t2 = call damage(25 i32, 8 i32)
    d = t2
    t3 = array "Orc takes "
    t4 = load d
    t5 = array " damage — dead: "
    t6 = load d
    t7 = sub t6, 60 i32
    t8 = call is_dead(t7)
    t9 = array "\n"
    t10 = format "%s%d%s%s%s", t3, t4, t5, t8, t9
    call io.out(t10)
    free t10
    t11 = array "4 squared: "
    t12 = call square(4 i32)
    t13 = array "\n"
    t14 = format "%s%d%s", t11, t12, t13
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

## 033 — dungeon: floor09b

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
    declare hp i32
    hp = 80 i32
    declare r &i32
    t2 = ref hp
    r = t2
    t3 = load r
    t3 = 100 i32
    t4 = array ""
    t5 = load hp
    t6 = array "\n"
    t7 = format "%s%d%s", t4, t5, t6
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

## 034 — libft: isalnum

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
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    if:
        t2 = call isalnum(49 i8)
    then t2:
        t3 = array "is alnum\n"
        call io.out(t3)
    else:
        t4 = array "is not alnum\n"
        call io.out(t4)
    end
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

## 035 — libft: isalpha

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
fn isalpha(c i8) u1:
    t0 = load c
    t1 = ge t0, 97 i8
    t2 = load c
    t3 = le t2, 122 i8
    t4 = and t1, t3
    return t4
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    if:
        t2 = call isalpha(49 i8)
    then t2:
        t3 = array "is alpha\n"
        call io.out(t3)
    else:
        t4 = array "is not alpha\n"
        call io.out(t4)
    end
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

## 036 — libft: isdigit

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
fn isdigit(c i8) u1:
    t0 = load c
    t1 = ge t0, 49 i8
    t2 = load c
    t3 = le t2, 57 i8
    t4 = and t1, t3
    return t4
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    if:
        t2 = call isdigit(49 i8)
    then t2:
        t3 = array "is alnum\n"
        call io.out(t3)
    else:
        t4 = array "is not alnum\n"
        call io.out(t4)
    end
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
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a i32
    a = 12 i32
    declare text String
    t2 = array "hello world"
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    text = t4
    t5 = array ""
    t6 = ref text
    t7 = call operator$(t6)
    t8 = array " "
    t9 = load a
    t10 = array "\n"
    t11 = format "%s%s%s%d%s", t5, t7, t8, t9, t10
    call io.out(t11)
    free t11
    t12 = ref text
    t13 = cast t12 to &Array<char>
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

## 042 — literal: an integer literal too wide for i32 keeps its width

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
fn twice(n i64) i64:
    t0 = load n
    t1 = mul t0, 2 i64
    return t1
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare with_target i64
    with_target = 9000000000 i64
    t2 = array ""
    t3 = load with_target
    t4 = array "\n"
    t5 = format "%s%lld%s", t2, t3, t4
    call io.out(t5)
    free t5
    t6 = array ""
    t7 = array "\n"
    t8 = format "%s%lld%s", t6, 9000000000 i64, t7
    call io.out(t8)
    free t8
    t9 = array ""
    t10 = add 9000000000 i64, 1 i64
    t11 = array "\n"
    t12 = format "%s%lld%s", t9, t10, t11
    call io.out(t12)
    free t12
    t13 = array ""
    t14 = add 1 i64, 9000000000 i64
    t15 = array "\n"
    t16 = format "%s%lld%s", t13, t14, t15
    call io.out(t16)
    free t16
    t17 = array ""
    t18 = call twice(9000000000 i64)
    t19 = array "\n"
    t20 = format "%s%lld%s", t17, t18, t19
    call io.out(t20)
    free t20
    t21 = array ""
    t22 = array " "
    t23 = array "\n"
    t24 = format "%s%d%s%d%s", t21, 42 i32, t22, 2147483647 i32, t23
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

## 043 — builtin: sizeof folds to a constant

```ucg
global ura.argc i32
global ura.argv i8[][]
struct String(data i8[], size i32, capacity i32)
struct Pad(flag i8, count i32)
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
    declare x i32
    declare s i8[]
    declare p Pad
    t2 = sizeof i32
    t3 = sizeof i8[]
    t4 = add t2, t3
    t5 = sizeof Pad
    t6 = add t4, t5
    t7 = cast t6 to i32
    t8 = ref os.argv
    call operator.clean(t8)
    return t7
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

## 044 — literal: f32 and f64 math, casts and printf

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
proto printf(fmt i8[], ...) i32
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
fn half() f32:
    return 0.5 f32
end
fn main() i32:
    t0 = load ura.argc
    os.argc = t0
    t1 = call os.args()
    os.argv = t1
    declare a f32
    a = 3.0 f32
    declare b f32
    b = 2.0 f32
    t2 = array "%f %f %f %f\n"
    t3 = load a
    t4 = load b
    t5 = add t3, t4
    t6 = cast t5 to f64
    t7 = load a
    t8 = load b
    t9 = sub t7, t8
    t10 = cast t9 to f64
    t11 = load a
    t12 = load b
    t13 = mul t11, t12
    t14 = cast t13 to f64
    t15 = load a
    t16 = load b
    t17 = div t15, t16
    t18 = cast t17 to f64
    t19 = call printf(t2, t6, t10, t14, t18)
    t20 = load a
    t21 = add t20, 1.5 f32
    a = t21
    declare c f64
    c = 4.5 f64
    t22 = load c
    t23 = mul t22, 2.0 f64
    c = t23
    t24 = array "%f %f %f\n"
    t25 = load a
    t26 = cast t25 to f64
    t27 = load c
    t28 = load c
    t29 = neg t28
    t30 = call printf(t24, t26, t27, t29)
    declare d f64
    d = 3.75 f64
    t31 = array "%f %d %f %f\n"
    t32 = load d
    t33 = load d
    t34 = cast t33 to i32
    t35 = cast 7 i32 to f64
    t36 = cast 1 u1 to f64
    t37 = call printf(t31, t32, t34, t35, t36)
    if:
        t38 = load a
        t39 = load b
        t40 = gt t38, t39
        t41 = call half()
        t42 = eq t41, 0.5 f32
        t43 = and t40, t42
    then t43:
        t44 = ref os.argv
        call operator.clean(t44)
        return 7 i32
    end
    t45 = ref os.argv
    call operator.clean(t45)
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

## 045 — builtin: default argument promotion in a user variadic call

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
proto printf(fmt i8[], ...) i32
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
    declare f f32
    f = 3.5 f32
    declare c i8
    c = 65 i8
    declare s i16
    t2 = cast 7 i32 to i16
    s = t2
    declare b u1
    b = 1 u1
    declare l i64
    t3 = cast 123456789 i32 to i64
    l = t3
    declare i i32
    i = 42 i32
    t4 = array "%.2f %c %d %d %d\n"
    t5 = load f
    t6 = cast t5 to f64
    t7 = load c
    t8 = cast t7 to i32
    t9 = load s
    t10 = cast t9 to i32
    t11 = load b
    t12 = cast t11 to i32
    t13 = load i
    t14 = call printf(t4, t6, t8, t10, t12, t13)
    t15 = array "%ld\n"
    t16 = load l
    t17 = call printf(t15, t16)
    t18 = array "%.2f %c %d\n"
    t19 = cast 90 i8 to i32
    t20 = call printf(t18, 2.5 f64, t19, 9 i32)
    t21 = array "%.2f %d\n"
    t22 = load f
    t23 = load f
    t24 = add t22, t23
    t25 = cast t24 to f64
    t26 = load i
    t27 = add t26, 1 i32
    t28 = call printf(t21, t25, t27)
    t29 = array "%d %d\n"
    t30 = lt 1 i32, 2 i32
    t31 = cast t30 to i32
    t32 = eq 3 i32, 4 i32
    t33 = cast t32 to i32
    t34 = call printf(t29, t31, t33)
    t35 = array "none\n"
    t36 = call printf(t35)
    t37 = ref os.argv
    call operator.clean(t37)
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

## 046 — builtins: typeof without an argument

```ucg
```

## 047 — builtins: sizeof with two arguments

```ucg
```

## 048 — builtin: typeof and sizeof on chars, bool, and a literal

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
    declare s i8[]
    t2 = array "hello"
    s = t2
    declare b u1
    b = 1 u1
    t3 = array ""
    t4 = array "i8[]"
    t5 = array " "
    t6 = array "bool"
    t7 = array "\n"
    t8 = format "%s%s%s%s%s", t3, t4, t5, t6, t7
    call io.out(t8)
    free t8
    t9 = array ""
    t10 = sizeof i8[]
    t11 = array " "
    t12 = sizeof i8[]
    t13 = array " "
    t14 = sizeof u1
    t15 = array "\n"
    t16 = format "%s%llu%s%llu%s%llu%s", t9, t10, t11, t12, t13, t14, t15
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

## 049 — input: read two lines from stdin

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
proto read(fd i32, buf i8[], count u64) i64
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
fn io.input() String:
    declare line String
    declare slot i8
    while:
    then 1 u1:
        declare n i64
        t0 = ref slot
        t1 = cast t0 to i8[]
        t2 = call read(0 i32, t1, 1 u64)
        n = t2
        if:
            t3 = load n
            t4 = nq t3, 1 i64
        then t4:
            break
        end
        if:
            t5 = load slot
            t6 = cast 10 i8 to i8
            t7 = eq t5, t6
        then t7:
            break
        end
        t8 = ref line
        t9 = load slot
        t10 = cast t9 to i8
        call String.push(t8, t10)
    end
    t11 = load line
    return t11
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
    t2 = array "name? "
    call io.out(t2)
    declare name String
    t3 = call io.input()
    name = t3
    t4 = array "hello "
    t5 = ref name
    t6 = call operator$(t5)
    t7 = array "\n"
    t8 = format "%s%s%s", t4, t6, t7
    call io.out(t8)
    free t8
    t9 = array "age? "
    call io.out(t9)
    declare age String
    t10 = call io.input()
    age = t10
    t11 = array "you said "
    t12 = ref age
    t13 = call operator$(t12)
    t14 = array "\n"
    t15 = format "%s%s%s", t11, t13, t14
    call io.out(t15)
    free t15
    t16 = ref age
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref name
    t19 = cast t18 to &Array<char>
    call operator.clean(t19)
    t20 = ref os.argv
    call operator.clean(t20)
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

## 050 — io: io::out, io::err and io::input from ura-core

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
proto read(fd i32, buf i8[], count u64) i64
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
fn String.len(self &String) i32:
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
fn io.input() String:
    declare line String
    declare slot i8
    while:
    then 1 u1:
        declare n i64
        t0 = ref slot
        t1 = cast t0 to i8[]
        t2 = call read(0 i32, t1, 1 u64)
        n = t2
        if:
            t3 = load n
            t4 = nq t3, 1 i64
        then t4:
            break
        end
        if:
            t5 = load slot
            t6 = cast 10 i8 to i8
            t7 = eq t5, t6
        then t7:
            break
        end
        t8 = ref line
        t9 = load slot
        t10 = cast t9 to i8
        call String.push(t8, t10)
    end
    t11 = load line
    return t11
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
    t2 = array "name? "
    call io.out(t2)
    declare name String
    t3 = call io.input()
    name = t3
    t4 = array "hello "
    t5 = ref name
    t6 = call operator$(t5)
    t7 = array "\n"
    t8 = format "%s%s%s", t4, t6, t7
    call io.out(t8)
    free t8
    t9 = array "this goes to stderr\n"
    call io.err(t9)
    t10 = array "3 letters? no, "
    t11 = ref name
    t12 = call String.len(t11)
    t13 = array "\n"
    t14 = format "%s%d%s", t10, t12, t13
    call io.out(t14)
    free t14
    t15 = ref name
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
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

