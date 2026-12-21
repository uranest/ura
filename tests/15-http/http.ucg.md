# http ucg

## 001 — response: status text html json mime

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn operator$(value &i32) String:
    t0 = load value
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = array "text/html; charset=utf-8"
        declare copy String
        t4 = ref copy
        call operator=(t4, t3)
        t5 = load copy
        return t5
    elif:
        t6 = eq t1, 2 i32
    then t6:
        t7 = array "application/json; charset=utf-8"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        return t9
    elif:
        t10 = eq t1, 1 i32
    then t10:
        t11 = array "text/plain; charset=utf-8"
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        return t13
    end
    return 0 String
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.html(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 0 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn Response.json(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 2 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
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
    declare a Response
    t17 = call Response.status(200 i32)
    declare status.value Response
    status.value = t17
    t18 = ref status.value
    t19 = array "hi"
    t20 = call String.new(t19)
    t21 = call Response.text(t18, t20)
    a = t21
    t22 = attr status.value, 3 i32
    t23 = ref t22
    call operator.clean(t23)
    t24 = attr status.value, 2 i32
    t25 = ref t24
    t26 = cast t25 to &Array<char>
    call operator.clean(t26)
    t27 = array ""
    t28 = attr a, 0 i32
    t29 = load t28
    t30 = array " "
    t31 = attr a, 1 i32
    t32 = ref t31
    t33 = call operator$(t32)
    declare operator$.value String
    operator$.value = t33
    t34 = ref operator$.value
    t35 = call operator$(t34)
    t36 = array " "
    t37 = attr a, 2 i32
    t38 = ref t37
    t39 = call operator$(t38)
    t40 = array "\n"
    t41 = format "%s%d%s%s%s%s%s", t27, t29, t30, t35, t36, t39, t40
    call io.out(t41)
    free t41
    t42 = ref operator$.value
    t43 = cast t42 to &Array<char>
    call operator.clean(t43)
    declare b Response
    t44 = call Response.status(201 i32)
    declare status.value Response
    status.value = t44
    t45 = ref status.value
    t46 = array "<p>x</p>"
    t47 = call String.new(t46)
    t48 = call Response.html(t45, t47)
    b = t48
    t49 = attr status.value, 3 i32
    t50 = ref t49
    call operator.clean(t50)
    t51 = attr status.value, 2 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = array ""
    t55 = attr b, 0 i32
    t56 = load t55
    t57 = array " "
    t58 = attr b, 1 i32
    t59 = ref t58
    t60 = call operator$(t59)
    declare operator$.value String
    operator$.value = t60
    t61 = ref operator$.value
    t62 = call operator$(t61)
    t63 = array " "
    t64 = attr b, 2 i32
    t65 = ref t64
    t66 = call operator$(t65)
    t67 = array "\n"
    t68 = format "%s%d%s%s%s%s%s", t54, t56, t57, t62, t63, t66, t67
    call io.out(t68)
    free t68
    t69 = ref operator$.value
    t70 = cast t69 to &Array<char>
    call operator.clean(t70)
    declare c Response
    t71 = call Response.status(200 i32)
    declare status.value Response
    status.value = t71
    t72 = ref status.value
    t73 = array "{}"
    t74 = call String.new(t73)
    t75 = call Response.json(t72, t74)
    c = t75
    t76 = attr status.value, 3 i32
    t77 = ref t76
    call operator.clean(t77)
    t78 = attr status.value, 2 i32
    t79 = ref t78
    t80 = cast t79 to &Array<char>
    call operator.clean(t80)
    t81 = array ""
    t82 = attr c, 0 i32
    t83 = load t82
    t84 = array " "
    t85 = attr c, 1 i32
    t86 = ref t85
    t87 = call operator$(t86)
    declare operator$.value String
    operator$.value = t87
    t88 = ref operator$.value
    t89 = call operator$(t88)
    t90 = array " "
    t91 = attr c, 2 i32
    t92 = ref t91
    t93 = call operator$(t92)
    t94 = array "\n"
    t95 = format "%s%d%s%s%s%s%s", t81, t83, t84, t89, t90, t93, t94
    call io.out(t95)
    free t95
    t96 = ref operator$.value
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    t98 = attr c, 3 i32
    t99 = ref t98
    call operator.clean(t99)
    t100 = attr c, 2 i32
    t101 = ref t100
    t102 = cast t101 to &Array<char>
    call operator.clean(t102)
    t103 = attr b, 3 i32
    t104 = ref t103
    call operator.clean(t104)
    t105 = attr b, 2 i32
    t106 = ref t105
    t107 = cast t106 to &Array<char>
    call operator.clean(t107)
    t108 = attr a, 3 i32
    t109 = ref t108
    call operator.clean(t109)
    t110 = attr a, 2 i32
    t111 = ref t110
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    t113 = ref os.argv
    call operator.clean(t113)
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
    declare match.17293 HeapChunk[]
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
        match.17293 = t29
    end
    t30 = load match.17293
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
    declare match.18768 String[]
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
        match.18768 = t29
    end
    t30 = load match.18768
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23480 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23480 = t29
    end
    t30 = load match.23480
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 002 — response: wire bytes shape 200/404/302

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    t3 = load count
    t4 = call Range.new(0 i32, t3)
    declare new.value Range
    new.value = t4
    t5 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t6 = ref i.index
        t7 = ref i
        t8 = call operator.in(t5, t6, t7)
    then t8:
        t9 = load self
        t10 = ref t9
        t11 = load text
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        t15 = cast t14 to i8
        call String.push(t10, t15)
    end
    return
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn operator$(value &i32) String:
    t0 = load value
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = array "text/html; charset=utf-8"
        declare copy String
        t4 = ref copy
        call operator=(t4, t3)
        t5 = load copy
        return t5
    elif:
        t6 = eq t1, 2 i32
    then t6:
        t7 = array "application/json; charset=utf-8"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        return t9
    elif:
        t10 = eq t1, 1 i32
    then t10:
        t11 = array "text/plain; charset=utf-8"
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        return t13
    end
    return 0 String
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn Response.reason(self &Response) String:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 200 i32
    then t3:
        t4 = array "OK"
        declare copy String
        t5 = ref copy
        call operator=(t5, t4)
        t6 = load copy
        return t6
    elif:
        t7 = eq t2, 201 i32
    then t7:
        t8 = array "Created"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        return t10
    elif:
        t11 = eq t2, 202 i32
    then t11:
        t12 = array "Accepted"
        declare copy String
        t13 = ref copy
        call operator=(t13, t12)
        t14 = load copy
        return t14
    elif:
        t15 = eq t2, 204 i32
    then t15:
        t16 = array "No Content"
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        return t18
    elif:
        t19 = eq t2, 301 i32
    then t19:
        t20 = array "Moved Permanently"
        declare copy String
        t21 = ref copy
        call operator=(t21, t20)
        t22 = load copy
        return t22
    elif:
        t23 = eq t2, 302 i32
    then t23:
        t24 = array "Found"
        declare copy String
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        return t26
    elif:
        t27 = eq t2, 304 i32
    then t27:
        t28 = array "Not Modified"
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        return t30
    elif:
        t31 = eq t2, 400 i32
    then t31:
        t32 = array "Bad Request"
        declare copy String
        t33 = ref copy
        call operator=(t33, t32)
        t34 = load copy
        return t34
    elif:
        t35 = eq t2, 401 i32
    then t35:
        t36 = array "Unauthorized"
        declare copy String
        t37 = ref copy
        call operator=(t37, t36)
        t38 = load copy
        return t38
    elif:
        t39 = eq t2, 403 i32
    then t39:
        t40 = array "Forbidden"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        return t42
    elif:
        t43 = eq t2, 404 i32
    then t43:
        t44 = array "Not Found"
        declare copy String
        t45 = ref copy
        call operator=(t45, t44)
        t46 = load copy
        return t46
    elif:
        t47 = eq t2, 405 i32
    then t47:
        t48 = array "Method Not Allowed"
        declare copy String
        t49 = ref copy
        call operator=(t49, t48)
        t50 = load copy
        return t50
    elif:
        t51 = eq t2, 409 i32
    then t51:
        t52 = array "Conflict"
        declare copy String
        t53 = ref copy
        call operator=(t53, t52)
        t54 = load copy
        return t54
    elif:
        t55 = eq t2, 422 i32
    then t55:
        t56 = array "Unprocessable Entity"
        declare copy String
        t57 = ref copy
        call operator=(t57, t56)
        t58 = load copy
        return t58
    elif:
        t59 = eq t2, 500 i32
    then t59:
        t60 = array "Internal Server Error"
        declare copy String
        t61 = ref copy
        call operator=(t61, t60)
        t62 = load copy
        return t62
    elif:
        t63 = eq t2, 502 i32
    then t63:
        t64 = array "Bad Gateway"
        declare copy String
        t65 = ref copy
        call operator=(t65, t64)
        t66 = load copy
        return t66
    elif:
        t67 = eq t2, 503 i32
    then t67:
        t68 = array "Service Unavailable"
        declare copy String
        t69 = ref copy
        call operator=(t69, t68)
        t70 = load copy
        return t70
    elif:
        t71 = eq t2, 100 i32
    then t71:
        t72 = array "Continue"
        declare copy String
        t73 = ref copy
        call operator=(t73, t72)
        t74 = load copy
        return t74
    elif:
        t75 = eq t2, 101 i32
    then t75:
        t76 = array "Switching Protocols"
        declare copy String
        t77 = ref copy
        call operator=(t77, t76)
        t78 = load copy
        return t78
    end
    t79 = array "OK"
    declare copy String
    t80 = ref copy
    call operator=(t80, t79)
    t81 = load copy
    return t81
end
fn Response.bytes(self &Response) String:
    declare reason String
    t0 = load self
    t1 = ref t0
    t2 = call Response.reason(t1)
    reason = t2
    declare code i32
    t3 = load self
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = cast t5 to i32
    code = t6
    declare out String
    t7 = array "HTTP/1.1 "
    t8 = load code
    t9 = array " "
    t10 = ref reason
    t11 = call operator$(t10)
    t12 = array "\n"
    t13 = format "%s%d%s%s%s", t7, t8, t9, t11, t12
    declare copy String
    t14 = ref copy
    call operator=(t14, t13)
    t15 = load copy
    out = t15
    free t13
    declare typeLine String
    t16 = array "Content-Type: "
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = ref t18
    t20 = call operator$(t19)
    declare operator$.value String
    operator$.value = t20
    t21 = ref operator$.value
    t22 = call operator$(t21)
    t23 = array "\n"
    t24 = format "%s%s%s", t16, t22, t23
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    typeLine = t26
    free t24
    t27 = ref operator$.value
    t28 = cast t27 to &Array<char>
    call operator.clean(t28)
    declare lenLine String
    t29 = array "Content-Length: "
    t30 = load self
    t31 = attr t30, 2 i32
    t32 = attr t31, 1 i32
    t33 = load t32
    t34 = array "\n"
    t35 = format "%s%d%s", t29, t33, t34
    declare copy String
    t36 = ref copy
    call operator=(t36, t35)
    t37 = load copy
    lenLine = t37
    free t35
    t38 = ref out
    t39 = ref typeLine
    t40 = call operator$(t39)
    call String.join(t38, t40)
    t41 = ref out
    t42 = ref lenLine
    t43 = call operator$(t42)
    call String.join(t41, t43)
    t44 = load self
    t45 = attr t44, 3 i32
    t46 = attr t45, 1 i32
    t47 = load t46
    t48 = call Range.new(0 i32, t47)
    declare new.value Range
    new.value = t48
    t49 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t50 = ref i.index
        t51 = ref i
        t52 = call operator.in(t49, t50, t51)
    then t52:
        declare name String
        t53 = load self
        t54 = attr t53, 3 i32
        t55 = ref t54
        t56 = load i
        t57 = call operator[](t55, t56)
        t58 = load t57
        t59 = attr t57, 0 i32
        t60 = ref t59
        declare copy String
        t61 = ref copy
        call operator=(t61, t60)
        t62 = load copy
        name = t62
        declare value String
        t63 = load self
        t64 = attr t63, 3 i32
        t65 = ref t64
        t66 = load i
        t67 = call operator[](t65, t66)
        t68 = load t67
        t69 = attr t67, 1 i32
        t70 = ref t69
        declare copy String
        t71 = ref copy
        call operator=(t71, t70)
        t72 = load copy
        value = t72
        declare line String
        t73 = array ""
        t74 = ref name
        t75 = call operator$(t74)
        t76 = array ": "
        t77 = ref value
        t78 = call operator$(t77)
        t79 = array "\n"
        t80 = format "%s%s%s%s%s", t73, t75, t76, t78, t79
        declare copy String
        t81 = ref copy
        call operator=(t81, t80)
        t82 = load copy
        line = t82
        free t80
        t83 = ref out
        t84 = ref line
        t85 = call operator$(t84)
        call String.join(t83, t85)
        t86 = ref line
        t87 = cast t86 to &Array<char>
        call operator.clean(t87)
        t88 = ref value
        t89 = cast t88 to &Array<char>
        call operator.clean(t89)
        t90 = ref name
        t91 = cast t90 to &Array<char>
        call operator.clean(t91)
    end
    t92 = ref out
    t93 = array "Connection: close\n\n"
    call String.join(t92, t93)
    if:
        t94 = load self
        t95 = attr t94, 2 i32
        t96 = attr t95, 1 i32
        t97 = load t96
        t98 = gt t97, 0 i32
    then t98:
        t99 = ref out
        t100 = load self
        t101 = attr t100, 2 i32
        t102 = ref t101
        t103 = call operator$(t102)
        call String.join(t99, t103)
    end
    t104 = load out
    t105 = ref lenLine
    t106 = cast t105 to &Array<char>
    call operator.clean(t106)
    t107 = ref typeLine
    t108 = cast t107 to &Array<char>
    call operator.clean(t108)
    t109 = ref reason
    t110 = cast t109 to &Array<char>
    call operator.clean(t110)
    return t104
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
    return
end
fn has(wire &String, part i8[]) u1:
    t0 = load wire
    t1 = ref t0
    t2 = load part
    t3 = call String.find(t1, t2)
    t4 = ge t3, 0 i32
    return t4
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
    declare ok Response
    t17 = call Response.status(200 i32)
    declare status.value Response
    status.value = t17
    t18 = ref status.value
    t19 = array "ok"
    t20 = call String.new(t19)
    t21 = call Response.text(t18, t20)
    ok = t21
    t22 = attr status.value, 3 i32
    t23 = ref t22
    call operator.clean(t23)
    t24 = attr status.value, 2 i32
    t25 = ref t24
    t26 = cast t25 to &Array<char>
    call operator.clean(t26)
    declare w200 String
    t27 = ref ok
    t28 = call Response.bytes(t27)
    w200 = t28
    if:
        t29 = ref w200
        t30 = array "HTTP/1.1 200 OK"
        t31 = call has(t29, t30)
        t32 = not t31
    then t32:
        t33 = ref w200
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = attr ok, 3 i32
        t36 = ref t35
        call operator.clean(t36)
        t37 = attr ok, 2 i32
        t38 = ref t37
        t39 = cast t38 to &Array<char>
        call operator.clean(t39)
        t40 = ref os.argv
        call operator.clean(t40)
        return 1 i32
    end
    if:
        t41 = ref w200
        t42 = array "Content-Length: 2"
        t43 = call has(t41, t42)
        t44 = not t43
    then t44:
        t45 = ref w200
        t46 = cast t45 to &Array<char>
        call operator.clean(t46)
        t47 = attr ok, 3 i32
        t48 = ref t47
        call operator.clean(t48)
        t49 = attr ok, 2 i32
        t50 = ref t49
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        t52 = ref os.argv
        call operator.clean(t52)
        return 2 i32
    end
    declare nf Response
    t53 = call Response.status(404 i32)
    declare status.value Response
    status.value = t53
    t54 = ref status.value
    t55 = array "no"
    t56 = call String.new(t55)
    t57 = call Response.text(t54, t56)
    nf = t57
    t58 = attr status.value, 3 i32
    t59 = ref t58
    call operator.clean(t59)
    t60 = attr status.value, 2 i32
    t61 = ref t60
    t62 = cast t61 to &Array<char>
    call operator.clean(t62)
    declare w404 String
    t63 = ref nf
    t64 = call Response.bytes(t63)
    w404 = t64
    if:
        t65 = ref w404
        t66 = array "HTTP/1.1 404 Not Found"
        t67 = call has(t65, t66)
        t68 = not t67
    then t68:
        t69 = ref w404
        t70 = cast t69 to &Array<char>
        call operator.clean(t70)
        t71 = attr nf, 3 i32
        t72 = ref t71
        call operator.clean(t72)
        t73 = attr nf, 2 i32
        t74 = ref t73
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        t76 = ref w200
        t77 = cast t76 to &Array<char>
        call operator.clean(t77)
        t78 = attr ok, 3 i32
        t79 = ref t78
        call operator.clean(t79)
        t80 = attr ok, 2 i32
        t81 = ref t80
        t82 = cast t81 to &Array<char>
        call operator.clean(t82)
        t83 = ref os.argv
        call operator.clean(t83)
        return 3 i32
    end
    declare re Response
    t84 = call Response.status(302 i32)
    declare status.value Response
    status.value = t84
    t85 = ref status.value
    t86 = array "go"
    t87 = call String.new(t86)
    t88 = call Response.text(t85, t87)
    re = t88
    t89 = attr status.value, 3 i32
    t90 = ref t89
    call operator.clean(t90)
    t91 = attr status.value, 2 i32
    t92 = ref t91
    t93 = cast t92 to &Array<char>
    call operator.clean(t93)
    declare w302 String
    t94 = ref re
    t95 = call Response.bytes(t94)
    w302 = t95
    if:
        t96 = ref w302
        t97 = array "HTTP/1.1 302 Found"
        t98 = call has(t96, t97)
        t99 = not t98
    then t99:
        t100 = ref w302
        t101 = cast t100 to &Array<char>
        call operator.clean(t101)
        t102 = attr re, 3 i32
        t103 = ref t102
        call operator.clean(t103)
        t104 = attr re, 2 i32
        t105 = ref t104
        t106 = cast t105 to &Array<char>
        call operator.clean(t106)
        t107 = ref w404
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr nf, 3 i32
        t110 = ref t109
        call operator.clean(t110)
        t111 = attr nf, 2 i32
        t112 = ref t111
        t113 = cast t112 to &Array<char>
        call operator.clean(t113)
        t114 = ref w200
        t115 = cast t114 to &Array<char>
        call operator.clean(t115)
        t116 = attr ok, 3 i32
        t117 = ref t116
        call operator.clean(t117)
        t118 = attr ok, 2 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = ref os.argv
        call operator.clean(t121)
        return 4 i32
    end
    if:
        t122 = ref w302
        t123 = array "Connection: close"
        t124 = call has(t122, t123)
        t125 = not t124
    then t125:
        t126 = ref w302
        t127 = cast t126 to &Array<char>
        call operator.clean(t127)
        t128 = attr re, 3 i32
        t129 = ref t128
        call operator.clean(t129)
        t130 = attr re, 2 i32
        t131 = ref t130
        t132 = cast t131 to &Array<char>
        call operator.clean(t132)
        t133 = ref w404
        t134 = cast t133 to &Array<char>
        call operator.clean(t134)
        t135 = attr nf, 3 i32
        t136 = ref t135
        call operator.clean(t136)
        t137 = attr nf, 2 i32
        t138 = ref t137
        t139 = cast t138 to &Array<char>
        call operator.clean(t139)
        t140 = ref w200
        t141 = cast t140 to &Array<char>
        call operator.clean(t141)
        t142 = attr ok, 3 i32
        t143 = ref t142
        call operator.clean(t143)
        t144 = attr ok, 2 i32
        t145 = ref t144
        t146 = cast t145 to &Array<char>
        call operator.clean(t146)
        t147 = ref os.argv
        call operator.clean(t147)
        return 5 i32
    end
    t148 = array "ok\n"
    call io.out(t148)
    t149 = ref w302
    t150 = cast t149 to &Array<char>
    call operator.clean(t150)
    t151 = attr re, 3 i32
    t152 = ref t151
    call operator.clean(t152)
    t153 = attr re, 2 i32
    t154 = ref t153
    t155 = cast t154 to &Array<char>
    call operator.clean(t155)
    t156 = ref w404
    t157 = cast t156 to &Array<char>
    call operator.clean(t157)
    t158 = attr nf, 3 i32
    t159 = ref t158
    call operator.clean(t159)
    t160 = attr nf, 2 i32
    t161 = ref t160
    t162 = cast t161 to &Array<char>
    call operator.clean(t162)
    t163 = ref w200
    t164 = cast t163 to &Array<char>
    call operator.clean(t164)
    t165 = attr ok, 3 i32
    t166 = ref t165
    call operator.clean(t166)
    t167 = attr ok, 2 i32
    t168 = ref t167
    t169 = cast t168 to &Array<char>
    call operator.clean(t169)
    t170 = ref os.argv
    call operator.clean(t170)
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
    declare match.17408 HeapChunk[]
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
        match.17408 = t29
    end
    t30 = load match.17408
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
    declare match.18883 String[]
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
        match.18883 = t29
    end
    t30 = load match.18883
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23595 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23595 = t29
    end
    t30 = load match.23595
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Header>, index i32) &Header:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 003 — request: parse GET with query and body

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
struct Socket(fd i32)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Request>.pending()
struct Promise<Request>.ok(value Request)
struct Promise<Request>.fail(text String)
spec Promise<Request>(Promise<Request>.pending, Promise<Request>.ok, Promise<Request>.fail)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.lower(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    t4 = attr result, 1 i32
    t5 = load t4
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
        declare c i8
        t11 = attr result, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        c = t15
        if:
            t16 = load c
            t17 = ge t16, 65 i8
            t18 = load c
            t19 = le t18, 90 i8
            t20 = and t17, t19
        then t20:
            t21 = attr result, 0 i32
            t22 = load t21
            t23 = load i
            t24 = access t22, t23
            t25 = load c
            t26 = cast t25 to i32
            t27 = add t26, 32 i32
            t28 = cast t27 to i8
            t24 = t28
        end
    end
    t29 = load result
    return t29
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.trim(self &String) String:
    declare result String
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load result
        return t4
    end
    declare start i32
    start = 0 i32
    while:
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = lt t5, t8
    then t9:
        declare c i8
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load start
        t14 = access t12, t13
        t15 = load t14
        c = t15
        declare space u1
        t16 = load c
        t17 = eq t16, 32 i8
        t18 = load c
        t19 = eq t18, 9 i8
        t20 = or t17, t19
        t21 = load c
        t22 = eq t21, 10 i8
        t23 = or t20, t22
        t24 = load c
        t25 = eq t24, 13 i8
        t26 = or t23, t25
        space = t26
        if:
            t27 = load space
            t28 = not t27
        then t28:
            break
        end
        t29 = load start
        t30 = add t29, 1 i32
        start = t30
    end
    declare end i32
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    end = t33
    while:
        t34 = load end
        t35 = load start
        t36 = gt t34, t35
    then t36:
        declare c i8
        t37 = load self
        t38 = attr t37, 0 i32
        t39 = load t38
        t40 = load end
        t41 = sub t40, 1 i32
        t42 = access t39, t41
        t43 = load t42
        c = t43
        declare space u1
        t44 = load c
        t45 = eq t44, 32 i8
        t46 = load c
        t47 = eq t46, 9 i8
        t48 = or t45, t47
        t49 = load c
        t50 = eq t49, 10 i8
        t51 = or t48, t50
        t52 = load c
        t53 = eq t52, 13 i8
        t54 = or t51, t53
        space = t54
        if:
            t55 = load space
            t56 = not t55
        then t56:
            break
        end
        t57 = load end
        t58 = sub t57, 1 i32
        end = t58
    end
    t59 = load start
    t60 = load end
    t61 = call Range.new(t59, t60)
    declare new.value Range
    new.value = t61
    t62 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t63 = ref i.index
        t64 = ref i
        t65 = call operator.in(t62, t63, t64)
    then t65:
        t66 = ref result
        t67 = load self
        t68 = attr t67, 0 i32
        t69 = load t68
        t70 = load i
        t71 = access t69, t70
        t72 = load t71
        call String.push(t66, t72)
    end
    t73 = load result
    return t73
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Request.parse(raw String, socket Socket) Promise<Request>:
    declare end i32
    t0 = ref raw
    t1 = array "\n"
    t2 = call String.find(t0, t1)
    end = t2
    if:
        t3 = load end
        t4 = lt t3, 0 i32
    then t4:
        declare attr Promise<Request>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Request>.fail
        t8 = array "http: bad request line\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref raw
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        return t12
    end
    declare line String
    t15 = ref raw
    t16 = load end
    t17 = call String.substr(t15, 0 i32, t16)
    line = t17
    declare sp1 i32
    t18 = ref line
    t19 = array " "
    t20 = call String.find(t18, t19)
    sp1 = t20
    if:
        t21 = load sp1
        t22 = lt t21, 0 i32
    then t22:
        declare attr Promise<Request>
        t23 = attr attr, 0 i32
        t23 = 2 i32
        t24 = attr attr, 1 i32
        t25 = cast t24 to &Promise<Request>.fail
        t26 = array "http: missing method\n"
        declare copy String
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        t29 = attr t25, 0 i32
        t29 = t28
        t30 = load attr
        t31 = ref line
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = ref raw
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        return t30
    end
    declare rest String
    t35 = ref line
    t36 = load sp1
    t37 = add t36, 1 i32
    t38 = attr line, 1 i32
    t39 = load t38
    t40 = load sp1
    t41 = sub t39, t40
    t42 = sub t41, 1 i32
    t43 = call String.substr(t35, t37, t42)
    rest = t43
    declare sp2 i32
    t44 = ref rest
    t45 = array " "
    t46 = call String.find(t44, t45)
    sp2 = t46
    if:
        t47 = load sp2
        t48 = lt t47, 0 i32
    then t48:
        declare attr Promise<Request>
        t49 = attr attr, 0 i32
        t49 = 2 i32
        t50 = attr attr, 1 i32
        t51 = cast t50 to &Promise<Request>.fail
        t52 = array "http: missing path\n"
        declare copy String
        t53 = ref copy
        call operator=(t53, t52)
        t54 = load copy
        t55 = attr t51, 0 i32
        t55 = t54
        t56 = load attr
        t57 = ref rest
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
        t59 = ref line
        t60 = cast t59 to &Array<char>
        call operator.clean(t60)
        t61 = ref raw
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        return t56
    end
    declare method String
    t63 = ref line
    t64 = load sp1
    t65 = call String.substr(t63, 0 i32, t64)
    method = t65
    declare path String
    t66 = ref rest
    t67 = load sp2
    t68 = call String.substr(t66, 0 i32, t67)
    path = t68
    declare version String
    t69 = ref rest
    t70 = load sp2
    t71 = add t70, 1 i32
    t72 = attr rest, 1 i32
    t73 = load t72
    t74 = load sp2
    t75 = sub t73, t74
    t76 = sub t75, 1 i32
    t77 = call String.substr(t69, t71, t76)
    version = t77
    declare body String
    declare headers Array<Header>
    declare params Array<Header>
    declare sepMark String
    t78 = array "\n\n"
    declare copy String
    t79 = ref copy
    call operator=(t79, t78)
    t80 = load copy
    sepMark = t80
    declare sep i32
    t81 = ref raw
    t82 = ref sepMark
    t83 = call operator$(t82)
    t84 = call String.find(t81, t83)
    sep = t84
    if:
        t85 = load sep
        t86 = ge t85, 0 i32
    then t86:
        t87 = ref raw
        t88 = load sep
        t89 = add t88, 4 i32
        t90 = attr raw, 1 i32
        t91 = load t90
        t92 = load sep
        t93 = sub t91, t92
        t94 = sub t93, 4 i32
        t95 = call String.substr(t87, t89, t94)
        t96 = ref body
        t97 = cast t96 to &Array<char>
        call operator.clean(t97)
        body = t95
        declare i i32
        t98 = load end
        t99 = add t98, 2 i32
        i = t99
        while:
            t100 = load i
            t101 = load sep
            t102 = lt t100, t101
        then t102:
            declare lineEnd i32
            t103 = load i
            lineEnd = t103
            while:
                t104 = load lineEnd
                t105 = load sep
                t106 = lt t104, t105
                t107 = attr raw, 0 i32
                t108 = load t107
                t109 = load lineEnd
                t110 = access t108, t109
                t111 = load t110
                t112 = nq t111, 13 i8
                t113 = and t106, t112
            then t113:
                t114 = load lineEnd
                t115 = add t114, 1 i32
                lineEnd = t115
            end
            declare headerLine String
            t116 = ref raw
            t117 = load i
            t118 = load lineEnd
            t119 = load i
            t120 = sub t118, t119
            t121 = call String.substr(t116, t117, t120)
            headerLine = t121
            declare colon i32
            t122 = ref headerLine
            t123 = array ":"
            t124 = call String.find(t122, t123)
            colon = t124
            if:
                t125 = load colon
                t126 = gt t125, 0 i32
            then t126:
                declare name String
                t127 = ref headerLine
                t128 = load colon
                t129 = call String.substr(t127, 0 i32, t128)
                declare substr.value String
                substr.value = t129
                t130 = ref substr.value
                t131 = call String.trim(t130)
                declare trim.value String
                trim.value = t131
                t132 = ref trim.value
                t133 = call String.lower(t132)
                name = t133
                t134 = ref trim.value
                t135 = cast t134 to &Array<char>
                call operator.clean(t135)
                t136 = ref substr.value
                t137 = cast t136 to &Array<char>
                call operator.clean(t137)
                declare value String
                t138 = ref headerLine
                t139 = load colon
                t140 = add t139, 1 i32
                t141 = attr headerLine, 1 i32
                t142 = load t141
                t143 = load colon
                t144 = sub t142, t143
                t145 = sub t144, 1 i32
                t146 = call String.substr(t138, t140, t145)
                declare substr.value String
                substr.value = t146
                t147 = ref substr.value
                t148 = call String.trim(t147)
                value = t148
                t149 = ref substr.value
                t150 = cast t149 to &Array<char>
                call operator.clean(t150)
                t151 = ref headers
                declare attr Header
                t152 = ref name
                declare copy String
                t153 = ref copy
                call operator=(t153, t152)
                t154 = load copy
                t155 = attr attr, 0 i32
                t155 = t154
                t156 = ref value
                declare copy String
                t157 = ref copy
                call operator=(t157, t156)
                t158 = load copy
                t159 = attr attr, 1 i32
                t159 = t158
                t160 = load attr
                call Array<Header>.push(t151, t160)
                t161 = ref value
                t162 = cast t161 to &Array<char>
                call operator.clean(t162)
                t163 = ref name
                t164 = cast t163 to &Array<char>
                call operator.clean(t164)
            end
            if:
                t165 = load lineEnd
                t166 = add t165, 2 i32
                t167 = load sep
                t168 = le t166, t167
            then t168:
                t169 = load lineEnd
                t170 = add t169, 2 i32
                i = t170
            else:
                t171 = load sep
                i = t171
            end
            t172 = ref headerLine
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
        end
    end
    declare attr Promise<Request>
    t174 = attr attr, 0 i32
    t174 = 1 i32
    t175 = attr attr, 1 i32
    t176 = cast t175 to &Promise<Request>.ok
    declare attr Request
    t177 = ref method
    declare copy String
    t178 = ref copy
    call operator=(t178, t177)
    t179 = load copy
    t180 = attr attr, 0 i32
    t180 = t179
    t181 = ref path
    declare copy String
    t182 = ref copy
    call operator=(t182, t181)
    t183 = load copy
    t184 = attr attr, 1 i32
    t184 = t183
    t185 = ref version
    declare copy String
    t186 = ref copy
    call operator=(t186, t185)
    t187 = load copy
    t188 = attr attr, 2 i32
    t188 = t187
    t189 = ref body
    declare copy String
    t190 = ref copy
    call operator=(t190, t189)
    t191 = load copy
    t192 = attr attr, 3 i32
    t192 = t191
    t193 = load socket
    t194 = attr attr, 4 i32
    t194 = t193
    t195 = ref headers
    declare copy Array<Header>
    t196 = ref copy
    call operator=(t196, t195)
    t197 = load copy
    t198 = attr attr, 5 i32
    t198 = t197
    t199 = ref params
    declare copy Array<Header>
    t200 = ref copy
    call operator=(t200, t199)
    t201 = load copy
    t202 = attr attr, 6 i32
    t202 = t201
    t203 = load attr
    t204 = attr t176, 0 i32
    t204 = t203
    t205 = load attr
    t206 = ref sepMark
    t207 = cast t206 to &Array<char>
    call operator.clean(t207)
    t208 = ref params
    call operator.clean(t208)
    t209 = ref headers
    call operator.clean(t209)
    t210 = ref body
    t211 = cast t210 to &Array<char>
    call operator.clean(t211)
    t212 = ref version
    t213 = cast t212 to &Array<char>
    call operator.clean(t213)
    t214 = ref path
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    t216 = ref method
    t217 = cast t216 to &Array<char>
    call operator.clean(t217)
    t218 = ref rest
    t219 = cast t218 to &Array<char>
    call operator.clean(t219)
    t220 = ref line
    t221 = cast t220 to &Array<char>
    call operator.clean(t221)
    t222 = ref raw
    t223 = cast t222 to &Array<char>
    call operator.clean(t223)
    return t205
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
    declare sock Socket
    declare raw String
    t17 = array "GET /hi?x=1 HTTP/1.1\nHost: a\n\nbody"
    t18 = call String.new(t17)
    raw = t18
    t19 = ref raw
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = load sock
    t23 = call Request.parse(t21, t22)
    declare parse.value Promise<Request>
    parse.value = t23
    t24 = attr parse.value, 0 i32
    t25 = load t24
    if:
        t26 = eq t25, 1 i32
    then t26:
        t27 = attr parse.value, 1 i32
        t28 = cast t27 to &Promise<Request>.ok
        declare r &Request
        t29 = attr t28, 0 i32
        r = t29
        t30 = array ""
        t31 = load r
        t32 = attr t31, 0 i32
        t33 = ref t32
        t34 = call operator$(t33)
        t35 = array " "
        t36 = load r
        t37 = attr t36, 1 i32
        t38 = ref t37
        t39 = call operator$(t38)
        t40 = array " "
        t41 = load r
        t42 = attr t41, 2 i32
        t43 = ref t42
        t44 = call operator$(t43)
        t45 = array " "
        t46 = load r
        t47 = attr t46, 3 i32
        t48 = ref t47
        t49 = call operator$(t48)
        t50 = array "\n"
        t51 = format "%s%s%s%s%s%s%s%s%s", t30, t34, t35, t39, t40, t44, t45, t49, t50
        call io.out(t51)
        free t51
    elif:
        t52 = eq t25, 2 i32
    then t52:
        t53 = attr parse.value, 1 i32
        t54 = cast t53 to &Promise<Request>.fail
        declare _ &String
        t55 = attr t54, 0 i32
        _ = t55
        t56 = attr parse.value, 0 i32
        t57 = load t56
        if:
            t58 = eq t57, 1 i32
        then t58:
            t59 = attr parse.value, 1 i32
            t60 = cast t59 to &Promise<Request>.ok
            t61 = attr t60, 0 i32
            t62 = attr t61, 6 i32
            t63 = ref t62
            call operator.clean(t63)
            t64 = attr t61, 5 i32
            t65 = ref t64
            call operator.clean(t65)
            t66 = attr t61, 3 i32
            t67 = ref t66
            t68 = cast t67 to &Array<char>
            call operator.clean(t68)
            t69 = attr t61, 2 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
            t72 = attr t61, 1 i32
            t73 = ref t72
            t74 = cast t73 to &Array<char>
            call operator.clean(t74)
            t75 = attr t61, 0 i32
            t76 = ref t75
            t77 = cast t76 to &Array<char>
            call operator.clean(t77)
        elif:
            t78 = eq t57, 2 i32
        then t78:
            t79 = attr parse.value, 1 i32
            t80 = cast t79 to &Promise<Request>.fail
            t81 = attr t80, 0 i32
            t82 = ref t81
            t83 = cast t82 to &Array<char>
            call operator.clean(t83)
        end
        t84 = ref raw
        t85 = cast t84 to &Array<char>
        call operator.clean(t85)
        t86 = ref os.argv
        call operator.clean(t86)
        return 1 i32
    elif:
        t87 = eq t25, 0 i32
    then t87:
        t88 = attr parse.value, 0 i32
        t89 = load t88
        if:
            t90 = eq t89, 1 i32
        then t90:
            t91 = attr parse.value, 1 i32
            t92 = cast t91 to &Promise<Request>.ok
            t93 = attr t92, 0 i32
            t94 = attr t93, 6 i32
            t95 = ref t94
            call operator.clean(t95)
            t96 = attr t93, 5 i32
            t97 = ref t96
            call operator.clean(t97)
            t98 = attr t93, 3 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
            t101 = attr t93, 2 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
            t104 = attr t93, 1 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
            t107 = attr t93, 0 i32
            t108 = ref t107
            t109 = cast t108 to &Array<char>
            call operator.clean(t109)
        elif:
            t110 = eq t89, 2 i32
        then t110:
            t111 = attr parse.value, 1 i32
            t112 = cast t111 to &Promise<Request>.fail
            t113 = attr t112, 0 i32
            t114 = ref t113
            t115 = cast t114 to &Array<char>
            call operator.clean(t115)
        end
        t116 = ref raw
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = ref os.argv
        call operator.clean(t118)
        return 2 i32
    end
    t119 = attr parse.value, 0 i32
    t120 = load t119
    if:
        t121 = eq t120, 1 i32
    then t121:
        t122 = attr parse.value, 1 i32
        t123 = cast t122 to &Promise<Request>.ok
        t124 = attr t123, 0 i32
        t125 = attr t124, 6 i32
        t126 = ref t125
        call operator.clean(t126)
        t127 = attr t124, 5 i32
        t128 = ref t127
        call operator.clean(t128)
        t129 = attr t124, 3 i32
        t130 = ref t129
        t131 = cast t130 to &Array<char>
        call operator.clean(t131)
        t132 = attr t124, 2 i32
        t133 = ref t132
        t134 = cast t133 to &Array<char>
        call operator.clean(t134)
        t135 = attr t124, 1 i32
        t136 = ref t135
        t137 = cast t136 to &Array<char>
        call operator.clean(t137)
        t138 = attr t124, 0 i32
        t139 = ref t138
        t140 = cast t139 to &Array<char>
        call operator.clean(t140)
    elif:
        t141 = eq t120, 2 i32
    then t141:
        t142 = attr parse.value, 1 i32
        t143 = cast t142 to &Promise<Request>.fail
        t144 = attr t143, 0 i32
        t145 = ref t144
        t146 = cast t145 to &Array<char>
        call operator.clean(t146)
    end
    t147 = ref raw
    t148 = cast t147 to &Array<char>
    call operator.clean(t148)
    t149 = ref os.argv
    call operator.clean(t149)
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
    declare match.17353 HeapChunk[]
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
        match.17353 = t29
    end
    t30 = load match.17353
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
    declare match.18828 String[]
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
        match.18828 = t29
    end
    t30 = load match.18828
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23540 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23540 = t29
    end
    t30 = load match.23540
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 004 — request: parse POST body after headers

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
struct Socket(fd i32)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Request>.pending()
struct Promise<Request>.ok(value Request)
struct Promise<Request>.fail(text String)
spec Promise<Request>(Promise<Request>.pending, Promise<Request>.ok, Promise<Request>.fail)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.lower(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    t4 = attr result, 1 i32
    t5 = load t4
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
        declare c i8
        t11 = attr result, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        c = t15
        if:
            t16 = load c
            t17 = ge t16, 65 i8
            t18 = load c
            t19 = le t18, 90 i8
            t20 = and t17, t19
        then t20:
            t21 = attr result, 0 i32
            t22 = load t21
            t23 = load i
            t24 = access t22, t23
            t25 = load c
            t26 = cast t25 to i32
            t27 = add t26, 32 i32
            t28 = cast t27 to i8
            t24 = t28
        end
    end
    t29 = load result
    return t29
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.trim(self &String) String:
    declare result String
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load result
        return t4
    end
    declare start i32
    start = 0 i32
    while:
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = lt t5, t8
    then t9:
        declare c i8
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load start
        t14 = access t12, t13
        t15 = load t14
        c = t15
        declare space u1
        t16 = load c
        t17 = eq t16, 32 i8
        t18 = load c
        t19 = eq t18, 9 i8
        t20 = or t17, t19
        t21 = load c
        t22 = eq t21, 10 i8
        t23 = or t20, t22
        t24 = load c
        t25 = eq t24, 13 i8
        t26 = or t23, t25
        space = t26
        if:
            t27 = load space
            t28 = not t27
        then t28:
            break
        end
        t29 = load start
        t30 = add t29, 1 i32
        start = t30
    end
    declare end i32
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    end = t33
    while:
        t34 = load end
        t35 = load start
        t36 = gt t34, t35
    then t36:
        declare c i8
        t37 = load self
        t38 = attr t37, 0 i32
        t39 = load t38
        t40 = load end
        t41 = sub t40, 1 i32
        t42 = access t39, t41
        t43 = load t42
        c = t43
        declare space u1
        t44 = load c
        t45 = eq t44, 32 i8
        t46 = load c
        t47 = eq t46, 9 i8
        t48 = or t45, t47
        t49 = load c
        t50 = eq t49, 10 i8
        t51 = or t48, t50
        t52 = load c
        t53 = eq t52, 13 i8
        t54 = or t51, t53
        space = t54
        if:
            t55 = load space
            t56 = not t55
        then t56:
            break
        end
        t57 = load end
        t58 = sub t57, 1 i32
        end = t58
    end
    t59 = load start
    t60 = load end
    t61 = call Range.new(t59, t60)
    declare new.value Range
    new.value = t61
    t62 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t63 = ref i.index
        t64 = ref i
        t65 = call operator.in(t62, t63, t64)
    then t65:
        t66 = ref result
        t67 = load self
        t68 = attr t67, 0 i32
        t69 = load t68
        t70 = load i
        t71 = access t69, t70
        t72 = load t71
        call String.push(t66, t72)
    end
    t73 = load result
    return t73
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Request.parse(raw String, socket Socket) Promise<Request>:
    declare end i32
    t0 = ref raw
    t1 = array "\n"
    t2 = call String.find(t0, t1)
    end = t2
    if:
        t3 = load end
        t4 = lt t3, 0 i32
    then t4:
        declare attr Promise<Request>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Request>.fail
        t8 = array "http: bad request line\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref raw
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        return t12
    end
    declare line String
    t15 = ref raw
    t16 = load end
    t17 = call String.substr(t15, 0 i32, t16)
    line = t17
    declare sp1 i32
    t18 = ref line
    t19 = array " "
    t20 = call String.find(t18, t19)
    sp1 = t20
    if:
        t21 = load sp1
        t22 = lt t21, 0 i32
    then t22:
        declare attr Promise<Request>
        t23 = attr attr, 0 i32
        t23 = 2 i32
        t24 = attr attr, 1 i32
        t25 = cast t24 to &Promise<Request>.fail
        t26 = array "http: missing method\n"
        declare copy String
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        t29 = attr t25, 0 i32
        t29 = t28
        t30 = load attr
        t31 = ref line
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = ref raw
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        return t30
    end
    declare rest String
    t35 = ref line
    t36 = load sp1
    t37 = add t36, 1 i32
    t38 = attr line, 1 i32
    t39 = load t38
    t40 = load sp1
    t41 = sub t39, t40
    t42 = sub t41, 1 i32
    t43 = call String.substr(t35, t37, t42)
    rest = t43
    declare sp2 i32
    t44 = ref rest
    t45 = array " "
    t46 = call String.find(t44, t45)
    sp2 = t46
    if:
        t47 = load sp2
        t48 = lt t47, 0 i32
    then t48:
        declare attr Promise<Request>
        t49 = attr attr, 0 i32
        t49 = 2 i32
        t50 = attr attr, 1 i32
        t51 = cast t50 to &Promise<Request>.fail
        t52 = array "http: missing path\n"
        declare copy String
        t53 = ref copy
        call operator=(t53, t52)
        t54 = load copy
        t55 = attr t51, 0 i32
        t55 = t54
        t56 = load attr
        t57 = ref rest
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
        t59 = ref line
        t60 = cast t59 to &Array<char>
        call operator.clean(t60)
        t61 = ref raw
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        return t56
    end
    declare method String
    t63 = ref line
    t64 = load sp1
    t65 = call String.substr(t63, 0 i32, t64)
    method = t65
    declare path String
    t66 = ref rest
    t67 = load sp2
    t68 = call String.substr(t66, 0 i32, t67)
    path = t68
    declare version String
    t69 = ref rest
    t70 = load sp2
    t71 = add t70, 1 i32
    t72 = attr rest, 1 i32
    t73 = load t72
    t74 = load sp2
    t75 = sub t73, t74
    t76 = sub t75, 1 i32
    t77 = call String.substr(t69, t71, t76)
    version = t77
    declare body String
    declare headers Array<Header>
    declare params Array<Header>
    declare sepMark String
    t78 = array "\n\n"
    declare copy String
    t79 = ref copy
    call operator=(t79, t78)
    t80 = load copy
    sepMark = t80
    declare sep i32
    t81 = ref raw
    t82 = ref sepMark
    t83 = call operator$(t82)
    t84 = call String.find(t81, t83)
    sep = t84
    if:
        t85 = load sep
        t86 = ge t85, 0 i32
    then t86:
        t87 = ref raw
        t88 = load sep
        t89 = add t88, 4 i32
        t90 = attr raw, 1 i32
        t91 = load t90
        t92 = load sep
        t93 = sub t91, t92
        t94 = sub t93, 4 i32
        t95 = call String.substr(t87, t89, t94)
        t96 = ref body
        t97 = cast t96 to &Array<char>
        call operator.clean(t97)
        body = t95
        declare i i32
        t98 = load end
        t99 = add t98, 2 i32
        i = t99
        while:
            t100 = load i
            t101 = load sep
            t102 = lt t100, t101
        then t102:
            declare lineEnd i32
            t103 = load i
            lineEnd = t103
            while:
                t104 = load lineEnd
                t105 = load sep
                t106 = lt t104, t105
                t107 = attr raw, 0 i32
                t108 = load t107
                t109 = load lineEnd
                t110 = access t108, t109
                t111 = load t110
                t112 = nq t111, 13 i8
                t113 = and t106, t112
            then t113:
                t114 = load lineEnd
                t115 = add t114, 1 i32
                lineEnd = t115
            end
            declare headerLine String
            t116 = ref raw
            t117 = load i
            t118 = load lineEnd
            t119 = load i
            t120 = sub t118, t119
            t121 = call String.substr(t116, t117, t120)
            headerLine = t121
            declare colon i32
            t122 = ref headerLine
            t123 = array ":"
            t124 = call String.find(t122, t123)
            colon = t124
            if:
                t125 = load colon
                t126 = gt t125, 0 i32
            then t126:
                declare name String
                t127 = ref headerLine
                t128 = load colon
                t129 = call String.substr(t127, 0 i32, t128)
                declare substr.value String
                substr.value = t129
                t130 = ref substr.value
                t131 = call String.trim(t130)
                declare trim.value String
                trim.value = t131
                t132 = ref trim.value
                t133 = call String.lower(t132)
                name = t133
                t134 = ref trim.value
                t135 = cast t134 to &Array<char>
                call operator.clean(t135)
                t136 = ref substr.value
                t137 = cast t136 to &Array<char>
                call operator.clean(t137)
                declare value String
                t138 = ref headerLine
                t139 = load colon
                t140 = add t139, 1 i32
                t141 = attr headerLine, 1 i32
                t142 = load t141
                t143 = load colon
                t144 = sub t142, t143
                t145 = sub t144, 1 i32
                t146 = call String.substr(t138, t140, t145)
                declare substr.value String
                substr.value = t146
                t147 = ref substr.value
                t148 = call String.trim(t147)
                value = t148
                t149 = ref substr.value
                t150 = cast t149 to &Array<char>
                call operator.clean(t150)
                t151 = ref headers
                declare attr Header
                t152 = ref name
                declare copy String
                t153 = ref copy
                call operator=(t153, t152)
                t154 = load copy
                t155 = attr attr, 0 i32
                t155 = t154
                t156 = ref value
                declare copy String
                t157 = ref copy
                call operator=(t157, t156)
                t158 = load copy
                t159 = attr attr, 1 i32
                t159 = t158
                t160 = load attr
                call Array<Header>.push(t151, t160)
                t161 = ref value
                t162 = cast t161 to &Array<char>
                call operator.clean(t162)
                t163 = ref name
                t164 = cast t163 to &Array<char>
                call operator.clean(t164)
            end
            if:
                t165 = load lineEnd
                t166 = add t165, 2 i32
                t167 = load sep
                t168 = le t166, t167
            then t168:
                t169 = load lineEnd
                t170 = add t169, 2 i32
                i = t170
            else:
                t171 = load sep
                i = t171
            end
            t172 = ref headerLine
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
        end
    end
    declare attr Promise<Request>
    t174 = attr attr, 0 i32
    t174 = 1 i32
    t175 = attr attr, 1 i32
    t176 = cast t175 to &Promise<Request>.ok
    declare attr Request
    t177 = ref method
    declare copy String
    t178 = ref copy
    call operator=(t178, t177)
    t179 = load copy
    t180 = attr attr, 0 i32
    t180 = t179
    t181 = ref path
    declare copy String
    t182 = ref copy
    call operator=(t182, t181)
    t183 = load copy
    t184 = attr attr, 1 i32
    t184 = t183
    t185 = ref version
    declare copy String
    t186 = ref copy
    call operator=(t186, t185)
    t187 = load copy
    t188 = attr attr, 2 i32
    t188 = t187
    t189 = ref body
    declare copy String
    t190 = ref copy
    call operator=(t190, t189)
    t191 = load copy
    t192 = attr attr, 3 i32
    t192 = t191
    t193 = load socket
    t194 = attr attr, 4 i32
    t194 = t193
    t195 = ref headers
    declare copy Array<Header>
    t196 = ref copy
    call operator=(t196, t195)
    t197 = load copy
    t198 = attr attr, 5 i32
    t198 = t197
    t199 = ref params
    declare copy Array<Header>
    t200 = ref copy
    call operator=(t200, t199)
    t201 = load copy
    t202 = attr attr, 6 i32
    t202 = t201
    t203 = load attr
    t204 = attr t176, 0 i32
    t204 = t203
    t205 = load attr
    t206 = ref sepMark
    t207 = cast t206 to &Array<char>
    call operator.clean(t207)
    t208 = ref params
    call operator.clean(t208)
    t209 = ref headers
    call operator.clean(t209)
    t210 = ref body
    t211 = cast t210 to &Array<char>
    call operator.clean(t211)
    t212 = ref version
    t213 = cast t212 to &Array<char>
    call operator.clean(t213)
    t214 = ref path
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    t216 = ref method
    t217 = cast t216 to &Array<char>
    call operator.clean(t217)
    t218 = ref rest
    t219 = cast t218 to &Array<char>
    call operator.clean(t219)
    t220 = ref line
    t221 = cast t220 to &Array<char>
    call operator.clean(t221)
    t222 = ref raw
    t223 = cast t222 to &Array<char>
    call operator.clean(t223)
    return t205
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
    declare sock Socket
    declare raw String
    t17 = array "POST /book HTTP/1.1\nContent-Length: 8\n\nname=ada"
    t18 = call String.new(t17)
    raw = t18
    t19 = ref raw
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = load sock
    t23 = call Request.parse(t21, t22)
    declare parse.value Promise<Request>
    parse.value = t23
    t24 = attr parse.value, 0 i32
    t25 = load t24
    if:
        t26 = eq t25, 1 i32
    then t26:
        t27 = attr parse.value, 1 i32
        t28 = cast t27 to &Promise<Request>.ok
        declare r &Request
        t29 = attr t28, 0 i32
        r = t29
        t30 = array ""
        t31 = load r
        t32 = attr t31, 0 i32
        t33 = ref t32
        t34 = call operator$(t33)
        t35 = array " "
        t36 = load r
        t37 = attr t36, 1 i32
        t38 = ref t37
        t39 = call operator$(t38)
        t40 = array " "
        t41 = load r
        t42 = attr t41, 3 i32
        t43 = ref t42
        t44 = call operator$(t43)
        t45 = array "\n"
        t46 = format "%s%s%s%s%s%s%s", t30, t34, t35, t39, t40, t44, t45
        call io.out(t46)
        free t46
    elif:
        t47 = eq t25, 2 i32
    then t47:
        t48 = attr parse.value, 1 i32
        t49 = cast t48 to &Promise<Request>.fail
        declare _ &String
        t50 = attr t49, 0 i32
        _ = t50
        t51 = attr parse.value, 0 i32
        t52 = load t51
        if:
            t53 = eq t52, 1 i32
        then t53:
            t54 = attr parse.value, 1 i32
            t55 = cast t54 to &Promise<Request>.ok
            t56 = attr t55, 0 i32
            t57 = attr t56, 6 i32
            t58 = ref t57
            call operator.clean(t58)
            t59 = attr t56, 5 i32
            t60 = ref t59
            call operator.clean(t60)
            t61 = attr t56, 3 i32
            t62 = ref t61
            t63 = cast t62 to &Array<char>
            call operator.clean(t63)
            t64 = attr t56, 2 i32
            t65 = ref t64
            t66 = cast t65 to &Array<char>
            call operator.clean(t66)
            t67 = attr t56, 1 i32
            t68 = ref t67
            t69 = cast t68 to &Array<char>
            call operator.clean(t69)
            t70 = attr t56, 0 i32
            t71 = ref t70
            t72 = cast t71 to &Array<char>
            call operator.clean(t72)
        elif:
            t73 = eq t52, 2 i32
        then t73:
            t74 = attr parse.value, 1 i32
            t75 = cast t74 to &Promise<Request>.fail
            t76 = attr t75, 0 i32
            t77 = ref t76
            t78 = cast t77 to &Array<char>
            call operator.clean(t78)
        end
        t79 = ref raw
        t80 = cast t79 to &Array<char>
        call operator.clean(t80)
        t81 = ref os.argv
        call operator.clean(t81)
        return 1 i32
    elif:
        t82 = eq t25, 0 i32
    then t82:
        t83 = attr parse.value, 0 i32
        t84 = load t83
        if:
            t85 = eq t84, 1 i32
        then t85:
            t86 = attr parse.value, 1 i32
            t87 = cast t86 to &Promise<Request>.ok
            t88 = attr t87, 0 i32
            t89 = attr t88, 6 i32
            t90 = ref t89
            call operator.clean(t90)
            t91 = attr t88, 5 i32
            t92 = ref t91
            call operator.clean(t92)
            t93 = attr t88, 3 i32
            t94 = ref t93
            t95 = cast t94 to &Array<char>
            call operator.clean(t95)
            t96 = attr t88, 2 i32
            t97 = ref t96
            t98 = cast t97 to &Array<char>
            call operator.clean(t98)
            t99 = attr t88, 1 i32
            t100 = ref t99
            t101 = cast t100 to &Array<char>
            call operator.clean(t101)
            t102 = attr t88, 0 i32
            t103 = ref t102
            t104 = cast t103 to &Array<char>
            call operator.clean(t104)
        elif:
            t105 = eq t84, 2 i32
        then t105:
            t106 = attr parse.value, 1 i32
            t107 = cast t106 to &Promise<Request>.fail
            t108 = attr t107, 0 i32
            t109 = ref t108
            t110 = cast t109 to &Array<char>
            call operator.clean(t110)
        end
        t111 = ref raw
        t112 = cast t111 to &Array<char>
        call operator.clean(t112)
        t113 = ref os.argv
        call operator.clean(t113)
        return 2 i32
    end
    t114 = attr parse.value, 0 i32
    t115 = load t114
    if:
        t116 = eq t115, 1 i32
    then t116:
        t117 = attr parse.value, 1 i32
        t118 = cast t117 to &Promise<Request>.ok
        t119 = attr t118, 0 i32
        t120 = attr t119, 6 i32
        t121 = ref t120
        call operator.clean(t121)
        t122 = attr t119, 5 i32
        t123 = ref t122
        call operator.clean(t123)
        t124 = attr t119, 3 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr t119, 2 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        t130 = attr t119, 1 i32
        t131 = ref t130
        t132 = cast t131 to &Array<char>
        call operator.clean(t132)
        t133 = attr t119, 0 i32
        t134 = ref t133
        t135 = cast t134 to &Array<char>
        call operator.clean(t135)
    elif:
        t136 = eq t115, 2 i32
    then t136:
        t137 = attr parse.value, 1 i32
        t138 = cast t137 to &Promise<Request>.fail
        t139 = attr t138, 0 i32
        t140 = ref t139
        t141 = cast t140 to &Array<char>
        call operator.clean(t141)
    end
    t142 = ref raw
    t143 = cast t142 to &Array<char>
    call operator.clean(t143)
    t144 = ref os.argv
    call operator.clean(t144)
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
    declare match.17348 HeapChunk[]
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
        match.17348 = t29
    end
    t30 = load match.17348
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
    declare match.18823 String[]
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
        match.18823 = t29
    end
    t30 = load match.18823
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23535 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23535 = t29
    end
    t30 = load match.23535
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 005 — request: reject bad request line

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
struct Socket(fd i32)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Request>.pending()
struct Promise<Request>.ok(value Request)
struct Promise<Request>.fail(text String)
spec Promise<Request>(Promise<Request>.pending, Promise<Request>.ok, Promise<Request>.fail)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.lower(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    t4 = attr result, 1 i32
    t5 = load t4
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
        declare c i8
        t11 = attr result, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        c = t15
        if:
            t16 = load c
            t17 = ge t16, 65 i8
            t18 = load c
            t19 = le t18, 90 i8
            t20 = and t17, t19
        then t20:
            t21 = attr result, 0 i32
            t22 = load t21
            t23 = load i
            t24 = access t22, t23
            t25 = load c
            t26 = cast t25 to i32
            t27 = add t26, 32 i32
            t28 = cast t27 to i8
            t24 = t28
        end
    end
    t29 = load result
    return t29
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.trim(self &String) String:
    declare result String
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load result
        return t4
    end
    declare start i32
    start = 0 i32
    while:
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = lt t5, t8
    then t9:
        declare c i8
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load start
        t14 = access t12, t13
        t15 = load t14
        c = t15
        declare space u1
        t16 = load c
        t17 = eq t16, 32 i8
        t18 = load c
        t19 = eq t18, 9 i8
        t20 = or t17, t19
        t21 = load c
        t22 = eq t21, 10 i8
        t23 = or t20, t22
        t24 = load c
        t25 = eq t24, 13 i8
        t26 = or t23, t25
        space = t26
        if:
            t27 = load space
            t28 = not t27
        then t28:
            break
        end
        t29 = load start
        t30 = add t29, 1 i32
        start = t30
    end
    declare end i32
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    end = t33
    while:
        t34 = load end
        t35 = load start
        t36 = gt t34, t35
    then t36:
        declare c i8
        t37 = load self
        t38 = attr t37, 0 i32
        t39 = load t38
        t40 = load end
        t41 = sub t40, 1 i32
        t42 = access t39, t41
        t43 = load t42
        c = t43
        declare space u1
        t44 = load c
        t45 = eq t44, 32 i8
        t46 = load c
        t47 = eq t46, 9 i8
        t48 = or t45, t47
        t49 = load c
        t50 = eq t49, 10 i8
        t51 = or t48, t50
        t52 = load c
        t53 = eq t52, 13 i8
        t54 = or t51, t53
        space = t54
        if:
            t55 = load space
            t56 = not t55
        then t56:
            break
        end
        t57 = load end
        t58 = sub t57, 1 i32
        end = t58
    end
    t59 = load start
    t60 = load end
    t61 = call Range.new(t59, t60)
    declare new.value Range
    new.value = t61
    t62 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t63 = ref i.index
        t64 = ref i
        t65 = call operator.in(t62, t63, t64)
    then t65:
        t66 = ref result
        t67 = load self
        t68 = attr t67, 0 i32
        t69 = load t68
        t70 = load i
        t71 = access t69, t70
        t72 = load t71
        call String.push(t66, t72)
    end
    t73 = load result
    return t73
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Request.parse(raw String, socket Socket) Promise<Request>:
    declare end i32
    t0 = ref raw
    t1 = array "\n"
    t2 = call String.find(t0, t1)
    end = t2
    if:
        t3 = load end
        t4 = lt t3, 0 i32
    then t4:
        declare attr Promise<Request>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Request>.fail
        t8 = array "http: bad request line\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref raw
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        return t12
    end
    declare line String
    t15 = ref raw
    t16 = load end
    t17 = call String.substr(t15, 0 i32, t16)
    line = t17
    declare sp1 i32
    t18 = ref line
    t19 = array " "
    t20 = call String.find(t18, t19)
    sp1 = t20
    if:
        t21 = load sp1
        t22 = lt t21, 0 i32
    then t22:
        declare attr Promise<Request>
        t23 = attr attr, 0 i32
        t23 = 2 i32
        t24 = attr attr, 1 i32
        t25 = cast t24 to &Promise<Request>.fail
        t26 = array "http: missing method\n"
        declare copy String
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        t29 = attr t25, 0 i32
        t29 = t28
        t30 = load attr
        t31 = ref line
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = ref raw
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        return t30
    end
    declare rest String
    t35 = ref line
    t36 = load sp1
    t37 = add t36, 1 i32
    t38 = attr line, 1 i32
    t39 = load t38
    t40 = load sp1
    t41 = sub t39, t40
    t42 = sub t41, 1 i32
    t43 = call String.substr(t35, t37, t42)
    rest = t43
    declare sp2 i32
    t44 = ref rest
    t45 = array " "
    t46 = call String.find(t44, t45)
    sp2 = t46
    if:
        t47 = load sp2
        t48 = lt t47, 0 i32
    then t48:
        declare attr Promise<Request>
        t49 = attr attr, 0 i32
        t49 = 2 i32
        t50 = attr attr, 1 i32
        t51 = cast t50 to &Promise<Request>.fail
        t52 = array "http: missing path\n"
        declare copy String
        t53 = ref copy
        call operator=(t53, t52)
        t54 = load copy
        t55 = attr t51, 0 i32
        t55 = t54
        t56 = load attr
        t57 = ref rest
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
        t59 = ref line
        t60 = cast t59 to &Array<char>
        call operator.clean(t60)
        t61 = ref raw
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        return t56
    end
    declare method String
    t63 = ref line
    t64 = load sp1
    t65 = call String.substr(t63, 0 i32, t64)
    method = t65
    declare path String
    t66 = ref rest
    t67 = load sp2
    t68 = call String.substr(t66, 0 i32, t67)
    path = t68
    declare version String
    t69 = ref rest
    t70 = load sp2
    t71 = add t70, 1 i32
    t72 = attr rest, 1 i32
    t73 = load t72
    t74 = load sp2
    t75 = sub t73, t74
    t76 = sub t75, 1 i32
    t77 = call String.substr(t69, t71, t76)
    version = t77
    declare body String
    declare headers Array<Header>
    declare params Array<Header>
    declare sepMark String
    t78 = array "\n\n"
    declare copy String
    t79 = ref copy
    call operator=(t79, t78)
    t80 = load copy
    sepMark = t80
    declare sep i32
    t81 = ref raw
    t82 = ref sepMark
    t83 = call operator$(t82)
    t84 = call String.find(t81, t83)
    sep = t84
    if:
        t85 = load sep
        t86 = ge t85, 0 i32
    then t86:
        t87 = ref raw
        t88 = load sep
        t89 = add t88, 4 i32
        t90 = attr raw, 1 i32
        t91 = load t90
        t92 = load sep
        t93 = sub t91, t92
        t94 = sub t93, 4 i32
        t95 = call String.substr(t87, t89, t94)
        t96 = ref body
        t97 = cast t96 to &Array<char>
        call operator.clean(t97)
        body = t95
        declare i i32
        t98 = load end
        t99 = add t98, 2 i32
        i = t99
        while:
            t100 = load i
            t101 = load sep
            t102 = lt t100, t101
        then t102:
            declare lineEnd i32
            t103 = load i
            lineEnd = t103
            while:
                t104 = load lineEnd
                t105 = load sep
                t106 = lt t104, t105
                t107 = attr raw, 0 i32
                t108 = load t107
                t109 = load lineEnd
                t110 = access t108, t109
                t111 = load t110
                t112 = nq t111, 13 i8
                t113 = and t106, t112
            then t113:
                t114 = load lineEnd
                t115 = add t114, 1 i32
                lineEnd = t115
            end
            declare headerLine String
            t116 = ref raw
            t117 = load i
            t118 = load lineEnd
            t119 = load i
            t120 = sub t118, t119
            t121 = call String.substr(t116, t117, t120)
            headerLine = t121
            declare colon i32
            t122 = ref headerLine
            t123 = array ":"
            t124 = call String.find(t122, t123)
            colon = t124
            if:
                t125 = load colon
                t126 = gt t125, 0 i32
            then t126:
                declare name String
                t127 = ref headerLine
                t128 = load colon
                t129 = call String.substr(t127, 0 i32, t128)
                declare substr.value String
                substr.value = t129
                t130 = ref substr.value
                t131 = call String.trim(t130)
                declare trim.value String
                trim.value = t131
                t132 = ref trim.value
                t133 = call String.lower(t132)
                name = t133
                t134 = ref trim.value
                t135 = cast t134 to &Array<char>
                call operator.clean(t135)
                t136 = ref substr.value
                t137 = cast t136 to &Array<char>
                call operator.clean(t137)
                declare value String
                t138 = ref headerLine
                t139 = load colon
                t140 = add t139, 1 i32
                t141 = attr headerLine, 1 i32
                t142 = load t141
                t143 = load colon
                t144 = sub t142, t143
                t145 = sub t144, 1 i32
                t146 = call String.substr(t138, t140, t145)
                declare substr.value String
                substr.value = t146
                t147 = ref substr.value
                t148 = call String.trim(t147)
                value = t148
                t149 = ref substr.value
                t150 = cast t149 to &Array<char>
                call operator.clean(t150)
                t151 = ref headers
                declare attr Header
                t152 = ref name
                declare copy String
                t153 = ref copy
                call operator=(t153, t152)
                t154 = load copy
                t155 = attr attr, 0 i32
                t155 = t154
                t156 = ref value
                declare copy String
                t157 = ref copy
                call operator=(t157, t156)
                t158 = load copy
                t159 = attr attr, 1 i32
                t159 = t158
                t160 = load attr
                call Array<Header>.push(t151, t160)
                t161 = ref value
                t162 = cast t161 to &Array<char>
                call operator.clean(t162)
                t163 = ref name
                t164 = cast t163 to &Array<char>
                call operator.clean(t164)
            end
            if:
                t165 = load lineEnd
                t166 = add t165, 2 i32
                t167 = load sep
                t168 = le t166, t167
            then t168:
                t169 = load lineEnd
                t170 = add t169, 2 i32
                i = t170
            else:
                t171 = load sep
                i = t171
            end
            t172 = ref headerLine
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
        end
    end
    declare attr Promise<Request>
    t174 = attr attr, 0 i32
    t174 = 1 i32
    t175 = attr attr, 1 i32
    t176 = cast t175 to &Promise<Request>.ok
    declare attr Request
    t177 = ref method
    declare copy String
    t178 = ref copy
    call operator=(t178, t177)
    t179 = load copy
    t180 = attr attr, 0 i32
    t180 = t179
    t181 = ref path
    declare copy String
    t182 = ref copy
    call operator=(t182, t181)
    t183 = load copy
    t184 = attr attr, 1 i32
    t184 = t183
    t185 = ref version
    declare copy String
    t186 = ref copy
    call operator=(t186, t185)
    t187 = load copy
    t188 = attr attr, 2 i32
    t188 = t187
    t189 = ref body
    declare copy String
    t190 = ref copy
    call operator=(t190, t189)
    t191 = load copy
    t192 = attr attr, 3 i32
    t192 = t191
    t193 = load socket
    t194 = attr attr, 4 i32
    t194 = t193
    t195 = ref headers
    declare copy Array<Header>
    t196 = ref copy
    call operator=(t196, t195)
    t197 = load copy
    t198 = attr attr, 5 i32
    t198 = t197
    t199 = ref params
    declare copy Array<Header>
    t200 = ref copy
    call operator=(t200, t199)
    t201 = load copy
    t202 = attr attr, 6 i32
    t202 = t201
    t203 = load attr
    t204 = attr t176, 0 i32
    t204 = t203
    t205 = load attr
    t206 = ref sepMark
    t207 = cast t206 to &Array<char>
    call operator.clean(t207)
    t208 = ref params
    call operator.clean(t208)
    t209 = ref headers
    call operator.clean(t209)
    t210 = ref body
    t211 = cast t210 to &Array<char>
    call operator.clean(t211)
    t212 = ref version
    t213 = cast t212 to &Array<char>
    call operator.clean(t213)
    t214 = ref path
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    t216 = ref method
    t217 = cast t216 to &Array<char>
    call operator.clean(t217)
    t218 = ref rest
    t219 = cast t218 to &Array<char>
    call operator.clean(t219)
    t220 = ref line
    t221 = cast t220 to &Array<char>
    call operator.clean(t221)
    t222 = ref raw
    t223 = cast t222 to &Array<char>
    call operator.clean(t223)
    return t205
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
    declare sock Socket
    declare raw String
    t17 = array "NOTAVALID\n\n"
    t18 = call String.new(t17)
    raw = t18
    t19 = ref raw
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = load sock
    t23 = call Request.parse(t21, t22)
    declare parse.value Promise<Request>
    parse.value = t23
    t24 = attr parse.value, 0 i32
    t25 = load t24
    if:
        t26 = eq t25, 1 i32
    then t26:
        t27 = attr parse.value, 1 i32
        t28 = cast t27 to &Promise<Request>.ok
        declare _ &Request
        t29 = attr t28, 0 i32
        _ = t29
        t30 = attr parse.value, 0 i32
        t31 = load t30
        if:
            t32 = eq t31, 1 i32
        then t32:
            t33 = attr parse.value, 1 i32
            t34 = cast t33 to &Promise<Request>.ok
            t35 = attr t34, 0 i32
            t36 = attr t35, 6 i32
            t37 = ref t36
            call operator.clean(t37)
            t38 = attr t35, 5 i32
            t39 = ref t38
            call operator.clean(t39)
            t40 = attr t35, 3 i32
            t41 = ref t40
            t42 = cast t41 to &Array<char>
            call operator.clean(t42)
            t43 = attr t35, 2 i32
            t44 = ref t43
            t45 = cast t44 to &Array<char>
            call operator.clean(t45)
            t46 = attr t35, 1 i32
            t47 = ref t46
            t48 = cast t47 to &Array<char>
            call operator.clean(t48)
            t49 = attr t35, 0 i32
            t50 = ref t49
            t51 = cast t50 to &Array<char>
            call operator.clean(t51)
        elif:
            t52 = eq t31, 2 i32
        then t52:
            t53 = attr parse.value, 1 i32
            t54 = cast t53 to &Promise<Request>.fail
            t55 = attr t54, 0 i32
            t56 = ref t55
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
        end
        t58 = ref raw
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = ref os.argv
        call operator.clean(t60)
        return 1 i32
    elif:
        t61 = eq t25, 2 i32
    then t61:
        t62 = attr parse.value, 1 i32
        t63 = cast t62 to &Promise<Request>.fail
        declare _ &String
        t64 = attr t63, 0 i32
        _ = t64
        t65 = array "fail\n"
        call io.out(t65)
    elif:
        t66 = eq t25, 0 i32
    then t66:
        t67 = attr parse.value, 0 i32
        t68 = load t67
        if:
            t69 = eq t68, 1 i32
        then t69:
            t70 = attr parse.value, 1 i32
            t71 = cast t70 to &Promise<Request>.ok
            t72 = attr t71, 0 i32
            t73 = attr t72, 6 i32
            t74 = ref t73
            call operator.clean(t74)
            t75 = attr t72, 5 i32
            t76 = ref t75
            call operator.clean(t76)
            t77 = attr t72, 3 i32
            t78 = ref t77
            t79 = cast t78 to &Array<char>
            call operator.clean(t79)
            t80 = attr t72, 2 i32
            t81 = ref t80
            t82 = cast t81 to &Array<char>
            call operator.clean(t82)
            t83 = attr t72, 1 i32
            t84 = ref t83
            t85 = cast t84 to &Array<char>
            call operator.clean(t85)
            t86 = attr t72, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        elif:
            t89 = eq t68, 2 i32
        then t89:
            t90 = attr parse.value, 1 i32
            t91 = cast t90 to &Promise<Request>.fail
            t92 = attr t91, 0 i32
            t93 = ref t92
            t94 = cast t93 to &Array<char>
            call operator.clean(t94)
        end
        t95 = ref raw
        t96 = cast t95 to &Array<char>
        call operator.clean(t96)
        t97 = ref os.argv
        call operator.clean(t97)
        return 2 i32
    end
    t98 = attr parse.value, 0 i32
    t99 = load t98
    if:
        t100 = eq t99, 1 i32
    then t100:
        t101 = attr parse.value, 1 i32
        t102 = cast t101 to &Promise<Request>.ok
        t103 = attr t102, 0 i32
        t104 = attr t103, 6 i32
        t105 = ref t104
        call operator.clean(t105)
        t106 = attr t103, 5 i32
        t107 = ref t106
        call operator.clean(t107)
        t108 = attr t103, 3 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
        t111 = attr t103, 2 i32
        t112 = ref t111
        t113 = cast t112 to &Array<char>
        call operator.clean(t113)
        t114 = attr t103, 1 i32
        t115 = ref t114
        t116 = cast t115 to &Array<char>
        call operator.clean(t116)
        t117 = attr t103, 0 i32
        t118 = ref t117
        t119 = cast t118 to &Array<char>
        call operator.clean(t119)
    elif:
        t120 = eq t99, 2 i32
    then t120:
        t121 = attr parse.value, 1 i32
        t122 = cast t121 to &Promise<Request>.fail
        t123 = attr t122, 0 i32
        t124 = ref t123
        t125 = cast t124 to &Array<char>
        call operator.clean(t125)
    end
    t126 = ref raw
    t127 = cast t126 to &Array<char>
    call operator.clean(t127)
    t128 = ref os.argv
    call operator.clean(t128)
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
    declare match.17331 HeapChunk[]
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
        match.17331 = t29
    end
    t30 = load match.17331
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
    declare match.18806 String[]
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
        match.18806 = t29
    end
    t30 = load match.18806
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23518 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23518 = t29
    end
    t30 = load match.23518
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 006 — router: find exact and strip query

```ucg
global ura.argc i32
global ura.argv i8[][]
struct in_addr(s_addr u32)
struct sockaddr_in(sin_family u16, sin_port u16, sin_addr in_addr, sin_zero i64)
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Address(raw sockaddr_in)
struct Socket(fd i32)
struct Server(socket Socket, address Address)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Route(method String, path String, h t0)
struct Array<Route>(data Route[], size i32, capacity i32, heap Maybe<&Heap>)
struct Http(routes Array<Route>, server Server, ready u1, allowOrigin Array<String>, allowMethods Array<String>, allowHeaders Array<String>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
struct Mem<Route>.ok(ptr Route[])
struct Mem<Route>.err()
spec Mem<Route>(Mem<Route>.ok, Mem<Route>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        if:
            t15 = load left
            t16 = attr t15, 0 i32
            t17 = load t16
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = load right
            t22 = attr t21, 0 i32
            t23 = load t22
            t24 = load i
            t25 = access t23, t24
            t26 = load t25
            t27 = nq t20, t26
        then t27:
            return 0 u1
        end
    end
    return 1 u1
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
    return
end
fn Http.get(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "GET"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.routePath(self &Http, path String) String:
    declare q i32
    t0 = ref path
    t1 = array "?"
    t2 = call String.find(t0, t1)
    q = t2
    if:
        t3 = load q
        t4 = lt t3, 0 i32
    then t4:
        t5 = load path
        return t5
    end
    t6 = ref path
    t7 = load q
    t8 = call String.substr(t6, 0 i32, t7)
    t9 = ref path
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    return t8
end
fn Http.find(self &Http, method String, path String) i32:
    declare clean String
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Http.routePath(t1, t4)
    clean = t5
    t6 = load self
    t7 = attr t6, 0 i32
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        declare r Route
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        t18 = load i
        t19 = call operator[](t17, t18)
        t20 = load t19
        t21 = ref t19
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        r = t23
        if:
            t24 = attr r, 0 i32
            t25 = ref t24
            t26 = ref method
            t27 = call operator==(t25, t26)
            t28 = attr r, 1 i32
            t29 = ref t28
            t30 = ref clean
            t31 = call operator==(t29, t30)
            t32 = and t27, t31
        then t32:
            t33 = load i
            t34 = attr r, 1 i32
            t35 = ref t34
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            t37 = attr r, 0 i32
            t38 = ref t37
            t39 = cast t38 to &Array<char>
            call operator.clean(t39)
            t40 = ref clean
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
            t42 = ref path
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
            t44 = ref method
            t45 = cast t44 to &Array<char>
            call operator.clean(t45)
            return t33
        end
        t46 = attr r, 1 i32
        t47 = ref t46
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = attr r, 0 i32
        t50 = ref t49
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
    end
    t52 = ref clean
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref path
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = ref method
    t57 = cast t56 to &Array<char>
    call operator.clean(t57)
    return -1 i32
end
fn operator=(left &Route, right &Route) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    t22 = load left
    t23 = attr t22, 2 i32
    t24 = load right
    t25 = attr t24, 2 i32
    t26 = load t25
    t23 = t26
    return
end
fn hi(req &Request) Response:
    t0 = call Response.status(200 i32)
    declare status.value Response
    status.value = t0
    t1 = ref status.value
    t2 = array "hi"
    t3 = call String.new(t2)
    t4 = call Response.text(t1, t3)
    t5 = attr status.value, 3 i32
    t6 = ref t5
    call operator.clean(t6)
    t7 = attr status.value, 2 i32
    t8 = ref t7
    t9 = cast t8 to &Array<char>
    call operator.clean(t9)
    return t4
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
    declare app Http
    t17 = ref app
    t18 = array "/"
    declare copy String
    t19 = ref copy
    call operator=(t19, t18)
    t20 = load copy
    call Http.get(t17, t20, hi)
    t21 = ref app
    t22 = array "/slots"
    declare copy String
    t23 = ref copy
    call operator=(t23, t22)
    t24 = load copy
    call Http.get(t21, t24, hi)
    declare a i32
    t25 = ref app
    t26 = array "GET"
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = array "/"
    declare copy String
    t30 = ref copy
    call operator=(t30, t29)
    t31 = load copy
    t32 = call Http.find(t25, t28, t31)
    a = t32
    declare b i32
    t33 = ref app
    t34 = array "GET"
    declare copy String
    t35 = ref copy
    call operator=(t35, t34)
    t36 = load copy
    t37 = array "/slots?open=1"
    declare copy String
    t38 = ref copy
    call operator=(t38, t37)
    t39 = load copy
    t40 = call Http.find(t33, t36, t39)
    b = t40
    declare c i32
    t41 = ref app
    t42 = array "GET"
    declare copy String
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    t45 = array "/nope"
    declare copy String
    t46 = ref copy
    call operator=(t46, t45)
    t47 = load copy
    t48 = call Http.find(t41, t44, t47)
    c = t48
    t49 = array ""
    t50 = load a
    t51 = array " "
    t52 = load b
    t53 = array " "
    t54 = load c
    t55 = array "\n"
    t56 = format "%s%d%s%d%s%d%s", t49, t50, t51, t52, t53, t54, t55
    call io.out(t56)
    free t56
    t57 = attr app, 5 i32
    t58 = ref t57
    call operator.clean(t58)
    t59 = attr app, 4 i32
    t60 = ref t59
    call operator.clean(t60)
    t61 = attr app, 3 i32
    t62 = ref t61
    call operator.clean(t62)
    t63 = attr app, 0 i32
    t64 = ref t63
    call operator.clean(t64)
    t65 = ref os.argv
    call operator.clean(t65)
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
    declare match.17254 HeapChunk[]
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
        match.17254 = t29
    end
    t30 = load match.17254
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
    declare match.18729 String[]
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
        match.18729 = t29
    end
    t30 = load match.18729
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23441 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23441 = t29
    end
    t30 = load match.23441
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Array<Route>.grow(self &Array<Route>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Route
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Route[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Route[]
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
        t27 = sizeof Route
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
fn Array<Route>.reserve(self &Array<Route>, capacity i32) void:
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
        call Array<Route>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Route[]
    declare match.24322 Route[]
    t19 = load capacity
    t20 = call Raw<Route>.alloc(t19)
    declare alloc.value Mem<Route>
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
        t26 = cast t25 to &Mem<Route>.ok
        declare ptr &Route[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.24322 = t29
    end
    t30 = load match.24322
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
        t42 = call Raw<Route>.copy(t35, t38, t41)
        declare copy.value Mem<Route>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Route>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Route>.ok
            declare p &Route[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Route>.release(t53)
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
fn Array<Route>.push(self &Array<Route>, value Route) void:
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
        call Array<Route>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Route
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Route>.clear(self &Array<Route>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Route
    end
    return
end
fn operator[](list &Array<Route>, index i32) &Route:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Route>) void:
    t0 = load list
    t1 = ref t0
    call Array<Route>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Route>.alloc(count i32) Mem<Route>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Route>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Route>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Route
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Route>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Route>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Route>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Route>.ok
    t20 = load raw
    t21 = cast t20 to Route[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Route>.copy(dst Route[], src Route[], count i32) Mem<Route>:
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
        declare attr Mem<Route>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Route>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Route
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Route>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Route>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Route>.release(data Route[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 007 — router: method mismatch is miss

```ucg
global ura.argc i32
global ura.argv i8[][]
struct in_addr(s_addr u32)
struct sockaddr_in(sin_family u16, sin_port u16, sin_addr in_addr, sin_zero i64)
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Address(raw sockaddr_in)
struct Socket(fd i32)
struct Server(socket Socket, address Address)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Route(method String, path String, h t0)
struct Array<Route>(data Route[], size i32, capacity i32, heap Maybe<&Heap>)
struct Http(routes Array<Route>, server Server, ready u1, allowOrigin Array<String>, allowMethods Array<String>, allowHeaders Array<String>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
struct Mem<Route>.ok(ptr Route[])
struct Mem<Route>.err()
spec Mem<Route>(Mem<Route>.ok, Mem<Route>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        if:
            t15 = load left
            t16 = attr t15, 0 i32
            t17 = load t16
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = load right
            t22 = attr t21, 0 i32
            t23 = load t22
            t24 = load i
            t25 = access t23, t24
            t26 = load t25
            t27 = nq t20, t26
        then t27:
            return 0 u1
        end
    end
    return 1 u1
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
    return
end
fn Http.get(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "GET"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.post(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "POST"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.routePath(self &Http, path String) String:
    declare q i32
    t0 = ref path
    t1 = array "?"
    t2 = call String.find(t0, t1)
    q = t2
    if:
        t3 = load q
        t4 = lt t3, 0 i32
    then t4:
        t5 = load path
        return t5
    end
    t6 = ref path
    t7 = load q
    t8 = call String.substr(t6, 0 i32, t7)
    t9 = ref path
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    return t8
end
fn Http.find(self &Http, method String, path String) i32:
    declare clean String
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Http.routePath(t1, t4)
    clean = t5
    t6 = load self
    t7 = attr t6, 0 i32
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        declare r Route
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        t18 = load i
        t19 = call operator[](t17, t18)
        t20 = load t19
        t21 = ref t19
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        r = t23
        if:
            t24 = attr r, 0 i32
            t25 = ref t24
            t26 = ref method
            t27 = call operator==(t25, t26)
            t28 = attr r, 1 i32
            t29 = ref t28
            t30 = ref clean
            t31 = call operator==(t29, t30)
            t32 = and t27, t31
        then t32:
            t33 = load i
            t34 = attr r, 1 i32
            t35 = ref t34
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            t37 = attr r, 0 i32
            t38 = ref t37
            t39 = cast t38 to &Array<char>
            call operator.clean(t39)
            t40 = ref clean
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
            t42 = ref path
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
            t44 = ref method
            t45 = cast t44 to &Array<char>
            call operator.clean(t45)
            return t33
        end
        t46 = attr r, 1 i32
        t47 = ref t46
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = attr r, 0 i32
        t50 = ref t49
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
    end
    t52 = ref clean
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref path
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = ref method
    t57 = cast t56 to &Array<char>
    call operator.clean(t57)
    return -1 i32
end
fn operator=(left &Route, right &Route) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    t22 = load left
    t23 = attr t22, 2 i32
    t24 = load right
    t25 = attr t24, 2 i32
    t26 = load t25
    t23 = t26
    return
end
fn hi(req &Request) Response:
    t0 = call Response.status(200 i32)
    declare status.value Response
    status.value = t0
    t1 = ref status.value
    t2 = array "hi"
    t3 = call String.new(t2)
    t4 = call Response.text(t1, t3)
    t5 = attr status.value, 3 i32
    t6 = ref t5
    call operator.clean(t6)
    t7 = attr status.value, 2 i32
    t8 = ref t7
    t9 = cast t8 to &Array<char>
    call operator.clean(t9)
    return t4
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
    declare app Http
    t17 = ref app
    t18 = array "/x"
    declare copy String
    t19 = ref copy
    call operator=(t19, t18)
    t20 = load copy
    call Http.get(t17, t20, hi)
    t21 = ref app
    t22 = array "/x"
    declare copy String
    t23 = ref copy
    call operator=(t23, t22)
    t24 = load copy
    call Http.post(t21, t24, hi)
    declare g i32
    t25 = ref app
    t26 = array "GET"
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = array "/x"
    declare copy String
    t30 = ref copy
    call operator=(t30, t29)
    t31 = load copy
    t32 = call Http.find(t25, t28, t31)
    g = t32
    declare u i32
    t33 = ref app
    t34 = array "PUT"
    declare copy String
    t35 = ref copy
    call operator=(t35, t34)
    t36 = load copy
    t37 = array "/x"
    declare copy String
    t38 = ref copy
    call operator=(t38, t37)
    t39 = load copy
    t40 = call Http.find(t33, t36, t39)
    u = t40
    declare p i32
    t41 = ref app
    t42 = array "POST"
    declare copy String
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    t45 = array "/x"
    declare copy String
    t46 = ref copy
    call operator=(t46, t45)
    t47 = load copy
    t48 = call Http.find(t41, t44, t47)
    p = t48
    t49 = array ""
    t50 = load g
    t51 = array " "
    t52 = load u
    t53 = array " "
    t54 = load p
    t55 = array "\n"
    t56 = format "%s%d%s%d%s%d%s", t49, t50, t51, t52, t53, t54, t55
    call io.out(t56)
    free t56
    t57 = attr app, 5 i32
    t58 = ref t57
    call operator.clean(t58)
    t59 = attr app, 4 i32
    t60 = ref t59
    call operator.clean(t60)
    t61 = attr app, 3 i32
    t62 = ref t61
    call operator.clean(t62)
    t63 = attr app, 0 i32
    t64 = ref t63
    call operator.clean(t64)
    t65 = ref os.argv
    call operator.clean(t65)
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
    declare match.17254 HeapChunk[]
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
        match.17254 = t29
    end
    t30 = load match.17254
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
    declare match.18729 String[]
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
        match.18729 = t29
    end
    t30 = load match.18729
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23441 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23441 = t29
    end
    t30 = load match.23441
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Array<Route>.grow(self &Array<Route>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Route
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Route[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Route[]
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
        t27 = sizeof Route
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
fn Array<Route>.reserve(self &Array<Route>, capacity i32) void:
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
        call Array<Route>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Route[]
    declare match.24322 Route[]
    t19 = load capacity
    t20 = call Raw<Route>.alloc(t19)
    declare alloc.value Mem<Route>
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
        t26 = cast t25 to &Mem<Route>.ok
        declare ptr &Route[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.24322 = t29
    end
    t30 = load match.24322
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
        t42 = call Raw<Route>.copy(t35, t38, t41)
        declare copy.value Mem<Route>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Route>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Route>.ok
            declare p &Route[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Route>.release(t53)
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
fn Array<Route>.push(self &Array<Route>, value Route) void:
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
        call Array<Route>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Route
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Route>.clear(self &Array<Route>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Route
    end
    return
end
fn operator[](list &Array<Route>, index i32) &Route:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Route>) void:
    t0 = load list
    t1 = ref t0
    call Array<Route>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Route>.alloc(count i32) Mem<Route>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Route>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Route>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Route
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Route>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Route>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Route>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Route>.ok
    t20 = load raw
    t21 = cast t20 to Route[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Route>.copy(dst Route[], src Route[], count i32) Mem<Route>:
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
        declare attr Mem<Route>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Route>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Route
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Route>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Route>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Route>.release(data Route[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 008 — router: mount merges routes

```ucg
global ura.argc i32
global ura.argv i8[][]
struct in_addr(s_addr u32)
struct sockaddr_in(sin_family u16, sin_port u16, sin_addr in_addr, sin_zero i64)
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Address(raw sockaddr_in)
struct Socket(fd i32)
struct Server(socket Socket, address Address)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Route(method String, path String, h t0)
struct Array<Route>(data Route[], size i32, capacity i32, heap Maybe<&Heap>)
struct Http(routes Array<Route>, server Server, ready u1, allowOrigin Array<String>, allowMethods Array<String>, allowHeaders Array<String>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
struct Mem<Route>.ok(ptr Route[])
struct Mem<Route>.err()
spec Mem<Route>(Mem<Route>.ok, Mem<Route>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        if:
            t15 = load left
            t16 = attr t15, 0 i32
            t17 = load t16
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = load right
            t22 = attr t21, 0 i32
            t23 = load t22
            t24 = load i
            t25 = access t23, t24
            t26 = load t25
            t27 = nq t20, t26
        then t27:
            return 0 u1
        end
    end
    return 1 u1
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
    return
end
fn Http.get(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "GET"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.post(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "POST"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.mount(self &Http, other Http) void:
    t0 = attr other, 0 i32
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = call Range.new(0 i32, t2)
    declare new.value Range
    new.value = t3
    t4 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t5 = ref i.index
        t6 = ref i
        t7 = call operator.in(t4, t5, t6)
    then t7:
        declare r Route
        t8 = attr other, 0 i32
        t9 = ref t8
        t10 = load i
        t11 = call operator[](t9, t10)
        t12 = load t11
        t13 = ref t11
        declare copy Route
        t14 = ref copy
        call operator=(t14, t13)
        t15 = load copy
        t16 = attr r, 1 i32
        t17 = ref t16
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
        t19 = attr r, 0 i32
        t20 = ref t19
        t21 = cast t20 to &Array<char>
        call operator.clean(t21)
        r = t15
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = ref r
        declare copy Route
        t26 = ref copy
        call operator=(t26, t25)
        t27 = load copy
        call Array<Route>.push(t24, t27)
        t28 = attr r, 1 i32
        t29 = ref t28
        t30 = cast t29 to &Array<char>
        call operator.clean(t30)
        t31 = attr r, 0 i32
        t32 = ref t31
        t33 = cast t32 to &Array<char>
        call operator.clean(t33)
    end
    t34 = attr other, 5 i32
    t35 = ref t34
    call operator.clean(t35)
    t36 = attr other, 4 i32
    t37 = ref t36
    call operator.clean(t37)
    t38 = attr other, 3 i32
    t39 = ref t38
    call operator.clean(t39)
    t40 = attr other, 0 i32
    t41 = ref t40
    call operator.clean(t41)
    return
end
fn Http.routePath(self &Http, path String) String:
    declare q i32
    t0 = ref path
    t1 = array "?"
    t2 = call String.find(t0, t1)
    q = t2
    if:
        t3 = load q
        t4 = lt t3, 0 i32
    then t4:
        t5 = load path
        return t5
    end
    t6 = ref path
    t7 = load q
    t8 = call String.substr(t6, 0 i32, t7)
    t9 = ref path
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    return t8
end
fn Http.find(self &Http, method String, path String) i32:
    declare clean String
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Http.routePath(t1, t4)
    clean = t5
    t6 = load self
    t7 = attr t6, 0 i32
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        declare r Route
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        t18 = load i
        t19 = call operator[](t17, t18)
        t20 = load t19
        t21 = ref t19
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        r = t23
        if:
            t24 = attr r, 0 i32
            t25 = ref t24
            t26 = ref method
            t27 = call operator==(t25, t26)
            t28 = attr r, 1 i32
            t29 = ref t28
            t30 = ref clean
            t31 = call operator==(t29, t30)
            t32 = and t27, t31
        then t32:
            t33 = load i
            t34 = attr r, 1 i32
            t35 = ref t34
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            t37 = attr r, 0 i32
            t38 = ref t37
            t39 = cast t38 to &Array<char>
            call operator.clean(t39)
            t40 = ref clean
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
            t42 = ref path
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
            t44 = ref method
            t45 = cast t44 to &Array<char>
            call operator.clean(t45)
            return t33
        end
        t46 = attr r, 1 i32
        t47 = ref t46
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = attr r, 0 i32
        t50 = ref t49
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
    end
    t52 = ref clean
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref path
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = ref method
    t57 = cast t56 to &Array<char>
    call operator.clean(t57)
    return -1 i32
end
fn operator=(left &Http, right &Http) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy Array<Route>
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    call operator.clean(t9)
    t1 = t6
    t10 = load left
    t11 = attr t10, 1 i32
    t12 = load right
    t13 = attr t12, 1 i32
    t14 = ref t13
    declare copy Server
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t11 = t16
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = load right
    t20 = attr t19, 2 i32
    t21 = load t20
    t18 = t21
    t22 = load left
    t23 = attr t22, 3 i32
    t24 = load right
    t25 = attr t24, 3 i32
    t26 = ref t25
    declare copy Array<String>
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = load left
    t30 = attr t29, 3 i32
    t31 = ref t30
    call operator.clean(t31)
    t23 = t28
    t32 = load left
    t33 = attr t32, 4 i32
    t34 = load right
    t35 = attr t34, 4 i32
    t36 = ref t35
    declare copy Array<String>
    t37 = ref copy
    call operator=(t37, t36)
    t38 = load copy
    t39 = load left
    t40 = attr t39, 4 i32
    t41 = ref t40
    call operator.clean(t41)
    t33 = t38
    t42 = load left
    t43 = attr t42, 5 i32
    t44 = load right
    t45 = attr t44, 5 i32
    t46 = ref t45
    declare copy Array<String>
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    t49 = load left
    t50 = attr t49, 5 i32
    t51 = ref t50
    call operator.clean(t51)
    t43 = t48
    return
end
fn operator=(left &Route, right &Route) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    t22 = load left
    t23 = attr t22, 2 i32
    t24 = load right
    t25 = attr t24, 2 i32
    t26 = load t25
    t23 = t26
    return
end
fn operator=(left &Server, right &Server) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    return
end
fn hi(req &Request) Response:
    t0 = call Response.status(200 i32)
    declare status.value Response
    status.value = t0
    t1 = ref status.value
    t2 = array "hi"
    t3 = call String.new(t2)
    t4 = call Response.text(t1, t3)
    t5 = attr status.value, 3 i32
    t6 = ref t5
    call operator.clean(t6)
    t7 = attr status.value, 2 i32
    t8 = ref t7
    t9 = cast t8 to &Array<char>
    call operator.clean(t9)
    return t4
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
    declare sub Http
    t17 = ref sub
    t18 = array "/a"
    declare copy String
    t19 = ref copy
    call operator=(t19, t18)
    t20 = load copy
    call Http.get(t17, t20, hi)
    t21 = ref sub
    t22 = array "/b"
    declare copy String
    t23 = ref copy
    call operator=(t23, t22)
    t24 = load copy
    call Http.post(t21, t24, hi)
    declare app Http
    t25 = ref app
    t26 = array "/"
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    call Http.get(t25, t28, hi)
    t29 = ref app
    t30 = ref sub
    declare copy Http
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    call Http.mount(t29, t32)
    declare a i32
    t33 = ref app
    t34 = array "GET"
    declare copy String
    t35 = ref copy
    call operator=(t35, t34)
    t36 = load copy
    t37 = array "/"
    declare copy String
    t38 = ref copy
    call operator=(t38, t37)
    t39 = load copy
    t40 = call Http.find(t33, t36, t39)
    a = t40
    declare b i32
    t41 = ref app
    t42 = array "GET"
    declare copy String
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    t45 = array "/a"
    declare copy String
    t46 = ref copy
    call operator=(t46, t45)
    t47 = load copy
    t48 = call Http.find(t41, t44, t47)
    b = t48
    declare c i32
    t49 = ref app
    t50 = array "POST"
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = array "/b"
    declare copy String
    t54 = ref copy
    call operator=(t54, t53)
    t55 = load copy
    t56 = call Http.find(t49, t52, t55)
    c = t56
    t57 = array ""
    t58 = load a
    t59 = array " "
    t60 = load b
    t61 = array " "
    t62 = load c
    t63 = array "\n"
    t64 = format "%s%d%s%d%s%d%s", t57, t58, t59, t60, t61, t62, t63
    call io.out(t64)
    free t64
    t65 = attr app, 5 i32
    t66 = ref t65
    call operator.clean(t66)
    t67 = attr app, 4 i32
    t68 = ref t67
    call operator.clean(t68)
    t69 = attr app, 3 i32
    t70 = ref t69
    call operator.clean(t70)
    t71 = attr app, 0 i32
    t72 = ref t71
    call operator.clean(t72)
    t73 = attr sub, 5 i32
    t74 = ref t73
    call operator.clean(t74)
    t75 = attr sub, 4 i32
    t76 = ref t75
    call operator.clean(t76)
    t77 = attr sub, 3 i32
    t78 = ref t77
    call operator.clean(t78)
    t79 = attr sub, 0 i32
    t80 = ref t79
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
    declare match.17281 HeapChunk[]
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
        match.17281 = t29
    end
    t30 = load match.17281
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
    declare match.18756 String[]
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
        match.18756 = t29
    end
    t30 = load match.18756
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
fn operator=(left &Array<String>, right &Array<String>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<String>.reserve(t1, t4)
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
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<String>.push(t13, t23)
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23468 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23468 = t29
    end
    t30 = load match.23468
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Array<Route>.grow(self &Array<Route>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Route
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Route[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Route[]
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
        t27 = sizeof Route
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
fn Array<Route>.reserve(self &Array<Route>, capacity i32) void:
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
        call Array<Route>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Route[]
    declare match.24349 Route[]
    t19 = load capacity
    t20 = call Raw<Route>.alloc(t19)
    declare alloc.value Mem<Route>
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
        t26 = cast t25 to &Mem<Route>.ok
        declare ptr &Route[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.24349 = t29
    end
    t30 = load match.24349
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
        t42 = call Raw<Route>.copy(t35, t38, t41)
        declare copy.value Mem<Route>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Route>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Route>.ok
            declare p &Route[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Route>.release(t53)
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
fn Array<Route>.push(self &Array<Route>, value Route) void:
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
        call Array<Route>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Route
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Route>.clear(self &Array<Route>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Route
    end
    return
end
fn operator=(left &Array<Route>, right &Array<Route>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Route>.reserve(t1, t4)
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
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Route>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Route>, index i32) &Route:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Route>) void:
    t0 = load list
    t1 = ref t0
    call Array<Route>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Route>.alloc(count i32) Mem<Route>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Route>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Route>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Route
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Route>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Route>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Route>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Route>.ok
    t20 = load raw
    t21 = cast t20 to Route[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Route>.copy(dst Route[], src Route[], count i32) Mem<Route>:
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
        declare attr Mem<Route>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Route>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Route
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Route>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Route>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Route>.release(data Route[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 009 — router: many routes last wins index

```ucg
global ura.argc i32
global ura.argv i8[][]
struct in_addr(s_addr u32)
struct sockaddr_in(sin_family u16, sin_port u16, sin_addr in_addr, sin_zero i64)
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Address(raw sockaddr_in)
struct Socket(fd i32)
struct Server(socket Socket, address Address)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Route(method String, path String, h t0)
struct Array<Route>(data Route[], size i32, capacity i32, heap Maybe<&Heap>)
struct Http(routes Array<Route>, server Server, ready u1, allowOrigin Array<String>, allowMethods Array<String>, allowHeaders Array<String>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
struct Mem<Route>.ok(ptr Route[])
struct Mem<Route>.err()
spec Mem<Route>(Mem<Route>.ok, Mem<Route>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        if:
            t15 = load left
            t16 = attr t15, 0 i32
            t17 = load t16
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = load right
            t22 = attr t21, 0 i32
            t23 = load t22
            t24 = load i
            t25 = access t23, t24
            t26 = load t25
            t27 = nq t20, t26
        then t27:
            return 0 u1
        end
    end
    return 1 u1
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
    return
end
fn Http.get(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "GET"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.routePath(self &Http, path String) String:
    declare q i32
    t0 = ref path
    t1 = array "?"
    t2 = call String.find(t0, t1)
    q = t2
    if:
        t3 = load q
        t4 = lt t3, 0 i32
    then t4:
        t5 = load path
        return t5
    end
    t6 = ref path
    t7 = load q
    t8 = call String.substr(t6, 0 i32, t7)
    t9 = ref path
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    return t8
end
fn Http.find(self &Http, method String, path String) i32:
    declare clean String
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Http.routePath(t1, t4)
    clean = t5
    t6 = load self
    t7 = attr t6, 0 i32
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        declare r Route
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        t18 = load i
        t19 = call operator[](t17, t18)
        t20 = load t19
        t21 = ref t19
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        r = t23
        if:
            t24 = attr r, 0 i32
            t25 = ref t24
            t26 = ref method
            t27 = call operator==(t25, t26)
            t28 = attr r, 1 i32
            t29 = ref t28
            t30 = ref clean
            t31 = call operator==(t29, t30)
            t32 = and t27, t31
        then t32:
            t33 = load i
            t34 = attr r, 1 i32
            t35 = ref t34
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            t37 = attr r, 0 i32
            t38 = ref t37
            t39 = cast t38 to &Array<char>
            call operator.clean(t39)
            t40 = ref clean
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
            t42 = ref path
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
            t44 = ref method
            t45 = cast t44 to &Array<char>
            call operator.clean(t45)
            return t33
        end
        t46 = attr r, 1 i32
        t47 = ref t46
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = attr r, 0 i32
        t50 = ref t49
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
    end
    t52 = ref clean
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref path
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = ref method
    t57 = cast t56 to &Array<char>
    call operator.clean(t57)
    return -1 i32
end
fn operator=(left &Route, right &Route) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    t22 = load left
    t23 = attr t22, 2 i32
    t24 = load right
    t25 = attr t24, 2 i32
    t26 = load t25
    t23 = t26
    return
end
fn hi(req &Request) Response:
    t0 = call Response.status(200 i32)
    declare status.value Response
    status.value = t0
    t1 = ref status.value
    t2 = array "hi"
    t3 = call String.new(t2)
    t4 = call Response.text(t1, t3)
    t5 = attr status.value, 3 i32
    t6 = ref t5
    call operator.clean(t6)
    t7 = attr status.value, 2 i32
    t8 = ref t7
    t9 = cast t8 to &Array<char>
    call operator.clean(t9)
    return t4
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
    declare app Http
    declare i i32
    i = 0 i32
    while:
        t17 = load i
        t18 = lt t17, 40 i32
    then t18:
        declare path String
        t19 = array "/p"
        t20 = load i
        t21 = array ""
        t22 = format "%s%d%s", t19, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        path = t24
        free t22
        t25 = ref app
        t26 = ref path
        declare copy String
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        call Http.get(t25, t28, hi)
        t29 = load i
        t30 = add t29, 1 i32
        i = t30
        t31 = ref path
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
    end
    i = 0 i32
    while:
        t33 = load i
        t34 = lt t33, 40 i32
    then t34:
        declare path String
        t35 = array "/p"
        t36 = load i
        t37 = array ""
        t38 = format "%s%d%s", t35, t36, t37
        declare copy String
        t39 = ref copy
        call operator=(t39, t38)
        t40 = load copy
        path = t40
        free t38
        declare got i32
        t41 = ref app
        t42 = array "GET"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = ref path
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Http.find(t41, t44, t47)
        got = t48
        if:
            t49 = load got
            t50 = load i
            t51 = nq t49, t50
        then t51:
            t52 = ref path
            t53 = cast t52 to &Array<char>
            call operator.clean(t53)
            t54 = attr app, 5 i32
            t55 = ref t54
            call operator.clean(t55)
            t56 = attr app, 4 i32
            t57 = ref t56
            call operator.clean(t57)
            t58 = attr app, 3 i32
            t59 = ref t58
            call operator.clean(t59)
            t60 = attr app, 0 i32
            t61 = ref t60
            call operator.clean(t61)
            t62 = ref os.argv
            call operator.clean(t62)
            return 1 i32
        end
        t63 = load i
        t64 = add t63, 1 i32
        i = t64
        t65 = ref path
        t66 = cast t65 to &Array<char>
        call operator.clean(t66)
    end
    if:
        t67 = ref app
        t68 = array "GET"
        declare copy String
        t69 = ref copy
        call operator=(t69, t68)
        t70 = load copy
        t71 = array "/p0?z=1"
        declare copy String
        t72 = ref copy
        call operator=(t72, t71)
        t73 = load copy
        t74 = call Http.find(t67, t70, t73)
        t75 = nq t74, 0 i32
    then t75:
        t76 = attr app, 5 i32
        t77 = ref t76
        call operator.clean(t77)
        t78 = attr app, 4 i32
        t79 = ref t78
        call operator.clean(t79)
        t80 = attr app, 3 i32
        t81 = ref t80
        call operator.clean(t81)
        t82 = attr app, 0 i32
        t83 = ref t82
        call operator.clean(t83)
        t84 = ref os.argv
        call operator.clean(t84)
        return 2 i32
    end
    t85 = array "ok\n"
    call io.out(t85)
    t86 = attr app, 5 i32
    t87 = ref t86
    call operator.clean(t87)
    t88 = attr app, 4 i32
    t89 = ref t88
    call operator.clean(t89)
    t90 = attr app, 3 i32
    t91 = ref t90
    call operator.clean(t91)
    t92 = attr app, 0 i32
    t93 = ref t92
    call operator.clean(t93)
    t94 = ref os.argv
    call operator.clean(t94)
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
    declare match.17313 HeapChunk[]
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
        match.17313 = t29
    end
    t30 = load match.17313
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
    declare match.18788 String[]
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
        match.18788 = t29
    end
    t30 = load match.18788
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23500 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23500 = t29
    end
    t30 = load match.23500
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Array<Route>.grow(self &Array<Route>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Route
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Route[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Route[]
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
        t27 = sizeof Route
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
fn Array<Route>.reserve(self &Array<Route>, capacity i32) void:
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
        call Array<Route>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Route[]
    declare match.24381 Route[]
    t19 = load capacity
    t20 = call Raw<Route>.alloc(t19)
    declare alloc.value Mem<Route>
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
        t26 = cast t25 to &Mem<Route>.ok
        declare ptr &Route[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.24381 = t29
    end
    t30 = load match.24381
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
        t42 = call Raw<Route>.copy(t35, t38, t41)
        declare copy.value Mem<Route>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Route>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Route>.ok
            declare p &Route[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Route>.release(t53)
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
fn Array<Route>.push(self &Array<Route>, value Route) void:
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
        call Array<Route>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Route
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Route>.clear(self &Array<Route>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Route
    end
    return
end
fn operator[](list &Array<Route>, index i32) &Route:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Route>) void:
    t0 = load list
    t1 = ref t0
    call Array<Route>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Route>.alloc(count i32) Mem<Route>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Route>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Route>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Route
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Route>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Route>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Route>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Route>.ok
    t20 = load raw
    t21 = cast t20 to Route[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Route>.copy(dst Route[], src Route[], count i32) Mem<Route>:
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
        declare attr Mem<Route>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Route>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Route
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Route>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Route>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Route>.release(data Route[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 010 — response: large body content-length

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.join(self &String, text i8[]) void:
    declare count i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    t3 = load count
    t4 = call Range.new(0 i32, t3)
    declare new.value Range
    new.value = t4
    t5 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t6 = ref i.index
        t7 = ref i
        t8 = call operator.in(t5, t6, t7)
    then t8:
        t9 = load self
        t10 = ref t9
        t11 = load text
        t12 = load i
        t13 = access t11, t12
        t14 = load t13
        t15 = cast t14 to i8
        call String.push(t10, t15)
    end
    return
end
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
    return t3
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn operator$(value &i32) String:
    t0 = load value
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = array "text/html; charset=utf-8"
        declare copy String
        t4 = ref copy
        call operator=(t4, t3)
        t5 = load copy
        return t5
    elif:
        t6 = eq t1, 2 i32
    then t6:
        t7 = array "application/json; charset=utf-8"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        return t9
    elif:
        t10 = eq t1, 1 i32
    then t10:
        t11 = array "text/plain; charset=utf-8"
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        return t13
    end
    return 0 String
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn Response.reason(self &Response) String:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 200 i32
    then t3:
        t4 = array "OK"
        declare copy String
        t5 = ref copy
        call operator=(t5, t4)
        t6 = load copy
        return t6
    elif:
        t7 = eq t2, 201 i32
    then t7:
        t8 = array "Created"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        return t10
    elif:
        t11 = eq t2, 202 i32
    then t11:
        t12 = array "Accepted"
        declare copy String
        t13 = ref copy
        call operator=(t13, t12)
        t14 = load copy
        return t14
    elif:
        t15 = eq t2, 204 i32
    then t15:
        t16 = array "No Content"
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        return t18
    elif:
        t19 = eq t2, 301 i32
    then t19:
        t20 = array "Moved Permanently"
        declare copy String
        t21 = ref copy
        call operator=(t21, t20)
        t22 = load copy
        return t22
    elif:
        t23 = eq t2, 302 i32
    then t23:
        t24 = array "Found"
        declare copy String
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        return t26
    elif:
        t27 = eq t2, 304 i32
    then t27:
        t28 = array "Not Modified"
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        return t30
    elif:
        t31 = eq t2, 400 i32
    then t31:
        t32 = array "Bad Request"
        declare copy String
        t33 = ref copy
        call operator=(t33, t32)
        t34 = load copy
        return t34
    elif:
        t35 = eq t2, 401 i32
    then t35:
        t36 = array "Unauthorized"
        declare copy String
        t37 = ref copy
        call operator=(t37, t36)
        t38 = load copy
        return t38
    elif:
        t39 = eq t2, 403 i32
    then t39:
        t40 = array "Forbidden"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        return t42
    elif:
        t43 = eq t2, 404 i32
    then t43:
        t44 = array "Not Found"
        declare copy String
        t45 = ref copy
        call operator=(t45, t44)
        t46 = load copy
        return t46
    elif:
        t47 = eq t2, 405 i32
    then t47:
        t48 = array "Method Not Allowed"
        declare copy String
        t49 = ref copy
        call operator=(t49, t48)
        t50 = load copy
        return t50
    elif:
        t51 = eq t2, 409 i32
    then t51:
        t52 = array "Conflict"
        declare copy String
        t53 = ref copy
        call operator=(t53, t52)
        t54 = load copy
        return t54
    elif:
        t55 = eq t2, 422 i32
    then t55:
        t56 = array "Unprocessable Entity"
        declare copy String
        t57 = ref copy
        call operator=(t57, t56)
        t58 = load copy
        return t58
    elif:
        t59 = eq t2, 500 i32
    then t59:
        t60 = array "Internal Server Error"
        declare copy String
        t61 = ref copy
        call operator=(t61, t60)
        t62 = load copy
        return t62
    elif:
        t63 = eq t2, 502 i32
    then t63:
        t64 = array "Bad Gateway"
        declare copy String
        t65 = ref copy
        call operator=(t65, t64)
        t66 = load copy
        return t66
    elif:
        t67 = eq t2, 503 i32
    then t67:
        t68 = array "Service Unavailable"
        declare copy String
        t69 = ref copy
        call operator=(t69, t68)
        t70 = load copy
        return t70
    elif:
        t71 = eq t2, 100 i32
    then t71:
        t72 = array "Continue"
        declare copy String
        t73 = ref copy
        call operator=(t73, t72)
        t74 = load copy
        return t74
    elif:
        t75 = eq t2, 101 i32
    then t75:
        t76 = array "Switching Protocols"
        declare copy String
        t77 = ref copy
        call operator=(t77, t76)
        t78 = load copy
        return t78
    end
    t79 = array "OK"
    declare copy String
    t80 = ref copy
    call operator=(t80, t79)
    t81 = load copy
    return t81
end
fn Response.bytes(self &Response) String:
    declare reason String
    t0 = load self
    t1 = ref t0
    t2 = call Response.reason(t1)
    reason = t2
    declare code i32
    t3 = load self
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = cast t5 to i32
    code = t6
    declare out String
    t7 = array "HTTP/1.1 "
    t8 = load code
    t9 = array " "
    t10 = ref reason
    t11 = call operator$(t10)
    t12 = array "\n"
    t13 = format "%s%d%s%s%s", t7, t8, t9, t11, t12
    declare copy String
    t14 = ref copy
    call operator=(t14, t13)
    t15 = load copy
    out = t15
    free t13
    declare typeLine String
    t16 = array "Content-Type: "
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = ref t18
    t20 = call operator$(t19)
    declare operator$.value String
    operator$.value = t20
    t21 = ref operator$.value
    t22 = call operator$(t21)
    t23 = array "\n"
    t24 = format "%s%s%s", t16, t22, t23
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    typeLine = t26
    free t24
    t27 = ref operator$.value
    t28 = cast t27 to &Array<char>
    call operator.clean(t28)
    declare lenLine String
    t29 = array "Content-Length: "
    t30 = load self
    t31 = attr t30, 2 i32
    t32 = attr t31, 1 i32
    t33 = load t32
    t34 = array "\n"
    t35 = format "%s%d%s", t29, t33, t34
    declare copy String
    t36 = ref copy
    call operator=(t36, t35)
    t37 = load copy
    lenLine = t37
    free t35
    t38 = ref out
    t39 = ref typeLine
    t40 = call operator$(t39)
    call String.join(t38, t40)
    t41 = ref out
    t42 = ref lenLine
    t43 = call operator$(t42)
    call String.join(t41, t43)
    t44 = load self
    t45 = attr t44, 3 i32
    t46 = attr t45, 1 i32
    t47 = load t46
    t48 = call Range.new(0 i32, t47)
    declare new.value Range
    new.value = t48
    t49 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t50 = ref i.index
        t51 = ref i
        t52 = call operator.in(t49, t50, t51)
    then t52:
        declare name String
        t53 = load self
        t54 = attr t53, 3 i32
        t55 = ref t54
        t56 = load i
        t57 = call operator[](t55, t56)
        t58 = load t57
        t59 = attr t57, 0 i32
        t60 = ref t59
        declare copy String
        t61 = ref copy
        call operator=(t61, t60)
        t62 = load copy
        name = t62
        declare value String
        t63 = load self
        t64 = attr t63, 3 i32
        t65 = ref t64
        t66 = load i
        t67 = call operator[](t65, t66)
        t68 = load t67
        t69 = attr t67, 1 i32
        t70 = ref t69
        declare copy String
        t71 = ref copy
        call operator=(t71, t70)
        t72 = load copy
        value = t72
        declare line String
        t73 = array ""
        t74 = ref name
        t75 = call operator$(t74)
        t76 = array ": "
        t77 = ref value
        t78 = call operator$(t77)
        t79 = array "\n"
        t80 = format "%s%s%s%s%s", t73, t75, t76, t78, t79
        declare copy String
        t81 = ref copy
        call operator=(t81, t80)
        t82 = load copy
        line = t82
        free t80
        t83 = ref out
        t84 = ref line
        t85 = call operator$(t84)
        call String.join(t83, t85)
        t86 = ref line
        t87 = cast t86 to &Array<char>
        call operator.clean(t87)
        t88 = ref value
        t89 = cast t88 to &Array<char>
        call operator.clean(t89)
        t90 = ref name
        t91 = cast t90 to &Array<char>
        call operator.clean(t91)
    end
    t92 = ref out
    t93 = array "Connection: close\n\n"
    call String.join(t92, t93)
    if:
        t94 = load self
        t95 = attr t94, 2 i32
        t96 = attr t95, 1 i32
        t97 = load t96
        t98 = gt t97, 0 i32
    then t98:
        t99 = ref out
        t100 = load self
        t101 = attr t100, 2 i32
        t102 = ref t101
        t103 = call operator$(t102)
        call String.join(t99, t103)
    end
    t104 = load out
    t105 = ref lenLine
    t106 = cast t105 to &Array<char>
    call operator.clean(t106)
    t107 = ref typeLine
    t108 = cast t107 to &Array<char>
    call operator.clean(t108)
    t109 = ref reason
    t110 = cast t109 to &Array<char>
    call operator.clean(t110)
    return t104
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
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
    declare body String
    declare i i32
    i = 0 i32
    while:
        t17 = load i
        t18 = lt t17, 500 i32
    then t18:
        t19 = ref body
        t20 = array "abcdefghij"
        call String.join(t19, t20)
        t21 = load i
        t22 = add t21, 1 i32
        i = t22
    end
    declare res Response
    t23 = call Response.status(200 i32)
    declare status.value Response
    status.value = t23
    t24 = ref status.value
    t25 = ref body
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = call Response.text(t24, t27)
    res = t28
    t29 = attr status.value, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t31 = attr status.value, 2 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    declare wire String
    t34 = ref res
    t35 = call Response.bytes(t34)
    wire = t35
    declare want String
    t36 = array "Content-Length: "
    t37 = attr body, 1 i32
    t38 = load t37
    t39 = array ""
    t40 = format "%s%d%s", t36, t38, t39
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    want = t42
    free t40
    if:
        t43 = ref wire
        t44 = ref want
        t45 = call String.chars(t44)
        t46 = call String.find(t43, t45)
        t47 = lt t46, 0 i32
    then t47:
        t48 = ref want
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref wire
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        t52 = attr res, 3 i32
        t53 = ref t52
        call operator.clean(t53)
        t54 = attr res, 2 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = ref body
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
        t59 = ref os.argv
        call operator.clean(t59)
        return 1 i32
    end
    if:
        t60 = ref wire
        t61 = ref body
        t62 = call String.chars(t61)
        t63 = call String.find(t60, t62)
        t64 = lt t63, 0 i32
    then t64:
        t65 = ref want
        t66 = cast t65 to &Array<char>
        call operator.clean(t66)
        t67 = ref wire
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr res, 3 i32
        t70 = ref t69
        call operator.clean(t70)
        t71 = attr res, 2 i32
        t72 = ref t71
        t73 = cast t72 to &Array<char>
        call operator.clean(t73)
        t74 = ref body
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        t76 = ref os.argv
        call operator.clean(t76)
        return 2 i32
    end
    t77 = array "ok\n"
    call io.out(t77)
    t78 = ref want
    t79 = cast t78 to &Array<char>
    call operator.clean(t79)
    t80 = ref wire
    t81 = cast t80 to &Array<char>
    call operator.clean(t81)
    t82 = attr res, 3 i32
    t83 = ref t82
    call operator.clean(t83)
    t84 = attr res, 2 i32
    t85 = ref t84
    t86 = cast t85 to &Array<char>
    call operator.clean(t86)
    t87 = ref body
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    t89 = ref os.argv
    call operator.clean(t89)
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
    declare match.17279 HeapChunk[]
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
        match.17279 = t29
    end
    t30 = load match.17279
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
    declare match.18754 String[]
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
        match.18754 = t29
    end
    t30 = load match.18754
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23466 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23466 = t29
    end
    t30 = load match.23466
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Header>, index i32) &Header:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 011 — request: parse versions and paths stress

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
struct Socket(fd i32)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Request>.pending()
struct Promise<Request>.ok(value Request)
struct Promise<Request>.fail(text String)
spec Promise<Request>(Promise<Request>.pending, Promise<Request>.ok, Promise<Request>.fail)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.lower(self &String) String:
    declare result String
    t0 = load self
    t1 = ref t0
    declare copy String
    t2 = ref copy
    call operator=(t2, t1)
    t3 = load copy
    result = t3
    t4 = attr result, 1 i32
    t5 = load t4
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
        declare c i8
        t11 = attr result, 0 i32
        t12 = load t11
        t13 = load i
        t14 = access t12, t13
        t15 = load t14
        c = t15
        if:
            t16 = load c
            t17 = ge t16, 65 i8
            t18 = load c
            t19 = le t18, 90 i8
            t20 = and t17, t19
        then t20:
            t21 = attr result, 0 i32
            t22 = load t21
            t23 = load i
            t24 = access t22, t23
            t25 = load c
            t26 = cast t25 to i32
            t27 = add t26, 32 i32
            t28 = cast t27 to i8
            t24 = t28
        end
    end
    t29 = load result
    return t29
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.trim(self &String) String:
    declare result String
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load result
        return t4
    end
    declare start i32
    start = 0 i32
    while:
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = lt t5, t8
    then t9:
        declare c i8
        t10 = load self
        t11 = attr t10, 0 i32
        t12 = load t11
        t13 = load start
        t14 = access t12, t13
        t15 = load t14
        c = t15
        declare space u1
        t16 = load c
        t17 = eq t16, 32 i8
        t18 = load c
        t19 = eq t18, 9 i8
        t20 = or t17, t19
        t21 = load c
        t22 = eq t21, 10 i8
        t23 = or t20, t22
        t24 = load c
        t25 = eq t24, 13 i8
        t26 = or t23, t25
        space = t26
        if:
            t27 = load space
            t28 = not t27
        then t28:
            break
        end
        t29 = load start
        t30 = add t29, 1 i32
        start = t30
    end
    declare end i32
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    end = t33
    while:
        t34 = load end
        t35 = load start
        t36 = gt t34, t35
    then t36:
        declare c i8
        t37 = load self
        t38 = attr t37, 0 i32
        t39 = load t38
        t40 = load end
        t41 = sub t40, 1 i32
        t42 = access t39, t41
        t43 = load t42
        c = t43
        declare space u1
        t44 = load c
        t45 = eq t44, 32 i8
        t46 = load c
        t47 = eq t46, 9 i8
        t48 = or t45, t47
        t49 = load c
        t50 = eq t49, 10 i8
        t51 = or t48, t50
        t52 = load c
        t53 = eq t52, 13 i8
        t54 = or t51, t53
        space = t54
        if:
            t55 = load space
            t56 = not t55
        then t56:
            break
        end
        t57 = load end
        t58 = sub t57, 1 i32
        end = t58
    end
    t59 = load start
    t60 = load end
    t61 = call Range.new(t59, t60)
    declare new.value Range
    new.value = t61
    t62 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t63 = ref i.index
        t64 = ref i
        t65 = call operator.in(t62, t63, t64)
    then t65:
        t66 = ref result
        t67 = load self
        t68 = attr t67, 0 i32
        t69 = load t68
        t70 = load i
        t71 = access t69, t70
        t72 = load t71
        call String.push(t66, t72)
    end
    t73 = load result
    return t73
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Request.parse(raw String, socket Socket) Promise<Request>:
    declare end i32
    t0 = ref raw
    t1 = array "\n"
    t2 = call String.find(t0, t1)
    end = t2
    if:
        t3 = load end
        t4 = lt t3, 0 i32
    then t4:
        declare attr Promise<Request>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Request>.fail
        t8 = array "http: bad request line\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref raw
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        return t12
    end
    declare line String
    t15 = ref raw
    t16 = load end
    t17 = call String.substr(t15, 0 i32, t16)
    line = t17
    declare sp1 i32
    t18 = ref line
    t19 = array " "
    t20 = call String.find(t18, t19)
    sp1 = t20
    if:
        t21 = load sp1
        t22 = lt t21, 0 i32
    then t22:
        declare attr Promise<Request>
        t23 = attr attr, 0 i32
        t23 = 2 i32
        t24 = attr attr, 1 i32
        t25 = cast t24 to &Promise<Request>.fail
        t26 = array "http: missing method\n"
        declare copy String
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        t29 = attr t25, 0 i32
        t29 = t28
        t30 = load attr
        t31 = ref line
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = ref raw
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        return t30
    end
    declare rest String
    t35 = ref line
    t36 = load sp1
    t37 = add t36, 1 i32
    t38 = attr line, 1 i32
    t39 = load t38
    t40 = load sp1
    t41 = sub t39, t40
    t42 = sub t41, 1 i32
    t43 = call String.substr(t35, t37, t42)
    rest = t43
    declare sp2 i32
    t44 = ref rest
    t45 = array " "
    t46 = call String.find(t44, t45)
    sp2 = t46
    if:
        t47 = load sp2
        t48 = lt t47, 0 i32
    then t48:
        declare attr Promise<Request>
        t49 = attr attr, 0 i32
        t49 = 2 i32
        t50 = attr attr, 1 i32
        t51 = cast t50 to &Promise<Request>.fail
        t52 = array "http: missing path\n"
        declare copy String
        t53 = ref copy
        call operator=(t53, t52)
        t54 = load copy
        t55 = attr t51, 0 i32
        t55 = t54
        t56 = load attr
        t57 = ref rest
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
        t59 = ref line
        t60 = cast t59 to &Array<char>
        call operator.clean(t60)
        t61 = ref raw
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        return t56
    end
    declare method String
    t63 = ref line
    t64 = load sp1
    t65 = call String.substr(t63, 0 i32, t64)
    method = t65
    declare path String
    t66 = ref rest
    t67 = load sp2
    t68 = call String.substr(t66, 0 i32, t67)
    path = t68
    declare version String
    t69 = ref rest
    t70 = load sp2
    t71 = add t70, 1 i32
    t72 = attr rest, 1 i32
    t73 = load t72
    t74 = load sp2
    t75 = sub t73, t74
    t76 = sub t75, 1 i32
    t77 = call String.substr(t69, t71, t76)
    version = t77
    declare body String
    declare headers Array<Header>
    declare params Array<Header>
    declare sepMark String
    t78 = array "\n\n"
    declare copy String
    t79 = ref copy
    call operator=(t79, t78)
    t80 = load copy
    sepMark = t80
    declare sep i32
    t81 = ref raw
    t82 = ref sepMark
    t83 = call operator$(t82)
    t84 = call String.find(t81, t83)
    sep = t84
    if:
        t85 = load sep
        t86 = ge t85, 0 i32
    then t86:
        t87 = ref raw
        t88 = load sep
        t89 = add t88, 4 i32
        t90 = attr raw, 1 i32
        t91 = load t90
        t92 = load sep
        t93 = sub t91, t92
        t94 = sub t93, 4 i32
        t95 = call String.substr(t87, t89, t94)
        t96 = ref body
        t97 = cast t96 to &Array<char>
        call operator.clean(t97)
        body = t95
        declare i i32
        t98 = load end
        t99 = add t98, 2 i32
        i = t99
        while:
            t100 = load i
            t101 = load sep
            t102 = lt t100, t101
        then t102:
            declare lineEnd i32
            t103 = load i
            lineEnd = t103
            while:
                t104 = load lineEnd
                t105 = load sep
                t106 = lt t104, t105
                t107 = attr raw, 0 i32
                t108 = load t107
                t109 = load lineEnd
                t110 = access t108, t109
                t111 = load t110
                t112 = nq t111, 13 i8
                t113 = and t106, t112
            then t113:
                t114 = load lineEnd
                t115 = add t114, 1 i32
                lineEnd = t115
            end
            declare headerLine String
            t116 = ref raw
            t117 = load i
            t118 = load lineEnd
            t119 = load i
            t120 = sub t118, t119
            t121 = call String.substr(t116, t117, t120)
            headerLine = t121
            declare colon i32
            t122 = ref headerLine
            t123 = array ":"
            t124 = call String.find(t122, t123)
            colon = t124
            if:
                t125 = load colon
                t126 = gt t125, 0 i32
            then t126:
                declare name String
                t127 = ref headerLine
                t128 = load colon
                t129 = call String.substr(t127, 0 i32, t128)
                declare substr.value String
                substr.value = t129
                t130 = ref substr.value
                t131 = call String.trim(t130)
                declare trim.value String
                trim.value = t131
                t132 = ref trim.value
                t133 = call String.lower(t132)
                name = t133
                t134 = ref trim.value
                t135 = cast t134 to &Array<char>
                call operator.clean(t135)
                t136 = ref substr.value
                t137 = cast t136 to &Array<char>
                call operator.clean(t137)
                declare value String
                t138 = ref headerLine
                t139 = load colon
                t140 = add t139, 1 i32
                t141 = attr headerLine, 1 i32
                t142 = load t141
                t143 = load colon
                t144 = sub t142, t143
                t145 = sub t144, 1 i32
                t146 = call String.substr(t138, t140, t145)
                declare substr.value String
                substr.value = t146
                t147 = ref substr.value
                t148 = call String.trim(t147)
                value = t148
                t149 = ref substr.value
                t150 = cast t149 to &Array<char>
                call operator.clean(t150)
                t151 = ref headers
                declare attr Header
                t152 = ref name
                declare copy String
                t153 = ref copy
                call operator=(t153, t152)
                t154 = load copy
                t155 = attr attr, 0 i32
                t155 = t154
                t156 = ref value
                declare copy String
                t157 = ref copy
                call operator=(t157, t156)
                t158 = load copy
                t159 = attr attr, 1 i32
                t159 = t158
                t160 = load attr
                call Array<Header>.push(t151, t160)
                t161 = ref value
                t162 = cast t161 to &Array<char>
                call operator.clean(t162)
                t163 = ref name
                t164 = cast t163 to &Array<char>
                call operator.clean(t164)
            end
            if:
                t165 = load lineEnd
                t166 = add t165, 2 i32
                t167 = load sep
                t168 = le t166, t167
            then t168:
                t169 = load lineEnd
                t170 = add t169, 2 i32
                i = t170
            else:
                t171 = load sep
                i = t171
            end
            t172 = ref headerLine
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
        end
    end
    declare attr Promise<Request>
    t174 = attr attr, 0 i32
    t174 = 1 i32
    t175 = attr attr, 1 i32
    t176 = cast t175 to &Promise<Request>.ok
    declare attr Request
    t177 = ref method
    declare copy String
    t178 = ref copy
    call operator=(t178, t177)
    t179 = load copy
    t180 = attr attr, 0 i32
    t180 = t179
    t181 = ref path
    declare copy String
    t182 = ref copy
    call operator=(t182, t181)
    t183 = load copy
    t184 = attr attr, 1 i32
    t184 = t183
    t185 = ref version
    declare copy String
    t186 = ref copy
    call operator=(t186, t185)
    t187 = load copy
    t188 = attr attr, 2 i32
    t188 = t187
    t189 = ref body
    declare copy String
    t190 = ref copy
    call operator=(t190, t189)
    t191 = load copy
    t192 = attr attr, 3 i32
    t192 = t191
    t193 = load socket
    t194 = attr attr, 4 i32
    t194 = t193
    t195 = ref headers
    declare copy Array<Header>
    t196 = ref copy
    call operator=(t196, t195)
    t197 = load copy
    t198 = attr attr, 5 i32
    t198 = t197
    t199 = ref params
    declare copy Array<Header>
    t200 = ref copy
    call operator=(t200, t199)
    t201 = load copy
    t202 = attr attr, 6 i32
    t202 = t201
    t203 = load attr
    t204 = attr t176, 0 i32
    t204 = t203
    t205 = load attr
    t206 = ref sepMark
    t207 = cast t206 to &Array<char>
    call operator.clean(t207)
    t208 = ref params
    call operator.clean(t208)
    t209 = ref headers
    call operator.clean(t209)
    t210 = ref body
    t211 = cast t210 to &Array<char>
    call operator.clean(t211)
    t212 = ref version
    t213 = cast t212 to &Array<char>
    call operator.clean(t213)
    t214 = ref path
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    t216 = ref method
    t217 = cast t216 to &Array<char>
    call operator.clean(t217)
    t218 = ref rest
    t219 = cast t218 to &Array<char>
    call operator.clean(t219)
    t220 = ref line
    t221 = cast t220 to &Array<char>
    call operator.clean(t221)
    t222 = ref raw
    t223 = cast t222 to &Array<char>
    call operator.clean(t223)
    return t205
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
    declare sock Socket
    declare cases Array<String>
    t17 = ref cases
    t18 = array "GET / HTTP/1.0\n\n"
    t19 = call String.new(t18)
    call Array<String>.push(t17, t19)
    t20 = ref cases
    t21 = array "HEAD /x HTTP/1.1\n\n"
    t22 = call String.new(t21)
    call Array<String>.push(t20, t22)
    t23 = ref cases
    t24 = array "DELETE /a/b/c HTTP/1.1\nHost: z\n\n"
    t25 = call String.new(t24)
    call Array<String>.push(t23, t25)
    t26 = ref cases
    t27 = array "PUT /q?a=1&b=2 HTTP/1.1\n\npayload"
    t28 = call String.new(t27)
    call Array<String>.push(t26, t28)
    declare i i32
    i = 0 i32
    while:
        t29 = load i
        t30 = ref cases
        t31 = call Array<String>.size(t30)
        t32 = lt t29, t31
    then t32:
        t33 = ref cases
        t34 = load i
        t35 = call operator[](t33, t34)
        t36 = load t35
        t37 = ref t35
        declare copy String
        t38 = ref copy
        call operator=(t38, t37)
        t39 = load copy
        t40 = load sock
        t41 = call Request.parse(t39, t40)
        declare parse.value Promise<Request>
        parse.value = t41
        t42 = attr parse.value, 0 i32
        t43 = load t42
        if:
            t44 = eq t43, 2 i32
        then t44:
            t45 = attr parse.value, 1 i32
            t46 = cast t45 to &Promise<Request>.fail
            declare _ &String
            t47 = attr t46, 0 i32
            _ = t47
            t48 = attr parse.value, 0 i32
            t49 = load t48
            if:
                t50 = eq t49, 1 i32
            then t50:
                t51 = attr parse.value, 1 i32
                t52 = cast t51 to &Promise<Request>.ok
                t53 = attr t52, 0 i32
                t54 = attr t53, 6 i32
                t55 = ref t54
                call operator.clean(t55)
                t56 = attr t53, 5 i32
                t57 = ref t56
                call operator.clean(t57)
                t58 = attr t53, 3 i32
                t59 = ref t58
                t60 = cast t59 to &Array<char>
                call operator.clean(t60)
                t61 = attr t53, 2 i32
                t62 = ref t61
                t63 = cast t62 to &Array<char>
                call operator.clean(t63)
                t64 = attr t53, 1 i32
                t65 = ref t64
                t66 = cast t65 to &Array<char>
                call operator.clean(t66)
                t67 = attr t53, 0 i32
                t68 = ref t67
                t69 = cast t68 to &Array<char>
                call operator.clean(t69)
            elif:
                t70 = eq t49, 2 i32
            then t70:
                t71 = attr parse.value, 1 i32
                t72 = cast t71 to &Promise<Request>.fail
                t73 = attr t72, 0 i32
                t74 = ref t73
                t75 = cast t74 to &Array<char>
                call operator.clean(t75)
            end
            t76 = ref cases
            call operator.clean(t76)
            t77 = ref os.argv
            call operator.clean(t77)
            return 1 i32
        elif:
            t78 = eq t43, 0 i32
        then t78:
            t79 = attr parse.value, 0 i32
            t80 = load t79
            if:
                t81 = eq t80, 1 i32
            then t81:
                t82 = attr parse.value, 1 i32
                t83 = cast t82 to &Promise<Request>.ok
                t84 = attr t83, 0 i32
                t85 = attr t84, 6 i32
                t86 = ref t85
                call operator.clean(t86)
                t87 = attr t84, 5 i32
                t88 = ref t87
                call operator.clean(t88)
                t89 = attr t84, 3 i32
                t90 = ref t89
                t91 = cast t90 to &Array<char>
                call operator.clean(t91)
                t92 = attr t84, 2 i32
                t93 = ref t92
                t94 = cast t93 to &Array<char>
                call operator.clean(t94)
                t95 = attr t84, 1 i32
                t96 = ref t95
                t97 = cast t96 to &Array<char>
                call operator.clean(t97)
                t98 = attr t84, 0 i32
                t99 = ref t98
                t100 = cast t99 to &Array<char>
                call operator.clean(t100)
            elif:
                t101 = eq t80, 2 i32
            then t101:
                t102 = attr parse.value, 1 i32
                t103 = cast t102 to &Promise<Request>.fail
                t104 = attr t103, 0 i32
                t105 = ref t104
                t106 = cast t105 to &Array<char>
                call operator.clean(t106)
            end
            t107 = ref cases
            call operator.clean(t107)
            t108 = ref os.argv
            call operator.clean(t108)
            return 2 i32
        elif:
            t109 = eq t43, 1 i32
        then t109:
            t110 = attr parse.value, 1 i32
            t111 = cast t110 to &Promise<Request>.ok
            declare r &Request
            t112 = attr t111, 0 i32
            r = t112
            if:
                t113 = load r
                t114 = attr t113, 0 i32
                t115 = attr t114, 1 i32
                t116 = load t115
                t117 = eq t116, 0 i32
                t118 = load r
                t119 = attr t118, 1 i32
                t120 = attr t119, 1 i32
                t121 = load t120
                t122 = eq t121, 0 i32
                t123 = or t117, t122
            then t123:
                t124 = attr parse.value, 0 i32
                t125 = load t124
                if:
                    t126 = eq t125, 1 i32
                then t126:
                    t127 = attr parse.value, 1 i32
                    t128 = cast t127 to &Promise<Request>.ok
                    t129 = attr t128, 0 i32
                    t130 = attr t129, 6 i32
                    t131 = ref t130
                    call operator.clean(t131)
                    t132 = attr t129, 5 i32
                    t133 = ref t132
                    call operator.clean(t133)
                    t134 = attr t129, 3 i32
                    t135 = ref t134
                    t136 = cast t135 to &Array<char>
                    call operator.clean(t136)
                    t137 = attr t129, 2 i32
                    t138 = ref t137
                    t139 = cast t138 to &Array<char>
                    call operator.clean(t139)
                    t140 = attr t129, 1 i32
                    t141 = ref t140
                    t142 = cast t141 to &Array<char>
                    call operator.clean(t142)
                    t143 = attr t129, 0 i32
                    t144 = ref t143
                    t145 = cast t144 to &Array<char>
                    call operator.clean(t145)
                elif:
                    t146 = eq t125, 2 i32
                then t146:
                    t147 = attr parse.value, 1 i32
                    t148 = cast t147 to &Promise<Request>.fail
                    t149 = attr t148, 0 i32
                    t150 = ref t149
                    t151 = cast t150 to &Array<char>
                    call operator.clean(t151)
                end
                t152 = ref cases
                call operator.clean(t152)
                t153 = ref os.argv
                call operator.clean(t153)
                return 3 i32
            end
        end
        t154 = attr parse.value, 0 i32
        t155 = load t154
        if:
            t156 = eq t155, 1 i32
        then t156:
            t157 = attr parse.value, 1 i32
            t158 = cast t157 to &Promise<Request>.ok
            t159 = attr t158, 0 i32
            t160 = attr t159, 6 i32
            t161 = ref t160
            call operator.clean(t161)
            t162 = attr t159, 5 i32
            t163 = ref t162
            call operator.clean(t163)
            t164 = attr t159, 3 i32
            t165 = ref t164
            t166 = cast t165 to &Array<char>
            call operator.clean(t166)
            t167 = attr t159, 2 i32
            t168 = ref t167
            t169 = cast t168 to &Array<char>
            call operator.clean(t169)
            t170 = attr t159, 1 i32
            t171 = ref t170
            t172 = cast t171 to &Array<char>
            call operator.clean(t172)
            t173 = attr t159, 0 i32
            t174 = ref t173
            t175 = cast t174 to &Array<char>
            call operator.clean(t175)
        elif:
            t176 = eq t155, 2 i32
        then t176:
            t177 = attr parse.value, 1 i32
            t178 = cast t177 to &Promise<Request>.fail
            t179 = attr t178, 0 i32
            t180 = ref t179
            t181 = cast t180 to &Array<char>
            call operator.clean(t181)
        end
        t182 = load i
        t183 = add t182, 1 i32
        i = t183
    end
    t184 = array "GET"
    t185 = call String.new(t184)
    t186 = load sock
    t187 = call Request.parse(t185, t186)
    declare parse.value Promise<Request>
    parse.value = t187
    t188 = attr parse.value, 0 i32
    t189 = load t188
    if:
        t190 = eq t189, 2 i32
    then t190:
        t191 = attr parse.value, 1 i32
        t192 = cast t191 to &Promise<Request>.fail
        declare _ &String
        t193 = attr t192, 0 i32
        _ = t193
    elif:
        t194 = eq t189, 1 i32
    then t194:
        t195 = attr parse.value, 1 i32
        t196 = cast t195 to &Promise<Request>.ok
        declare _ &Request
        t197 = attr t196, 0 i32
        _ = t197
        t198 = attr parse.value, 0 i32
        t199 = load t198
        if:
            t200 = eq t199, 1 i32
        then t200:
            t201 = attr parse.value, 1 i32
            t202 = cast t201 to &Promise<Request>.ok
            t203 = attr t202, 0 i32
            t204 = attr t203, 6 i32
            t205 = ref t204
            call operator.clean(t205)
            t206 = attr t203, 5 i32
            t207 = ref t206
            call operator.clean(t207)
            t208 = attr t203, 3 i32
            t209 = ref t208
            t210 = cast t209 to &Array<char>
            call operator.clean(t210)
            t211 = attr t203, 2 i32
            t212 = ref t211
            t213 = cast t212 to &Array<char>
            call operator.clean(t213)
            t214 = attr t203, 1 i32
            t215 = ref t214
            t216 = cast t215 to &Array<char>
            call operator.clean(t216)
            t217 = attr t203, 0 i32
            t218 = ref t217
            t219 = cast t218 to &Array<char>
            call operator.clean(t219)
        elif:
            t220 = eq t199, 2 i32
        then t220:
            t221 = attr parse.value, 1 i32
            t222 = cast t221 to &Promise<Request>.fail
            t223 = attr t222, 0 i32
            t224 = ref t223
            t225 = cast t224 to &Array<char>
            call operator.clean(t225)
        end
        t226 = ref cases
        call operator.clean(t226)
        t227 = ref os.argv
        call operator.clean(t227)
        return 4 i32
    elif:
        t228 = eq t189, 0 i32
    then t228:
        t229 = attr parse.value, 0 i32
        t230 = load t229
        if:
            t231 = eq t230, 1 i32
        then t231:
            t232 = attr parse.value, 1 i32
            t233 = cast t232 to &Promise<Request>.ok
            t234 = attr t233, 0 i32
            t235 = attr t234, 6 i32
            t236 = ref t235
            call operator.clean(t236)
            t237 = attr t234, 5 i32
            t238 = ref t237
            call operator.clean(t238)
            t239 = attr t234, 3 i32
            t240 = ref t239
            t241 = cast t240 to &Array<char>
            call operator.clean(t241)
            t242 = attr t234, 2 i32
            t243 = ref t242
            t244 = cast t243 to &Array<char>
            call operator.clean(t244)
            t245 = attr t234, 1 i32
            t246 = ref t245
            t247 = cast t246 to &Array<char>
            call operator.clean(t247)
            t248 = attr t234, 0 i32
            t249 = ref t248
            t250 = cast t249 to &Array<char>
            call operator.clean(t250)
        elif:
            t251 = eq t230, 2 i32
        then t251:
            t252 = attr parse.value, 1 i32
            t253 = cast t252 to &Promise<Request>.fail
            t254 = attr t253, 0 i32
            t255 = ref t254
            t256 = cast t255 to &Array<char>
            call operator.clean(t256)
        end
        t257 = ref cases
        call operator.clean(t257)
        t258 = ref os.argv
        call operator.clean(t258)
        return 5 i32
    end
    t259 = attr parse.value, 0 i32
    t260 = load t259
    if:
        t261 = eq t260, 1 i32
    then t261:
        t262 = attr parse.value, 1 i32
        t263 = cast t262 to &Promise<Request>.ok
        t264 = attr t263, 0 i32
        t265 = attr t264, 6 i32
        t266 = ref t265
        call operator.clean(t266)
        t267 = attr t264, 5 i32
        t268 = ref t267
        call operator.clean(t268)
        t269 = attr t264, 3 i32
        t270 = ref t269
        t271 = cast t270 to &Array<char>
        call operator.clean(t271)
        t272 = attr t264, 2 i32
        t273 = ref t272
        t274 = cast t273 to &Array<char>
        call operator.clean(t274)
        t275 = attr t264, 1 i32
        t276 = ref t275
        t277 = cast t276 to &Array<char>
        call operator.clean(t277)
        t278 = attr t264, 0 i32
        t279 = ref t278
        t280 = cast t279 to &Array<char>
        call operator.clean(t280)
    elif:
        t281 = eq t260, 2 i32
    then t281:
        t282 = attr parse.value, 1 i32
        t283 = cast t282 to &Promise<Request>.fail
        t284 = attr t283, 0 i32
        t285 = ref t284
        t286 = cast t285 to &Array<char>
        call operator.clean(t286)
    end
    t287 = array "ok\n"
    call io.out(t287)
    t288 = ref cases
    call operator.clean(t288)
    t289 = ref os.argv
    call operator.clean(t289)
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
    declare match.17574 HeapChunk[]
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
        match.17574 = t29
    end
    t30 = load match.17574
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
    declare match.19049 String[]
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
        match.19049 = t29
    end
    t30 = load match.19049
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23761 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23761 = t29
    end
    t30 = load match.23761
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 012 — router: adversarial path catalog

```ucg
global ura.argc i32
global ura.argv i8[][]
struct in_addr(s_addr u32)
struct sockaddr_in(sin_family u16, sin_port u16, sin_addr in_addr, sin_zero i64)
struct HeapChunk(data i8[], capacity i32, used i32)
struct Maybe<&Heap>.none()
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunkBytes i32, isArena u1)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Address(raw sockaddr_in)
struct Socket(fd i32)
struct Server(socket Socket, address Address)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Header(name String, value String)
struct Array<Header>(data Header[], size i32, capacity i32, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Array<Header>)
struct Request(method String, path String, version String, body String, socket Socket, headers Array<Header>, params Array<Header>)
struct Route(method String, path String, h t0)
struct Array<Route>(data Route[], size i32, capacity i32, heap Maybe<&Heap>)
struct Http(routes Array<Route>, server Server, ready u1, allowOrigin Array<String>, allowMethods Array<String>, allowHeaders Array<String>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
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
struct Mem<Header>.ok(ptr Header[])
struct Mem<Header>.err()
spec Mem<Header>(Mem<Header>.ok, Mem<Header>.err)
struct Mem<Route>.ok(ptr Route[])
struct Mem<Route>.err()
spec Mem<Route>(Mem<Route>.ok, Mem<Route>.err)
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
    declare match.1174 i8[]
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
        match.1174 = t29
    end
    t30 = load match.1174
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
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        t11 = load result
        return t11
    end
    declare end i32
    t12 = load start
    t13 = load count
    t14 = add t12, t13
    end = t14
    if:
        t15 = load end
        t16 = load self
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t15, t18
    then t19:
        t20 = load self
        t21 = attr t20, 1 i32
        t22 = load t21
        end = t22
    end
    t23 = load start
    t24 = load end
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
        t30 = ref result
        t31 = load self
        t32 = attr t31, 0 i32
        t33 = load t32
        t34 = load i
        t35 = access t33, t34
        t36 = load t35
        call String.push(t30, t36)
    end
    t37 = load result
    return t37
end
fn String.find(self &String, text i8[]) i32:
    declare needle i32
    t0 = load text
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    needle = t2
    if:
        t3 = load needle
        t4 = eq t3, 0 i32
    then t4:
        return 0 i32
    end
    if:
        t5 = load needle
        t6 = load self
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = gt t5, t8
    then t9:
        return -1 i32
    end
    t10 = load self
    t11 = attr t10, 1 i32
    t12 = load t11
    t13 = load needle
    t14 = sub t12, t13
    t15 = add t14, 1 i32
    t16 = call Range.new(0 i32, t15)
    declare new.value Range
    new.value = t16
    t17 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t18 = ref i.index
        t19 = ref i
        t20 = call operator.in(t17, t18, t19)
    then t20:
        declare j i32
        j = 0 i32
        while:
            t21 = load j
            t22 = load needle
            t23 = lt t21, t22
            t24 = load self
            t25 = attr t24, 0 i32
            t26 = load t25
            t27 = load i
            t28 = load j
            t29 = add t27, t28
            t30 = access t26, t29
            t31 = load t30
            t32 = load text
            t33 = load j
            t34 = access t32, t33
            t35 = load t34
            t36 = cast t35 to i8
            t37 = eq t31, t36
            t38 = and t23, t37
        then t38:
            t39 = load j
            t40 = add t39, 1 i32
            j = t40
        end
        if:
            t41 = load j
            t42 = load needle
            t43 = eq t41, t42
        then t43:
            t44 = load i
            return t44
        end
    end
    return -1 i32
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
fn operator==(left &String, right &String) u1:
    if:
        t0 = load left
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = load right
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = nq t2, t5
    then t6:
        return 0 u1
    end
    t7 = load left
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        if:
            t15 = load left
            t16 = attr t15, 0 i32
            t17 = load t16
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = load right
            t22 = attr t21, 0 i32
            t23 = load t22
            t24 = load i
            t25 = access t23, t24
            t26 = load t25
            t27 = nq t20, t26
        then t27:
            return 0 u1
        end
    end
    return 1 u1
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
fn operator=(left &Header, right &Header) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    return
end
fn Response.status(code i32) Response:
    declare empty Array<Header>
    declare attr Response
    t0 = load code
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = attr attr, 1 i32
    t2 = 1 i32
    t3 = array ""
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 2 i32
    t6 = t5
    t7 = ref empty
    declare copy Array<Header>
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 3 i32
    t10 = t9
    t11 = load attr
    t12 = ref empty
    call operator.clean(t12)
    return t11
end
fn Response.text(self &Response, body String) Response:
    t0 = load self
    t1 = attr t0, 1 i32
    t1 = 1 i32
    t2 = load self
    t3 = attr t2, 2 i32
    t4 = ref body
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load self
    t8 = attr t7, 2 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t3 = t6
    t11 = load self
    t12 = ref t11
    declare copy Response
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = ref body
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t14
end
fn operator=(left &Response, right &Response) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    t10 = load left
    t11 = attr t10, 2 i32
    t12 = load right
    t13 = attr t12, 2 i32
    t14 = ref t13
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t11 = t16
    t21 = load left
    t22 = attr t21, 3 i32
    t23 = load right
    t24 = attr t23, 3 i32
    t25 = ref t24
    declare copy Array<Header>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t22 = t27
    return
end
fn Http.get(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "GET"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.post(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "POST"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.put(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "PUT"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.delete(self &Http, path String, h t0) void:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = ref t1
    declare attr Route
    t3 = array "DELETE"
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = ref path
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    t10 = attr attr, 1 i32
    t10 = t9
    t11 = load h
    t12 = attr attr, 2 i32
    t12 = t11
    t13 = load attr
    call Array<Route>.push(t2, t13)
    t14 = ref path
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    return
end
fn Http.mount(self &Http, other Http) void:
    t0 = attr other, 0 i32
    t1 = attr t0, 1 i32
    t2 = load t1
    t3 = call Range.new(0 i32, t2)
    declare new.value Range
    new.value = t3
    t4 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t5 = ref i.index
        t6 = ref i
        t7 = call operator.in(t4, t5, t6)
    then t7:
        declare r Route
        t8 = attr other, 0 i32
        t9 = ref t8
        t10 = load i
        t11 = call operator[](t9, t10)
        t12 = load t11
        t13 = ref t11
        declare copy Route
        t14 = ref copy
        call operator=(t14, t13)
        t15 = load copy
        t16 = attr r, 1 i32
        t17 = ref t16
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
        t19 = attr r, 0 i32
        t20 = ref t19
        t21 = cast t20 to &Array<char>
        call operator.clean(t21)
        r = t15
        t22 = load self
        t23 = attr t22, 0 i32
        t24 = ref t23
        t25 = ref r
        declare copy Route
        t26 = ref copy
        call operator=(t26, t25)
        t27 = load copy
        call Array<Route>.push(t24, t27)
        t28 = attr r, 1 i32
        t29 = ref t28
        t30 = cast t29 to &Array<char>
        call operator.clean(t30)
        t31 = attr r, 0 i32
        t32 = ref t31
        t33 = cast t32 to &Array<char>
        call operator.clean(t33)
    end
    t34 = attr other, 5 i32
    t35 = ref t34
    call operator.clean(t35)
    t36 = attr other, 4 i32
    t37 = ref t36
    call operator.clean(t37)
    t38 = attr other, 3 i32
    t39 = ref t38
    call operator.clean(t39)
    t40 = attr other, 0 i32
    t41 = ref t40
    call operator.clean(t41)
    return
end
fn Http.routePath(self &Http, path String) String:
    declare q i32
    t0 = ref path
    t1 = array "?"
    t2 = call String.find(t0, t1)
    q = t2
    if:
        t3 = load q
        t4 = lt t3, 0 i32
    then t4:
        t5 = load path
        return t5
    end
    t6 = ref path
    t7 = load q
    t8 = call String.substr(t6, 0 i32, t7)
    t9 = ref path
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    return t8
end
fn Http.find(self &Http, method String, path String) i32:
    declare clean String
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Http.routePath(t1, t4)
    clean = t5
    t6 = load self
    t7 = attr t6, 0 i32
    t8 = attr t7, 1 i32
    t9 = load t8
    t10 = call Range.new(0 i32, t9)
    declare new.value Range
    new.value = t10
    t11 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t12 = ref i.index
        t13 = ref i
        t14 = call operator.in(t11, t12, t13)
    then t14:
        declare r Route
        t15 = load self
        t16 = attr t15, 0 i32
        t17 = ref t16
        t18 = load i
        t19 = call operator[](t17, t18)
        t20 = load t19
        t21 = ref t19
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        r = t23
        if:
            t24 = attr r, 0 i32
            t25 = ref t24
            t26 = ref method
            t27 = call operator==(t25, t26)
            t28 = attr r, 1 i32
            t29 = ref t28
            t30 = ref clean
            t31 = call operator==(t29, t30)
            t32 = and t27, t31
        then t32:
            t33 = load i
            t34 = attr r, 1 i32
            t35 = ref t34
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            t37 = attr r, 0 i32
            t38 = ref t37
            t39 = cast t38 to &Array<char>
            call operator.clean(t39)
            t40 = ref clean
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
            t42 = ref path
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
            t44 = ref method
            t45 = cast t44 to &Array<char>
            call operator.clean(t45)
            return t33
        end
        t46 = attr r, 1 i32
        t47 = ref t46
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = attr r, 0 i32
        t50 = ref t49
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
    end
    t52 = ref clean
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref path
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = ref method
    t57 = cast t56 to &Array<char>
    call operator.clean(t57)
    return -1 i32
end
fn operator=(left &Http, right &Http) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy Array<Route>
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    call operator.clean(t9)
    t1 = t6
    t10 = load left
    t11 = attr t10, 1 i32
    t12 = load right
    t13 = attr t12, 1 i32
    t14 = ref t13
    declare copy Server
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t11 = t16
    t17 = load left
    t18 = attr t17, 2 i32
    t19 = load right
    t20 = attr t19, 2 i32
    t21 = load t20
    t18 = t21
    t22 = load left
    t23 = attr t22, 3 i32
    t24 = load right
    t25 = attr t24, 3 i32
    t26 = ref t25
    declare copy Array<String>
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = load left
    t30 = attr t29, 3 i32
    t31 = ref t30
    call operator.clean(t31)
    t23 = t28
    t32 = load left
    t33 = attr t32, 4 i32
    t34 = load right
    t35 = attr t34, 4 i32
    t36 = ref t35
    declare copy Array<String>
    t37 = ref copy
    call operator=(t37, t36)
    t38 = load copy
    t39 = load left
    t40 = attr t39, 4 i32
    t41 = ref t40
    call operator.clean(t41)
    t33 = t38
    t42 = load left
    t43 = attr t42, 5 i32
    t44 = load right
    t45 = attr t44, 5 i32
    t46 = ref t45
    declare copy Array<String>
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    t49 = load left
    t50 = attr t49, 5 i32
    t51 = ref t50
    call operator.clean(t51)
    t43 = t48
    return
end
fn operator=(left &Route, right &Route) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy String
    t5 = ref copy
    call operator=(t5, t4)
    t6 = load copy
    t7 = load left
    t8 = attr t7, 0 i32
    t9 = ref t8
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t1 = t6
    t11 = load left
    t12 = attr t11, 1 i32
    t13 = load right
    t14 = attr t13, 1 i32
    t15 = ref t14
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = ref t19
    t21 = cast t20 to &Array<char>
    call operator.clean(t21)
    t12 = t17
    t22 = load left
    t23 = attr t22, 2 i32
    t24 = load right
    t25 = attr t24, 2 i32
    t26 = load t25
    t23 = t26
    return
end
fn operator=(left &Server, right &Server) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    t5 = load left
    t6 = attr t5, 1 i32
    t7 = load right
    t8 = attr t7, 1 i32
    t9 = load t8
    t6 = t9
    return
end
fn hi(req &Request) Response:
    t0 = call Response.status(200 i32)
    declare status.value Response
    status.value = t0
    t1 = ref status.value
    t2 = array "hi"
    t3 = call String.new(t2)
    t4 = call Response.text(t1, t3)
    t5 = attr status.value, 3 i32
    t6 = ref t5
    call operator.clean(t6)
    t7 = attr status.value, 2 i32
    t8 = ref t7
    t9 = cast t8 to &Array<char>
    call operator.clean(t9)
    return t4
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
    declare app Http
    t17 = ref app
    t18 = array "/"
    declare copy String
    t19 = ref copy
    call operator=(t19, t18)
    t20 = load copy
    call Http.get(t17, t20, hi)
    t21 = ref app
    t22 = array "/book"
    declare copy String
    t23 = ref copy
    call operator=(t23, t22)
    t24 = load copy
    call Http.get(t21, t24, hi)
    t25 = ref app
    t26 = array "/book"
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    call Http.post(t25, t28, hi)
    t29 = ref app
    t30 = array "/slots"
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    call Http.get(t29, t32, hi)
    t33 = ref app
    t34 = array "/slots/open"
    declare copy String
    t35 = ref copy
    call operator=(t35, t34)
    t36 = load copy
    call Http.get(t33, t36, hi)
    t37 = ref app
    t38 = array "/slots/1"
    declare copy String
    t39 = ref copy
    call operator=(t39, t38)
    t40 = load copy
    call Http.put(t37, t40, hi)
    t41 = ref app
    t42 = array "/slots/1"
    declare copy String
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    call Http.delete(t41, t44, hi)
    t45 = ref app
    t46 = ref app
    declare copy Http
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    call Http.mount(t45, t48)
    if:
        t49 = ref app
        t50 = array "GET"
        declare copy String
        t51 = ref copy
        call operator=(t51, t50)
        t52 = load copy
        t53 = array "/"
        declare copy String
        t54 = ref copy
        call operator=(t54, t53)
        t55 = load copy
        t56 = call Http.find(t49, t52, t55)
        t57 = lt t56, 0 i32
    then t57:
        t58 = attr app, 5 i32
        t59 = ref t58
        call operator.clean(t59)
        t60 = attr app, 4 i32
        t61 = ref t60
        call operator.clean(t61)
        t62 = attr app, 3 i32
        t63 = ref t62
        call operator.clean(t63)
        t64 = attr app, 0 i32
        t65 = ref t64
        call operator.clean(t65)
        t66 = ref os.argv
        call operator.clean(t66)
        return 1 i32
    end
    if:
        t67 = ref app
        t68 = array "POST"
        declare copy String
        t69 = ref copy
        call operator=(t69, t68)
        t70 = load copy
        t71 = array "/book"
        declare copy String
        t72 = ref copy
        call operator=(t72, t71)
        t73 = load copy
        t74 = call Http.find(t67, t70, t73)
        t75 = lt t74, 0 i32
    then t75:
        t76 = attr app, 5 i32
        t77 = ref t76
        call operator.clean(t77)
        t78 = attr app, 4 i32
        t79 = ref t78
        call operator.clean(t79)
        t80 = attr app, 3 i32
        t81 = ref t80
        call operator.clean(t81)
        t82 = attr app, 0 i32
        t83 = ref t82
        call operator.clean(t83)
        t84 = ref os.argv
        call operator.clean(t84)
        return 2 i32
    end
    if:
        t85 = ref app
        t86 = array "GET"
        declare copy String
        t87 = ref copy
        call operator=(t87, t86)
        t88 = load copy
        t89 = array "/slots/open?x=1"
        declare copy String
        t90 = ref copy
        call operator=(t90, t89)
        t91 = load copy
        t92 = call Http.find(t85, t88, t91)
        t93 = lt t92, 0 i32
    then t93:
        t94 = attr app, 5 i32
        t95 = ref t94
        call operator.clean(t95)
        t96 = attr app, 4 i32
        t97 = ref t96
        call operator.clean(t97)
        t98 = attr app, 3 i32
        t99 = ref t98
        call operator.clean(t99)
        t100 = attr app, 0 i32
        t101 = ref t100
        call operator.clean(t101)
        t102 = ref os.argv
        call operator.clean(t102)
        return 3 i32
    end
    if:
        t103 = ref app
        t104 = array "PUT"
        declare copy String
        t105 = ref copy
        call operator=(t105, t104)
        t106 = load copy
        t107 = array "/slots/1"
        declare copy String
        t108 = ref copy
        call operator=(t108, t107)
        t109 = load copy
        t110 = call Http.find(t103, t106, t109)
        t111 = lt t110, 0 i32
    then t111:
        t112 = attr app, 5 i32
        t113 = ref t112
        call operator.clean(t113)
        t114 = attr app, 4 i32
        t115 = ref t114
        call operator.clean(t115)
        t116 = attr app, 3 i32
        t117 = ref t116
        call operator.clean(t117)
        t118 = attr app, 0 i32
        t119 = ref t118
        call operator.clean(t119)
        t120 = ref os.argv
        call operator.clean(t120)
        return 4 i32
    end
    if:
        t121 = ref app
        t122 = array "DELETE"
        declare copy String
        t123 = ref copy
        call operator=(t123, t122)
        t124 = load copy
        t125 = array "/slots/1"
        declare copy String
        t126 = ref copy
        call operator=(t126, t125)
        t127 = load copy
        t128 = call Http.find(t121, t124, t127)
        t129 = lt t128, 0 i32
    then t129:
        t130 = attr app, 5 i32
        t131 = ref t130
        call operator.clean(t131)
        t132 = attr app, 4 i32
        t133 = ref t132
        call operator.clean(t133)
        t134 = attr app, 3 i32
        t135 = ref t134
        call operator.clean(t135)
        t136 = attr app, 0 i32
        t137 = ref t136
        call operator.clean(t137)
        t138 = ref os.argv
        call operator.clean(t138)
        return 5 i32
    end
    if:
        t139 = ref app
        t140 = array "GET"
        declare copy String
        t141 = ref copy
        call operator=(t141, t140)
        t142 = load copy
        t143 = array "/book"
        declare copy String
        t144 = ref copy
        call operator=(t144, t143)
        t145 = load copy
        t146 = call Http.find(t139, t142, t145)
        t147 = lt t146, 0 i32
    then t147:
        t148 = attr app, 5 i32
        t149 = ref t148
        call operator.clean(t149)
        t150 = attr app, 4 i32
        t151 = ref t150
        call operator.clean(t151)
        t152 = attr app, 3 i32
        t153 = ref t152
        call operator.clean(t153)
        t154 = attr app, 0 i32
        t155 = ref t154
        call operator.clean(t155)
        t156 = ref os.argv
        call operator.clean(t156)
        return 6 i32
    end
    if:
        t157 = ref app
        t158 = array "PATCH"
        declare copy String
        t159 = ref copy
        call operator=(t159, t158)
        t160 = load copy
        t161 = array "/book"
        declare copy String
        t162 = ref copy
        call operator=(t162, t161)
        t163 = load copy
        t164 = call Http.find(t157, t160, t163)
        t165 = ge t164, 0 i32
    then t165:
        t166 = attr app, 5 i32
        t167 = ref t166
        call operator.clean(t167)
        t168 = attr app, 4 i32
        t169 = ref t168
        call operator.clean(t169)
        t170 = attr app, 3 i32
        t171 = ref t170
        call operator.clean(t171)
        t172 = attr app, 0 i32
        t173 = ref t172
        call operator.clean(t173)
        t174 = ref os.argv
        call operator.clean(t174)
        return 7 i32
    end
    if:
        t175 = attr app, 0 i32
        t176 = attr t175, 1 i32
        t177 = load t176
        t178 = lt t177, 14 i32
    then t178:
        t179 = attr app, 5 i32
        t180 = ref t179
        call operator.clean(t180)
        t181 = attr app, 4 i32
        t182 = ref t181
        call operator.clean(t182)
        t183 = attr app, 3 i32
        t184 = ref t183
        call operator.clean(t184)
        t185 = attr app, 0 i32
        t186 = ref t185
        call operator.clean(t186)
        t187 = ref os.argv
        call operator.clean(t187)
        return 8 i32
    end
    t188 = array "ok\n"
    call io.out(t188)
    t189 = attr app, 5 i32
    t190 = ref t189
    call operator.clean(t190)
    t191 = attr app, 4 i32
    t192 = ref t191
    call operator.clean(t192)
    t193 = attr app, 3 i32
    t194 = ref t193
    call operator.clean(t194)
    t195 = attr app, 0 i32
    t196 = ref t195
    call operator.clean(t196)
    t197 = ref os.argv
    call operator.clean(t197)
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
    declare match.17485 HeapChunk[]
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
        match.17485 = t29
    end
    t30 = load match.17485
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
    declare match.18960 String[]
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
        match.18960 = t29
    end
    t30 = load match.18960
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
fn operator=(left &Array<String>, right &Array<String>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<String>.reserve(t1, t4)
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
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<String>.push(t13, t23)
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
fn Array<Header>.grow(self &Array<Header>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Header
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Header[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Header[]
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
        t27 = sizeof Header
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
fn Array<Header>.reserve(self &Array<Header>, capacity i32) void:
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
        call Array<Header>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Header[]
    declare match.23672 Header[]
    t19 = load capacity
    t20 = call Raw<Header>.alloc(t19)
    declare alloc.value Mem<Header>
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
        t26 = cast t25 to &Mem<Header>.ok
        declare ptr &Header[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.23672 = t29
    end
    t30 = load match.23672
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
        t42 = call Raw<Header>.copy(t35, t38, t41)
        declare copy.value Mem<Header>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Header>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Header>.ok
            declare p &Header[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Header>.release(t53)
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
fn Array<Header>.push(self &Array<Header>, value Header) void:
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
        call Array<Header>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Header
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Header>.clear(self &Array<Header>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Header
    end
    return
end
fn operator=(left &Array<Header>, right &Array<Header>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Header>.reserve(t1, t4)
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
        declare copy Header
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Header>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Header>) void:
    t0 = load list
    t1 = ref t0
    call Array<Header>.clear(t1)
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
fn Array<Route>.grow(self &Array<Route>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Route
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Route[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Route[]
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
        t27 = sizeof Route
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
fn Array<Route>.reserve(self &Array<Route>, capacity i32) void:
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
        call Array<Route>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Route[]
    declare match.24553 Route[]
    t19 = load capacity
    t20 = call Raw<Route>.alloc(t19)
    declare alloc.value Mem<Route>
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
        t26 = cast t25 to &Mem<Route>.ok
        declare ptr &Route[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.24553 = t29
    end
    t30 = load match.24553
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
        t42 = call Raw<Route>.copy(t35, t38, t41)
        declare copy.value Mem<Route>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Route>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Route>.ok
            declare p &Route[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Route>.release(t53)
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
fn Array<Route>.push(self &Array<Route>, value Route) void:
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
        call Array<Route>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Route
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t20 = t23
    t24 = load self
    t25 = attr t24, 1 i32
    t26 = load t25
    t27 = add t26, 1 i32
    t25 = t27
    t28 = attr value, 1 i32
    t29 = ref t28
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
    t31 = attr value, 0 i32
    t32 = ref t31
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return
end
fn Array<Route>.clear(self &Array<Route>) void:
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
        t15 = attr t14, 1 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 0 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t14 = 0 Route
    end
    return
end
fn operator=(left &Array<Route>, right &Array<Route>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Route>.reserve(t1, t4)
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
        declare copy Route
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Route>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Route>, index i32) &Route:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Route>) void:
    t0 = load list
    t1 = ref t0
    call Array<Route>.clear(t1)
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
fn Raw<Header>.alloc(count i32) Mem<Header>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Header>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Header>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Header
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Header>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Header>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Header>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Header>.ok
    t20 = load raw
    t21 = cast t20 to Header[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Header>.copy(dst Header[], src Header[], count i32) Mem<Header>:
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
        declare attr Mem<Header>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Header>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Header
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Header>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Header>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Header>.release(data Header[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Route>.alloc(count i32) Mem<Route>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Route>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Route>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Route
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Route>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Route>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Route>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Route>.ok
    t20 = load raw
    t21 = cast t20 to Route[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Route>.copy(dst Route[], src Route[], count i32) Mem<Route>:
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
        declare attr Mem<Route>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Route>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Route
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Route>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Route>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Route>.release(data Route[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

