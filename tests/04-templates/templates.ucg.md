# templates ucg

## 001 — template: struct with a type parameter

```ucg
struct Box<i32>(value i32)
fn main() i32:
    declare b Box<i32>
    t0 = attr b, 0 i32
    t0 = 7 i32
    t1 = attr b, 0 i32
    t2 = load t1
    return t2
end
```

## 002 — template: method that takes the type parameter

```ucg
struct Box<i32>(value i32)
fn main() i32:
    declare b Box<i32>
    t0 = ref b
    call Box<i32>.set(t0, 20 i32)
    t1 = attr b, 0 i32
    t2 = load t1
    return t2
end
fn Box<i32>.set(self &Box<i32>, v i32) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load v
    t1 = t2
    return
end
```

## 003 — template: two type parameters

```ucg
struct Pair<i8,i32>(key i8, value i32)
fn main() i32:
    declare p Pair<i8,i32>
    t0 = attr p, 0 i32
    t0 = 122 i8
    t1 = attr p, 1 i32
    t1 = 5 i32
    t2 = attr p, 1 i32
    t3 = load t2
    return t3
end
```

## 004 — template: two instances of the same template

```ucg
struct Box<i32>(value i32)
struct Box<i8>(value i8)
fn main() i32:
    declare a Box<i32>
    declare b Box<i8>
    t0 = attr a, 0 i32
    t0 = 3 i32
    t1 = attr b, 0 i32
    t1 = 97 i8
    t2 = attr a, 0 i32
    t3 = load t2
    return t3
end
```

## 005 — template: a template inside itself

```ucg
struct Box<i32>(value i32)
struct Box<Box<i32>>(value Box<i32>)
fn main() i32:
    declare n Box<Box<i32>>
    t0 = attr n, 0 i32
    t1 = attr t0, 0 i32
    t1 = 9 i32
    t2 = attr n, 0 i32
    t3 = attr t2, 0 i32
    t4 = load t3
    return t4
end
```

## 006 — template: proto inside a template keeps its symbol

```ucg
struct Vec<i32>(arr i32[])
fn main() i32:
    declare v Vec<i32>
    t0 = ref v
    call Vec<i32>.init(t0)
    t1 = ref v
    call operator.clean(t1)
    return 0 i32
end
proto malloc(size u64) i32[]
proto free(ptr i32[]) void
fn Vec<i32>.init(self &Vec<i32>) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = call malloc(40 u64)
    t1 = t2
    return
end
fn operator.clean(self &Vec<i32>) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    call free(t2)
    return
end
```

## 007 — template: function called with type arguments

```ucg
fn main() i32:
    declare a i32
    t0 = call twice<i32>(5 i32)
    a = t0
    declare b i8
    t1 = call twice<i8>(3 i8)
    b = t1
    declare c i32
    c = 0 i32
    if:
        t2 = load b
        t3 = eq t2, 6 i8
    then t3:
        c = 1 i32
    end
    t4 = load a
    t5 = load c
    t6 = add t4, t5
    return t6
end
fn twice<i32>(v i32) i32:
    t0 = load v
    t1 = load v
    t2 = add t0, t1
    return t2
end
fn twice<i8>(v i8) i8:
    t0 = load v
    t1 = load v
    t2 = add t0, t1
    return t2
end
```

## 009 — templates: too many type arguments

```ucg
```

## 010 — templates: used without type arguments

```ucg
```

## 011 — templates: parameter is not a name

```ucg
```

## 012 — templates: body holds something else

```ucg
```

## 013 — templates: missing colon

```ucg
```

## 014 — template: declared inside a function

```ucg
struct Box<i32>(value i32)
fn main() i32:
    declare b Box<i32>
    t0 = attr b, 0 i32
    t0 = 4 i32
    t1 = attr b, 0 i32
    t2 = load t1
    return t2
end
```

## 015 — templates: used outside the scope it is declared in

```ucg
struct String(data i8[], size i32, capacity i32)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32)
struct Box<i32>(value i32)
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
fn f() i32:
    return 0 i32
end
fn main() i32:
    declare b Box<i32>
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

