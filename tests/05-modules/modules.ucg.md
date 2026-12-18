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

## 031 — macro: @error stops the build with a message

```ucg
```

## 032 — macro: @if on something it can't check

```ucg
```

## 033 — macros: @if / @elif / @else on os and has()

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
global os.argc i32
global os.argv Array<String>
global name i8[]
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
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count i64, size i64) i8[]
proto free(ptr i8[]) void
proto strlen(text i8[]) i64
proto memcpy(dst i8[], src i8[], n i64) i8[]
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
        declare bytes i64
        t17 = load self
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = cast t19 to i64
        t21 = sizeof i8
        t22 = cast t21 to i64
        t23 = mul t20, t22
        bytes = t23
        t24 = load grown
        t25 = cast t24 to i8[]
        t26 = load self
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = cast t28 to i8[]
        t30 = load bytes
        t31 = call memcpy(t25, t29, t30)
    end
    t32 = load h
    t33 = ref t32
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = cast t36 to i8[]
    call Heap.free(t33, t37)
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = load grown
    t39 = t40
    t41 = load self
    t42 = attr t41, 2 i32
    t43 = load capacity
    t42 = t43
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
    t3 = cast t2 to i8[]
    t4 = call strlen(t3)
    t5 = cast t4 to i32
    count = t5
    declare i i32
    i = 0 i32
    while:
        t6 = load i
        t7 = load count
        t8 = lt t6, t7
    then t8:
        t9 = load left
        t10 = ref t9
        t11 = load right
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        t15 = cast t14 to i8
        call String.push(t10, t15)
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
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
    t1 = cast t0 to i8[]
    t2 = load text
    t3 = cast t2 to i8[]
    t4 = call dprintf(1 i32, t1, t3)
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
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    t12 = array "unix"
    name = t12
    t13 = array ""
    t14 = load name
    t15 = array " sdl only\n"
    t16 = format "%s%s%s", t13, t14, t15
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
    t7 = cast t6 to i64
    t8 = sizeof i8
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<i8>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<i8>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<i8>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<i8>.ok
    t21 = load raw
    t22 = cast t21 to i8[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
        declare bytes i64
        t17 = load self
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = cast t19 to i64
        t21 = sizeof HeapChunk
        t22 = cast t21 to i64
        t23 = mul t20, t22
        bytes = t23
        t24 = load grown
        t25 = cast t24 to i8[]
        t26 = load self
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = cast t28 to i8[]
        t30 = load bytes
        t31 = call memcpy(t25, t29, t30)
    end
    t32 = load h
    t33 = ref t32
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = cast t36 to i8[]
    call Heap.free(t33, t37)
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = load grown
    t39 = t40
    t41 = load self
    t42 = attr t41, 2 i32
    t43 = load capacity
    t42 = t43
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
        declare bytes i64
        t17 = load self
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = cast t19 to i64
        t21 = sizeof String
        t22 = cast t21 to i64
        t23 = mul t20, t22
        bytes = t23
        t24 = load grown
        t25 = cast t24 to i8[]
        t26 = load self
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = cast t28 to i8[]
        t30 = load bytes
        t31 = call memcpy(t25, t29, t30)
    end
    t32 = load h
    t33 = ref t32
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = cast t36 to i8[]
    call Heap.free(t33, t37)
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = load grown
    t39 = t40
    t41 = load self
    t42 = attr t41, 2 i32
    t43 = load capacity
    t42 = t43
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
    t7 = cast t6 to i64
    t8 = sizeof i8
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<char>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<char>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<char>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<char>.ok
    t21 = load raw
    t22 = cast t21 to i8[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
    declare bytes i64
    t14 = load count
    t15 = cast t14 to i64
    t16 = sizeof i8
    t17 = cast t16 to i64
    t18 = mul t15, t17
    bytes = t18
    t19 = load dst
    t20 = cast t19 to i8[]
    t21 = load src
    t22 = cast t21 to i8[]
    t23 = load bytes
    t24 = call memcpy(t20, t22, t23)
    declare attr Mem<char>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Mem<char>.ok
    t28 = load dst
    t29 = attr t27, 0 i32
    t29 = t28
    t30 = load attr
    return t30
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
    t7 = cast t6 to i64
    t8 = sizeof HeapChunk
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<HeapChunk>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<HeapChunk>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<HeapChunk>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<HeapChunk>.ok
    t21 = load raw
    t22 = cast t21 to HeapChunk[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
    declare bytes i64
    t14 = load count
    t15 = cast t14 to i64
    t16 = sizeof HeapChunk
    t17 = cast t16 to i64
    t18 = mul t15, t17
    bytes = t18
    t19 = load dst
    t20 = cast t19 to i8[]
    t21 = load src
    t22 = cast t21 to i8[]
    t23 = load bytes
    t24 = call memcpy(t20, t22, t23)
    declare attr Mem<HeapChunk>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Mem<HeapChunk>.ok
    t28 = load dst
    t29 = attr t27, 0 i32
    t29 = t28
    t30 = load attr
    return t30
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
    t7 = cast t6 to i64
    t8 = sizeof String
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<String>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<String>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<String>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<String>.ok
    t21 = load raw
    t22 = cast t21 to String[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
    declare bytes i64
    t14 = load count
    t15 = cast t14 to i64
    t16 = sizeof String
    t17 = cast t16 to i64
    t18 = mul t15, t17
    bytes = t18
    t19 = load dst
    t20 = cast t19 to i8[]
    t21 = load src
    t22 = cast t21 to i8[]
    t23 = load bytes
    t24 = call memcpy(t20, t22, t23)
    declare attr Mem<String>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Mem<String>.ok
    t28 = load dst
    t29 = attr t27, 0 i32
    t29 = t28
    t30 = load attr
    return t30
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
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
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
proto dprintf(fd i32, format i8[], ...) i32
proto calloc(count i64, size i64) i8[]
proto free(ptr i8[]) void
proto strlen(text i8[]) i64
proto memcpy(dst i8[], src i8[], n i64) i8[]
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
        declare bytes i64
        t17 = load self
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = cast t19 to i64
        t21 = sizeof i8
        t22 = cast t21 to i64
        t23 = mul t20, t22
        bytes = t23
        t24 = load grown
        t25 = cast t24 to i8[]
        t26 = load self
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = cast t28 to i8[]
        t30 = load bytes
        t31 = call memcpy(t25, t29, t30)
    end
    t32 = load h
    t33 = ref t32
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = cast t36 to i8[]
    call Heap.free(t33, t37)
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = load grown
    t39 = t40
    t41 = load self
    t42 = attr t41, 2 i32
    t43 = load capacity
    t42 = t43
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
    t3 = cast t2 to i8[]
    t4 = call strlen(t3)
    t5 = cast t4 to i32
    count = t5
    declare i i32
    i = 0 i32
    while:
        t6 = load i
        t7 = load count
        t8 = lt t6, t7
    then t8:
        t9 = load left
        t10 = ref t9
        t11 = load right
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        t15 = cast t14 to i8
        call String.push(t10, t15)
        t16 = load i
        t17 = add t16, 1 i32
        i = t17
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
    t1 = cast t0 to i8[]
    t2 = load text
    t3 = cast t2 to i8[]
    t4 = call dprintf(1 i32, t1, t3)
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
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    t12 = array "argc: "
    t13 = load os.argc
    t14 = array "\n"
    t15 = format "%s%d%s", t12, t13, t14
    call io.out(t15)
    free t15
    t16 = array "argv: "
    t17 = ref os.argv
    t18 = call Array<String>.len(t17)
    t19 = array "\n"
    t20 = format "%s%d%s", t16, t18, t19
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
    t7 = cast t6 to i64
    t8 = sizeof i8
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<i8>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<i8>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<i8>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<i8>.ok
    t21 = load raw
    t22 = cast t21 to i8[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
        declare bytes i64
        t17 = load self
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = cast t19 to i64
        t21 = sizeof HeapChunk
        t22 = cast t21 to i64
        t23 = mul t20, t22
        bytes = t23
        t24 = load grown
        t25 = cast t24 to i8[]
        t26 = load self
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = cast t28 to i8[]
        t30 = load bytes
        t31 = call memcpy(t25, t29, t30)
    end
    t32 = load h
    t33 = ref t32
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = cast t36 to i8[]
    call Heap.free(t33, t37)
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = load grown
    t39 = t40
    t41 = load self
    t42 = attr t41, 2 i32
    t43 = load capacity
    t42 = t43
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
        declare bytes i64
        t17 = load self
        t18 = attr t17, 1 i32
        t19 = load t18
        t20 = cast t19 to i64
        t21 = sizeof String
        t22 = cast t21 to i64
        t23 = mul t20, t22
        bytes = t23
        t24 = load grown
        t25 = cast t24 to i8[]
        t26 = load self
        t27 = attr t26, 0 i32
        t28 = load t27
        t29 = cast t28 to i8[]
        t30 = load bytes
        t31 = call memcpy(t25, t29, t30)
    end
    t32 = load h
    t33 = ref t32
    t34 = load self
    t35 = attr t34, 0 i32
    t36 = load t35
    t37 = cast t36 to i8[]
    call Heap.free(t33, t37)
    t38 = load self
    t39 = attr t38, 0 i32
    t40 = load grown
    t39 = t40
    t41 = load self
    t42 = attr t41, 2 i32
    t43 = load capacity
    t42 = t43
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
    t7 = cast t6 to i64
    t8 = sizeof i8
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<char>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<char>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<char>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<char>.ok
    t21 = load raw
    t22 = cast t21 to i8[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
    declare bytes i64
    t14 = load count
    t15 = cast t14 to i64
    t16 = sizeof i8
    t17 = cast t16 to i64
    t18 = mul t15, t17
    bytes = t18
    t19 = load dst
    t20 = cast t19 to i8[]
    t21 = load src
    t22 = cast t21 to i8[]
    t23 = load bytes
    t24 = call memcpy(t20, t22, t23)
    declare attr Mem<char>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Mem<char>.ok
    t28 = load dst
    t29 = attr t27, 0 i32
    t29 = t28
    t30 = load attr
    return t30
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
    t7 = cast t6 to i64
    t8 = sizeof HeapChunk
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<HeapChunk>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<HeapChunk>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<HeapChunk>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<HeapChunk>.ok
    t21 = load raw
    t22 = cast t21 to HeapChunk[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
    declare bytes i64
    t14 = load count
    t15 = cast t14 to i64
    t16 = sizeof HeapChunk
    t17 = cast t16 to i64
    t18 = mul t15, t17
    bytes = t18
    t19 = load dst
    t20 = cast t19 to i8[]
    t21 = load src
    t22 = cast t21 to i8[]
    t23 = load bytes
    t24 = call memcpy(t20, t22, t23)
    declare attr Mem<HeapChunk>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Mem<HeapChunk>.ok
    t28 = load dst
    t29 = attr t27, 0 i32
    t29 = t28
    t30 = load attr
    return t30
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
    t7 = cast t6 to i64
    t8 = sizeof String
    t9 = cast t8 to i64
    t10 = call calloc(t7, t9)
    raw = t10
    if:
        t11 = load raw
        t12 = array []
        t13 = eq t11, t12
    then t13:
        declare attr Mem<String>
        t14 = attr attr, 0 i32
        t14 = 1 i32
        t15 = attr attr, 1 i32
        t16 = cast t15 to &Mem<String>.err
        t17 = load attr
        return t17
    end
    declare attr Mem<String>
    t18 = attr attr, 0 i32
    t18 = 0 i32
    t19 = attr attr, 1 i32
    t20 = cast t19 to &Mem<String>.ok
    t21 = load raw
    t22 = cast t21 to String[]
    t23 = attr t20, 0 i32
    t23 = t22
    t24 = load attr
    return t24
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
    declare bytes i64
    t14 = load count
    t15 = cast t14 to i64
    t16 = sizeof String
    t17 = cast t16 to i64
    t18 = mul t15, t17
    bytes = t18
    t19 = load dst
    t20 = cast t19 to i8[]
    t21 = load src
    t22 = cast t21 to i8[]
    t23 = load bytes
    t24 = call memcpy(t20, t22, t23)
    declare attr Mem<String>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Mem<String>.ok
    t28 = load dst
    t29 = attr t27, 0 i32
    t29 = t28
    t30 = load attr
    return t30
end
fn Raw<String>.release(data String[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

