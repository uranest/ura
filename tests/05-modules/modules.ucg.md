# modules ucg

## 001 — macro: @if/@elif/@else selects the matching platform branch

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "unix\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 002 — macro: or joins two platform checks

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "posix\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 003 — macro: a non-matching branch is cleaned before parsing

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "kept\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 004 — macro: a platform-gated top-level declaration

```ucg
global n i32
proto printf(fmt i8[], ...) i32
fn main() i32:
    n = 7 i32
    t0 = array "%d\n"
    t1 = load n
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 005 — macro: @if selects a return inside a function

```ucg
proto printf(fmt i8[], ...) i32
fn tag() i32:
    return 1 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call tag()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 006 — macro: @if inside a struct picks an attribute

```ucg
struct Box(w i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare b Box
    t0 = attr b, 0 i32
    t0 = 4 i32
    t1 = array "%d\n"
    t2 = attr b, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    return 0 i32
end
```

## 007 — lexer: use missing opening quote

```ucg
```

## 008 — lexer: use with unclosed quote

```ucg
```

## 009 — lexer: link missing opening quote

```ucg
```

## 010 — lexer: link with unclosed quote

```ucg
```

## 011 — mod: a module function is called with ::

```ucg
proto printf(fmt i8[], ...) i32
fn lib.foo() i32:
    return 1 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call lib.foo()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 012 — mod: nested modules: a::b::f()

```ucg
proto printf(fmt i8[], ...) i32
fn a.b.f() i32:
    return 42 i32
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call a.b.f()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 014 — mod: a module may be referenced before it is declared

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "%d\n"
    t1 = call later.hi()
    t2 = call printf(t0, t1)
    return 0 i32
end
fn later.hi() i32:
    return 7 i32
end
```

## 015 — mod: a module function calls a sibling unqualified

```ucg
proto printf(fmt i8[], ...) i32
fn m.helper() i32:
    return 5 i32
end
fn m.use_it() i32:
    t0 = call m.helper()
    t1 = add t0, 1 i32
    return t1
end
fn main() i32:
    t0 = array "%d\n"
    t1 = call m.use_it()
    t2 = call printf(t0, t1)
    return 0 i32
end
```

## 016 — mod: a struct declared in a module, used as mod::Type

```ucg
struct Point(x i32)
proto printf(fmt i8[], ...) i32
fn main() i32:
    declare p Point
    t0 = attr p, 0 i32
    t0 = 9 i32
    t1 = array "%d\n"
    t2 = attr p, 0 i32
    t3 = load t2
    t4 = call printf(t1, t3)
    return 0 i32
end
```

## 018 — mod: calling a module member with . is an error

```ucg
```

## 019 — mod: an unknown member of a known module is an error

```ucg
```

## 020 — mod: a global inside a module, read and written with ::

```ucg
global lib.x i32
proto printf(fmt i8[], ...) i32
fn lib.bump() void:
    t0 = load lib.x
    t1 = add t0, 1 i32
    lib.x = t1
    return
end
fn main() i32:
    lib.x = 5 i32
    t0 = array "%d "
    t1 = load lib.x
    t2 = call printf(t0, t1)
    call lib.bump()
    t3 = array "%d\n"
    t4 = load lib.x
    t5 = call printf(t3, t4)
    return 0 i32
end
```

## 021 — mod: a module call is arity-checked

```ucg
```

## 023 — mod: a struct attribute with the name of a module global

```ucg
struct Point(x i32)
global geo.x i32
proto printf(fmt i8[], ...) i32
fn Point.show(self &Point) void:
    t0 = array "%d %d\n"
    t1 = load geo.x
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = call printf(t0, t1, t4)
    return
end
fn main() i32:
    geo.x = 1 i32
    declare p Point
    t0 = attr p, 0 i32
    t0 = 2 i32
    t1 = ref p
    call Point.show(t1)
    return 0 i32
end
```

## 024 — ura::line, ura::filename, ura::function

```ucg
struct Point(x i32)
proto printf(fmt i8[], ...) i32
fn where() void:
    t0 = array "%s:%d in %s\n"
    t1 = array "test.ura"
    t2 = array "where"
    t3 = call printf(t0, t1, 8 i32, t2)
    return
end
fn Point.show(self &Point) void:
    t0 = array "%s %d\n"
    t1 = array "show"
    t2 = call printf(t0, t1, 13 i32)
    return
end
fn main() i32:
    call where()
    declare p Point
    t0 = ref p
    call Point.show(t0)
    declare n i32
    t1 = add 19 i32, 1 i32
    n = t1
    t2 = array "%d\n"
    t3 = load n
    t4 = call printf(t2, t3)
    return 0 i32
end
```

## 030 — macro: has() is false for a library that is not there

```ucg
proto printf(fmt i8[], ...) i32
fn main() i32:
    t0 = array "no nothing\n"
    t1 = call printf(t0)
    return 0 i32
