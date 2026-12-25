# parser ucg

## 021 — array: 1D i32 array: literal, index read, indexed write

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    t17 = array [10 i32, 20 i32, 30 i32]
    a = t17
    t18 = array "a[0]="
    t19 = load a
    t20 = access t19, 0 i32
    t21 = load t20
    t22 = array " a[1]="
    t23 = load a
    t24 = access t23, 1 i32
    t25 = load t24
    t26 = array " a[2]="
    t27 = load a
    t28 = access t27, 2 i32
    t29 = load t28
    t30 = array "\n"
    t31 = format "%s%d%s%d%s%d%s", t18, t21, t22, t25, t26, t29, t30
    call io.out(t31)
    free t31
    t32 = load a
    t33 = access t32, 1 i32
    t33 = 99 i32
    t34 = array "after a[1]=99: "
    t35 = load a
    t36 = access t35, 1 i32
    t37 = load t36
    t38 = array "\n"
    t39 = format "%s%d%s", t34, t37, t38
    call io.out(t39)
    free t39
    t40 = ref os.argv
    call operator.clean(t40)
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
    declare match.10216 HeapChunk[]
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
        match.10216 = t29
    end
    t30 = load match.10216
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
    declare match.11966 String[]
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
        match.11966 = t29
    end
    t30 = load match.11966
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

## 022 — array: variable index and element arithmetic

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    t17 = array [5 i32, 10 i32, 15 i32, 20 i32]
    a = t17
    declare i i32
    i = 3 i32
    t18 = array "a[i]="
    t19 = load a
    t20 = load i
    t21 = access t19, t20
    t22 = load t21
    t23 = array " a[i-1]="
    t24 = load a
    t25 = load i
    t26 = sub t25, 1 i32
    t27 = access t24, t26
    t28 = load t27
    t29 = array "\n"
    t30 = format "%s%d%s%d%s", t18, t22, t23, t28, t29
    call io.out(t30)
    free t30
    t31 = array "a[0]+a[3]="
    t32 = load a
    t33 = access t32, 0 i32
    t34 = load t33
    t35 = load a
    t36 = access t35, 3 i32
    t37 = load t36
    t38 = add t34, t37
    t39 = array "\n"
    t40 = format "%s%d%s", t31, t38, t39
    call io.out(t40)
    free t40
    t41 = ref os.argv
    call operator.clean(t41)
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
    declare match.10218 HeapChunk[]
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
        match.10218 = t29
    end
    t30 = load match.10218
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
    declare match.11968 String[]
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
        match.11968 = t29
    end
    t30 = load match.11968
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

## 023 — array: arrays of bool, char, f32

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare b u1[]
    t17 = array [1 u1, 0 u1, 1 u1]
    b = t17
    declare c i8[]
    t18 = array [97 i8, 98 i8, 99 i8]
    c = t18
    declare f f32[]
    t19 = array [1.5 f32, 2.5 f32, 3.0 f32]
    f = t19
    t20 = array "b[0]="
    t21 = load b
    t22 = access t21, 0 i32
    t23 = load t22
    t24 = array " c[1]="
    t25 = load c
    t26 = access t25, 1 i32
    t27 = load t26
    t28 = cast t27 to i32
    t29 = array " f[2]="
    t30 = load f
    t31 = access t30, 2 i32
    t32 = load t31
    t33 = cast t32 to f64
    t34 = array "\n"
    t35 = format "%s%s%s%c%s%f%s", t20, t23, t24, t28, t29, t33, t34
    call io.out(t35)
    free t35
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
    declare match.10213 HeapChunk[]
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
        match.10213 = t29
    end
    t30 = load match.10213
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
    declare match.11963 String[]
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
        match.11963 = t29
    end
    t30 = load match.11963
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

## 024 — function: single ref param: buff hero hp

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
fn buff(hp &i32) void:
    t0 = load hp
    t1 = load hp
    t2 = load t1
    t3 = add t2, 20 i32
    t0 = t3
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
    declare hero_hp i32
    hero_hp = 80 i32
    t17 = ref hero_hp
    call buff(t17)
    t18 = array "<"
    t19 = load hero_hp
    t20 = array ">\n"
    t21 = format "%s%d%s", t18, t19, t20
    call io.out(t21)
    free t21
    t22 = ref os.argv
    call operator.clean(t22)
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
    declare match.10204 HeapChunk[]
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
        match.10204 = t29
    end
    t30 = load match.10204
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
    declare match.11954 String[]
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
        match.11954 = t29
    end
    t30 = load match.11954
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

