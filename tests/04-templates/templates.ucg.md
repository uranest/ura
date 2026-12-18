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
struct Box<i32>(value i32)
fn main() i32:
    declare b Box<i32>
    return 0 i32
end
```

## 016 — template: Maybe<T> is some(value) or none()

```ucg
struct Maybe<i32>.some(value i32)
struct Maybe<i32>.none()
spec Maybe<i32>(Maybe<i32>.some, Maybe<i32>.none)
fn count_none(a Maybe<i32>[], n i32) i32:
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
            t13 = cast t12 to &Maybe<i32>.some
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
    declare a Maybe<i32>[]
    declare attr Maybe<i32>
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<i32>.none
    t3 = load attr
    declare attr Maybe<i32>
    t4 = attr attr, 0 i32
    t4 = 0 i32
    t5 = attr attr, 1 i32
    t6 = cast t5 to &Maybe<i32>.some
    t7 = attr t6, 0 i32
    t7 = 5 i32
    t8 = load attr
    declare attr Maybe<i32>
    t9 = attr attr, 0 i32
    t9 = 1 i32
    t10 = attr attr, 1 i32
    t11 = cast t10 to &Maybe<i32>.none
    t12 = load attr
    declare attr Maybe<i32>
    t13 = attr attr, 0 i32
    t13 = 1 i32
    t14 = attr attr, 1 i32
    t15 = cast t14 to &Maybe<i32>.none
    t16 = load attr
    declare attr Maybe<i32>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Maybe<i32>.some
    t20 = attr t19, 0 i32
    t20 = 7 i32
    t21 = load attr
    t22 = array [t3, t8, t12, t16, t21]
    a = t22
    struct Maybe<i8>.some(value i8)
    struct Maybe<i8>.none()
    spec Maybe<i8>(Maybe<i8>.some, Maybe<i8>.none)
    declare s Maybe<i8>[]
    declare attr Maybe<i8>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Maybe<i8>.some
    t26 = attr t25, 0 i32
    t26 = 97 i8
    t27 = load attr
    declare attr Maybe<i8>
    t28 = attr attr, 0 i32
    t28 = 0 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Maybe<i8>.some
    t31 = attr t30, 0 i32
    t31 = 98 i8
    t32 = load attr
    declare attr Maybe<i8>
    t33 = attr attr, 0 i32
    t33 = 1 i32
    t34 = attr attr, 1 i32
    t35 = cast t34 to &Maybe<i8>.none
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
        t50 = cast t49 to &Maybe<i8>.some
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
        t58 = cast t57 to &Maybe<i8>.some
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

## 017 — template: Promise<T> is pending, ok(value) or fail(text)

```ucg
fn main() i32:
    declare r i32
    r = 0 i32
    struct Promise<i32>.pending()
    struct Promise<i32>.ok(value i32)
    struct Promise<i32>.fail(text i8[])
    spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
    declare pending Promise<i32>
    declare attr Promise<i32>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Promise<i32>.pending
    t3 = load attr
    pending = t3
    declare ready Promise<i32>
    declare attr Promise<i32>
    t4 = attr attr, 0 i32
    t4 = 1 i32
    t5 = attr attr, 1 i32
    t6 = cast t5 to &Promise<i32>.ok
    t7 = attr t6, 0 i32
    t7 = 40 i32
    t8 = load attr
    ready = t8
    declare down Promise<i32>
    declare attr Promise<i32>
    t9 = attr attr, 0 i32
    t9 = 2 i32
    t10 = attr attr, 1 i32
    t11 = cast t10 to &Promise<i32>.fail
    t12 = array "down"
    t13 = attr t11, 0 i32
    t13 = t12
    t14 = load attr
    down = t14
    t15 = attr pending, 0 i32
    t16 = load t15
    if:
        t17 = eq t16, 0 i32
    then t17:
        t18 = load r
        t19 = add t18, 1 i32
        r = t19
    elif:
        t20 = eq t16, 1 i32
    then t20:
        t21 = attr pending, 1 i32
        t22 = cast t21 to &Promise<i32>.ok
        declare value &i32
        t23 = attr t22, 0 i32
        value = t23
    elif:
        t24 = eq t16, 2 i32
    then t24:
        t25 = attr pending, 1 i32
        t26 = cast t25 to &Promise<i32>.fail
        declare text &i8[]
        t27 = attr t26, 0 i32
        text = t27
    end
    t28 = attr ready, 0 i32
    t29 = load t28
    if:
        t30 = eq t29, 1 i32
    then t30:
        t31 = attr ready, 1 i32
        t32 = cast t31 to &Promise<i32>.ok
        declare value &i32
        t33 = attr t32, 0 i32
        value = t33
        t34 = load value
        t35 = load t34
        t36 = load r
        t37 = add t36, t35
        r = t37
    elif:
        t38 = eq t29, 0 i32
    then t38:
    elif:
        t39 = eq t29, 2 i32
    then t39:
        t40 = attr ready, 1 i32
        t41 = cast t40 to &Promise<i32>.fail
        declare text &i8[]
        t42 = attr t41, 0 i32
        text = t42
    end
    t43 = attr down, 0 i32
    t44 = load t43
    if:
        t45 = eq t44, 2 i32
    then t45:
        t46 = attr down, 1 i32
        t47 = cast t46 to &Promise<i32>.fail
        declare text &i8[]
        t48 = attr t47, 0 i32
        text = t48
        t49 = load r
        t50 = add t49, 1 i32
        r = t50
    elif:
        t51 = eq t44, 0 i32
    then t51:
    elif:
        t52 = eq t44, 1 i32
    then t52:
        t53 = attr down, 1 i32
        t54 = cast t53 to &Promise<i32>.ok
        declare value &i32
        t55 = attr t54, 0 i32
        value = t55
    end
    t56 = load r
    return t56
end
```

## 018 — template: Vec of T filled with Array push

```ucg
struct Array<i32>(data i32[], size i32, capacity i32)
struct Vec<i32>(arr Array<i32>)
proto calloc(size u64, count u64) i8[]
proto free(ptr i8[]) void
proto memcpy(dest i8[], source i8[], size u64) i8[]
fn main() i32:
    declare x Vec<i32>
    t0 = ref x
    call Vec<i32>.init(t0)
    t1 = attr x, 0 i32
    t2 = ref t1
    t3 = call operator[](t2, 3 i32)
    t4 = load t3
    t3 = 7 i32
    t5 = attr x, 0 i32
    t6 = ref t5
    t7 = call operator[](t6, 3 i32)
    t8 = load t7
    t9 = load t7
    t10 = attr x, 0 i32
    t11 = ref t10
    call operator.clean(t11)
    return t9
end
fn Vec<i32>.init(self &Vec<i32>) void:
    declare i i32
    i = 0 i32
    while:
        t0 = load i
        t1 = lt t0, 10 i32
    then t1:
        declare v i32
        t2 = load self
        t3 = attr t2, 0 i32
        t4 = ref t3
        t5 = load v
        call Array<i32>.push(t4, t5)
        t6 = load i
        t7 = add t6, 1 i32
        i = t7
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

