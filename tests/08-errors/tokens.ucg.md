# tokens ucg

## 004 — parser error: a function with no name

```ucg
```

## 005 — parser error: nothing after =

```ucg
```

## 006 — parser error: nothing after an operator

```ucg
```

## 007 — if: basic if: first floor greeting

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
    declare floor i32
    floor = 1 i32
    if:
        t17 = load floor
        t18 = eq t17, 1 i32
    then t18:
        t19 = array "Fresh start\n"
        call io.out(t19)
    end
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
    declare match.10183 HeapChunk[]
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
        match.10183 = t29
    end
    t30 = load match.10183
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
    declare match.11933 String[]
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
        match.11933 = t29
    end
    t30 = load match.11933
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

## 008 — if: if-else: alive or dead check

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
    hp = 0 i32
    if:
        t17 = load hp
        t18 = gt t17, 0 i32
    then t18:
        t19 = array "Hero is alive\n"
        call io.out(t19)
    else:
        t20 = array "Hero has fallen\n"
        call io.out(t20)
    end
    t21 = ref os.argv
    call operator.clean(t21)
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
    declare match.10186 HeapChunk[]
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
        match.10186 = t29
    end
    t30 = load match.10186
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
    declare match.11936 String[]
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
        match.11936 = t29
    end
    t30 = load match.11936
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

## 009 — if: if-elif-else: floor difficulty rating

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
    declare floor i32
    floor = 6 i32
    if:
        t17 = load floor
        t18 = lt t17, 3 i32
    then t18:
        t19 = array "Easy\n"
        call io.out(t19)
    elif:
        t20 = load floor
        t21 = lt t20, 7 i32
    then t21:
        t22 = array "Normal\n"
        call io.out(t22)
    else:
        t23 = array "Hard\n"
        call io.out(t23)
    end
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
    declare match.10192 HeapChunk[]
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
        match.10192 = t29
    end
    t30 = load match.10192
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
    declare match.11942 String[]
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
        match.11942 = t29
    end
    t30 = load match.11942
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

## 010 — function: void fn: announce dungeon floor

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
fn announce_floor(floor i32) void:
    t0 = array "=== Entering floor "
    t1 = load floor
    t2 = array " ===\n"
    t3 = format "%s%d%s", t0, t1, t2
    call io.out(t3)
    free t3
    return