## 025 — function: swap two weapon damage values via refs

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
fn swap_weapons(a &i32, b &i32) void:
    declare temp i32
    t0 = load a
    t1 = load t0
    temp = t1
    t2 = load a
    t3 = load b
    t4 = load t3
    t2 = t4
    t5 = load b
    t6 = load temp
    t5 = t6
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
    declare sword i32
    sword = 30 i32
    declare dagger i32
    dagger = 15 i32
    t17 = ref sword
    t18 = ref dagger
    call swap_weapons(t17, t18)
    t19 = array "<"
    t20 = load sword
    t21 = array " "
    t22 = load dagger
    t23 = array ">\n"
    t24 = format "%s%d%s%d%s", t19, t20, t21, t22, t23
    call io.out(t24)
    free t24
    t25 = ref os.argv
    call operator.clean(t25)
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
    declare match.10215 HeapChunk[]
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
        match.10215 = t29
    end
    t30 = load match.10215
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
    declare match.11965 String[]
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
        match.11965 = t29
    end
    t30 = load match.11965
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

## 026 — function: refs used in expression, return result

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
fn add_xp(a &i32, b &i32) i32:
    declare result i32
    t0 = load a
    t1 = load t0
    t2 = load b
    t3 = load t2
    t4 = add t1, t3
    result = t4
    t5 = load result
    return t5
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
    declare kill_xp i32
    kill_xp = 30 i32
    declare bonus_xp i32
    bonus_xp = 20 i32
    declare z i32
    t17 = ref kill_xp
    t18 = ref bonus_xp
    t19 = call add_xp(t17, t18)
    z = t19
    t20 = array "<"
    t21 = load z
    t22 = array ">\n"
    t23 = format "%s%d%s", t20, t21, t22
    call io.out(t23)
    free t23
    t24 = ref os.argv
    call operator.clean(t24)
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
    declare match.10212 HeapChunk[]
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
        match.10212 = t29
    end
    t30 = load match.10212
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
    declare match.11962 String[]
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
        match.11962 = t29
    end
    t30 = load match.11962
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

## 027 — function: compound ref assign through in a loop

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
fn tick(kills &i32) void:
    t0 = load kills
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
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
    declare kills i32
    kills = 0 i32
    declare i i32
    i = 0 i32
    while:
        t17 = load i
        t18 = lt t17, 5 i32
    then t18:
        t19 = ref kills
        call tick(t19)
        t20 = load i
        t21 = add t20, 1 i32
        i = t21
    end
    t22 = array "<"
    t23 = load kills
    t24 = array ">\n"
    t25 = format "%s%d%s", t22, t23, t24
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
    declare match.10213 HeapChunk[]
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
        match.10213 = t29
    end
    t30 = load match.10213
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
    declare match.11963 String[]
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
        match.11963 = t29
    end
    t30 = load match.11963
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

## 028 — function: ref-to-value: ref passing a where value is expected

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
fn show_hp(hp i32) void:
    t0 = array "HP: "
    t1 = load hp
    t2 = array "\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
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
    declare hero_hp i32
    hero_hp = 75 i32
    declare r &i32
    t17 = ref hero_hp
    r = t17
    t18 = load r
    t19 = load t18
    call show_hp(t19)
    t20 = ref os.argv
    call operator.clean(t20)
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
    declare match.10203 HeapChunk[]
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
        match.10203 = t29
    end
    t30 = load match.10203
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
    declare match.11953 String[]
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
        match.11953 = t29
    end
    t30 = load match.11953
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

## 029 — ref: basic ref: bind to hp, ref write through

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare hp i32
    hp = 100 i32
    declare r &i32
    t17 = ref hp
    r = t17
    t18 = load r
    t18 = 0 i32
    t19 = array "<"
    t20 = load hp
    t21 = array ">\n"
    t22 = format "%s%d%s", t19, t20, t21
    call io.out(t22)
    free t22
    t23 = ref os.argv
    call operator.clean(t23)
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
    declare match.10199 HeapChunk[]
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
        match.10199 = t29
    end
    t30 = load match.10199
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
    declare match.11949 String[]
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
        match.11949 = t29
    end
    t30 = load match.11949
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