end
```

## 031 — macro: a missing library reports at run time with io::err

```ucg
global ura.argc i32
global ura.argv i8[][]
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global io.reset i8[]
global io.red i8[]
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
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto isatty(fd i32) i32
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
        call Heap.addChunk(t25, t26)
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
        call Heap.addChunk(t71, t72)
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
    declare match.1137 i8[]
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
        match.1137 = t29
    end
    t30 = load match.1137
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
    t5 = load count
    t6 = call Range.new(0 i32, t5)
    declare new.value Range
    new.value = t6
    t7 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t8 = ref i.index
        t9 = ref i
        t10 = call operator.in(t7, t8, t9)
    then t10:
        t11 = load left
        t12 = ref t11
        t13 = load right
        t14 = load i
        t15 = access t13, t14
        t16 = load t15
        t17 = cast t16 to i8
        call String.push(t12, t17)
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = call Range.new(0 i32, t4)
    declare new.value Range
    new.value = t5
    t6 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t7 = ref i.index
        t8 = ref i
        t9 = call operator.in(t6, t7, t8)
    then t9:
        t10 = load left
        t11 = ref t10
        t12 = load right
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = load i
        t16 = access t14, t15
        t17 = load t16
        call String.push(t11, t17)
    end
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
fn io.err(text i8[]) void:
    t0 = load io.red
    t1 = load text
    call io.writeLine(2 i32, t0, t1)
    return
end
fn io.isTerm(fd i32) u1:
    t0 = load fd
    t1 = call isatty(t0)
    t2 = eq t1, 1 i32
    return t2
end
fn io.writeLine(fd i32, color i8[], text i8[]) void:
    declare tty u1
    t0 = load fd
    t1 = call io.isTerm(t0)
    tty = t1
    if:
        t2 = load tty
    then t2:
        t3 = load fd
        t4 = array "%s"
        t5 = load color
        t6 = call dprintf(t3, t4, t5)
    end
    t7 = load fd
    t8 = array "%s"
    t9 = load text
    t10 = call dprintf(t7, t8, t9)
    declare line String
    t11 = load text
    declare copy String
    t12 = ref copy
    call operator=(t12, t11)
    t13 = load copy
    line = t13
    declare n i32
    t14 = attr line, 1 i32
    t15 = load t14
    n = t15
    declare ends u1
    t16 = load n
    t17 = gt t16, 0 i32
    t18 = ref line
    t19 = cast t18 to &Array<char>
    t20 = load n
    t21 = sub t20, 1 i32
    t22 = call operator[](t19, t21)
    t23 = load t22
    t24 = load t22
    t25 = eq t24, 10 i8
    t26 = and t17, t25
    ends = t26
    if:
        t27 = load ends
        t28 = not t27
    then t28:
        t29 = load fd
        t30 = array "\n"
        t31 = call dprintf(t29, t30)
    end
    if:
        t32 = load tty
    then t32:
        t33 = load fd
        t34 = array "%s"
        t35 = load io.reset
        t36 = call dprintf(t33, t34, t35)
    end
    t37 = ref line
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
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
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t0 = load max.i256Type
    t1 = sub -1 i256, t0
    t2 = array "[0m"
    io.reset = t2
    t3 = array "[1m"
    t4 = array "[2m"
    t5 = array "[31m"
    io.red = t5
    t6 = array "[32m"
    t7 = array "[33m"
    t8 = array "[34m"
    t9 = array "[35m"
    t10 = array "[36m"
    t11 = array "[37m"
    t12 = load ura.argc
    t13 = call os.args()
    os.argv = t13
    t14 = array "nothing_like_this is not installed\n"
    call io.err(t14)
    t15 = load cstd.S_IRUSR
    t16 = load cstd.S_IWUSR
    t17 = or t15, t16
    t18 = ref os.argv
    call operator.clean(t18)
    return 1 i32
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
    declare match.7487 HeapChunk[]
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
        match.7487 = t29
    end
    t30 = load match.7487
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
fn operator[](list &Array<char>, index i32) &i8:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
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
    declare match.8962 String[]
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
        match.8962 = t29
    end
    t30 = load match.8962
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

## 032 — macro: @if on something it can't check

```ucg
```

## 033 — macros: @if / @elif / @else on os and has()