end
fn announce_boss(name i8[]) void:
    t0 = array "BOSS: "
    t1 = load name
    t2 = array " appears!\n"
    t3 = format "%s%s%s", t0, t1, t2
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
    call announce_floor(1 i32)
    call announce_floor(5 i32)
    t17 = array "The Lich King"
    call announce_boss(t17)
    t18 = ref os.argv
    call operator.clean(t18)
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
```

## 011 — function: fn with return value + single-line fns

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
fn victory_bonus(floor i32) i32:
    t0 = load floor
    t1 = mul t0, 50 i32
    return t1
end
fn is_alive(hp i32) u1:
    t0 = load hp
    t1 = gt t0, 0 i32
    return t1
end
fn is_boss_floor(floor i32) u1:
    t0 = load floor
    t1 = eq t0, 10 i32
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
    declare bonus i32
    t17 = call victory_bonus(3 i32)
    bonus = t17
    t18 = array "Floor 3 bonus: "
    t19 = load bonus
    t20 = array "\n"
    t21 = format "%s%d%s", t18, t19, t20
    call io.out(t21)
    free t21
    t22 = array "Hero alive:    "
    t23 = call is_alive(80 i32)
    t24 = array "\n"
    t25 = format "%s%s%s", t22, t23, t24
    call io.out(t25)
    free t25
    t26 = array "Boss floor:    "
    t27 = call is_boss_floor(10 i32)
    t28 = array "\n"
    t29 = format "%s%s%s", t26, t27, t28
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
    declare match.10210 HeapChunk[]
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
        match.10210 = t29
    end
    t30 = load match.10210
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
    declare match.11960 String[]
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
        match.11960 = t29
    end
    t30 = load match.11960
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

## 012 — function: multi-fn: clamp, damage, is_dead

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
    declare d i32
    t17 = call damage(25 i32, 8 i32)
    d = t17
    t18 = array "Orc takes "
    t19 = load d
    t20 = array " damage\n"
    t21 = format "%s%d%s", t18, t19, t20
    call io.out(t21)
    free t21
    t22 = array "Orc dead: "
    t23 = load d
    t24 = sub t23, 60 i32
    t25 = call is_dead(t24)
    t26 = array "\n"
    t27 = format "%s%s%s", t22, t25, t26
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
    declare match.10223 HeapChunk[]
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
        match.10223 = t29
    end
    t30 = load match.10223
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
    declare match.11973 String[]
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
        match.11973 = t29
    end
    t30 = load match.11973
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

## 013 — function: value parameters: take_damage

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
fn take_damage(hp i32, atk i32) i32:
    t0 = load hp
    t1 = load atk
    t2 = sub t0, t1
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
    declare result i32
    t17 = call take_damage(100 i32, 18 i32)
    result = t17
    t18 = array "<"
    t19 = load result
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
    declare match.10189 HeapChunk[]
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
        match.10189 = t29
    end
    t30 = load match.10189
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
    declare match.11939 String[]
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
        match.11939 = t29
    end
    t30 = load match.11939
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

## 014 — function: a bare return in a void function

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
fn announce() void:
    t0 = array "floor cleared\n"
    call io.out(t0)
    return
end
fn guard(hp i32) void:
    if:
        t0 = load hp
        t1 = le t0, 0 i32
    then t1:
        t2 = array "down\n"
        call io.out(t2)
        return
    end
    t3 = array "still up\n"
    call io.out(t3)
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
    call announce()
    call guard(0 i32)
    call guard(5 i32)
    t17 = ref os.argv
    call operator.clean(t17)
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
    declare match.10195 HeapChunk[]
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
        match.10195 = t29
    end
    t30 = load match.10195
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
    declare match.11945 String[]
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
        match.11945 = t29
    end
    t30 = load match.11945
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

## 015 — lexer: an unknown escape sequence

```ucg
```

## 016 — lexer: a function declaration missing its colon

```ucg
```

## 017 — lexer: a function declaration missing its name

```ucg
```

## 018 — function: a fn without a return type returns nothing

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
fn greet() void:
    t0 = array "hi\n"
    call io.out(t0)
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
    call greet()
    t17 = ref os.argv
    call operator.clean(t17)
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
    declare match.10180 HeapChunk[]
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
        match.10180 = t29
    end
    t30 = load match.10180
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
    declare match.11930 String[]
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
        match.11930 = t29
    end
    t30 = load match.11930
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

## 019 — literal: char literals: declare, print, escapes, in a function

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
fn grade() i8:
    return 65 i8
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
    declare c i8
    c = 122 i8
    t17 = array ""
    t18 = load c
    t19 = cast t18 to i32
    t20 = array "\n"
    t21 = format "%s%c%s", t17, t19, t20
    call io.out(t21)
    free t21
    t22 = array "!\n"
    call io.out(t22)
    t23 = array ""
    t24 = call grade()
    t25 = cast t24 to i32
    t26 = array "\n"
    t27 = format "%s%c%s", t23, t25, t26
    call io.out(t27)
    free t27
    t28 = array "\n"
    call io.out(t28)
    t29 = ref os.argv
    call operator.clean(t29)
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
    declare match.10197 HeapChunk[]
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
        match.10197 = t29
    end
    t30 = load match.10197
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
    declare match.11947 String[]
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
        match.11947 = t29
    end
    t30 = load match.11947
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

## 020 — loop: basic while: count enemy kills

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
    declare kills i32
    kills = 0 i32
    while:
        t17 = load kills
        t18 = lt t17, 5 i32
    then t18:
        t19 = load kills
        t20 = add t19, 1 i32
        kills = t20
    end
    t21 = array "<"
    t22 = load kills
    t23 = array ">\n"
    t24 = format "%s%d%s", t21, t22, t23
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
    declare match.10190 HeapChunk[]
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
        match.10190 = t29
    end
    t30 = load match.10190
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
    declare match.11940 String[]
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
        match.11940 = t29
    end
    t30 = load match.11940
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

## 069 — tokenizer error: character with two letters

```ucg
```

## 070 — name error: a variable used before its declaration

```ucg
```

## 071 — name error: a variable declared twice

```ucg
```

## 072 — name error: a function declared twice

```ucg
```

## 073 — function: redeclaring a function

```ucg
```

## 074 — function: too many arguments

```ucg
```

## 075 — function: an argument of the wrong type

```ucg
```

## 076 — function: two parameters with the same name

```ucg
```

## 077 — lexer: unterminated block comment

```ucg
```

## 078 — lexer: a parameter missing its type

```ucg
```

## 079 — lexer: if and while missing their colon

```ucg
```

## 080 — lexer: a struct declaration missing its name

```ucg
```

## 092 — tokenizer: character with two letters

```ucg
```

## 093 — functions: missing name

```ucg
```

## 094 — functions: defined twice

```ucg
```

## 095 — functions: overloaded on return type only

```ucg
```

## 096 — expressions: missing operand

```ucg
```

## 097 — expressions: assign to a literal

```ucg
```

## 098 — expressions: assign to a call

```ucg
```

## 099 — expressions: compare a number and a string

```ucg
```

## 100 — calls: trailing comma

```ucg
```

## 101 — calls: use a void result

```ucg
```

## 102 — types: bool into i32

```ucg
```

## 103 — types: number into bool

```ucg
```

## 112 — functions: parameter declared twice

```ucg
```

## 113 — variables: declared twice

```ucg
```

## 114 — variables: used before its declaration

```ucg
```

## 116 — type: compound assignment/unary operator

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
    a = -10 i32
    t17 = load a
    t18 = add t17, 2 i32
    a = t18
    t19 = load a
    t20 = mul t19, 4 i32
    a = t20
    t21 = load a
    t22 = div t21, 2 i32
    a = t22
    t23 = load a
    t24 = sub t23, 2 i32
    a = t24
    t25 = load a
    t26 = mod t25, 3 i32
    a = t26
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
    declare match.10191 HeapChunk[]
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
        match.10191 = t29
    end
    t30 = load match.10191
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
    declare match.11941 String[]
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
        match.11941 = t29
    end
    t30 = load match.11941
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

## 118 — lexer: member access with no member name after .

```ucg
```

## 119 — name error: unknown type

```ucg
```

## 120 — functions: variadic not last

```ucg
```

## 121 — functions: unknown return type

```ucg
```

## 122 — functions: unknown parameter type

```ucg
```

## 123 — variables: unknown type

```ucg
```

## 124 — control flow: if without a condition

```ucg
```

## 125 — lexer: proto not followed by fn

```ucg
```

## 126 — builtin: custom putchar via write: print dungeon tiles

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
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto write(fd i32, buf i8[], len u64) i64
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
fn putchar(c i8) i32:
    declare buf i8[]
    t0 = load c
    t1 = array [t0, 0 i8]
    buf = t1
    t2 = load buf
    t3 = call write(1 i32, t2, 1 u64)
    return 0 i32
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
    t17 = call putchar(68 i8)
    t18 = call putchar(85 i8)
    t19 = call putchar(78 i8)
    t20 = call putchar(71 i8)
    t21 = call putchar(69 i8)
    t22 = call putchar(79 i8)
    t23 = call putchar(78 i8)
    t24 = call putchar(10 i8)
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
    declare match.10191 HeapChunk[]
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
        match.10191 = t29
    end
    t30 = load match.10191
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
    declare match.11941 String[]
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
        match.11941 = t29
    end
    t30 = load match.11941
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

## 127 — lexer: a newline inside a string is an error, join two strings instead

```ucg
```

## 128 — operator: calling .clean() yourself is rejected

```ucg
```

## 129 — structs: method called on the type

```ucg
```

## 130 — struct: from a struct that doesn't exist

```ucg
```

## 131 — ref: a reference function must return a reference, not a bare value

```ucg
```

## 132 — struct: an unknown type as a parameter

```ucg
```

## 133 — lexer: a trailing underscore in a number

```ucg
```

## 134 — lexer: a double underscore in a number

```ucg
```