## 030 — ref: aliasing: two refs to same hp, both see mutations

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare hp i32
    hp = 100 i32
    declare a &i32
    t17 = ref hp
    a = t17
    declare b &i32
    t18 = ref hp
    b = t18
    t19 = load a
    t19 = 80 i32
    t20 = load b
    t21 = load b
    t22 = load t21
    t23 = sub t22, 10 i32
    t20 = t23
    t24 = array "<"
    t25 = load hp
    t26 = array ">\n"
    t27 = format "%s%d%s", t24, t25, t26
    call io.out(t27)
    free t27
    t28 = ref os.argv
    call operator.clean(t28)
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
    declare match.10207 HeapChunk[]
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
        match.10207 = t29
    end
    t30 = load match.10207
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
    declare match.11957 String[]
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
        match.11957 = t29
    end
    t30 = load match.11957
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

## 031 — ref: compound ref assignment through in a loop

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare xp i32
    xp = 0 i32
    declare xp_gain i32
    xp_gain = 50 i32
    declare r &i32
    t17 = ref xp
    r = t17
    declare i i32
    i = 0 i32
    while:
        t18 = load i
        t19 = lt t18, 4 i32
    then t19:
        t20 = load r
        t21 = load xp_gain
        t22 = load t20
        t23 = add t22, t21
        t20 = t23
        t24 = load i
        t25 = add t24, 1 i32
        i = t25
    end
    t26 = array "<"
    t27 = load xp
    t28 = array ">\n"
    t29 = format "%s%d%s", t26, t27, t28
    call io.out(t29)
    free t29
    t30 = ref os.argv
    call operator.clean(t30)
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
    declare match.10214 HeapChunk[]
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
        match.10214 = t29
    end
    t30 = load match.10214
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
    declare match.11964 String[]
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
        match.11964 = t29
    end
    t30 = load match.11964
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

## 032 — ref: separate refs to different vars: hp ref ref and mp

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare hp i32
    hp = 100 i32
    declare mp i32
    mp = 50 i32
    declare shield &i32
    t17 = ref hp
    shield = t17
    t18 = load shield
    t19 = load shield
    t20 = load t19
    t21 = sub t20, 30 i32
    t18 = t21
    t22 = array "HP after hit:   "
    t23 = load hp
    t24 = array "\n"
    t25 = format "%s%d%s", t22, t23, t24
    call io.out(t25)
    free t25
    declare mana &i32
    t26 = ref mp
    mana = t26
    t27 = load mana
    t28 = load mana
    t29 = load t28
    t30 = sub t29, 20 i32
    t27 = t30
    t31 = array "MP after spell: "
    t32 = load mp
    t33 = array "\n"
    t34 = format "%s%d%s", t31, t32, t33
    call io.out(t34)
    free t34
    t35 = ref os.argv
    call operator.clean(t35)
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
    declare match.10218 HeapChunk[]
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
        match.10218 = t29
    end
    t30 = load match.10218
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
    declare match.11968 String[]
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
        match.11968 = t29
    end
    t30 = load match.11968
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

## 033 — ref: multiply and subtract through refs: f64 shield, pay mana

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare shield i32
    shield = 10 i32
    declare mp i32
    mp = 80 i32
    declare s &i32
    t17 = ref shield
    s = t17
    declare m &i32
    t18 = ref mp
    m = t18
    t19 = load s
    t20 = load t19
    t21 = mul t20, 2 i32
    t19 = t21
    t22 = load m
    t23 = load t22
    t24 = sub t23, 25 i32
    t22 = t24
    t25 = array "<"
    t26 = load shield
    t27 = array " "
    t28 = load mp
    t29 = array ">\n"
    t30 = format "%s%d%s%d%s", t25, t26, t27, t28, t29
    call io.out(t30)
    free t30
    t31 = ref os.argv
    call operator.clean(t31)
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
    declare match.10212 HeapChunk[]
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
        match.10212 = t29
    end
    t30 = load match.10212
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
    declare match.11962 String[]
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
        match.11962 = t29
    end
    t30 = load match.11962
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