```ucg
global ura.argc i32
global ura.argv i8[][]
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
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
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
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
        call Heap.addChunk(t25, t26)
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
        call Heap.addChunk(t71, t72)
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
    declare match.1138 i8[]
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
        match.1138 = t29
    end
    t30 = load match.1138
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
    t5 = load count
    t6 = call Range.new(0 i32, t5)
    declare new.value Range
    new.value = t6
    t7 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t8 = ref i.index
        t9 = ref i
        t10 = call operator.in(t7, t8, t9)
    then t10:
        t11 = load left
        t12 = ref t11
        t13 = load right
        t14 = load i
        t15 = access t13, t14
        t16 = load t15
        t17 = cast t16 to i8
        call String.push(t12, t17)
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = call Range.new(0 i32, t4)
    declare new.value Range
    new.value = t5
    t6 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t7 = ref i.index
        t8 = ref i
        t9 = call operator.in(t6, t7, t8)
    then t9:
        t10 = load left
        t11 = ref t10
        t12 = load right
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = load i
        t16 = access t14, t15
        t17 = load t16
        call String.push(t11, t17)
    end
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
    t14 = array "unix"
    t15 = load cstd.S_IRUSR
    t16 = load cstd.S_IWUSR
    t17 = or t15, t16
    t18 = array "other\n"
    call io.out(t18)
    t19 = ref os.argv
    call operator.clean(t19)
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
    declare match.7490 HeapChunk[]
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
        match.7490 = t29
    end
    t30 = load match.7490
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
    declare match.8965 String[]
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
        match.8965 = t29
    end
    t30 = load match.8965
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

## 034 — os: argc and argv from mod os

```ucg
global ura.argc i32
global ura.argv i8[][]
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argc i32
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
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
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
        call Heap.addChunk(t25, t26)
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
        call Heap.addChunk(t71, t72)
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
    declare match.1137 i8[]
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
        match.1137 = t29
    end
    t30 = load match.1137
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
    t5 = load count
    t6 = call Range.new(0 i32, t5)
    declare new.value Range
    new.value = t6
    t7 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t8 = ref i.index
        t9 = ref i
        t10 = call operator.in(t7, t8, t9)
    then t10:
        t11 = load left
        t12 = ref t11
        t13 = load right
        t14 = load i
        t15 = access t13, t14
        t16 = load t15
        t17 = cast t16 to i8
        call String.push(t12, t17)
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = call Range.new(0 i32, t4)
    declare new.value Range
    new.value = t5
    t6 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t7 = ref i.index
        t8 = ref i
        t9 = call operator.in(t6, t7, t8)
    then t9:
        t10 = load left
        t11 = ref t10
        t12 = load right
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = load i
        t16 = access t14, t15
        t17 = load t16
        call String.push(t11, t17)
    end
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
    os.argc = t12
    t13 = call os.args()
    os.argv = t13
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    t17 = array "argc: "
    t18 = load os.argc
    t19 = array "\n"
    t20 = format "%s%d%s", t17, t18, t19
    call io.out(t20)
    free t20
    t21 = array "argv: "
    t22 = ref os.argv
    t23 = call Array<String>.len(t22)
    t24 = array "\n"
    t25 = format "%s%d%s", t21, t23, t24
    call io.out(t25)
    free t25
    t26 = ref os.argv
    call operator.clean(t26)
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
    declare match.7498 HeapChunk[]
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
        match.7498 = t29
    end
    t30 = load match.7498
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
    declare match.8973 String[]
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
        match.8973 = t29
    end
    t30 = load match.8973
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
fn Array<String>.len(self &Array<String>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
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

## 035 — mod: two modules may share a global name

```ucg
global ura.argc i32
global ura.argv i8[][]
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i32Type i32
global max.i256Type i256
global min.i32Type i32
global os.argv Array<String>
global high.i32Type i32
global low.i32Type i32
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
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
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
        call Heap.addChunk(t25, t26)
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
        call Heap.addChunk(t71, t72)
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
    declare match.1139 i8[]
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
        match.1139 = t29
    end
    t30 = load match.1139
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
    t5 = load count
    t6 = call Range.new(0 i32, t5)
    declare new.value Range
    new.value = t6
    t7 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t8 = ref i.index
        t9 = ref i
        t10 = call operator.in(t7, t8, t9)
    then t10:
        t11 = load left
        t12 = ref t11
        t13 = load right
        t14 = load i
        t15 = access t13, t14
        t16 = load t15
        t17 = cast t16 to i8
        call String.push(t12, t17)
    end
    return
end
fn operator=(left &String, right &String) void:
    t0 = load left
    t1 = ref t0
    call String.clear(t1)
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = call Range.new(0 i32, t4)
    declare new.value Range
    new.value = t5
    t6 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t7 = ref i.index
        t8 = ref i
        t9 = call operator.in(t6, t7, t8)
    then t9:
        t10 = load left
        t11 = ref t10
        t12 = load right
        t13 = attr t12, 0 i32
        t14 = load t13
        t15 = load i
        t16 = access t14, t15
        t17 = load t16
        call String.push(t11, t17)
    end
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
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i32Type = 2147483647 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    min.i32Type = -2147483648 i32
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
    high.i32Type = 7 i32
    low.i32Type = 3 i32
    t14 = load cstd.S_IRUSR
    t15 = load cstd.S_IWUSR
    t16 = or t14, t15
    t17 = array ""
    t18 = load max.i32Type
    t19 = array " "
    t20 = load min.i32Type
    t21 = array "\n"
    t22 = format "%s%d%s%d%s", t17, t18, t19, t20, t21
    call io.out(t22)
    free t22
    t23 = load high.i32Type
    t24 = load low.i32Type
    t25 = add t23, t24
    high.i32Type = t25
    t26 = ref os.argv
    call operator.clean(t26)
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
    declare match.7501 HeapChunk[]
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
        match.7501 = t29
    end
    t30 = load match.7501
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
    declare match.8976 String[]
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
        match.8976 = t29
    end
    t30 = load match.8976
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