## 034 — ref: chain of compound mutations ref through a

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare score i32
    score = 0 i32
    declare r &i32
    t17 = ref score
    r = t17
    t18 = load r
    t19 = load t18
    t20 = add t19, 100 i32
    t18 = t20
    t21 = load r
    t22 = load t21
    t23 = add t22, 50 i32
    t21 = t23
    t24 = load r
    t25 = load t24
    t26 = mul t25, 2 i32
    t24 = t26
    t27 = load r
    t28 = load t27
    t29 = sub t28, 30 i32
    t27 = t29
    t30 = array "<"
    t31 = load score
    t32 = array ">\n"
    t33 = format "%s%d%s", t30, t31, t32
    call io.out(t33)
    free t33
    t34 = ref os.argv
    call operator.clean(t34)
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
    declare match.10213 HeapChunk[]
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
        match.10213 = t29
    end
    t30 = load match.10213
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
    declare match.11963 String[]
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
        match.11963 = t29
    end
    t30 = load match.11963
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

## 035 — ref: reference in conditional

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare hp i32
    hp = 75 i32
    declare r &i32
    t17 = ref hp
    r = t17
    if:
        t18 = load r
        t19 = load t18
        t20 = gt t19, 50 i32
    then t20:
        t21 = array "healthy\n"
        call io.out(t21)
    else:
        t22 = array "critical\n"
        call io.out(t22)
    end
    t23 = ref os.argv
    call operator.clean(t23)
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
    declare match.10202 HeapChunk[]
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
        match.10202 = t29
    end
    t30 = load match.10202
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
    declare match.11952 String[]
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
        match.11952 = t29
    end
    t30 = load match.11952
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

## 036 — ref: a ref reads correctly through every operator + as a by-value arg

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare x i32
    x = 12 i32
    declare r &i32
    t17 = ref x
    r = t17
    t18 = array ""
    t19 = load r
    t20 = load t19
    t21 = add t20, 3 i32
    t22 = array "\n"
    t23 = format "%s%d%s", t18, t21, t22
    call io.out(t23)
    free t23
    t24 = array ""
    t25 = load r
    t26 = load t25
    t27 = sub t26, 5 i32
    t28 = array "\n"
    t29 = format "%s%d%s", t24, t27, t28
    call io.out(t29)
    free t29
    t30 = array ""
    t31 = load r
    t32 = load t31
    t33 = mul t32, 2 i32
    t34 = array "\n"
    t35 = format "%s%d%s", t30, t33, t34
    call io.out(t35)
    free t35
    t36 = array ""
    t37 = load r
    t38 = load t37
    t39 = gt t38, 10 i32
    t40 = array "\n"
    t41 = format "%s%s%s", t36, t39, t40
    call io.out(t41)
    free t41
    t42 = array ""
    t43 = load r
    t44 = load t43
    t45 = eq t44, 12 i32
    t46 = array "\n"
    t47 = format "%s%s%s", t42, t45, t46
    call io.out(t47)
    free t47
    t48 = array ""
    t49 = load r
    t50 = load t49
    t51 = and t50, 10 i32
    t52 = array "\n"
    t53 = format "%s%d%s", t48, t51, t52
    call io.out(t53)
    free t53
    t54 = array ""
    t55 = load r
    t56 = load t55
    t57 = shl t56, 1 i32
    t58 = array "\n"
    t59 = format "%s%d%s", t54, t57, t58
    call io.out(t59)
    free t59
    t60 = array ""
    t61 = load r
    t62 = load t61
    t63 = neg t62
    t64 = array "\n"
    t65 = format "%s%d%s", t60, t63, t64
    call io.out(t65)
    free t65
    t66 = array ""
    t67 = load r
    t68 = load t67
    t69 = not t68
    t70 = array "\n"
    t71 = format "%s%d%s", t66, t69, t70
    call io.out(t71)
    free t71
    t72 = array ""
    t73 = load r
    t74 = load t73
    t75 = call twice(t74)
    t76 = array "\n"
    t77 = format "%s%d%s", t72, t75, t76
    call io.out(t77)
    free t77
    t78 = ref os.argv
    call operator.clean(t78)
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
    declare match.10276 HeapChunk[]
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
        match.10276 = t29
    end
    t30 = load match.10276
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
    declare match.12026 String[]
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
        match.12026 = t29
    end
    t30 = load match.12026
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

## 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare x i32
    x = 42 i32
    declare m &i32
    t17 = ref x
    m = t17
    t18 = array ""
    t19 = load m
    t20 = load t19
    t21 = array "\n"
    t22 = format "%s%d%s", t18, t20, t21
    call io.out(t22)
    free t22
    t23 = load m
    t23 = 7 i32
    t24 = array ""
    t25 = load x
    t26 = array "\n"
    t27 = format "%s%d%s", t24, t25, t26
    call io.out(t27)
    free t27
    t28 = ref os.argv
    call operator.clean(t28)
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
    declare match.10206 HeapChunk[]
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
        match.10206 = t29
    end
    t30 = load match.10206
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
    declare match.11956 String[]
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
        match.11956 = t29
    end
    t30 = load match.11956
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

## 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare x i32
    x = 5 i32
    t17 = ref x
    call main.bump(t17)
    t18 = array ""
    t19 = load x
    t20 = array "\n"
    t21 = format "%s%d%s", t18, t19, t20
    call io.out(t21)
    free t21
    t22 = ref os.argv
    call operator.clean(t22)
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
    declare match.10196 HeapChunk[]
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
        match.10196 = t29
    end
    t30 = load match.10196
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
    declare match.11946 String[]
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
        match.11946 = t29
    end
    t30 = load match.11946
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
fn main.bump(n &i32) void:
    t0 = load n
    t1 = load n
    t2 = load t1
    t3 = add t2, 1 i32
    t0 = t3
    return
end
```

## 039 — ref: a ref reads correctly through the remaining math / comparison / bitwise / cast / logical ops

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare a i32
    a = 20 i32
    declare r &i32
    t17 = ref a
    r = t17
    t18 = array ""
    t19 = load r
    t20 = load t19
    t21 = div t20, 6 i32
    t22 = array "\n"
    t23 = format "%s%d%s", t18, t21, t22
    call io.out(t23)
    free t23
    t24 = array ""
    t25 = load r
    t26 = load t25
    t27 = mod t26, 6 i32
    t28 = array "\n"
    t29 = format "%s%d%s", t24, t27, t28
    call io.out(t29)
    free t29
    t30 = array ""
    t31 = load r
    t32 = load t31
    t33 = nq t32, 20 i32
    t34 = array "\n"
    t35 = format "%s%s%s", t30, t33, t34
    call io.out(t35)
    free t35
    t36 = array ""
    t37 = load r
    t38 = load t37
    t39 = lt t38, 25 i32
    t40 = array "\n"
    t41 = format "%s%s%s", t36, t39, t40
    call io.out(t41)
    free t41
    t42 = array ""
    t43 = load r
    t44 = load t43
    t45 = le t44, 20 i32
    t46 = array "\n"
    t47 = format "%s%s%s", t42, t45, t46
    call io.out(t47)
    free t47
    t48 = array ""
    t49 = load r
    t50 = load t49
    t51 = ge t50, 21 i32
    t52 = array "\n"
    t53 = format "%s%s%s", t48, t51, t52
    call io.out(t53)
    free t53
    t54 = array ""
    t55 = load r
    t56 = load t55
    t57 = or t56, 3 i32
    t58 = array "\n"
    t59 = format "%s%d%s", t54, t57, t58
    call io.out(t59)
    free t59
    t60 = array ""
    t61 = load r
    t62 = load t61
    t63 = xor t62, 4 i32
    t64 = array "\n"
    t65 = format "%s%d%s", t60, t63, t64
    call io.out(t65)
    free t65
    t66 = array ""
    t67 = load r
    t68 = load t67
    t69 = shr t68, 2 i32
    t70 = array "\n"
    t71 = format "%s%d%s", t66, t69, t70
    call io.out(t71)
    free t71
    t72 = array ""
    t73 = load r
    t74 = load t73
    t75 = cast t74 to i64
    t76 = array "\n"
    t77 = format "%s%lld%s", t72, t75, t76
    call io.out(t77)
    free t77
    declare flag u1
    flag = 1 u1
    declare b &u1
    t78 = ref flag
    b = t78
    t79 = array ""
    t80 = load b
    t81 = load t80
    t82 = and t81, 0 u1
    t83 = array "\n"
    t84 = format "%s%s%s", t79, t82, t83
    call io.out(t84)
    free t84
    t85 = array ""
    t86 = load b
    t87 = load t86
    t88 = or t87, 0 u1
    t89 = array "\n"
    t90 = format "%s%s%s", t85, t88, t89
    call io.out(t90)
    free t90
    t91 = array ""
    t92 = load b
    t93 = load t92
    t94 = not t93
    t95 = array "\n"
    t96 = format "%s%s%s", t91, t94, t95
    call io.out(t96)
    free t96
    t97 = ref os.argv
    call operator.clean(t97)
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
    declare match.10300 HeapChunk[]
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
        match.10300 = t29
    end
    t30 = load match.10300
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
    declare match.12050 String[]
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
        match.12050 = t29
    end
    t30 = load match.12050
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

## 040 — ref: = ref rebinds the pointer, = value writes through the referent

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
    declare match.1474 i8[]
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
        match.1474 = t29
    end
    t30 = load match.1474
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
    declare x i32
    x = 10 i32
    declare y i32
    y = 20 i32
    declare cur &i32
    t17 = ref x
    cur = t17
    t18 = load cur
    t18 = 99 i32
    t19 = array ""
    t20 = load x
    t21 = array " "
    t22 = format "%s%d%s", t19, t20, t21
    call io.out(t22)
    free t22
    t23 = ref y
    cur = t23
    t24 = load cur
    t24 = 88 i32
    t25 = array ""
    t26 = load x
    t27 = array " "
    t28 = load y
    t29 = array "\n"
    t30 = format "%s%d%s%d%s", t25, t26, t27, t28, t29
    call io.out(t30)
    free t30
    t31 = ref os.argv
    call operator.clean(t31)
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
    declare match.10213 HeapChunk[]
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
        match.10213 = t29
    end
    t30 = load match.10213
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
    declare match.11963 String[]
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
        match.11963 = t29
    end
    t30 = load match.11963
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

## 041 — ref: ref a == ref a is identity true, ref a == ref b is false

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
struct N(v i32)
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
    declare match.1475 i8[]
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
        match.1475 = t29
    end
    t30 = load match.1475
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
    declare a N
    declare b N
    t17 = array ""
    t18 = ref a
    t19 = ref a
    t20 = eq t18, t19
    t21 = array " "
    t22 = ref a
    t23 = ref b
    t24 = eq t22, t23
    t25 = array "\n"
    t26 = format "%s%s%s%s%s", t17, t20, t21, t24, t25
    call io.out(t26)
    free t26
    t27 = ref os.argv
    call operator.clean(t27)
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
    declare match.10201 HeapChunk[]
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
        match.10201 = t29
    end
    t30 = load match.10201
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
    declare match.11951 String[]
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
        match.11951 = t29
    end
    t30 = load match.11951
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

## 067 — logic: a lone && shows '&&' in the error

```ucg
```

## 068 — logic: a lone and shows 'and' in the error

```ucg
```

## 081 — array: indexing a non-array

```ucg
```

## 082 — array: non-integer index

```ucg
```

## 083 — array: unknown member

```ucg
```

## 104 — expressions: compound assign on chars

```ucg
```

## 105 — expressions: negate a string

```ucg
```

## 106 — refs: ref to a ref

```ucg
```

## 107 — refs: missing type after &

```ucg
```

## 108 — refs: initialized with a value

```ucg
```

## 109 — refs: address of an address

```ucg
```

## 110 — null: assigned to a value

```ucg
```

## 111 — null: compared with a value

```ucg
```

## 112 — null: address of null

```ucg
```

## 113 — arrays: missing comma between elements

```ucg
```

## 114 — ref: a ref declaration cannot be bound to a plain value

```ucg
```

## 115 — ref: a non-nullable value cannot be compared to null

```ucg
```

## 116 — format: storing $"..." in i8[] is rejected

```ucg
```

## 117 — from: 'from' as a parameter name is an error, not a crash

```ucg
```

## 118 — spec: ? needs a spec on the left

```ucg
```

## 119 — spec: ? rejects a fallback of another type

```ucg
```

## 120 — spec: ? rejects a later case with no value

```ucg
```

## 121 — spec: operator ? is rejected

```ucg
```

## 122 — spec: ? with nothing on the right is an error

```ucg
```

