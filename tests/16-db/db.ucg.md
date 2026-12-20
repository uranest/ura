# db ucg

## 001 — query: select sql shape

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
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
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare q Query
    declare attr Query
    t15 = array "select"
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = attr attr, 0 i32
    t18 = t17
    t19 = array "slots"
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = attr attr, 1 i32
    t22 = t21
    t23 = array "id, label"
    declare copy String
    t24 = ref copy
    call operator=(t24, t23)
    t25 = load copy
    t26 = attr attr, 2 i32
    t26 = t25
    t27 = array "taken = 0"
    declare copy String
    t28 = ref copy
    call operator=(t28, t27)
    t29 = load copy
    t30 = attr attr, 3 i32
    t30 = t29
    t31 = array "id"
    declare copy String
    t32 = ref copy
    call operator=(t32, t31)
    t33 = load copy
    t34 = attr attr, 6 i32
    t34 = t33
    t35 = load attr
    q = t35
    t36 = array ""
    t37 = ref q
    t38 = call Query.sql(t37)
    declare sql.value String
    sql.value = t38
    t39 = ref sql.value
    t40 = call operator$(t39)
    t41 = array "\n"
    t42 = format "%s%s%s", t36, t40, t41
    call io.out(t42)
    free t42
    t43 = ref sql.value
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = attr q, 7 i32
    t46 = ref t45
    t47 = cast t46 to &Array<char>
    call operator.clean(t47)
    t48 = attr q, 6 i32
    t49 = ref t48
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = attr q, 5 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = attr q, 4 i32
    t55 = ref t54
    t56 = cast t55 to &Array<char>
    call operator.clean(t56)
    t57 = attr q, 3 i32
    t58 = ref t57
    t59 = cast t58 to &Array<char>
    call operator.clean(t59)
    t60 = attr q, 2 i32
    t61 = ref t60
    t62 = cast t61 to &Array<char>
    call operator.clean(t62)
    t63 = attr q, 1 i32
    t64 = ref t63
    t65 = cast t64 to &Array<char>
    call operator.clean(t65)
    t66 = attr q, 0 i32
    t67 = ref t66
    t68 = cast t67 to &Array<char>
    call operator.clean(t68)
    t69 = ref os.argv
    call operator.clean(t69)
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

## 002 — query: insert update delete create sql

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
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
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare a Query
    declare attr Query
    t15 = array "insert"
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = attr attr, 0 i32
    t18 = t17
    t19 = array "t"
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = attr attr, 1 i32
    t22 = t21
    t23 = array "a, b"
    declare copy String
    t24 = ref copy
    call operator=(t24, t23)
    t25 = load copy
    t26 = attr attr, 2 i32
    t26 = t25
    t27 = array "(1, 2)"
    declare copy String
    t28 = ref copy
    call operator=(t28, t27)
    t29 = load copy
    t30 = attr attr, 4 i32
    t30 = t29
    t31 = load attr
    a = t31
    t32 = array ""
    t33 = ref a
    t34 = call Query.sql(t33)
    declare sql.value String
    sql.value = t34
    t35 = ref sql.value
    t36 = call operator$(t35)
    t37 = array "\n"
    t38 = format "%s%s%s", t32, t36, t37
    call io.out(t38)
    free t38
    t39 = ref sql.value
    t40 = cast t39 to &Array<char>
    call operator.clean(t40)
    declare b Query
    declare attr Query
    t41 = array "update"
    declare copy String
    t42 = ref copy
    call operator=(t42, t41)
    t43 = load copy
    t44 = attr attr, 0 i32
    t44 = t43
    t45 = array "t"
    declare copy String
    t46 = ref copy
    call operator=(t46, t45)
    t47 = load copy
    t48 = attr attr, 1 i32
    t48 = t47
    t49 = array "b = 9"
    declare copy String
    t50 = ref copy
    call operator=(t50, t49)
    t51 = load copy
    t52 = attr attr, 5 i32
    t52 = t51
    t53 = array "a = 1"
    declare copy String
    t54 = ref copy
    call operator=(t54, t53)
    t55 = load copy
    t56 = attr attr, 3 i32
    t56 = t55
    t57 = load attr
    b = t57
    t58 = array ""
    t59 = ref b
    t60 = call Query.sql(t59)
    declare sql.value String
    sql.value = t60
    t61 = ref sql.value
    t62 = call operator$(t61)
    t63 = array "\n"
    t64 = format "%s%s%s", t58, t62, t63
    call io.out(t64)
    free t64
    t65 = ref sql.value
    t66 = cast t65 to &Array<char>
    call operator.clean(t66)
    declare c Query
    declare attr Query
    t67 = array "delete"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 0 i32
    t70 = t69
    t71 = array "t"
    declare copy String
    t72 = ref copy
    call operator=(t72, t71)
    t73 = load copy
    t74 = attr attr, 1 i32
    t74 = t73
    t75 = array "a = 1"
    declare copy String
    t76 = ref copy
    call operator=(t76, t75)
    t77 = load copy
    t78 = attr attr, 3 i32
    t78 = t77
    t79 = load attr
    c = t79
    t80 = array ""
    t81 = ref c
    t82 = call Query.sql(t81)
    declare sql.value String
    sql.value = t82
    t83 = ref sql.value
    t84 = call operator$(t83)
    t85 = array "\n"
    t86 = format "%s%s%s", t80, t84, t85
    call io.out(t86)
    free t86
    t87 = ref sql.value
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    declare d Query
    declare attr Query
    t89 = array "create"
    declare copy String
    t90 = ref copy
    call operator=(t90, t89)
    t91 = load copy
    t92 = attr attr, 0 i32
    t92 = t91
    t93 = array "t"
    declare copy String
    t94 = ref copy
    call operator=(t94, t93)
    t95 = load copy
    t96 = attr attr, 1 i32
    t96 = t95
    t97 = array "a integer, b integer"
    declare copy String
    t98 = ref copy
    call operator=(t98, t97)
    t99 = load copy
    t100 = attr attr, 7 i32
    t100 = t99
    t101 = load attr
    d = t101
    t102 = array ""
    t103 = ref d
    t104 = call Query.sql(t103)
    declare sql.value String
    sql.value = t104
    t105 = ref sql.value
    t106 = call operator$(t105)
    t107 = array "\n"
    t108 = format "%s%s%s", t102, t106, t107
    call io.out(t108)
    free t108
    t109 = ref sql.value
    t110 = cast t109 to &Array<char>
    call operator.clean(t110)
    t111 = attr d, 7 i32
    t112 = ref t111
    t113 = cast t112 to &Array<char>
    call operator.clean(t113)
    t114 = attr d, 6 i32
    t115 = ref t114
    t116 = cast t115 to &Array<char>
    call operator.clean(t116)
    t117 = attr d, 5 i32
    t118 = ref t117
    t119 = cast t118 to &Array<char>
    call operator.clean(t119)
    t120 = attr d, 4 i32
    t121 = ref t120
    t122 = cast t121 to &Array<char>
    call operator.clean(t122)
    t123 = attr d, 3 i32
    t124 = ref t123
    t125 = cast t124 to &Array<char>
    call operator.clean(t125)
    t126 = attr d, 2 i32
    t127 = ref t126
    t128 = cast t127 to &Array<char>
    call operator.clean(t128)
    t129 = attr d, 1 i32
    t130 = ref t129
    t131 = cast t130 to &Array<char>
    call operator.clean(t131)
    t132 = attr d, 0 i32
    t133 = ref t132
    t134 = cast t133 to &Array<char>
    call operator.clean(t134)
    t135 = attr c, 7 i32
    t136 = ref t135
    t137 = cast t136 to &Array<char>
    call operator.clean(t137)
    t138 = attr c, 6 i32
    t139 = ref t138
    t140 = cast t139 to &Array<char>
    call operator.clean(t140)
    t141 = attr c, 5 i32
    t142 = ref t141
    t143 = cast t142 to &Array<char>
    call operator.clean(t143)
    t144 = attr c, 4 i32
    t145 = ref t144
    t146 = cast t145 to &Array<char>
    call operator.clean(t146)
    t147 = attr c, 3 i32
    t148 = ref t147
    t149 = cast t148 to &Array<char>
    call operator.clean(t149)
    t150 = attr c, 2 i32
    t151 = ref t150
    t152 = cast t151 to &Array<char>
    call operator.clean(t152)
    t153 = attr c, 1 i32
    t154 = ref t153
    t155 = cast t154 to &Array<char>
    call operator.clean(t155)
    t156 = attr c, 0 i32
    t157 = ref t156
    t158 = cast t157 to &Array<char>
    call operator.clean(t158)
    t159 = attr b, 7 i32
    t160 = ref t159
    t161 = cast t160 to &Array<char>
    call operator.clean(t161)
    t162 = attr b, 6 i32
    t163 = ref t162
    t164 = cast t163 to &Array<char>
    call operator.clean(t164)
    t165 = attr b, 5 i32
    t166 = ref t165
    t167 = cast t166 to &Array<char>
    call operator.clean(t167)
    t168 = attr b, 4 i32
    t169 = ref t168
    t170 = cast t169 to &Array<char>
    call operator.clean(t170)
    t171 = attr b, 3 i32
    t172 = ref t171
    t173 = cast t172 to &Array<char>
    call operator.clean(t173)
    t174 = attr b, 2 i32
    t175 = ref t174
    t176 = cast t175 to &Array<char>
    call operator.clean(t176)
    t177 = attr b, 1 i32
    t178 = ref t177
    t179 = cast t178 to &Array<char>
    call operator.clean(t179)
    t180 = attr b, 0 i32
    t181 = ref t180
    t182 = cast t181 to &Array<char>
    call operator.clean(t182)
    t183 = attr a, 7 i32
    t184 = ref t183
    t185 = cast t184 to &Array<char>
    call operator.clean(t185)
    t186 = attr a, 6 i32
    t187 = ref t186
    t188 = cast t187 to &Array<char>
    call operator.clean(t188)
    t189 = attr a, 5 i32
    t190 = ref t189
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr a, 4 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr a, 3 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr a, 2 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr a, 1 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr a, 0 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = ref os.argv
    call operator.clean(t207)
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

## 003 — query: empty cols becomes star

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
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
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare q Query
    declare attr Query
    t15 = array "select"
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = attr attr, 0 i32
    t18 = t17
    t19 = array "slots"
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = attr attr, 1 i32
    t22 = t21
    t23 = load attr
    q = t23
    t24 = array ""
    t25 = ref q
    t26 = call Query.sql(t25)
    declare sql.value String
    sql.value = t26
    t27 = ref sql.value
    t28 = call operator$(t27)
    t29 = array "\n"
    t30 = format "%s%s%s", t24, t28, t29
    call io.out(t30)
    free t30
    t31 = ref sql.value
    t32 = cast t31 to &Array<char>
    call operator.clean(t32)
    t33 = attr q, 7 i32
    t34 = ref t33
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    t36 = attr q, 6 i32
    t37 = ref t36
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    t39 = attr q, 5 i32
    t40 = ref t39
    t41 = cast t40 to &Array<char>
    call operator.clean(t41)
    t42 = attr q, 4 i32
    t43 = ref t42
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = attr q, 3 i32
    t46 = ref t45
    t47 = cast t46 to &Array<char>
    call operator.clean(t47)
    t48 = attr q, 2 i32
    t49 = ref t48
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = attr q, 1 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = attr q, 0 i32
    t55 = ref t54
    t56 = cast t55 to &Array<char>
    call operator.clean(t56)
    t57 = ref os.argv
    call operator.clean(t57)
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

## 004 — query: unknown cmd yields empty sql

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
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
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare q Query
    declare attr Query
    t15 = array "upsert"
    declare copy String
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = attr attr, 0 i32
    t18 = t17
    t19 = array "t"
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = attr attr, 1 i32
    t22 = t21
    t23 = load attr
    q = t23
    t24 = array ""
    t25 = ref q
    t26 = call Query.sql(t25)
    declare sql.value String
    sql.value = t26
    t27 = attr sql.value, 1 i32
    t28 = load t27
    t29 = array "\n"
    t30 = format "%s%d%s", t24, t28, t29
    call io.out(t30)
    free t30
    t31 = ref sql.value
    t32 = cast t31 to &Array<char>
    call operator.clean(t32)
    t33 = attr q, 7 i32
    t34 = ref t33
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    t36 = attr q, 6 i32
    t37 = ref t36
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    t39 = attr q, 5 i32
    t40 = ref t39
    t41 = cast t40 to &Array<char>
    call operator.clean(t41)
    t42 = attr q, 4 i32
    t43 = ref t42
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = attr q, 3 i32
    t46 = ref t45
    t47 = cast t46 to &Array<char>
    call operator.clean(t47)
    t48 = attr q, 2 i32
    t49 = ref t48
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = attr q, 1 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = attr q, 0 i32
    t55 = ref t54
    t56 = cast t55 to &Array<char>
    call operator.clean(t56)
    t57 = ref os.argv
    call operator.clean(t57)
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

## 005 — execute: create insert select roundtrip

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
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Rows>.pending()
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Sqlite(handle i8[])
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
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
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call sqlite3_errmsg(t2)
    raw = t3
    if:
        t4 = load raw
        t5 = array []
        t6 = eq t4, t5
    then t6:
        t7 = array ""
        t8 = ref prefix
        t9 = call operator$(t8)
        t10 = array ": unknown error\n"
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        free t11
        t14 = ref prefix
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    declare reason String
    t16 = load raw
    t17 = call String.create(t16)
    reason = t17
    t18 = array ""
    t19 = ref prefix
    t20 = call operator$(t19)
    t21 = array ": "
    t22 = ref reason
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s%s%s", t18, t20, t21, t23, t24
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    free t25
    t28 = ref reason
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = ref prefix
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t27
end
fn Sqlite.open(path String) Promise<Sqlite>:
    declare handle i8[]
    t0 = array []
    handle = t0
    declare code i32
    t1 = ref path
    t2 = call String.chars(t1)
    t3 = ref handle
    t4 = call sqlite3_open(t2, t3)
    code = t4
    declare db Sqlite
    declare attr Sqlite
    t5 = load handle
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = load attr
    db = t7
    if:
        t8 = load code
        t9 = load sqlite.OK
        t10 = nq t8, t9
    then t10:
        declare msg String
        t11 = ref db
        t12 = array "sqlite open "
        t13 = ref path
        t14 = call operator$(t13)
        t15 = array ""
        t16 = format "%s%s%s", t12, t14, t15
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = call Sqlite.err(t11, t18)
        msg = t19
        free t16
        if:
            t20 = load handle
            t21 = array []
            t22 = nq t20, t21
        then t22:
            t23 = load handle
            t24 = call sqlite3_close(t23)
        end
        declare attr Promise<Sqlite>
        t25 = attr attr, 0 i32
        t25 = 2 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Promise<Sqlite>.fail
        t28 = ref msg
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t27, 0 i32
        t31 = t30
        t32 = load attr
        t33 = ref msg
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        return t32
    end
    declare attr Promise<Sqlite>
    t37 = attr attr, 0 i32
    t37 = 1 i32
    t38 = attr attr, 1 i32
    t39 = cast t38 to &Promise<Sqlite>.ok
    t40 = ref db
    declare copy Sqlite
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t43 = attr t39, 0 i32
    t43 = t42
    t44 = load attr
    t45 = ref path
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t44
end
fn Sqlite.close(self &Sqlite) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Promise<i32>
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<i32>.ok
        t8 = attr t7, 0 i32
        t8 = 0 i32
        t9 = load attr
        return t9
    end
    declare code i32
    t10 = load self
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = call sqlite3_close(t12)
    code = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = array []
    t15 = t16
    if:
        t17 = load code
        t18 = load sqlite.OK
        t19 = nq t17, t18
    then t19:
        declare attr Promise<i32>
        t20 = attr attr, 0 i32
        t20 = 2 i32
        t21 = attr attr, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        t23 = array "sqlite close failed\n"
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t22, 0 i32
        t26 = t25
        t27 = load attr
        return t27
    end
    declare attr Promise<i32>
    t28 = attr attr, 0 i32
    t28 = 1 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Promise<i32>.ok
    t31 = attr t30, 0 i32
    t31 = 0 i32
    t32 = load attr
    return t32
end
fn Sqlite.exec(self &Sqlite, sql String) Promise<i32>:
    declare err i8[]
    t0 = array []
    err = t0
    declare code i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = ref sql
    t5 = call String.chars(t4)
    t6 = array []
    t7 = array []
    t8 = ref err
    t9 = call sqlite3_exec(t3, t5, t6, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare msg String
        if:
            t13 = load err
            t14 = array []
            t15 = nq t13, t14
        then t15:
            t16 = load err
            t17 = call String.create(t16)
            t18 = ref msg
            t19 = cast t18 to &Array<char>
            call operator.clean(t19)
            msg = t17
            t20 = load err
            call sqlite3_free(t20)
            declare attr Promise<i32>
            t21 = attr attr, 0 i32
            t21 = 2 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Promise<i32>.fail
            t24 = array "sqlite exec: "
            t25 = ref msg
            t26 = call operator$(t25)
            t27 = array "\n"
            t28 = format "%s%s%s", t24, t26, t27
            declare copy String
            t29 = ref copy
            call operator=(t29, t28)
            t30 = load copy
            t31 = attr t23, 0 i32
            t31 = t30
            t32 = load attr
            free t28
            t33 = ref msg
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            t35 = ref sql
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            return t32
        end
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = load self
        t41 = ref t40
        t42 = array "sqlite exec"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = call Sqlite.err(t41, t44)
        t46 = attr t39, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref msg
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        return t47
    end
    declare attr Promise<i32>
    t52 = attr attr, 0 i32
    t52 = 1 i32
    t53 = attr attr, 1 i32
    t54 = cast t53 to &Promise<i32>.ok
    t55 = attr t54, 0 i32
    t55 = 0 i32
    t56 = load attr
    t57 = ref sql
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Rows>:
    declare stmt i8[]
    t0 = array []
    stmt = t0
    declare tail i8[]
    t1 = array []
    tail = t1
    declare code i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = ref sql
    t6 = call String.chars(t5)
    t7 = ref stmt
    t8 = ref tail
    t9 = call sqlite3_prepare_v2(t4, t6, -1 i32, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare attr Promise<Rows>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<Rows>.fail
        t16 = load self
        t17 = ref t16
        t18 = array "sqlite prepare "
        t19 = ref sql
        t20 = call operator$(t19)
        t21 = array ""
        t22 = format "%s%s%s", t18, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        t25 = call Sqlite.err(t17, t24)
        t26 = attr t15, 0 i32
        t26 = t25
        t27 = load attr
        free t22
        t28 = ref sql
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    declare rows Array<Strings>
    while:
    then 1 u1:
        t30 = load stmt
        t31 = call sqlite3_step(t30)
        code = t31
        if:
            t32 = load code
            t33 = load sqlite.DONE
            t34 = eq t32, t33
        then t34:
            break
        end
        if:
            t35 = load code
            t36 = load sqlite.ROW
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
            declare attr Promise<Rows>
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Promise<Rows>.fail
            t43 = load self
            t44 = ref t43
            t45 = array "sqlite step "
            t46 = ref sql
            t47 = call operator$(t46)
            t48 = array ""
            t49 = format "%s%s%s", t45, t47, t48
            declare copy String
            t50 = ref copy
            call operator=(t50, t49)
            t51 = load copy
            t52 = call Sqlite.err(t44, t51)
            t53 = attr t42, 0 i32
            t53 = t52
            t54 = load attr
            free t49
            t55 = ref rows
            call operator.clean(t55)
            t56 = ref sql
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
            return t54
        end
        declare row Array<String>
        declare cols i32
        t58 = load stmt
        t59 = call sqlite3_column_count(t58)
        cols = t59
        declare i i32
        i = 0 i32
        while:
            t60 = load i
            t61 = load cols
            t62 = lt t60, t61
        then t62:
            declare text i8[]
            t63 = load stmt
            t64 = load i
            t65 = call sqlite3_column_text(t63, t64)
            text = t65
            if:
                t66 = load text
                t67 = array []
                t68 = eq t66, t67
            then t68:
                declare cell String
                t69 = ref row
                t70 = ref cell
                declare copy String
                t71 = ref copy
                call operator=(t71, t70)
                t72 = load copy
                call Array<String>.push(t69, t72)
                t73 = ref cell
                t74 = cast t73 to &Array<char>
                call operator.clean(t74)
            else:
                t75 = ref row
                t76 = load text
                t77 = call String.create(t76)
                call Array<String>.push(t75, t77)
            end
            t78 = load i
            t79 = add t78, 1 i32
            i = t79
        end
        t80 = ref rows
        t81 = ref row
        declare copy Array<String>
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        call Array<Strings>.push(t80, t83)
        t84 = ref row
        call operator.clean(t84)
    end
    t85 = load stmt
    t86 = call sqlite3_finalize(t85)
    declare attr Promise<Rows>
    t87 = attr attr, 0 i32
    t87 = 1 i32
    t88 = attr attr, 1 i32
    t89 = cast t88 to &Promise<Rows>.ok
    t90 = ref rows
    declare copy Array<Strings>
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr t89, 0 i32
    t93 = t92
    t94 = load attr
    t95 = ref rows
    call operator.clean(t95)
    t96 = ref sql
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    return t94
end
fn operator=(left &Sqlite, right &Sqlite) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn Db.execute(self &Db, q Query) Promise<Rows>:
    declare sql String
    t0 = ref q
    t1 = call Query.sql(t0)
    sql = t1
    if:
        t2 = attr sql, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Promise<Rows>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Rows>.fail
        t8 = array "db: bad query cmd\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref sql
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        t15 = attr q, 7 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 6 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 5 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 4 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 3 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 2 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = attr q, 1 i32
        t34 = ref t33
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        t36 = attr q, 0 i32
        t37 = ref t36
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t12
    end
    if:
        t39 = attr q, 0 i32
        t40 = ref t39
        t41 = array "select"
        t42 = call operator==(t40, t41)
    then t42:
        t43 = load self
        t44 = ref t43
        t45 = ref sql
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Db.query(t44, t47)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        t51 = attr q, 7 i32
        t52 = ref t51
        t53 = cast t52 to &Array<char>
        call operator.clean(t53)
        t54 = attr q, 6 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = attr q, 5 i32
        t58 = ref t57
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = attr q, 4 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 3 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr q, 2 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr q, 1 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = attr q, 0 i32
        t73 = ref t72
        t74 = cast t73 to &Array<char>
        call operator.clean(t74)
        return t48
    end
    t75 = load self
    t76 = ref t75
    t77 = ref sql
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = call Db.exec(t76, t79)
    declare exec.value Promise<i32>
    exec.value = t80
    t81 = attr exec.value, 0 i32
    t82 = load t81
    if:
        t83 = eq t82, 2 i32
    then t83:
        t84 = attr exec.value, 1 i32
        t85 = cast t84 to &Promise<i32>.fail
        declare e &String
        t86 = attr t85, 0 i32
        e = t86
        declare attr Promise<Rows>
        t87 = attr attr, 0 i32
        t87 = 2 i32
        t88 = attr attr, 1 i32
        t89 = cast t88 to &Promise<Rows>.fail
        t90 = load e
        t91 = ref t90
        declare copy String
        t92 = ref copy
        call operator=(t92, t91)
        t93 = load copy
        t94 = attr t89, 0 i32
        t94 = t93
        t95 = load attr
        t96 = attr exec.value, 0 i32
        t97 = load t96
        if:
            t98 = eq t97, 2 i32
        then t98:
            t99 = attr exec.value, 1 i32
            t100 = cast t99 to &Promise<i32>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref sql
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
        t106 = attr q, 7 i32
        t107 = ref t106
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr q, 6 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
        t112 = attr q, 5 i32
        t113 = ref t112
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        t115 = attr q, 4 i32
        t116 = ref t115
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = attr q, 3 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = attr q, 2 i32
        t122 = ref t121
        t123 = cast t122 to &Array<char>
        call operator.clean(t123)
        t124 = attr q, 1 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr q, 0 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        return t95
    elif:
        t130 = eq t82, 0 i32
    then t130:
        declare attr Promise<Rows>
        t131 = attr attr, 0 i32
        t131 = 0 i32
        t132 = attr attr, 1 i32
        t133 = cast t132 to &Promise<Rows>.pending
        t134 = load attr
        t135 = attr exec.value, 0 i32
        t136 = load t135
        if:
            t137 = eq t136, 2 i32
        then t137:
            t138 = attr exec.value, 1 i32
            t139 = cast t138 to &Promise<i32>.fail
            t140 = attr t139, 0 i32
            t141 = ref t140
            t142 = cast t141 to &Array<char>
            call operator.clean(t142)
        end
        t143 = ref sql
        t144 = cast t143 to &Array<char>
        call operator.clean(t144)
        t145 = attr q, 7 i32
        t146 = ref t145
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 6 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 5 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 4 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 3 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 2 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 1 i32
        t164 = ref t163
        t165 = cast t164 to &Array<char>
        call operator.clean(t165)
        t166 = attr q, 0 i32
        t167 = ref t166
        t168 = cast t167 to &Array<char>
        call operator.clean(t168)
        return t134
    elif:
        t169 = eq t82, 1 i32
    then t169:
        t170 = attr exec.value, 1 i32
        t171 = cast t170 to &Promise<i32>.ok
        declare _ &i32
        t172 = attr t171, 0 i32
        _ = t172
    end
    t173 = attr exec.value, 0 i32
    t174 = load t173
    if:
        t175 = eq t174, 2 i32
    then t175:
        t176 = attr exec.value, 1 i32
        t177 = cast t176 to &Promise<i32>.fail
        t178 = attr t177, 0 i32
        t179 = ref t178
        t180 = cast t179 to &Array<char>
        call operator.clean(t180)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t181 = attr attr, 0 i32
    t181 = 1 i32
    t182 = attr attr, 1 i32
    t183 = cast t182 to &Promise<Rows>.ok
    t184 = ref empty
    declare copy Array<Strings>
    t185 = ref copy
    call operator=(t185, t184)
    t186 = load copy
    t187 = attr t183, 0 i32
    t187 = t186
    t188 = load attr
    t189 = ref empty
    call operator.clean(t189)
    t190 = ref sql
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr q, 7 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr q, 6 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr q, 5 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr q, 4 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr q, 3 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = attr q, 2 i32
    t208 = ref t207
    t209 = cast t208 to &Array<char>
    call operator.clean(t209)
    t210 = attr q, 1 i32
    t211 = ref t210
    t212 = cast t211 to &Array<char>
    call operator.clean(t212)
    t213 = attr q, 0 i32
    t214 = ref t213
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    return t188
end
fn Db.create(kind i32) Db:
    declare empty Sqlite
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref empty
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = attr attr, 2 i32
    t6 = 0 u1
    t7 = load attr
    return t7
end
fn Db.open(self &Db, path String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: POSTGRES not wired yet\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = nq t16, 0 i32
    then t17:
        declare attr Promise<i32>
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Promise<i32>.fail
        t21 = array "db: unknown driver\n"
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = attr t20, 0 i32
        t24 = t23
        t25 = load attr
        t26 = ref path
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        return t25
    end
    t28 = ref path
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = call Sqlite.open(t30)
    declare open.value Promise<Sqlite>
    open.value = t31
    t32 = attr open.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 2 i32
    then t34:
        t35 = attr open.value, 1 i32
        t36 = cast t35 to &Promise<Sqlite>.fail
        declare e &String
        t37 = attr t36, 0 i32
        e = t37
        declare attr Promise<i32>
        t38 = attr attr, 0 i32
        t38 = 2 i32
        t39 = attr attr, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        t41 = load e
        t42 = ref t41
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t40, 0 i32
        t45 = t44
        t46 = load attr
        t47 = attr open.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = attr open.value, 1 i32
            t51 = cast t50 to &Promise<Sqlite>.fail
            t52 = attr t51, 0 i32
            t53 = ref t52
            t54 = cast t53 to &Array<char>
            call operator.clean(t54)
        end
        t55 = ref path
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        return t46
    elif:
        t57 = eq t33, 0 i32
    then t57:
        declare attr Promise<i32>
        t58 = attr attr, 0 i32
        t58 = 2 i32
        t59 = attr attr, 1 i32
        t60 = cast t59 to &Promise<i32>.fail
        t61 = array "db: open pending\n"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t60, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr open.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 2 i32
        then t68:
            t69 = attr open.value, 1 i32
            t70 = cast t69 to &Promise<Sqlite>.fail
            t71 = attr t70, 0 i32
            t72 = ref t71
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
        end
        t74 = ref path
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        return t65
    elif:
        t76 = eq t33, 1 i32
    then t76:
        t77 = attr open.value, 1 i32
        t78 = cast t77 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t79 = attr t78, 0 i32
        s = t79
        t80 = load self
        t81 = attr t80, 1 i32
        t82 = load s
        t83 = ref t82
        declare copy Sqlite
        t84 = ref copy
        call operator=(t84, t83)
        t85 = load copy
        t81 = t85
        t86 = load self
        t87 = attr t86, 2 i32
        t87 = 1 u1
        declare attr Promise<i32>
        t88 = attr attr, 0 i32
        t88 = 1 i32
        t89 = attr attr, 1 i32
        t90 = cast t89 to &Promise<i32>.ok
        t91 = attr t90, 0 i32
        t91 = 0 i32
        t92 = load attr
        t93 = attr open.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 2 i32
        then t95:
            t96 = attr open.value, 1 i32
            t97 = cast t96 to &Promise<Sqlite>.fail
            t98 = attr t97, 0 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
        end
        t101 = ref path
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
        return t92
    end
    t103 = attr open.value, 0 i32
    t104 = load t103
    if:
        t105 = eq t104, 2 i32
    then t105:
        t106 = attr open.value, 1 i32
        t107 = cast t106 to &Promise<Sqlite>.fail
        t108 = attr t107, 0 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
    end
    t111 = ref path
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return 0 Promise<i32>
end
fn Db.connect(self &Db, path String) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.open(t1, t4)
    t6 = ref path
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Db.exec(self &Db, sql String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.exec(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<Rows>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<Rows>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.query(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.close(self &Db) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.ok
        t7 = attr t6, 0 i32
        t7 = 0 i32
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = ref t10
    t12 = call Sqlite.close(t11)
    declare close.value Promise<i32>
    close.value = t12
    t13 = attr close.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 2 i32
    then t15:
        t16 = attr close.value, 1 i32
        t17 = cast t16 to &Promise<i32>.fail
        declare e &String
        t18 = attr t17, 0 i32
        e = t18
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 2 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.fail
        t22 = load e
        t23 = ref t22
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t21, 0 i32
        t26 = t25
        t27 = load attr
        t28 = attr close.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 2 i32
        then t30:
            t31 = attr close.value, 1 i32
            t32 = cast t31 to &Promise<i32>.fail
            t33 = attr t32, 0 i32
            t34 = ref t33
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
        end
        return t27
    elif:
        t36 = eq t14, 0 i32
    then t36:
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = array "db: close pending\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = attr close.value, 0 i32
        t46 = load t45
        if:
            t47 = eq t46, 2 i32
        then t47:
            t48 = attr close.value, 1 i32
            t49 = cast t48 to &Promise<i32>.fail
            t50 = attr t49, 0 i32
            t51 = ref t50
            t52 = cast t51 to &Array<char>
            call operator.clean(t52)
        end
        return t44
    elif:
        t53 = eq t14, 1 i32
    then t53:
        t54 = attr close.value, 1 i32
        t55 = cast t54 to &Promise<i32>.ok
        declare _ &i32
        t56 = attr t55, 0 i32
        _ = t56
        t57 = load self
        t58 = attr t57, 2 i32
        t58 = 0 u1
        declare attr Promise<i32>
        t59 = attr attr, 0 i32
        t59 = 1 i32
        t60 = attr attr, 1 i32
        t61 = cast t60 to &Promise<i32>.ok
        t62 = attr t61, 0 i32
        t62 = 0 i32
        t63 = load attr
        t64 = attr close.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr close.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
        return t63
    end
    t72 = attr close.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr close.value, 1 i32
        t76 = cast t75 to &Promise<i32>.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return 0 Promise<i32>
end
fn Db.shutdown(self &Db) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = call Db.close(t1)
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare db Db
    t15 = call Db.create(0 i32)
    db = t15
    t16 = ref db
    t17 = array "agg-005.db"
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Db.connect(t16, t19)
    declare connect.value Promise<i32>
    connect.value = t20
    t21 = attr connect.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 2 i32
    then t23:
        t24 = attr connect.value, 1 i32
        t25 = cast t24 to &Promise<i32>.fail
        declare _ &String
        t26 = attr t25, 0 i32
        _ = t26
        t27 = attr connect.value, 0 i32
        t28 = load t27
        if:
            t29 = eq t28, 2 i32
        then t29:
            t30 = attr connect.value, 1 i32
            t31 = cast t30 to &Promise<i32>.fail
            t32 = attr t31, 0 i32
            t33 = ref t32
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
        end
        t35 = ref os.argv
        call operator.clean(t35)
        return 1 i32
    elif:
        t36 = eq t22, 0 i32
    then t36:
        t37 = attr connect.value, 0 i32
        t38 = load t37
        if:
            t39 = eq t38, 2 i32
        then t39:
            t40 = attr connect.value, 1 i32
            t41 = cast t40 to &Promise<i32>.fail
            t42 = attr t41, 0 i32
            t43 = ref t42
            t44 = cast t43 to &Array<char>
            call operator.clean(t44)
        end
        t45 = ref os.argv
        call operator.clean(t45)
        return 2 i32
    elif:
        t46 = eq t22, 1 i32
    then t46:
        t47 = attr connect.value, 1 i32
        t48 = cast t47 to &Promise<i32>.ok
        declare _ &i32
        t49 = attr t48, 0 i32
        _ = t49
    end
    t50 = attr connect.value, 0 i32
    t51 = load t50
    if:
        t52 = eq t51, 2 i32
    then t52:
        t53 = attr connect.value, 1 i32
        t54 = cast t53 to &Promise<i32>.fail
        t55 = attr t54, 0 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
    end
    t58 = ref db
    declare attr Query
    t59 = array "create"
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = attr attr, 0 i32
    t62 = t61
    t63 = array "t"
    declare copy String
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr attr, 1 i32
    t66 = t65
    t67 = array "id integer primary key, n integer"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 7 i32
    t70 = t69
    t71 = load attr
    t72 = call Db.execute(t58, t71)
    declare execute.value Promise<Rows>
    execute.value = t72
    t73 = attr execute.value, 0 i32
    t74 = load t73
    if:
        t75 = eq t74, 2 i32
    then t75:
        t76 = attr execute.value, 1 i32
        t77 = cast t76 to &Promise<Rows>.fail
        declare _ &String
        t78 = attr t77, 0 i32
        _ = t78
        t79 = attr execute.value, 0 i32
        t80 = load t79
        if:
            t81 = eq t80, 1 i32
        then t81:
            t82 = attr execute.value, 1 i32
            t83 = cast t82 to &Promise<Rows>.ok
            t84 = attr t83, 0 i32
            t85 = ref t84
            call operator.clean(t85)
        elif:
            t86 = eq t80, 2 i32
        then t86:
            t87 = attr execute.value, 1 i32
            t88 = cast t87 to &Promise<Rows>.fail
            t89 = attr t88, 0 i32
            t90 = ref t89
            t91 = cast t90 to &Array<char>
            call operator.clean(t91)
        end
        t92 = ref os.argv
        call operator.clean(t92)
        return 3 i32
    elif:
        t93 = eq t74, 0 i32
    then t93:
        t94 = attr execute.value, 0 i32
        t95 = load t94
        if:
            t96 = eq t95, 1 i32
        then t96:
            t97 = attr execute.value, 1 i32
            t98 = cast t97 to &Promise<Rows>.ok
            t99 = attr t98, 0 i32
            t100 = ref t99
            call operator.clean(t100)
        elif:
            t101 = eq t95, 2 i32
        then t101:
            t102 = attr execute.value, 1 i32
            t103 = cast t102 to &Promise<Rows>.fail
            t104 = attr t103, 0 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
        end
        t107 = ref os.argv
        call operator.clean(t107)
        return 4 i32
    elif:
        t108 = eq t74, 1 i32
    then t108:
        t109 = attr execute.value, 1 i32
        t110 = cast t109 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t111 = attr t110, 0 i32
        _ = t111
    end
    t112 = attr execute.value, 0 i32
    t113 = load t112
    if:
        t114 = eq t113, 1 i32
    then t114:
        t115 = attr execute.value, 1 i32
        t116 = cast t115 to &Promise<Rows>.ok
        t117 = attr t116, 0 i32
        t118 = ref t117
        call operator.clean(t118)
    elif:
        t119 = eq t113, 2 i32
    then t119:
        t120 = attr execute.value, 1 i32
        t121 = cast t120 to &Promise<Rows>.fail
        t122 = attr t121, 0 i32
        t123 = ref t122
        t124 = cast t123 to &Array<char>
        call operator.clean(t124)
    end
    t125 = ref db
    declare attr Query
    t126 = array "insert"
    declare copy String
    t127 = ref copy
    call operator=(t127, t126)
    t128 = load copy
    t129 = attr attr, 0 i32
    t129 = t128
    t130 = array "t"
    declare copy String
    t131 = ref copy
    call operator=(t131, t130)
    t132 = load copy
    t133 = attr attr, 1 i32
    t133 = t132
    t134 = array "n"
    declare copy String
    t135 = ref copy
    call operator=(t135, t134)
    t136 = load copy
    t137 = attr attr, 2 i32
    t137 = t136
    t138 = array "(10), (20)"
    declare copy String
    t139 = ref copy
    call operator=(t139, t138)
    t140 = load copy
    t141 = attr attr, 4 i32
    t141 = t140
    t142 = load attr
    t143 = call Db.execute(t125, t142)
    declare execute.value Promise<Rows>
    execute.value = t143
    t144 = attr execute.value, 0 i32
    t145 = load t144
    if:
        t146 = eq t145, 2 i32
    then t146:
        t147 = attr execute.value, 1 i32
        t148 = cast t147 to &Promise<Rows>.fail
        declare _ &String
        t149 = attr t148, 0 i32
        _ = t149
        t150 = attr execute.value, 0 i32
        t151 = load t150
        if:
            t152 = eq t151, 1 i32
        then t152:
            t153 = attr execute.value, 1 i32
            t154 = cast t153 to &Promise<Rows>.ok
            t155 = attr t154, 0 i32
            t156 = ref t155
            call operator.clean(t156)
        elif:
            t157 = eq t151, 2 i32
        then t157:
            t158 = attr execute.value, 1 i32
            t159 = cast t158 to &Promise<Rows>.fail
            t160 = attr t159, 0 i32
            t161 = ref t160
            t162 = cast t161 to &Array<char>
            call operator.clean(t162)
        end
        t163 = ref os.argv
        call operator.clean(t163)
        return 5 i32
    elif:
        t164 = eq t145, 0 i32
    then t164:
        t165 = attr execute.value, 0 i32
        t166 = load t165
        if:
            t167 = eq t166, 1 i32
        then t167:
            t168 = attr execute.value, 1 i32
            t169 = cast t168 to &Promise<Rows>.ok
            t170 = attr t169, 0 i32
            t171 = ref t170
            call operator.clean(t171)
        elif:
            t172 = eq t166, 2 i32
        then t172:
            t173 = attr execute.value, 1 i32
            t174 = cast t173 to &Promise<Rows>.fail
            t175 = attr t174, 0 i32
            t176 = ref t175
            t177 = cast t176 to &Array<char>
            call operator.clean(t177)
        end
        t178 = ref os.argv
        call operator.clean(t178)
        return 6 i32
    elif:
        t179 = eq t145, 1 i32
    then t179:
        t180 = attr execute.value, 1 i32
        t181 = cast t180 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t182 = attr t181, 0 i32
        _ = t182
    end
    t183 = attr execute.value, 0 i32
    t184 = load t183
    if:
        t185 = eq t184, 1 i32
    then t185:
        t186 = attr execute.value, 1 i32
        t187 = cast t186 to &Promise<Rows>.ok
        t188 = attr t187, 0 i32
        t189 = ref t188
        call operator.clean(t189)
    elif:
        t190 = eq t184, 2 i32
    then t190:
        t191 = attr execute.value, 1 i32
        t192 = cast t191 to &Promise<Rows>.fail
        t193 = attr t192, 0 i32
        t194 = ref t193
        t195 = cast t194 to &Array<char>
        call operator.clean(t195)
    end
    t196 = ref db
    declare attr Query
    t197 = array "select"
    declare copy String
    t198 = ref copy
    call operator=(t198, t197)
    t199 = load copy
    t200 = attr attr, 0 i32
    t200 = t199
    t201 = array "t"
    declare copy String
    t202 = ref copy
    call operator=(t202, t201)
    t203 = load copy
    t204 = attr attr, 1 i32
    t204 = t203
    t205 = array "n"
    declare copy String
    t206 = ref copy
    call operator=(t206, t205)
    t207 = load copy
    t208 = attr attr, 2 i32
    t208 = t207
    t209 = array "n"
    declare copy String
    t210 = ref copy
    call operator=(t210, t209)
    t211 = load copy
    t212 = attr attr, 6 i32
    t212 = t211
    t213 = load attr
    t214 = call Db.execute(t196, t213)
    declare execute.value Promise<Rows>
    execute.value = t214
    t215 = attr execute.value, 0 i32
    t216 = load t215
    if:
        t217 = eq t216, 2 i32
    then t217:
        t218 = attr execute.value, 1 i32
        t219 = cast t218 to &Promise<Rows>.fail
        declare _ &String
        t220 = attr t219, 0 i32
        _ = t220
        t221 = attr execute.value, 0 i32
        t222 = load t221
        if:
            t223 = eq t222, 1 i32
        then t223:
            t224 = attr execute.value, 1 i32
            t225 = cast t224 to &Promise<Rows>.ok
            t226 = attr t225, 0 i32
            t227 = ref t226
            call operator.clean(t227)
        elif:
            t228 = eq t222, 2 i32
        then t228:
            t229 = attr execute.value, 1 i32
            t230 = cast t229 to &Promise<Rows>.fail
            t231 = attr t230, 0 i32
            t232 = ref t231
            t233 = cast t232 to &Array<char>
            call operator.clean(t233)
        end
        t234 = ref os.argv
        call operator.clean(t234)
        return 7 i32
    elif:
        t235 = eq t216, 0 i32
    then t235:
        t236 = attr execute.value, 0 i32
        t237 = load t236
        if:
            t238 = eq t237, 1 i32
        then t238:
            t239 = attr execute.value, 1 i32
            t240 = cast t239 to &Promise<Rows>.ok
            t241 = attr t240, 0 i32
            t242 = ref t241
            call operator.clean(t242)
        elif:
            t243 = eq t237, 2 i32
        then t243:
            t244 = attr execute.value, 1 i32
            t245 = cast t244 to &Promise<Rows>.fail
            t246 = attr t245, 0 i32
            t247 = ref t246
            t248 = cast t247 to &Array<char>
            call operator.clean(t248)
        end
        t249 = ref os.argv
        call operator.clean(t249)
        return 8 i32
    elif:
        t250 = eq t216, 1 i32
    then t250:
        t251 = attr execute.value, 1 i32
        t252 = cast t251 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t253 = attr t252, 0 i32
        rows = t253
        t254 = array ""
        t255 = load rows
        t256 = ref t255
        t257 = call Array<Strings>.size(t256)
        t258 = array "\n"
        t259 = format "%s%d%s", t254, t257, t258
        call io.out(t259)
        free t259
        t260 = array ""
        t261 = load rows
        t262 = ref t261
        t263 = call operator[](t262, 0 i32)
        t264 = load t263
        t265 = ref t263
        t266 = call operator[](t265, 0 i32)
        t267 = load t266
        t268 = ref t266
        t269 = call operator$(t268)
        t270 = array "\n"
        t271 = format "%s%s%s", t260, t269, t270
        call io.out(t271)
        free t271
        t272 = array ""
        t273 = load rows
        t274 = ref t273
        t275 = call operator[](t274, 1 i32)
        t276 = load t275
        t277 = ref t275
        t278 = call operator[](t277, 0 i32)
        t279 = load t278
        t280 = ref t278
        t281 = call operator$(t280)
        t282 = array "\n"
        t283 = format "%s%s%s", t272, t281, t282
        call io.out(t283)
        free t283
    end
    t284 = attr execute.value, 0 i32
    t285 = load t284
    if:
        t286 = eq t285, 1 i32
    then t286:
        t287 = attr execute.value, 1 i32
        t288 = cast t287 to &Promise<Rows>.ok
        t289 = attr t288, 0 i32
        t290 = ref t289
        call operator.clean(t290)
    elif:
        t291 = eq t285, 2 i32
    then t291:
        t292 = attr execute.value, 1 i32
        t293 = cast t292 to &Promise<Rows>.fail
        t294 = attr t293, 0 i32
        t295 = ref t294
        t296 = cast t295 to &Array<char>
        call operator.clean(t296)
    end
    t297 = ref db
    t298 = call Db.shutdown(t297)
    declare shutdown.value Promise<i32>
    shutdown.value = t298
    t299 = attr shutdown.value, 0 i32
    t300 = load t299
    if:
        t301 = eq t300, 2 i32
    then t301:
        t302 = attr shutdown.value, 1 i32
        t303 = cast t302 to &Promise<i32>.fail
        t304 = attr t303, 0 i32
        t305 = ref t304
        t306 = cast t305 to &Array<char>
        call operator.clean(t306)
    end
    t307 = ref os.argv
    call operator.clean(t307)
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
fn Array<Strings>.push(self &Array<Strings>, value Array<String>) void:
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
        call Array<Strings>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<String>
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
    call operator.clean(t28)
    return
end
fn Array<Strings>.grow(self &Array<Strings>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Array<String>
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Array<String>[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Array<String>[]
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
        t27 = sizeof Array<String>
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
fn Array<Strings>.reserve(self &Array<Strings>, capacity i32) void:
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
        call Array<Strings>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<Strings>.alloc(t19)
        declare alloc.value Mem<Strings>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<Strings>.ok
            declare grown &Array<String>[]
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
                t39 = call Raw<Strings>.copy(t32, t35, t38)
                declare copy.value Mem<Strings>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<Strings>.ok
                    declare p &Array<String>[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<Strings>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<Strings>.release(t51)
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
fn Array<Strings>.clear(self &Array<Strings>) void:
    while:
        t0 = load self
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
        call operator.clean(t15)
        t14 = 0 Array<String>
    end
    return
end
fn Array<Strings>.size(self &Array<Strings>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator=(left &Array<Strings>, right &Array<Strings>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Strings>.reserve(t1, t4)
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
        declare copy Array<String>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Strings>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Strings>, index i32) &Array<String>:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Strings>) void:
    t0 = load list
    t1 = ref t0
    call Array<Strings>.clear(t1)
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
fn Raw<Strings>.alloc(count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Strings>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Strings>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Strings>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Strings>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Strings>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Strings>.ok
    t20 = load raw
    t21 = cast t20 to Array<String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Strings>.copy(dst Array<String>[], src Array<String>[], count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Strings>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Strings>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<String>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Strings>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Strings>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Strings>.release(data Array<String>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 006 — execute: update then select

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
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Rows>.pending()
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Sqlite(handle i8[])
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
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
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call sqlite3_errmsg(t2)
    raw = t3
    if:
        t4 = load raw
        t5 = array []
        t6 = eq t4, t5
    then t6:
        t7 = array ""
        t8 = ref prefix
        t9 = call operator$(t8)
        t10 = array ": unknown error\n"
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        free t11
        t14 = ref prefix
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    declare reason String
    t16 = load raw
    t17 = call String.create(t16)
    reason = t17
    t18 = array ""
    t19 = ref prefix
    t20 = call operator$(t19)
    t21 = array ": "
    t22 = ref reason
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s%s%s", t18, t20, t21, t23, t24
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    free t25
    t28 = ref reason
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = ref prefix
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t27
end
fn Sqlite.open(path String) Promise<Sqlite>:
    declare handle i8[]
    t0 = array []
    handle = t0
    declare code i32
    t1 = ref path
    t2 = call String.chars(t1)
    t3 = ref handle
    t4 = call sqlite3_open(t2, t3)
    code = t4
    declare db Sqlite
    declare attr Sqlite
    t5 = load handle
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = load attr
    db = t7
    if:
        t8 = load code
        t9 = load sqlite.OK
        t10 = nq t8, t9
    then t10:
        declare msg String
        t11 = ref db
        t12 = array "sqlite open "
        t13 = ref path
        t14 = call operator$(t13)
        t15 = array ""
        t16 = format "%s%s%s", t12, t14, t15
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = call Sqlite.err(t11, t18)
        msg = t19
        free t16
        if:
            t20 = load handle
            t21 = array []
            t22 = nq t20, t21
        then t22:
            t23 = load handle
            t24 = call sqlite3_close(t23)
        end
        declare attr Promise<Sqlite>
        t25 = attr attr, 0 i32
        t25 = 2 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Promise<Sqlite>.fail
        t28 = ref msg
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t27, 0 i32
        t31 = t30
        t32 = load attr
        t33 = ref msg
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        return t32
    end
    declare attr Promise<Sqlite>
    t37 = attr attr, 0 i32
    t37 = 1 i32
    t38 = attr attr, 1 i32
    t39 = cast t38 to &Promise<Sqlite>.ok
    t40 = ref db
    declare copy Sqlite
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t43 = attr t39, 0 i32
    t43 = t42
    t44 = load attr
    t45 = ref path
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t44
end
fn Sqlite.close(self &Sqlite) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Promise<i32>
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<i32>.ok
        t8 = attr t7, 0 i32
        t8 = 0 i32
        t9 = load attr
        return t9
    end
    declare code i32
    t10 = load self
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = call sqlite3_close(t12)
    code = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = array []
    t15 = t16
    if:
        t17 = load code
        t18 = load sqlite.OK
        t19 = nq t17, t18
    then t19:
        declare attr Promise<i32>
        t20 = attr attr, 0 i32
        t20 = 2 i32
        t21 = attr attr, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        t23 = array "sqlite close failed\n"
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t22, 0 i32
        t26 = t25
        t27 = load attr
        return t27
    end
    declare attr Promise<i32>
    t28 = attr attr, 0 i32
    t28 = 1 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Promise<i32>.ok
    t31 = attr t30, 0 i32
    t31 = 0 i32
    t32 = load attr
    return t32
end
fn Sqlite.exec(self &Sqlite, sql String) Promise<i32>:
    declare err i8[]
    t0 = array []
    err = t0
    declare code i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = ref sql
    t5 = call String.chars(t4)
    t6 = array []
    t7 = array []
    t8 = ref err
    t9 = call sqlite3_exec(t3, t5, t6, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare msg String
        if:
            t13 = load err
            t14 = array []
            t15 = nq t13, t14
        then t15:
            t16 = load err
            t17 = call String.create(t16)
            t18 = ref msg
            t19 = cast t18 to &Array<char>
            call operator.clean(t19)
            msg = t17
            t20 = load err
            call sqlite3_free(t20)
            declare attr Promise<i32>
            t21 = attr attr, 0 i32
            t21 = 2 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Promise<i32>.fail
            t24 = array "sqlite exec: "
            t25 = ref msg
            t26 = call operator$(t25)
            t27 = array "\n"
            t28 = format "%s%s%s", t24, t26, t27
            declare copy String
            t29 = ref copy
            call operator=(t29, t28)
            t30 = load copy
            t31 = attr t23, 0 i32
            t31 = t30
            t32 = load attr
            free t28
            t33 = ref msg
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            t35 = ref sql
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            return t32
        end
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = load self
        t41 = ref t40
        t42 = array "sqlite exec"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = call Sqlite.err(t41, t44)
        t46 = attr t39, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref msg
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        return t47
    end
    declare attr Promise<i32>
    t52 = attr attr, 0 i32
    t52 = 1 i32
    t53 = attr attr, 1 i32
    t54 = cast t53 to &Promise<i32>.ok
    t55 = attr t54, 0 i32
    t55 = 0 i32
    t56 = load attr
    t57 = ref sql
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Rows>:
    declare stmt i8[]
    t0 = array []
    stmt = t0
    declare tail i8[]
    t1 = array []
    tail = t1
    declare code i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = ref sql
    t6 = call String.chars(t5)
    t7 = ref stmt
    t8 = ref tail
    t9 = call sqlite3_prepare_v2(t4, t6, -1 i32, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare attr Promise<Rows>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<Rows>.fail
        t16 = load self
        t17 = ref t16
        t18 = array "sqlite prepare "
        t19 = ref sql
        t20 = call operator$(t19)
        t21 = array ""
        t22 = format "%s%s%s", t18, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        t25 = call Sqlite.err(t17, t24)
        t26 = attr t15, 0 i32
        t26 = t25
        t27 = load attr
        free t22
        t28 = ref sql
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    declare rows Array<Strings>
    while:
    then 1 u1:
        t30 = load stmt
        t31 = call sqlite3_step(t30)
        code = t31
        if:
            t32 = load code
            t33 = load sqlite.DONE
            t34 = eq t32, t33
        then t34:
            break
        end
        if:
            t35 = load code
            t36 = load sqlite.ROW
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
            declare attr Promise<Rows>
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Promise<Rows>.fail
            t43 = load self
            t44 = ref t43
            t45 = array "sqlite step "
            t46 = ref sql
            t47 = call operator$(t46)
            t48 = array ""
            t49 = format "%s%s%s", t45, t47, t48
            declare copy String
            t50 = ref copy
            call operator=(t50, t49)
            t51 = load copy
            t52 = call Sqlite.err(t44, t51)
            t53 = attr t42, 0 i32
            t53 = t52
            t54 = load attr
            free t49
            t55 = ref rows
            call operator.clean(t55)
            t56 = ref sql
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
            return t54
        end
        declare row Array<String>
        declare cols i32
        t58 = load stmt
        t59 = call sqlite3_column_count(t58)
        cols = t59
        declare i i32
        i = 0 i32
        while:
            t60 = load i
            t61 = load cols
            t62 = lt t60, t61
        then t62:
            declare text i8[]
            t63 = load stmt
            t64 = load i
            t65 = call sqlite3_column_text(t63, t64)
            text = t65
            if:
                t66 = load text
                t67 = array []
                t68 = eq t66, t67
            then t68:
                declare cell String
                t69 = ref row
                t70 = ref cell
                declare copy String
                t71 = ref copy
                call operator=(t71, t70)
                t72 = load copy
                call Array<String>.push(t69, t72)
                t73 = ref cell
                t74 = cast t73 to &Array<char>
                call operator.clean(t74)
            else:
                t75 = ref row
                t76 = load text
                t77 = call String.create(t76)
                call Array<String>.push(t75, t77)
            end
            t78 = load i
            t79 = add t78, 1 i32
            i = t79
        end
        t80 = ref rows
        t81 = ref row
        declare copy Array<String>
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        call Array<Strings>.push(t80, t83)
        t84 = ref row
        call operator.clean(t84)
    end
    t85 = load stmt
    t86 = call sqlite3_finalize(t85)
    declare attr Promise<Rows>
    t87 = attr attr, 0 i32
    t87 = 1 i32
    t88 = attr attr, 1 i32
    t89 = cast t88 to &Promise<Rows>.ok
    t90 = ref rows
    declare copy Array<Strings>
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr t89, 0 i32
    t93 = t92
    t94 = load attr
    t95 = ref rows
    call operator.clean(t95)
    t96 = ref sql
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    return t94
end
fn operator=(left &Sqlite, right &Sqlite) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn Db.execute(self &Db, q Query) Promise<Rows>:
    declare sql String
    t0 = ref q
    t1 = call Query.sql(t0)
    sql = t1
    if:
        t2 = attr sql, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Promise<Rows>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Rows>.fail
        t8 = array "db: bad query cmd\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref sql
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        t15 = attr q, 7 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 6 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 5 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 4 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 3 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 2 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = attr q, 1 i32
        t34 = ref t33
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        t36 = attr q, 0 i32
        t37 = ref t36
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t12
    end
    if:
        t39 = attr q, 0 i32
        t40 = ref t39
        t41 = array "select"
        t42 = call operator==(t40, t41)
    then t42:
        t43 = load self
        t44 = ref t43
        t45 = ref sql
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Db.query(t44, t47)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        t51 = attr q, 7 i32
        t52 = ref t51
        t53 = cast t52 to &Array<char>
        call operator.clean(t53)
        t54 = attr q, 6 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = attr q, 5 i32
        t58 = ref t57
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = attr q, 4 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 3 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr q, 2 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr q, 1 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = attr q, 0 i32
        t73 = ref t72
        t74 = cast t73 to &Array<char>
        call operator.clean(t74)
        return t48
    end
    t75 = load self
    t76 = ref t75
    t77 = ref sql
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = call Db.exec(t76, t79)
    declare exec.value Promise<i32>
    exec.value = t80
    t81 = attr exec.value, 0 i32
    t82 = load t81
    if:
        t83 = eq t82, 2 i32
    then t83:
        t84 = attr exec.value, 1 i32
        t85 = cast t84 to &Promise<i32>.fail
        declare e &String
        t86 = attr t85, 0 i32
        e = t86
        declare attr Promise<Rows>
        t87 = attr attr, 0 i32
        t87 = 2 i32
        t88 = attr attr, 1 i32
        t89 = cast t88 to &Promise<Rows>.fail
        t90 = load e
        t91 = ref t90
        declare copy String
        t92 = ref copy
        call operator=(t92, t91)
        t93 = load copy
        t94 = attr t89, 0 i32
        t94 = t93
        t95 = load attr
        t96 = attr exec.value, 0 i32
        t97 = load t96
        if:
            t98 = eq t97, 2 i32
        then t98:
            t99 = attr exec.value, 1 i32
            t100 = cast t99 to &Promise<i32>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref sql
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
        t106 = attr q, 7 i32
        t107 = ref t106
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr q, 6 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
        t112 = attr q, 5 i32
        t113 = ref t112
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        t115 = attr q, 4 i32
        t116 = ref t115
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = attr q, 3 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = attr q, 2 i32
        t122 = ref t121
        t123 = cast t122 to &Array<char>
        call operator.clean(t123)
        t124 = attr q, 1 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr q, 0 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        return t95
    elif:
        t130 = eq t82, 0 i32
    then t130:
        declare attr Promise<Rows>
        t131 = attr attr, 0 i32
        t131 = 0 i32
        t132 = attr attr, 1 i32
        t133 = cast t132 to &Promise<Rows>.pending
        t134 = load attr
        t135 = attr exec.value, 0 i32
        t136 = load t135
        if:
            t137 = eq t136, 2 i32
        then t137:
            t138 = attr exec.value, 1 i32
            t139 = cast t138 to &Promise<i32>.fail
            t140 = attr t139, 0 i32
            t141 = ref t140
            t142 = cast t141 to &Array<char>
            call operator.clean(t142)
        end
        t143 = ref sql
        t144 = cast t143 to &Array<char>
        call operator.clean(t144)
        t145 = attr q, 7 i32
        t146 = ref t145
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 6 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 5 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 4 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 3 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 2 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 1 i32
        t164 = ref t163
        t165 = cast t164 to &Array<char>
        call operator.clean(t165)
        t166 = attr q, 0 i32
        t167 = ref t166
        t168 = cast t167 to &Array<char>
        call operator.clean(t168)
        return t134
    elif:
        t169 = eq t82, 1 i32
    then t169:
        t170 = attr exec.value, 1 i32
        t171 = cast t170 to &Promise<i32>.ok
        declare _ &i32
        t172 = attr t171, 0 i32
        _ = t172
    end
    t173 = attr exec.value, 0 i32
    t174 = load t173
    if:
        t175 = eq t174, 2 i32
    then t175:
        t176 = attr exec.value, 1 i32
        t177 = cast t176 to &Promise<i32>.fail
        t178 = attr t177, 0 i32
        t179 = ref t178
        t180 = cast t179 to &Array<char>
        call operator.clean(t180)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t181 = attr attr, 0 i32
    t181 = 1 i32
    t182 = attr attr, 1 i32
    t183 = cast t182 to &Promise<Rows>.ok
    t184 = ref empty
    declare copy Array<Strings>
    t185 = ref copy
    call operator=(t185, t184)
    t186 = load copy
    t187 = attr t183, 0 i32
    t187 = t186
    t188 = load attr
    t189 = ref empty
    call operator.clean(t189)
    t190 = ref sql
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr q, 7 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr q, 6 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr q, 5 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr q, 4 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr q, 3 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = attr q, 2 i32
    t208 = ref t207
    t209 = cast t208 to &Array<char>
    call operator.clean(t209)
    t210 = attr q, 1 i32
    t211 = ref t210
    t212 = cast t211 to &Array<char>
    call operator.clean(t212)
    t213 = attr q, 0 i32
    t214 = ref t213
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    return t188
end
fn Db.create(kind i32) Db:
    declare empty Sqlite
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref empty
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = attr attr, 2 i32
    t6 = 0 u1
    t7 = load attr
    return t7
end
fn Db.open(self &Db, path String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: POSTGRES not wired yet\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = nq t16, 0 i32
    then t17:
        declare attr Promise<i32>
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Promise<i32>.fail
        t21 = array "db: unknown driver\n"
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = attr t20, 0 i32
        t24 = t23
        t25 = load attr
        t26 = ref path
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        return t25
    end
    t28 = ref path
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = call Sqlite.open(t30)
    declare open.value Promise<Sqlite>
    open.value = t31
    t32 = attr open.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 2 i32
    then t34:
        t35 = attr open.value, 1 i32
        t36 = cast t35 to &Promise<Sqlite>.fail
        declare e &String
        t37 = attr t36, 0 i32
        e = t37
        declare attr Promise<i32>
        t38 = attr attr, 0 i32
        t38 = 2 i32
        t39 = attr attr, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        t41 = load e
        t42 = ref t41
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t40, 0 i32
        t45 = t44
        t46 = load attr
        t47 = attr open.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = attr open.value, 1 i32
            t51 = cast t50 to &Promise<Sqlite>.fail
            t52 = attr t51, 0 i32
            t53 = ref t52
            t54 = cast t53 to &Array<char>
            call operator.clean(t54)
        end
        t55 = ref path
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        return t46
    elif:
        t57 = eq t33, 0 i32
    then t57:
        declare attr Promise<i32>
        t58 = attr attr, 0 i32
        t58 = 2 i32
        t59 = attr attr, 1 i32
        t60 = cast t59 to &Promise<i32>.fail
        t61 = array "db: open pending\n"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t60, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr open.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 2 i32
        then t68:
            t69 = attr open.value, 1 i32
            t70 = cast t69 to &Promise<Sqlite>.fail
            t71 = attr t70, 0 i32
            t72 = ref t71
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
        end
        t74 = ref path
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        return t65
    elif:
        t76 = eq t33, 1 i32
    then t76:
        t77 = attr open.value, 1 i32
        t78 = cast t77 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t79 = attr t78, 0 i32
        s = t79
        t80 = load self
        t81 = attr t80, 1 i32
        t82 = load s
        t83 = ref t82
        declare copy Sqlite
        t84 = ref copy
        call operator=(t84, t83)
        t85 = load copy
        t81 = t85
        t86 = load self
        t87 = attr t86, 2 i32
        t87 = 1 u1
        declare attr Promise<i32>
        t88 = attr attr, 0 i32
        t88 = 1 i32
        t89 = attr attr, 1 i32
        t90 = cast t89 to &Promise<i32>.ok
        t91 = attr t90, 0 i32
        t91 = 0 i32
        t92 = load attr
        t93 = attr open.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 2 i32
        then t95:
            t96 = attr open.value, 1 i32
            t97 = cast t96 to &Promise<Sqlite>.fail
            t98 = attr t97, 0 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
        end
        t101 = ref path
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
        return t92
    end
    t103 = attr open.value, 0 i32
    t104 = load t103
    if:
        t105 = eq t104, 2 i32
    then t105:
        t106 = attr open.value, 1 i32
        t107 = cast t106 to &Promise<Sqlite>.fail
        t108 = attr t107, 0 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
    end
    t111 = ref path
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return 0 Promise<i32>
end
fn Db.connect(self &Db, path String) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.open(t1, t4)
    t6 = ref path
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Db.exec(self &Db, sql String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.exec(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<Rows>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<Rows>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.query(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.close(self &Db) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.ok
        t7 = attr t6, 0 i32
        t7 = 0 i32
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = ref t10
    t12 = call Sqlite.close(t11)
    declare close.value Promise<i32>
    close.value = t12
    t13 = attr close.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 2 i32
    then t15:
        t16 = attr close.value, 1 i32
        t17 = cast t16 to &Promise<i32>.fail
        declare e &String
        t18 = attr t17, 0 i32
        e = t18
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 2 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.fail
        t22 = load e
        t23 = ref t22
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t21, 0 i32
        t26 = t25
        t27 = load attr
        t28 = attr close.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 2 i32
        then t30:
            t31 = attr close.value, 1 i32
            t32 = cast t31 to &Promise<i32>.fail
            t33 = attr t32, 0 i32
            t34 = ref t33
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
        end
        return t27
    elif:
        t36 = eq t14, 0 i32
    then t36:
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = array "db: close pending\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = attr close.value, 0 i32
        t46 = load t45
        if:
            t47 = eq t46, 2 i32
        then t47:
            t48 = attr close.value, 1 i32
            t49 = cast t48 to &Promise<i32>.fail
            t50 = attr t49, 0 i32
            t51 = ref t50
            t52 = cast t51 to &Array<char>
            call operator.clean(t52)
        end
        return t44
    elif:
        t53 = eq t14, 1 i32
    then t53:
        t54 = attr close.value, 1 i32
        t55 = cast t54 to &Promise<i32>.ok
        declare _ &i32
        t56 = attr t55, 0 i32
        _ = t56
        t57 = load self
        t58 = attr t57, 2 i32
        t58 = 0 u1
        declare attr Promise<i32>
        t59 = attr attr, 0 i32
        t59 = 1 i32
        t60 = attr attr, 1 i32
        t61 = cast t60 to &Promise<i32>.ok
        t62 = attr t61, 0 i32
        t62 = 0 i32
        t63 = load attr
        t64 = attr close.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr close.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
        return t63
    end
    t72 = attr close.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr close.value, 1 i32
        t76 = cast t75 to &Promise<i32>.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return 0 Promise<i32>
end
fn Db.shutdown(self &Db) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = call Db.close(t1)
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare db Db
    t15 = call Db.create(0 i32)
    db = t15
    t16 = ref db
    t17 = array "agg-006.db"
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Db.connect(t16, t19)
    declare connect.value Promise<i32>
    connect.value = t20
    t21 = attr connect.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 2 i32
    then t23:
        t24 = attr connect.value, 1 i32
        t25 = cast t24 to &Promise<i32>.fail
        declare _ &String
        t26 = attr t25, 0 i32
        _ = t26
        t27 = attr connect.value, 0 i32
        t28 = load t27
        if:
            t29 = eq t28, 2 i32
        then t29:
            t30 = attr connect.value, 1 i32
            t31 = cast t30 to &Promise<i32>.fail
            t32 = attr t31, 0 i32
            t33 = ref t32
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
        end
        t35 = ref os.argv
        call operator.clean(t35)
        return 1 i32
    elif:
        t36 = eq t22, 0 i32
    then t36:
        t37 = attr connect.value, 0 i32
        t38 = load t37
        if:
            t39 = eq t38, 2 i32
        then t39:
            t40 = attr connect.value, 1 i32
            t41 = cast t40 to &Promise<i32>.fail
            t42 = attr t41, 0 i32
            t43 = ref t42
            t44 = cast t43 to &Array<char>
            call operator.clean(t44)
        end
        t45 = ref os.argv
        call operator.clean(t45)
        return 2 i32
    elif:
        t46 = eq t22, 1 i32
    then t46:
        t47 = attr connect.value, 1 i32
        t48 = cast t47 to &Promise<i32>.ok
        declare _ &i32
        t49 = attr t48, 0 i32
        _ = t49
    end
    t50 = attr connect.value, 0 i32
    t51 = load t50
    if:
        t52 = eq t51, 2 i32
    then t52:
        t53 = attr connect.value, 1 i32
        t54 = cast t53 to &Promise<i32>.fail
        t55 = attr t54, 0 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
    end
    t58 = ref db
    declare attr Query
    t59 = array "create"
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = attr attr, 0 i32
    t62 = t61
    t63 = array "t"
    declare copy String
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr attr, 1 i32
    t66 = t65
    t67 = array "id integer primary key, n integer"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 7 i32
    t70 = t69
    t71 = load attr
    t72 = call Db.execute(t58, t71)
    declare execute.value Promise<Rows>
    execute.value = t72
    t73 = attr execute.value, 0 i32
    t74 = load t73
    if:
        t75 = eq t74, 2 i32
    then t75:
        t76 = attr execute.value, 1 i32
        t77 = cast t76 to &Promise<Rows>.fail
        declare _ &String
        t78 = attr t77, 0 i32
        _ = t78
        t79 = attr execute.value, 0 i32
        t80 = load t79
        if:
            t81 = eq t80, 1 i32
        then t81:
            t82 = attr execute.value, 1 i32
            t83 = cast t82 to &Promise<Rows>.ok
            t84 = attr t83, 0 i32
            t85 = ref t84
            call operator.clean(t85)
        elif:
            t86 = eq t80, 2 i32
        then t86:
            t87 = attr execute.value, 1 i32
            t88 = cast t87 to &Promise<Rows>.fail
            t89 = attr t88, 0 i32
            t90 = ref t89
            t91 = cast t90 to &Array<char>
            call operator.clean(t91)
        end
        t92 = ref os.argv
        call operator.clean(t92)
        return 3 i32
    elif:
        t93 = eq t74, 0 i32
    then t93:
        t94 = attr execute.value, 0 i32
        t95 = load t94
        if:
            t96 = eq t95, 1 i32
        then t96:
            t97 = attr execute.value, 1 i32
            t98 = cast t97 to &Promise<Rows>.ok
            t99 = attr t98, 0 i32
            t100 = ref t99
            call operator.clean(t100)
        elif:
            t101 = eq t95, 2 i32
        then t101:
            t102 = attr execute.value, 1 i32
            t103 = cast t102 to &Promise<Rows>.fail
            t104 = attr t103, 0 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
        end
        t107 = ref os.argv
        call operator.clean(t107)
        return 4 i32
    elif:
        t108 = eq t74, 1 i32
    then t108:
        t109 = attr execute.value, 1 i32
        t110 = cast t109 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t111 = attr t110, 0 i32
        _ = t111
    end
    t112 = attr execute.value, 0 i32
    t113 = load t112
    if:
        t114 = eq t113, 1 i32
    then t114:
        t115 = attr execute.value, 1 i32
        t116 = cast t115 to &Promise<Rows>.ok
        t117 = attr t116, 0 i32
        t118 = ref t117
        call operator.clean(t118)
    elif:
        t119 = eq t113, 2 i32
    then t119:
        t120 = attr execute.value, 1 i32
        t121 = cast t120 to &Promise<Rows>.fail
        t122 = attr t121, 0 i32
        t123 = ref t122
        t124 = cast t123 to &Array<char>
        call operator.clean(t124)
    end
    t125 = ref db
    declare attr Query
    t126 = array "insert"
    declare copy String
    t127 = ref copy
    call operator=(t127, t126)
    t128 = load copy
    t129 = attr attr, 0 i32
    t129 = t128
    t130 = array "t"
    declare copy String
    t131 = ref copy
    call operator=(t131, t130)
    t132 = load copy
    t133 = attr attr, 1 i32
    t133 = t132
    t134 = array "id, n"
    declare copy String
    t135 = ref copy
    call operator=(t135, t134)
    t136 = load copy
    t137 = attr attr, 2 i32
    t137 = t136
    t138 = array "(1, 5)"
    declare copy String
    t139 = ref copy
    call operator=(t139, t138)
    t140 = load copy
    t141 = attr attr, 4 i32
    t141 = t140
    t142 = load attr
    t143 = call Db.execute(t125, t142)
    declare execute.value Promise<Rows>
    execute.value = t143
    t144 = attr execute.value, 0 i32
    t145 = load t144
    if:
        t146 = eq t145, 2 i32
    then t146:
        t147 = attr execute.value, 1 i32
        t148 = cast t147 to &Promise<Rows>.fail
        declare _ &String
        t149 = attr t148, 0 i32
        _ = t149
        t150 = attr execute.value, 0 i32
        t151 = load t150
        if:
            t152 = eq t151, 1 i32
        then t152:
            t153 = attr execute.value, 1 i32
            t154 = cast t153 to &Promise<Rows>.ok
            t155 = attr t154, 0 i32
            t156 = ref t155
            call operator.clean(t156)
        elif:
            t157 = eq t151, 2 i32
        then t157:
            t158 = attr execute.value, 1 i32
            t159 = cast t158 to &Promise<Rows>.fail
            t160 = attr t159, 0 i32
            t161 = ref t160
            t162 = cast t161 to &Array<char>
            call operator.clean(t162)
        end
        t163 = ref os.argv
        call operator.clean(t163)
        return 5 i32
    elif:
        t164 = eq t145, 0 i32
    then t164:
        t165 = attr execute.value, 0 i32
        t166 = load t165
        if:
            t167 = eq t166, 1 i32
        then t167:
            t168 = attr execute.value, 1 i32
            t169 = cast t168 to &Promise<Rows>.ok
            t170 = attr t169, 0 i32
            t171 = ref t170
            call operator.clean(t171)
        elif:
            t172 = eq t166, 2 i32
        then t172:
            t173 = attr execute.value, 1 i32
            t174 = cast t173 to &Promise<Rows>.fail
            t175 = attr t174, 0 i32
            t176 = ref t175
            t177 = cast t176 to &Array<char>
            call operator.clean(t177)
        end
        t178 = ref os.argv
        call operator.clean(t178)
        return 6 i32
    elif:
        t179 = eq t145, 1 i32
    then t179:
        t180 = attr execute.value, 1 i32
        t181 = cast t180 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t182 = attr t181, 0 i32
        _ = t182
    end
    t183 = attr execute.value, 0 i32
    t184 = load t183
    if:
        t185 = eq t184, 1 i32
    then t185:
        t186 = attr execute.value, 1 i32
        t187 = cast t186 to &Promise<Rows>.ok
        t188 = attr t187, 0 i32
        t189 = ref t188
        call operator.clean(t189)
    elif:
        t190 = eq t184, 2 i32
    then t190:
        t191 = attr execute.value, 1 i32
        t192 = cast t191 to &Promise<Rows>.fail
        t193 = attr t192, 0 i32
        t194 = ref t193
        t195 = cast t194 to &Array<char>
        call operator.clean(t195)
    end
    t196 = ref db
    declare attr Query
    t197 = array "update"
    declare copy String
    t198 = ref copy
    call operator=(t198, t197)
    t199 = load copy
    t200 = attr attr, 0 i32
    t200 = t199
    t201 = array "t"
    declare copy String
    t202 = ref copy
    call operator=(t202, t201)
    t203 = load copy
    t204 = attr attr, 1 i32
    t204 = t203
    t205 = array "n = 99"
    declare copy String
    t206 = ref copy
    call operator=(t206, t205)
    t207 = load copy
    t208 = attr attr, 5 i32
    t208 = t207
    t209 = array "id = 1"
    declare copy String
    t210 = ref copy
    call operator=(t210, t209)
    t211 = load copy
    t212 = attr attr, 3 i32
    t212 = t211
    t213 = load attr
    t214 = call Db.execute(t196, t213)
    declare execute.value Promise<Rows>
    execute.value = t214
    t215 = attr execute.value, 0 i32
    t216 = load t215
    if:
        t217 = eq t216, 2 i32
    then t217:
        t218 = attr execute.value, 1 i32
        t219 = cast t218 to &Promise<Rows>.fail
        declare _ &String
        t220 = attr t219, 0 i32
        _ = t220
        t221 = attr execute.value, 0 i32
        t222 = load t221
        if:
            t223 = eq t222, 1 i32
        then t223:
            t224 = attr execute.value, 1 i32
            t225 = cast t224 to &Promise<Rows>.ok
            t226 = attr t225, 0 i32
            t227 = ref t226
            call operator.clean(t227)
        elif:
            t228 = eq t222, 2 i32
        then t228:
            t229 = attr execute.value, 1 i32
            t230 = cast t229 to &Promise<Rows>.fail
            t231 = attr t230, 0 i32
            t232 = ref t231
            t233 = cast t232 to &Array<char>
            call operator.clean(t233)
        end
        t234 = ref os.argv
        call operator.clean(t234)
        return 7 i32
    elif:
        t235 = eq t216, 0 i32
    then t235:
        t236 = attr execute.value, 0 i32
        t237 = load t236
        if:
            t238 = eq t237, 1 i32
        then t238:
            t239 = attr execute.value, 1 i32
            t240 = cast t239 to &Promise<Rows>.ok
            t241 = attr t240, 0 i32
            t242 = ref t241
            call operator.clean(t242)
        elif:
            t243 = eq t237, 2 i32
        then t243:
            t244 = attr execute.value, 1 i32
            t245 = cast t244 to &Promise<Rows>.fail
            t246 = attr t245, 0 i32
            t247 = ref t246
            t248 = cast t247 to &Array<char>
            call operator.clean(t248)
        end
        t249 = ref os.argv
        call operator.clean(t249)
        return 8 i32
    elif:
        t250 = eq t216, 1 i32
    then t250:
        t251 = attr execute.value, 1 i32
        t252 = cast t251 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t253 = attr t252, 0 i32
        _ = t253
    end
    t254 = attr execute.value, 0 i32
    t255 = load t254
    if:
        t256 = eq t255, 1 i32
    then t256:
        t257 = attr execute.value, 1 i32
        t258 = cast t257 to &Promise<Rows>.ok
        t259 = attr t258, 0 i32
        t260 = ref t259
        call operator.clean(t260)
    elif:
        t261 = eq t255, 2 i32
    then t261:
        t262 = attr execute.value, 1 i32
        t263 = cast t262 to &Promise<Rows>.fail
        t264 = attr t263, 0 i32
        t265 = ref t264
        t266 = cast t265 to &Array<char>
        call operator.clean(t266)
    end
    t267 = ref db
    declare attr Query
    t268 = array "select"
    declare copy String
    t269 = ref copy
    call operator=(t269, t268)
    t270 = load copy
    t271 = attr attr, 0 i32
    t271 = t270
    t272 = array "t"
    declare copy String
    t273 = ref copy
    call operator=(t273, t272)
    t274 = load copy
    t275 = attr attr, 1 i32
    t275 = t274
    t276 = array "n"
    declare copy String
    t277 = ref copy
    call operator=(t277, t276)
    t278 = load copy
    t279 = attr attr, 2 i32
    t279 = t278
    t280 = array "id = 1"
    declare copy String
    t281 = ref copy
    call operator=(t281, t280)
    t282 = load copy
    t283 = attr attr, 3 i32
    t283 = t282
    t284 = load attr
    t285 = call Db.execute(t267, t284)
    declare execute.value Promise<Rows>
    execute.value = t285
    t286 = attr execute.value, 0 i32
    t287 = load t286
    if:
        t288 = eq t287, 2 i32
    then t288:
        t289 = attr execute.value, 1 i32
        t290 = cast t289 to &Promise<Rows>.fail
        declare _ &String
        t291 = attr t290, 0 i32
        _ = t291
        t292 = attr execute.value, 0 i32
        t293 = load t292
        if:
            t294 = eq t293, 1 i32
        then t294:
            t295 = attr execute.value, 1 i32
            t296 = cast t295 to &Promise<Rows>.ok
            t297 = attr t296, 0 i32
            t298 = ref t297
            call operator.clean(t298)
        elif:
            t299 = eq t293, 2 i32
        then t299:
            t300 = attr execute.value, 1 i32
            t301 = cast t300 to &Promise<Rows>.fail
            t302 = attr t301, 0 i32
            t303 = ref t302
            t304 = cast t303 to &Array<char>
            call operator.clean(t304)
        end
        t305 = ref os.argv
        call operator.clean(t305)
        return 9 i32
    elif:
        t306 = eq t287, 0 i32
    then t306:
        t307 = attr execute.value, 0 i32
        t308 = load t307
        if:
            t309 = eq t308, 1 i32
        then t309:
            t310 = attr execute.value, 1 i32
            t311 = cast t310 to &Promise<Rows>.ok
            t312 = attr t311, 0 i32
            t313 = ref t312
            call operator.clean(t313)
        elif:
            t314 = eq t308, 2 i32
        then t314:
            t315 = attr execute.value, 1 i32
            t316 = cast t315 to &Promise<Rows>.fail
            t317 = attr t316, 0 i32
            t318 = ref t317
            t319 = cast t318 to &Array<char>
            call operator.clean(t319)
        end
        t320 = ref os.argv
        call operator.clean(t320)
        return 10 i32
    elif:
        t321 = eq t287, 1 i32
    then t321:
        t322 = attr execute.value, 1 i32
        t323 = cast t322 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t324 = attr t323, 0 i32
        rows = t324
        t325 = array ""
        t326 = load rows
        t327 = ref t326
        t328 = call operator[](t327, 0 i32)
        t329 = load t328
        t330 = ref t328
        t331 = call operator[](t330, 0 i32)
        t332 = load t331
        t333 = ref t331
        t334 = call operator$(t333)
        t335 = array "\n"
        t336 = format "%s%s%s", t325, t334, t335
        call io.out(t336)
        free t336
    end
    t337 = attr execute.value, 0 i32
    t338 = load t337
    if:
        t339 = eq t338, 1 i32
    then t339:
        t340 = attr execute.value, 1 i32
        t341 = cast t340 to &Promise<Rows>.ok
        t342 = attr t341, 0 i32
        t343 = ref t342
        call operator.clean(t343)
    elif:
        t344 = eq t338, 2 i32
    then t344:
        t345 = attr execute.value, 1 i32
        t346 = cast t345 to &Promise<Rows>.fail
        t347 = attr t346, 0 i32
        t348 = ref t347
        t349 = cast t348 to &Array<char>
        call operator.clean(t349)
    end
    t350 = ref db
    t351 = call Db.shutdown(t350)
    declare shutdown.value Promise<i32>
    shutdown.value = t351
    t352 = attr shutdown.value, 0 i32
    t353 = load t352
    if:
        t354 = eq t353, 2 i32
    then t354:
        t355 = attr shutdown.value, 1 i32
        t356 = cast t355 to &Promise<i32>.fail
        t357 = attr t356, 0 i32
        t358 = ref t357
        t359 = cast t358 to &Array<char>
        call operator.clean(t359)
    end
    t360 = ref os.argv
    call operator.clean(t360)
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
fn Array<Strings>.push(self &Array<Strings>, value Array<String>) void:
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
        call Array<Strings>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<String>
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
    call operator.clean(t28)
    return
end
fn Array<Strings>.grow(self &Array<Strings>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Array<String>
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Array<String>[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Array<String>[]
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
        t27 = sizeof Array<String>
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
fn Array<Strings>.reserve(self &Array<Strings>, capacity i32) void:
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
        call Array<Strings>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<Strings>.alloc(t19)
        declare alloc.value Mem<Strings>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<Strings>.ok
            declare grown &Array<String>[]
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
                t39 = call Raw<Strings>.copy(t32, t35, t38)
                declare copy.value Mem<Strings>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<Strings>.ok
                    declare p &Array<String>[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<Strings>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<Strings>.release(t51)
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
fn Array<Strings>.clear(self &Array<Strings>) void:
    while:
        t0 = load self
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
        call operator.clean(t15)
        t14 = 0 Array<String>
    end
    return
end
fn operator=(left &Array<Strings>, right &Array<Strings>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Strings>.reserve(t1, t4)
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
        declare copy Array<String>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Strings>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Strings>, index i32) &Array<String>:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Strings>) void:
    t0 = load list
    t1 = ref t0
    call Array<Strings>.clear(t1)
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
fn Raw<Strings>.alloc(count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Strings>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Strings>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Strings>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Strings>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Strings>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Strings>.ok
    t20 = load raw
    t21 = cast t20 to Array<String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Strings>.copy(dst Array<String>[], src Array<String>[], count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Strings>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Strings>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<String>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Strings>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Strings>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Strings>.release(data Array<String>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 007 — execute: delete then select empty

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
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Rows>.pending()
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Sqlite(handle i8[])
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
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
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call sqlite3_errmsg(t2)
    raw = t3
    if:
        t4 = load raw
        t5 = array []
        t6 = eq t4, t5
    then t6:
        t7 = array ""
        t8 = ref prefix
        t9 = call operator$(t8)
        t10 = array ": unknown error\n"
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        free t11
        t14 = ref prefix
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    declare reason String
    t16 = load raw
    t17 = call String.create(t16)
    reason = t17
    t18 = array ""
    t19 = ref prefix
    t20 = call operator$(t19)
    t21 = array ": "
    t22 = ref reason
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s%s%s", t18, t20, t21, t23, t24
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    free t25
    t28 = ref reason
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = ref prefix
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t27
end
fn Sqlite.open(path String) Promise<Sqlite>:
    declare handle i8[]
    t0 = array []
    handle = t0
    declare code i32
    t1 = ref path
    t2 = call String.chars(t1)
    t3 = ref handle
    t4 = call sqlite3_open(t2, t3)
    code = t4
    declare db Sqlite
    declare attr Sqlite
    t5 = load handle
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = load attr
    db = t7
    if:
        t8 = load code
        t9 = load sqlite.OK
        t10 = nq t8, t9
    then t10:
        declare msg String
        t11 = ref db
        t12 = array "sqlite open "
        t13 = ref path
        t14 = call operator$(t13)
        t15 = array ""
        t16 = format "%s%s%s", t12, t14, t15
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = call Sqlite.err(t11, t18)
        msg = t19
        free t16
        if:
            t20 = load handle
            t21 = array []
            t22 = nq t20, t21
        then t22:
            t23 = load handle
            t24 = call sqlite3_close(t23)
        end
        declare attr Promise<Sqlite>
        t25 = attr attr, 0 i32
        t25 = 2 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Promise<Sqlite>.fail
        t28 = ref msg
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t27, 0 i32
        t31 = t30
        t32 = load attr
        t33 = ref msg
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        return t32
    end
    declare attr Promise<Sqlite>
    t37 = attr attr, 0 i32
    t37 = 1 i32
    t38 = attr attr, 1 i32
    t39 = cast t38 to &Promise<Sqlite>.ok
    t40 = ref db
    declare copy Sqlite
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t43 = attr t39, 0 i32
    t43 = t42
    t44 = load attr
    t45 = ref path
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t44
end
fn Sqlite.close(self &Sqlite) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Promise<i32>
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<i32>.ok
        t8 = attr t7, 0 i32
        t8 = 0 i32
        t9 = load attr
        return t9
    end
    declare code i32
    t10 = load self
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = call sqlite3_close(t12)
    code = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = array []
    t15 = t16
    if:
        t17 = load code
        t18 = load sqlite.OK
        t19 = nq t17, t18
    then t19:
        declare attr Promise<i32>
        t20 = attr attr, 0 i32
        t20 = 2 i32
        t21 = attr attr, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        t23 = array "sqlite close failed\n"
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t22, 0 i32
        t26 = t25
        t27 = load attr
        return t27
    end
    declare attr Promise<i32>
    t28 = attr attr, 0 i32
    t28 = 1 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Promise<i32>.ok
    t31 = attr t30, 0 i32
    t31 = 0 i32
    t32 = load attr
    return t32
end
fn Sqlite.exec(self &Sqlite, sql String) Promise<i32>:
    declare err i8[]
    t0 = array []
    err = t0
    declare code i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = ref sql
    t5 = call String.chars(t4)
    t6 = array []
    t7 = array []
    t8 = ref err
    t9 = call sqlite3_exec(t3, t5, t6, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare msg String
        if:
            t13 = load err
            t14 = array []
            t15 = nq t13, t14
        then t15:
            t16 = load err
            t17 = call String.create(t16)
            t18 = ref msg
            t19 = cast t18 to &Array<char>
            call operator.clean(t19)
            msg = t17
            t20 = load err
            call sqlite3_free(t20)
            declare attr Promise<i32>
            t21 = attr attr, 0 i32
            t21 = 2 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Promise<i32>.fail
            t24 = array "sqlite exec: "
            t25 = ref msg
            t26 = call operator$(t25)
            t27 = array "\n"
            t28 = format "%s%s%s", t24, t26, t27
            declare copy String
            t29 = ref copy
            call operator=(t29, t28)
            t30 = load copy
            t31 = attr t23, 0 i32
            t31 = t30
            t32 = load attr
            free t28
            t33 = ref msg
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            t35 = ref sql
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            return t32
        end
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = load self
        t41 = ref t40
        t42 = array "sqlite exec"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = call Sqlite.err(t41, t44)
        t46 = attr t39, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref msg
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        return t47
    end
    declare attr Promise<i32>
    t52 = attr attr, 0 i32
    t52 = 1 i32
    t53 = attr attr, 1 i32
    t54 = cast t53 to &Promise<i32>.ok
    t55 = attr t54, 0 i32
    t55 = 0 i32
    t56 = load attr
    t57 = ref sql
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Rows>:
    declare stmt i8[]
    t0 = array []
    stmt = t0
    declare tail i8[]
    t1 = array []
    tail = t1
    declare code i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = ref sql
    t6 = call String.chars(t5)
    t7 = ref stmt
    t8 = ref tail
    t9 = call sqlite3_prepare_v2(t4, t6, -1 i32, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare attr Promise<Rows>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<Rows>.fail
        t16 = load self
        t17 = ref t16
        t18 = array "sqlite prepare "
        t19 = ref sql
        t20 = call operator$(t19)
        t21 = array ""
        t22 = format "%s%s%s", t18, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        t25 = call Sqlite.err(t17, t24)
        t26 = attr t15, 0 i32
        t26 = t25
        t27 = load attr
        free t22
        t28 = ref sql
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    declare rows Array<Strings>
    while:
    then 1 u1:
        t30 = load stmt
        t31 = call sqlite3_step(t30)
        code = t31
        if:
            t32 = load code
            t33 = load sqlite.DONE
            t34 = eq t32, t33
        then t34:
            break
        end
        if:
            t35 = load code
            t36 = load sqlite.ROW
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
            declare attr Promise<Rows>
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Promise<Rows>.fail
            t43 = load self
            t44 = ref t43
            t45 = array "sqlite step "
            t46 = ref sql
            t47 = call operator$(t46)
            t48 = array ""
            t49 = format "%s%s%s", t45, t47, t48
            declare copy String
            t50 = ref copy
            call operator=(t50, t49)
            t51 = load copy
            t52 = call Sqlite.err(t44, t51)
            t53 = attr t42, 0 i32
            t53 = t52
            t54 = load attr
            free t49
            t55 = ref rows
            call operator.clean(t55)
            t56 = ref sql
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
            return t54
        end
        declare row Array<String>
        declare cols i32
        t58 = load stmt
        t59 = call sqlite3_column_count(t58)
        cols = t59
        declare i i32
        i = 0 i32
        while:
            t60 = load i
            t61 = load cols
            t62 = lt t60, t61
        then t62:
            declare text i8[]
            t63 = load stmt
            t64 = load i
            t65 = call sqlite3_column_text(t63, t64)
            text = t65
            if:
                t66 = load text
                t67 = array []
                t68 = eq t66, t67
            then t68:
                declare cell String
                t69 = ref row
                t70 = ref cell
                declare copy String
                t71 = ref copy
                call operator=(t71, t70)
                t72 = load copy
                call Array<String>.push(t69, t72)
                t73 = ref cell
                t74 = cast t73 to &Array<char>
                call operator.clean(t74)
            else:
                t75 = ref row
                t76 = load text
                t77 = call String.create(t76)
                call Array<String>.push(t75, t77)
            end
            t78 = load i
            t79 = add t78, 1 i32
            i = t79
        end
        t80 = ref rows
        t81 = ref row
        declare copy Array<String>
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        call Array<Strings>.push(t80, t83)
        t84 = ref row
        call operator.clean(t84)
    end
    t85 = load stmt
    t86 = call sqlite3_finalize(t85)
    declare attr Promise<Rows>
    t87 = attr attr, 0 i32
    t87 = 1 i32
    t88 = attr attr, 1 i32
    t89 = cast t88 to &Promise<Rows>.ok
    t90 = ref rows
    declare copy Array<Strings>
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr t89, 0 i32
    t93 = t92
    t94 = load attr
    t95 = ref rows
    call operator.clean(t95)
    t96 = ref sql
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    return t94
end
fn operator=(left &Sqlite, right &Sqlite) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn Db.execute(self &Db, q Query) Promise<Rows>:
    declare sql String
    t0 = ref q
    t1 = call Query.sql(t0)
    sql = t1
    if:
        t2 = attr sql, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Promise<Rows>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Rows>.fail
        t8 = array "db: bad query cmd\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref sql
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        t15 = attr q, 7 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 6 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 5 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 4 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 3 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 2 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = attr q, 1 i32
        t34 = ref t33
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        t36 = attr q, 0 i32
        t37 = ref t36
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t12
    end
    if:
        t39 = attr q, 0 i32
        t40 = ref t39
        t41 = array "select"
        t42 = call operator==(t40, t41)
    then t42:
        t43 = load self
        t44 = ref t43
        t45 = ref sql
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Db.query(t44, t47)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        t51 = attr q, 7 i32
        t52 = ref t51
        t53 = cast t52 to &Array<char>
        call operator.clean(t53)
        t54 = attr q, 6 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = attr q, 5 i32
        t58 = ref t57
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = attr q, 4 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 3 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr q, 2 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr q, 1 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = attr q, 0 i32
        t73 = ref t72
        t74 = cast t73 to &Array<char>
        call operator.clean(t74)
        return t48
    end
    t75 = load self
    t76 = ref t75
    t77 = ref sql
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = call Db.exec(t76, t79)
    declare exec.value Promise<i32>
    exec.value = t80
    t81 = attr exec.value, 0 i32
    t82 = load t81
    if:
        t83 = eq t82, 2 i32
    then t83:
        t84 = attr exec.value, 1 i32
        t85 = cast t84 to &Promise<i32>.fail
        declare e &String
        t86 = attr t85, 0 i32
        e = t86
        declare attr Promise<Rows>
        t87 = attr attr, 0 i32
        t87 = 2 i32
        t88 = attr attr, 1 i32
        t89 = cast t88 to &Promise<Rows>.fail
        t90 = load e
        t91 = ref t90
        declare copy String
        t92 = ref copy
        call operator=(t92, t91)
        t93 = load copy
        t94 = attr t89, 0 i32
        t94 = t93
        t95 = load attr
        t96 = attr exec.value, 0 i32
        t97 = load t96
        if:
            t98 = eq t97, 2 i32
        then t98:
            t99 = attr exec.value, 1 i32
            t100 = cast t99 to &Promise<i32>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref sql
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
        t106 = attr q, 7 i32
        t107 = ref t106
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr q, 6 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
        t112 = attr q, 5 i32
        t113 = ref t112
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        t115 = attr q, 4 i32
        t116 = ref t115
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = attr q, 3 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = attr q, 2 i32
        t122 = ref t121
        t123 = cast t122 to &Array<char>
        call operator.clean(t123)
        t124 = attr q, 1 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr q, 0 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        return t95
    elif:
        t130 = eq t82, 0 i32
    then t130:
        declare attr Promise<Rows>
        t131 = attr attr, 0 i32
        t131 = 0 i32
        t132 = attr attr, 1 i32
        t133 = cast t132 to &Promise<Rows>.pending
        t134 = load attr
        t135 = attr exec.value, 0 i32
        t136 = load t135
        if:
            t137 = eq t136, 2 i32
        then t137:
            t138 = attr exec.value, 1 i32
            t139 = cast t138 to &Promise<i32>.fail
            t140 = attr t139, 0 i32
            t141 = ref t140
            t142 = cast t141 to &Array<char>
            call operator.clean(t142)
        end
        t143 = ref sql
        t144 = cast t143 to &Array<char>
        call operator.clean(t144)
        t145 = attr q, 7 i32
        t146 = ref t145
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 6 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 5 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 4 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 3 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 2 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 1 i32
        t164 = ref t163
        t165 = cast t164 to &Array<char>
        call operator.clean(t165)
        t166 = attr q, 0 i32
        t167 = ref t166
        t168 = cast t167 to &Array<char>
        call operator.clean(t168)
        return t134
    elif:
        t169 = eq t82, 1 i32
    then t169:
        t170 = attr exec.value, 1 i32
        t171 = cast t170 to &Promise<i32>.ok
        declare _ &i32
        t172 = attr t171, 0 i32
        _ = t172
    end
    t173 = attr exec.value, 0 i32
    t174 = load t173
    if:
        t175 = eq t174, 2 i32
    then t175:
        t176 = attr exec.value, 1 i32
        t177 = cast t176 to &Promise<i32>.fail
        t178 = attr t177, 0 i32
        t179 = ref t178
        t180 = cast t179 to &Array<char>
        call operator.clean(t180)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t181 = attr attr, 0 i32
    t181 = 1 i32
    t182 = attr attr, 1 i32
    t183 = cast t182 to &Promise<Rows>.ok
    t184 = ref empty
    declare copy Array<Strings>
    t185 = ref copy
    call operator=(t185, t184)
    t186 = load copy
    t187 = attr t183, 0 i32
    t187 = t186
    t188 = load attr
    t189 = ref empty
    call operator.clean(t189)
    t190 = ref sql
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr q, 7 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr q, 6 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr q, 5 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr q, 4 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr q, 3 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = attr q, 2 i32
    t208 = ref t207
    t209 = cast t208 to &Array<char>
    call operator.clean(t209)
    t210 = attr q, 1 i32
    t211 = ref t210
    t212 = cast t211 to &Array<char>
    call operator.clean(t212)
    t213 = attr q, 0 i32
    t214 = ref t213
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    return t188
end
fn Db.create(kind i32) Db:
    declare empty Sqlite
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref empty
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = attr attr, 2 i32
    t6 = 0 u1
    t7 = load attr
    return t7
end
fn Db.open(self &Db, path String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: POSTGRES not wired yet\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = nq t16, 0 i32
    then t17:
        declare attr Promise<i32>
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Promise<i32>.fail
        t21 = array "db: unknown driver\n"
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = attr t20, 0 i32
        t24 = t23
        t25 = load attr
        t26 = ref path
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        return t25
    end
    t28 = ref path
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = call Sqlite.open(t30)
    declare open.value Promise<Sqlite>
    open.value = t31
    t32 = attr open.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 2 i32
    then t34:
        t35 = attr open.value, 1 i32
        t36 = cast t35 to &Promise<Sqlite>.fail
        declare e &String
        t37 = attr t36, 0 i32
        e = t37
        declare attr Promise<i32>
        t38 = attr attr, 0 i32
        t38 = 2 i32
        t39 = attr attr, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        t41 = load e
        t42 = ref t41
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t40, 0 i32
        t45 = t44
        t46 = load attr
        t47 = attr open.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = attr open.value, 1 i32
            t51 = cast t50 to &Promise<Sqlite>.fail
            t52 = attr t51, 0 i32
            t53 = ref t52
            t54 = cast t53 to &Array<char>
            call operator.clean(t54)
        end
        t55 = ref path
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        return t46
    elif:
        t57 = eq t33, 0 i32
    then t57:
        declare attr Promise<i32>
        t58 = attr attr, 0 i32
        t58 = 2 i32
        t59 = attr attr, 1 i32
        t60 = cast t59 to &Promise<i32>.fail
        t61 = array "db: open pending\n"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t60, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr open.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 2 i32
        then t68:
            t69 = attr open.value, 1 i32
            t70 = cast t69 to &Promise<Sqlite>.fail
            t71 = attr t70, 0 i32
            t72 = ref t71
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
        end
        t74 = ref path
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        return t65
    elif:
        t76 = eq t33, 1 i32
    then t76:
        t77 = attr open.value, 1 i32
        t78 = cast t77 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t79 = attr t78, 0 i32
        s = t79
        t80 = load self
        t81 = attr t80, 1 i32
        t82 = load s
        t83 = ref t82
        declare copy Sqlite
        t84 = ref copy
        call operator=(t84, t83)
        t85 = load copy
        t81 = t85
        t86 = load self
        t87 = attr t86, 2 i32
        t87 = 1 u1
        declare attr Promise<i32>
        t88 = attr attr, 0 i32
        t88 = 1 i32
        t89 = attr attr, 1 i32
        t90 = cast t89 to &Promise<i32>.ok
        t91 = attr t90, 0 i32
        t91 = 0 i32
        t92 = load attr
        t93 = attr open.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 2 i32
        then t95:
            t96 = attr open.value, 1 i32
            t97 = cast t96 to &Promise<Sqlite>.fail
            t98 = attr t97, 0 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
        end
        t101 = ref path
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
        return t92
    end
    t103 = attr open.value, 0 i32
    t104 = load t103
    if:
        t105 = eq t104, 2 i32
    then t105:
        t106 = attr open.value, 1 i32
        t107 = cast t106 to &Promise<Sqlite>.fail
        t108 = attr t107, 0 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
    end
    t111 = ref path
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return 0 Promise<i32>
end
fn Db.connect(self &Db, path String) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.open(t1, t4)
    t6 = ref path
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Db.exec(self &Db, sql String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.exec(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<Rows>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<Rows>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.query(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.close(self &Db) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.ok
        t7 = attr t6, 0 i32
        t7 = 0 i32
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = ref t10
    t12 = call Sqlite.close(t11)
    declare close.value Promise<i32>
    close.value = t12
    t13 = attr close.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 2 i32
    then t15:
        t16 = attr close.value, 1 i32
        t17 = cast t16 to &Promise<i32>.fail
        declare e &String
        t18 = attr t17, 0 i32
        e = t18
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 2 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.fail
        t22 = load e
        t23 = ref t22
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t21, 0 i32
        t26 = t25
        t27 = load attr
        t28 = attr close.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 2 i32
        then t30:
            t31 = attr close.value, 1 i32
            t32 = cast t31 to &Promise<i32>.fail
            t33 = attr t32, 0 i32
            t34 = ref t33
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
        end
        return t27
    elif:
        t36 = eq t14, 0 i32
    then t36:
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = array "db: close pending\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = attr close.value, 0 i32
        t46 = load t45
        if:
            t47 = eq t46, 2 i32
        then t47:
            t48 = attr close.value, 1 i32
            t49 = cast t48 to &Promise<i32>.fail
            t50 = attr t49, 0 i32
            t51 = ref t50
            t52 = cast t51 to &Array<char>
            call operator.clean(t52)
        end
        return t44
    elif:
        t53 = eq t14, 1 i32
    then t53:
        t54 = attr close.value, 1 i32
        t55 = cast t54 to &Promise<i32>.ok
        declare _ &i32
        t56 = attr t55, 0 i32
        _ = t56
        t57 = load self
        t58 = attr t57, 2 i32
        t58 = 0 u1
        declare attr Promise<i32>
        t59 = attr attr, 0 i32
        t59 = 1 i32
        t60 = attr attr, 1 i32
        t61 = cast t60 to &Promise<i32>.ok
        t62 = attr t61, 0 i32
        t62 = 0 i32
        t63 = load attr
        t64 = attr close.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr close.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
        return t63
    end
    t72 = attr close.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr close.value, 1 i32
        t76 = cast t75 to &Promise<i32>.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return 0 Promise<i32>
end
fn Db.shutdown(self &Db) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = call Db.close(t1)
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare db Db
    t15 = call Db.create(0 i32)
    db = t15
    t16 = ref db
    t17 = array "agg-007.db"
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Db.connect(t16, t19)
    declare connect.value Promise<i32>
    connect.value = t20
    t21 = attr connect.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 2 i32
    then t23:
        t24 = attr connect.value, 1 i32
        t25 = cast t24 to &Promise<i32>.fail
        declare _ &String
        t26 = attr t25, 0 i32
        _ = t26
        t27 = attr connect.value, 0 i32
        t28 = load t27
        if:
            t29 = eq t28, 2 i32
        then t29:
            t30 = attr connect.value, 1 i32
            t31 = cast t30 to &Promise<i32>.fail
            t32 = attr t31, 0 i32
            t33 = ref t32
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
        end
        t35 = ref os.argv
        call operator.clean(t35)
        return 1 i32
    elif:
        t36 = eq t22, 0 i32
    then t36:
        t37 = attr connect.value, 0 i32
        t38 = load t37
        if:
            t39 = eq t38, 2 i32
        then t39:
            t40 = attr connect.value, 1 i32
            t41 = cast t40 to &Promise<i32>.fail
            t42 = attr t41, 0 i32
            t43 = ref t42
            t44 = cast t43 to &Array<char>
            call operator.clean(t44)
        end
        t45 = ref os.argv
        call operator.clean(t45)
        return 2 i32
    elif:
        t46 = eq t22, 1 i32
    then t46:
        t47 = attr connect.value, 1 i32
        t48 = cast t47 to &Promise<i32>.ok
        declare _ &i32
        t49 = attr t48, 0 i32
        _ = t49
    end
    t50 = attr connect.value, 0 i32
    t51 = load t50
    if:
        t52 = eq t51, 2 i32
    then t52:
        t53 = attr connect.value, 1 i32
        t54 = cast t53 to &Promise<i32>.fail
        t55 = attr t54, 0 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
    end
    t58 = ref db
    declare attr Query
    t59 = array "create"
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = attr attr, 0 i32
    t62 = t61
    t63 = array "t"
    declare copy String
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr attr, 1 i32
    t66 = t65
    t67 = array "id integer primary key"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 7 i32
    t70 = t69
    t71 = load attr
    t72 = call Db.execute(t58, t71)
    declare execute.value Promise<Rows>
    execute.value = t72
    t73 = attr execute.value, 0 i32
    t74 = load t73
    if:
        t75 = eq t74, 2 i32
    then t75:
        t76 = attr execute.value, 1 i32
        t77 = cast t76 to &Promise<Rows>.fail
        declare _ &String
        t78 = attr t77, 0 i32
        _ = t78
        t79 = attr execute.value, 0 i32
        t80 = load t79
        if:
            t81 = eq t80, 1 i32
        then t81:
            t82 = attr execute.value, 1 i32
            t83 = cast t82 to &Promise<Rows>.ok
            t84 = attr t83, 0 i32
            t85 = ref t84
            call operator.clean(t85)
        elif:
            t86 = eq t80, 2 i32
        then t86:
            t87 = attr execute.value, 1 i32
            t88 = cast t87 to &Promise<Rows>.fail
            t89 = attr t88, 0 i32
            t90 = ref t89
            t91 = cast t90 to &Array<char>
            call operator.clean(t91)
        end
        t92 = ref os.argv
        call operator.clean(t92)
        return 3 i32
    elif:
        t93 = eq t74, 0 i32
    then t93:
        t94 = attr execute.value, 0 i32
        t95 = load t94
        if:
            t96 = eq t95, 1 i32
        then t96:
            t97 = attr execute.value, 1 i32
            t98 = cast t97 to &Promise<Rows>.ok
            t99 = attr t98, 0 i32
            t100 = ref t99
            call operator.clean(t100)
        elif:
            t101 = eq t95, 2 i32
        then t101:
            t102 = attr execute.value, 1 i32
            t103 = cast t102 to &Promise<Rows>.fail
            t104 = attr t103, 0 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
        end
        t107 = ref os.argv
        call operator.clean(t107)
        return 4 i32
    elif:
        t108 = eq t74, 1 i32
    then t108:
        t109 = attr execute.value, 1 i32
        t110 = cast t109 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t111 = attr t110, 0 i32
        _ = t111
    end
    t112 = attr execute.value, 0 i32
    t113 = load t112
    if:
        t114 = eq t113, 1 i32
    then t114:
        t115 = attr execute.value, 1 i32
        t116 = cast t115 to &Promise<Rows>.ok
        t117 = attr t116, 0 i32
        t118 = ref t117
        call operator.clean(t118)
    elif:
        t119 = eq t113, 2 i32
    then t119:
        t120 = attr execute.value, 1 i32
        t121 = cast t120 to &Promise<Rows>.fail
        t122 = attr t121, 0 i32
        t123 = ref t122
        t124 = cast t123 to &Array<char>
        call operator.clean(t124)
    end
    t125 = ref db
    declare attr Query
    t126 = array "insert"
    declare copy String
    t127 = ref copy
    call operator=(t127, t126)
    t128 = load copy
    t129 = attr attr, 0 i32
    t129 = t128
    t130 = array "t"
    declare copy String
    t131 = ref copy
    call operator=(t131, t130)
    t132 = load copy
    t133 = attr attr, 1 i32
    t133 = t132
    t134 = array "id"
    declare copy String
    t135 = ref copy
    call operator=(t135, t134)
    t136 = load copy
    t137 = attr attr, 2 i32
    t137 = t136
    t138 = array "(1), (2)"
    declare copy String
    t139 = ref copy
    call operator=(t139, t138)
    t140 = load copy
    t141 = attr attr, 4 i32
    t141 = t140
    t142 = load attr
    t143 = call Db.execute(t125, t142)
    declare execute.value Promise<Rows>
    execute.value = t143
    t144 = attr execute.value, 0 i32
    t145 = load t144
    if:
        t146 = eq t145, 2 i32
    then t146:
        t147 = attr execute.value, 1 i32
        t148 = cast t147 to &Promise<Rows>.fail
        declare _ &String
        t149 = attr t148, 0 i32
        _ = t149
        t150 = attr execute.value, 0 i32
        t151 = load t150
        if:
            t152 = eq t151, 1 i32
        then t152:
            t153 = attr execute.value, 1 i32
            t154 = cast t153 to &Promise<Rows>.ok
            t155 = attr t154, 0 i32
            t156 = ref t155
            call operator.clean(t156)
        elif:
            t157 = eq t151, 2 i32
        then t157:
            t158 = attr execute.value, 1 i32
            t159 = cast t158 to &Promise<Rows>.fail
            t160 = attr t159, 0 i32
            t161 = ref t160
            t162 = cast t161 to &Array<char>
            call operator.clean(t162)
        end
        t163 = ref os.argv
        call operator.clean(t163)
        return 5 i32
    elif:
        t164 = eq t145, 0 i32
    then t164:
        t165 = attr execute.value, 0 i32
        t166 = load t165
        if:
            t167 = eq t166, 1 i32
        then t167:
            t168 = attr execute.value, 1 i32
            t169 = cast t168 to &Promise<Rows>.ok
            t170 = attr t169, 0 i32
            t171 = ref t170
            call operator.clean(t171)
        elif:
            t172 = eq t166, 2 i32
        then t172:
            t173 = attr execute.value, 1 i32
            t174 = cast t173 to &Promise<Rows>.fail
            t175 = attr t174, 0 i32
            t176 = ref t175
            t177 = cast t176 to &Array<char>
            call operator.clean(t177)
        end
        t178 = ref os.argv
        call operator.clean(t178)
        return 6 i32
    elif:
        t179 = eq t145, 1 i32
    then t179:
        t180 = attr execute.value, 1 i32
        t181 = cast t180 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t182 = attr t181, 0 i32
        _ = t182
    end
    t183 = attr execute.value, 0 i32
    t184 = load t183
    if:
        t185 = eq t184, 1 i32
    then t185:
        t186 = attr execute.value, 1 i32
        t187 = cast t186 to &Promise<Rows>.ok
        t188 = attr t187, 0 i32
        t189 = ref t188
        call operator.clean(t189)
    elif:
        t190 = eq t184, 2 i32
    then t190:
        t191 = attr execute.value, 1 i32
        t192 = cast t191 to &Promise<Rows>.fail
        t193 = attr t192, 0 i32
        t194 = ref t193
        t195 = cast t194 to &Array<char>
        call operator.clean(t195)
    end
    t196 = ref db
    declare attr Query
    t197 = array "delete"
    declare copy String
    t198 = ref copy
    call operator=(t198, t197)
    t199 = load copy
    t200 = attr attr, 0 i32
    t200 = t199
    t201 = array "t"
    declare copy String
    t202 = ref copy
    call operator=(t202, t201)
    t203 = load copy
    t204 = attr attr, 1 i32
    t204 = t203
    t205 = array "id > 0"
    declare copy String
    t206 = ref copy
    call operator=(t206, t205)
    t207 = load copy
    t208 = attr attr, 3 i32
    t208 = t207
    t209 = load attr
    t210 = call Db.execute(t196, t209)
    declare execute.value Promise<Rows>
    execute.value = t210
    t211 = attr execute.value, 0 i32
    t212 = load t211
    if:
        t213 = eq t212, 2 i32
    then t213:
        t214 = attr execute.value, 1 i32
        t215 = cast t214 to &Promise<Rows>.fail
        declare _ &String
        t216 = attr t215, 0 i32
        _ = t216
        t217 = attr execute.value, 0 i32
        t218 = load t217
        if:
            t219 = eq t218, 1 i32
        then t219:
            t220 = attr execute.value, 1 i32
            t221 = cast t220 to &Promise<Rows>.ok
            t222 = attr t221, 0 i32
            t223 = ref t222
            call operator.clean(t223)
        elif:
            t224 = eq t218, 2 i32
        then t224:
            t225 = attr execute.value, 1 i32
            t226 = cast t225 to &Promise<Rows>.fail
            t227 = attr t226, 0 i32
            t228 = ref t227
            t229 = cast t228 to &Array<char>
            call operator.clean(t229)
        end
        t230 = ref os.argv
        call operator.clean(t230)
        return 7 i32
    elif:
        t231 = eq t212, 0 i32
    then t231:
        t232 = attr execute.value, 0 i32
        t233 = load t232
        if:
            t234 = eq t233, 1 i32
        then t234:
            t235 = attr execute.value, 1 i32
            t236 = cast t235 to &Promise<Rows>.ok
            t237 = attr t236, 0 i32
            t238 = ref t237
            call operator.clean(t238)
        elif:
            t239 = eq t233, 2 i32
        then t239:
            t240 = attr execute.value, 1 i32
            t241 = cast t240 to &Promise<Rows>.fail
            t242 = attr t241, 0 i32
            t243 = ref t242
            t244 = cast t243 to &Array<char>
            call operator.clean(t244)
        end
        t245 = ref os.argv
        call operator.clean(t245)
        return 8 i32
    elif:
        t246 = eq t212, 1 i32
    then t246:
        t247 = attr execute.value, 1 i32
        t248 = cast t247 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t249 = attr t248, 0 i32
        _ = t249
    end
    t250 = attr execute.value, 0 i32
    t251 = load t250
    if:
        t252 = eq t251, 1 i32
    then t252:
        t253 = attr execute.value, 1 i32
        t254 = cast t253 to &Promise<Rows>.ok
        t255 = attr t254, 0 i32
        t256 = ref t255
        call operator.clean(t256)
    elif:
        t257 = eq t251, 2 i32
    then t257:
        t258 = attr execute.value, 1 i32
        t259 = cast t258 to &Promise<Rows>.fail
        t260 = attr t259, 0 i32
        t261 = ref t260
        t262 = cast t261 to &Array<char>
        call operator.clean(t262)
    end
    t263 = ref db
    declare attr Query
    t264 = array "select"
    declare copy String
    t265 = ref copy
    call operator=(t265, t264)
    t266 = load copy
    t267 = attr attr, 0 i32
    t267 = t266
    t268 = array "t"
    declare copy String
    t269 = ref copy
    call operator=(t269, t268)
    t270 = load copy
    t271 = attr attr, 1 i32
    t271 = t270
    t272 = array "id"
    declare copy String
    t273 = ref copy
    call operator=(t273, t272)
    t274 = load copy
    t275 = attr attr, 2 i32
    t275 = t274
    t276 = load attr
    t277 = call Db.execute(t263, t276)
    declare execute.value Promise<Rows>
    execute.value = t277
    t278 = attr execute.value, 0 i32
    t279 = load t278
    if:
        t280 = eq t279, 2 i32
    then t280:
        t281 = attr execute.value, 1 i32
        t282 = cast t281 to &Promise<Rows>.fail
        declare _ &String
        t283 = attr t282, 0 i32
        _ = t283
        t284 = attr execute.value, 0 i32
        t285 = load t284
        if:
            t286 = eq t285, 1 i32
        then t286:
            t287 = attr execute.value, 1 i32
            t288 = cast t287 to &Promise<Rows>.ok
            t289 = attr t288, 0 i32
            t290 = ref t289
            call operator.clean(t290)
        elif:
            t291 = eq t285, 2 i32
        then t291:
            t292 = attr execute.value, 1 i32
            t293 = cast t292 to &Promise<Rows>.fail
            t294 = attr t293, 0 i32
            t295 = ref t294
            t296 = cast t295 to &Array<char>
            call operator.clean(t296)
        end
        t297 = ref os.argv
        call operator.clean(t297)
        return 9 i32
    elif:
        t298 = eq t279, 0 i32
    then t298:
        t299 = attr execute.value, 0 i32
        t300 = load t299
        if:
            t301 = eq t300, 1 i32
        then t301:
            t302 = attr execute.value, 1 i32
            t303 = cast t302 to &Promise<Rows>.ok
            t304 = attr t303, 0 i32
            t305 = ref t304
            call operator.clean(t305)
        elif:
            t306 = eq t300, 2 i32
        then t306:
            t307 = attr execute.value, 1 i32
            t308 = cast t307 to &Promise<Rows>.fail
            t309 = attr t308, 0 i32
            t310 = ref t309
            t311 = cast t310 to &Array<char>
            call operator.clean(t311)
        end
        t312 = ref os.argv
        call operator.clean(t312)
        return 10 i32
    elif:
        t313 = eq t279, 1 i32
    then t313:
        t314 = attr execute.value, 1 i32
        t315 = cast t314 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t316 = attr t315, 0 i32
        rows = t316
        t317 = array ""
        t318 = load rows
        t319 = ref t318
        t320 = call Array<Strings>.size(t319)
        t321 = array "\n"
        t322 = format "%s%d%s", t317, t320, t321
        call io.out(t322)
        free t322
    end
    t323 = attr execute.value, 0 i32
    t324 = load t323
    if:
        t325 = eq t324, 1 i32
    then t325:
        t326 = attr execute.value, 1 i32
        t327 = cast t326 to &Promise<Rows>.ok
        t328 = attr t327, 0 i32
        t329 = ref t328
        call operator.clean(t329)
    elif:
        t330 = eq t324, 2 i32
    then t330:
        t331 = attr execute.value, 1 i32
        t332 = cast t331 to &Promise<Rows>.fail
        t333 = attr t332, 0 i32
        t334 = ref t333
        t335 = cast t334 to &Array<char>
        call operator.clean(t335)
    end
    t336 = ref db
    t337 = call Db.shutdown(t336)
    declare shutdown.value Promise<i32>
    shutdown.value = t337
    t338 = attr shutdown.value, 0 i32
    t339 = load t338
    if:
        t340 = eq t339, 2 i32
    then t340:
        t341 = attr shutdown.value, 1 i32
        t342 = cast t341 to &Promise<i32>.fail
        t343 = attr t342, 0 i32
        t344 = ref t343
        t345 = cast t344 to &Array<char>
        call operator.clean(t345)
    end
    t346 = ref os.argv
    call operator.clean(t346)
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
fn Array<Strings>.push(self &Array<Strings>, value Array<String>) void:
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
        call Array<Strings>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<String>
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
    call operator.clean(t28)
    return
end
fn Array<Strings>.grow(self &Array<Strings>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Array<String>
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Array<String>[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Array<String>[]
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
        t27 = sizeof Array<String>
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
fn Array<Strings>.reserve(self &Array<Strings>, capacity i32) void:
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
        call Array<Strings>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<Strings>.alloc(t19)
        declare alloc.value Mem<Strings>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<Strings>.ok
            declare grown &Array<String>[]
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
                t39 = call Raw<Strings>.copy(t32, t35, t38)
                declare copy.value Mem<Strings>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<Strings>.ok
                    declare p &Array<String>[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<Strings>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<Strings>.release(t51)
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
fn Array<Strings>.clear(self &Array<Strings>) void:
    while:
        t0 = load self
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
        call operator.clean(t15)
        t14 = 0 Array<String>
    end
    return
end
fn Array<Strings>.size(self &Array<Strings>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator=(left &Array<Strings>, right &Array<Strings>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Strings>.reserve(t1, t4)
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
        declare copy Array<String>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Strings>.push(t13, t23)
    end
    return
end
fn operator.clean(list &Array<Strings>) void:
    t0 = load list
    t1 = ref t0
    call Array<Strings>.clear(t1)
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
fn Raw<Strings>.alloc(count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Strings>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Strings>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Strings>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Strings>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Strings>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Strings>.ok
    t20 = load raw
    t21 = cast t20 to Array<String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Strings>.copy(dst Array<String>[], src Array<String>[], count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Strings>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Strings>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<String>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Strings>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Strings>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Strings>.release(data Array<String>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 008 — execute: many inserts order by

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
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Rows>.pending()
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Sqlite(handle i8[])
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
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
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        if:
            t12 = load left
            t13 = attr t12, 0 i32
            t14 = load t13
            t15 = load i
            t16 = access t14, t15
            t17 = load t16
            t18 = load right
            t19 = attr t18, 0 i32
            t20 = load t19
            t21 = load i
            t22 = access t20, t21
            t23 = load t22
            t24 = nq t17, t23
        then t24:
            return 0 u1
        end
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
    end
    return 1 u1
end
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn operator!=(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call operator==(t1, t3)
    t5 = not t4
    return t5
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call sqlite3_errmsg(t2)
    raw = t3
    if:
        t4 = load raw
        t5 = array []
        t6 = eq t4, t5
    then t6:
        t7 = array ""
        t8 = ref prefix
        t9 = call operator$(t8)
        t10 = array ": unknown error\n"
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        free t11
        t14 = ref prefix
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    declare reason String
    t16 = load raw
    t17 = call String.create(t16)
    reason = t17
    t18 = array ""
    t19 = ref prefix
    t20 = call operator$(t19)
    t21 = array ": "
    t22 = ref reason
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s%s%s", t18, t20, t21, t23, t24
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    free t25
    t28 = ref reason
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = ref prefix
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t27
end
fn Sqlite.open(path String) Promise<Sqlite>:
    declare handle i8[]
    t0 = array []
    handle = t0
    declare code i32
    t1 = ref path
    t2 = call String.chars(t1)
    t3 = ref handle
    t4 = call sqlite3_open(t2, t3)
    code = t4
    declare db Sqlite
    declare attr Sqlite
    t5 = load handle
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = load attr
    db = t7
    if:
        t8 = load code
        t9 = load sqlite.OK
        t10 = nq t8, t9
    then t10:
        declare msg String
        t11 = ref db
        t12 = array "sqlite open "
        t13 = ref path
        t14 = call operator$(t13)
        t15 = array ""
        t16 = format "%s%s%s", t12, t14, t15
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = call Sqlite.err(t11, t18)
        msg = t19
        free t16
        if:
            t20 = load handle
            t21 = array []
            t22 = nq t20, t21
        then t22:
            t23 = load handle
            t24 = call sqlite3_close(t23)
        end
        declare attr Promise<Sqlite>
        t25 = attr attr, 0 i32
        t25 = 2 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Promise<Sqlite>.fail
        t28 = ref msg
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t27, 0 i32
        t31 = t30
        t32 = load attr
        t33 = ref msg
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        return t32
    end
    declare attr Promise<Sqlite>
    t37 = attr attr, 0 i32
    t37 = 1 i32
    t38 = attr attr, 1 i32
    t39 = cast t38 to &Promise<Sqlite>.ok
    t40 = ref db
    declare copy Sqlite
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t43 = attr t39, 0 i32
    t43 = t42
    t44 = load attr
    t45 = ref path
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t44
end
fn Sqlite.close(self &Sqlite) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Promise<i32>
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<i32>.ok
        t8 = attr t7, 0 i32
        t8 = 0 i32
        t9 = load attr
        return t9
    end
    declare code i32
    t10 = load self
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = call sqlite3_close(t12)
    code = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = array []
    t15 = t16
    if:
        t17 = load code
        t18 = load sqlite.OK
        t19 = nq t17, t18
    then t19:
        declare attr Promise<i32>
        t20 = attr attr, 0 i32
        t20 = 2 i32
        t21 = attr attr, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        t23 = array "sqlite close failed\n"
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t22, 0 i32
        t26 = t25
        t27 = load attr
        return t27
    end
    declare attr Promise<i32>
    t28 = attr attr, 0 i32
    t28 = 1 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Promise<i32>.ok
    t31 = attr t30, 0 i32
    t31 = 0 i32
    t32 = load attr
    return t32
end
fn Sqlite.exec(self &Sqlite, sql String) Promise<i32>:
    declare err i8[]
    t0 = array []
    err = t0
    declare code i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = ref sql
    t5 = call String.chars(t4)
    t6 = array []
    t7 = array []
    t8 = ref err
    t9 = call sqlite3_exec(t3, t5, t6, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare msg String
        if:
            t13 = load err
            t14 = array []
            t15 = nq t13, t14
        then t15:
            t16 = load err
            t17 = call String.create(t16)
            t18 = ref msg
            t19 = cast t18 to &Array<char>
            call operator.clean(t19)
            msg = t17
            t20 = load err
            call sqlite3_free(t20)
            declare attr Promise<i32>
            t21 = attr attr, 0 i32
            t21 = 2 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Promise<i32>.fail
            t24 = array "sqlite exec: "
            t25 = ref msg
            t26 = call operator$(t25)
            t27 = array "\n"
            t28 = format "%s%s%s", t24, t26, t27
            declare copy String
            t29 = ref copy
            call operator=(t29, t28)
            t30 = load copy
            t31 = attr t23, 0 i32
            t31 = t30
            t32 = load attr
            free t28
            t33 = ref msg
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            t35 = ref sql
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            return t32
        end
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = load self
        t41 = ref t40
        t42 = array "sqlite exec"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = call Sqlite.err(t41, t44)
        t46 = attr t39, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref msg
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        return t47
    end
    declare attr Promise<i32>
    t52 = attr attr, 0 i32
    t52 = 1 i32
    t53 = attr attr, 1 i32
    t54 = cast t53 to &Promise<i32>.ok
    t55 = attr t54, 0 i32
    t55 = 0 i32
    t56 = load attr
    t57 = ref sql
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Rows>:
    declare stmt i8[]
    t0 = array []
    stmt = t0
    declare tail i8[]
    t1 = array []
    tail = t1
    declare code i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = ref sql
    t6 = call String.chars(t5)
    t7 = ref stmt
    t8 = ref tail
    t9 = call sqlite3_prepare_v2(t4, t6, -1 i32, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare attr Promise<Rows>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<Rows>.fail
        t16 = load self
        t17 = ref t16
        t18 = array "sqlite prepare "
        t19 = ref sql
        t20 = call operator$(t19)
        t21 = array ""
        t22 = format "%s%s%s", t18, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        t25 = call Sqlite.err(t17, t24)
        t26 = attr t15, 0 i32
        t26 = t25
        t27 = load attr
        free t22
        t28 = ref sql
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    declare rows Array<Strings>
    while:
    then 1 u1:
        t30 = load stmt
        t31 = call sqlite3_step(t30)
        code = t31
        if:
            t32 = load code
            t33 = load sqlite.DONE
            t34 = eq t32, t33
        then t34:
            break
        end
        if:
            t35 = load code
            t36 = load sqlite.ROW
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
            declare attr Promise<Rows>
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Promise<Rows>.fail
            t43 = load self
            t44 = ref t43
            t45 = array "sqlite step "
            t46 = ref sql
            t47 = call operator$(t46)
            t48 = array ""
            t49 = format "%s%s%s", t45, t47, t48
            declare copy String
            t50 = ref copy
            call operator=(t50, t49)
            t51 = load copy
            t52 = call Sqlite.err(t44, t51)
            t53 = attr t42, 0 i32
            t53 = t52
            t54 = load attr
            free t49
            t55 = ref rows
            call operator.clean(t55)
            t56 = ref sql
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
            return t54
        end
        declare row Array<String>
        declare cols i32
        t58 = load stmt
        t59 = call sqlite3_column_count(t58)
        cols = t59
        declare i i32
        i = 0 i32
        while:
            t60 = load i
            t61 = load cols
            t62 = lt t60, t61
        then t62:
            declare text i8[]
            t63 = load stmt
            t64 = load i
            t65 = call sqlite3_column_text(t63, t64)
            text = t65
            if:
                t66 = load text
                t67 = array []
                t68 = eq t66, t67
            then t68:
                declare cell String
                t69 = ref row
                t70 = ref cell
                declare copy String
                t71 = ref copy
                call operator=(t71, t70)
                t72 = load copy
                call Array<String>.push(t69, t72)
                t73 = ref cell
                t74 = cast t73 to &Array<char>
                call operator.clean(t74)
            else:
                t75 = ref row
                t76 = load text
                t77 = call String.create(t76)
                call Array<String>.push(t75, t77)
            end
            t78 = load i
            t79 = add t78, 1 i32
            i = t79
        end
        t80 = ref rows
        t81 = ref row
        declare copy Array<String>
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        call Array<Strings>.push(t80, t83)
        t84 = ref row
        call operator.clean(t84)
    end
    t85 = load stmt
    t86 = call sqlite3_finalize(t85)
    declare attr Promise<Rows>
    t87 = attr attr, 0 i32
    t87 = 1 i32
    t88 = attr attr, 1 i32
    t89 = cast t88 to &Promise<Rows>.ok
    t90 = ref rows
    declare copy Array<Strings>
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr t89, 0 i32
    t93 = t92
    t94 = load attr
    t95 = ref rows
    call operator.clean(t95)
    t96 = ref sql
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    return t94
end
fn operator=(left &Sqlite, right &Sqlite) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn operator=(left &Query, right &Query) void:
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
    t26 = ref t25
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = load left
    t30 = attr t29, 2 i32
    t31 = ref t30
    t32 = cast t31 to &Array<char>
    call operator.clean(t32)
    t23 = t28
    t33 = load left
    t34 = attr t33, 3 i32
    t35 = load right
    t36 = attr t35, 3 i32
    t37 = ref t36
    declare copy String
    t38 = ref copy
    call operator=(t38, t37)
    t39 = load copy
    t40 = load left
    t41 = attr t40, 3 i32
    t42 = ref t41
    t43 = cast t42 to &Array<char>
    call operator.clean(t43)
    t34 = t39
    t44 = load left
    t45 = attr t44, 4 i32
    t46 = load right
    t47 = attr t46, 4 i32
    t48 = ref t47
    declare copy String
    t49 = ref copy
    call operator=(t49, t48)
    t50 = load copy
    t51 = load left
    t52 = attr t51, 4 i32
    t53 = ref t52
    t54 = cast t53 to &Array<char>
    call operator.clean(t54)
    t45 = t50
    t55 = load left
    t56 = attr t55, 5 i32
    t57 = load right
    t58 = attr t57, 5 i32
    t59 = ref t58
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = load left
    t63 = attr t62, 5 i32
    t64 = ref t63
    t65 = cast t64 to &Array<char>
    call operator.clean(t65)
    t56 = t61
    t66 = load left
    t67 = attr t66, 6 i32
    t68 = load right
    t69 = attr t68, 6 i32
    t70 = ref t69
    declare copy String
    t71 = ref copy
    call operator=(t71, t70)
    t72 = load copy
    t73 = load left
    t74 = attr t73, 6 i32
    t75 = ref t74
    t76 = cast t75 to &Array<char>
    call operator.clean(t76)
    t67 = t72
    t77 = load left
    t78 = attr t77, 7 i32
    t79 = load right
    t80 = attr t79, 7 i32
    t81 = ref t80
    declare copy String
    t82 = ref copy
    call operator=(t82, t81)
    t83 = load copy
    t84 = load left
    t85 = attr t84, 7 i32
    t86 = ref t85
    t87 = cast t86 to &Array<char>
    call operator.clean(t87)
    t78 = t83
    return
end
fn Db.execute(self &Db, q Query) Promise<Rows>:
    declare sql String
    t0 = ref q
    t1 = call Query.sql(t0)
    sql = t1
    if:
        t2 = attr sql, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Promise<Rows>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Rows>.fail
        t8 = array "db: bad query cmd\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref sql
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        t15 = attr q, 7 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 6 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 5 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 4 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 3 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 2 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = attr q, 1 i32
        t34 = ref t33
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        t36 = attr q, 0 i32
        t37 = ref t36
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t12
    end
    if:
        t39 = attr q, 0 i32
        t40 = ref t39
        t41 = array "select"
        t42 = call operator==(t40, t41)
    then t42:
        t43 = load self
        t44 = ref t43
        t45 = ref sql
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Db.query(t44, t47)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        t51 = attr q, 7 i32
        t52 = ref t51
        t53 = cast t52 to &Array<char>
        call operator.clean(t53)
        t54 = attr q, 6 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = attr q, 5 i32
        t58 = ref t57
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = attr q, 4 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 3 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr q, 2 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr q, 1 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = attr q, 0 i32
        t73 = ref t72
        t74 = cast t73 to &Array<char>
        call operator.clean(t74)
        return t48
    end
    t75 = load self
    t76 = ref t75
    t77 = ref sql
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = call Db.exec(t76, t79)
    declare exec.value Promise<i32>
    exec.value = t80
    t81 = attr exec.value, 0 i32
    t82 = load t81
    if:
        t83 = eq t82, 2 i32
    then t83:
        t84 = attr exec.value, 1 i32
        t85 = cast t84 to &Promise<i32>.fail
        declare e &String
        t86 = attr t85, 0 i32
        e = t86
        declare attr Promise<Rows>
        t87 = attr attr, 0 i32
        t87 = 2 i32
        t88 = attr attr, 1 i32
        t89 = cast t88 to &Promise<Rows>.fail
        t90 = load e
        t91 = ref t90
        declare copy String
        t92 = ref copy
        call operator=(t92, t91)
        t93 = load copy
        t94 = attr t89, 0 i32
        t94 = t93
        t95 = load attr
        t96 = attr exec.value, 0 i32
        t97 = load t96
        if:
            t98 = eq t97, 2 i32
        then t98:
            t99 = attr exec.value, 1 i32
            t100 = cast t99 to &Promise<i32>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref sql
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
        t106 = attr q, 7 i32
        t107 = ref t106
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr q, 6 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
        t112 = attr q, 5 i32
        t113 = ref t112
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        t115 = attr q, 4 i32
        t116 = ref t115
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = attr q, 3 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = attr q, 2 i32
        t122 = ref t121
        t123 = cast t122 to &Array<char>
        call operator.clean(t123)
        t124 = attr q, 1 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr q, 0 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        return t95
    elif:
        t130 = eq t82, 0 i32
    then t130:
        declare attr Promise<Rows>
        t131 = attr attr, 0 i32
        t131 = 0 i32
        t132 = attr attr, 1 i32
        t133 = cast t132 to &Promise<Rows>.pending
        t134 = load attr
        t135 = attr exec.value, 0 i32
        t136 = load t135
        if:
            t137 = eq t136, 2 i32
        then t137:
            t138 = attr exec.value, 1 i32
            t139 = cast t138 to &Promise<i32>.fail
            t140 = attr t139, 0 i32
            t141 = ref t140
            t142 = cast t141 to &Array<char>
            call operator.clean(t142)
        end
        t143 = ref sql
        t144 = cast t143 to &Array<char>
        call operator.clean(t144)
        t145 = attr q, 7 i32
        t146 = ref t145
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 6 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 5 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 4 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 3 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 2 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 1 i32
        t164 = ref t163
        t165 = cast t164 to &Array<char>
        call operator.clean(t165)
        t166 = attr q, 0 i32
        t167 = ref t166
        t168 = cast t167 to &Array<char>
        call operator.clean(t168)
        return t134
    elif:
        t169 = eq t82, 1 i32
    then t169:
        t170 = attr exec.value, 1 i32
        t171 = cast t170 to &Promise<i32>.ok
        declare _ &i32
        t172 = attr t171, 0 i32
        _ = t172
    end
    t173 = attr exec.value, 0 i32
    t174 = load t173
    if:
        t175 = eq t174, 2 i32
    then t175:
        t176 = attr exec.value, 1 i32
        t177 = cast t176 to &Promise<i32>.fail
        t178 = attr t177, 0 i32
        t179 = ref t178
        t180 = cast t179 to &Array<char>
        call operator.clean(t180)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t181 = attr attr, 0 i32
    t181 = 1 i32
    t182 = attr attr, 1 i32
    t183 = cast t182 to &Promise<Rows>.ok
    t184 = ref empty
    declare copy Array<Strings>
    t185 = ref copy
    call operator=(t185, t184)
    t186 = load copy
    t187 = attr t183, 0 i32
    t187 = t186
    t188 = load attr
    t189 = ref empty
    call operator.clean(t189)
    t190 = ref sql
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr q, 7 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr q, 6 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr q, 5 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr q, 4 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr q, 3 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = attr q, 2 i32
    t208 = ref t207
    t209 = cast t208 to &Array<char>
    call operator.clean(t209)
    t210 = attr q, 1 i32
    t211 = ref t210
    t212 = cast t211 to &Array<char>
    call operator.clean(t212)
    t213 = attr q, 0 i32
    t214 = ref t213
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    return t188
end
fn Db.create(kind i32) Db:
    declare empty Sqlite
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref empty
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = attr attr, 2 i32
    t6 = 0 u1
    t7 = load attr
    return t7
end
fn Db.open(self &Db, path String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: POSTGRES not wired yet\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = nq t16, 0 i32
    then t17:
        declare attr Promise<i32>
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Promise<i32>.fail
        t21 = array "db: unknown driver\n"
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = attr t20, 0 i32
        t24 = t23
        t25 = load attr
        t26 = ref path
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        return t25
    end
    t28 = ref path
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = call Sqlite.open(t30)
    declare open.value Promise<Sqlite>
    open.value = t31
    t32 = attr open.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 2 i32
    then t34:
        t35 = attr open.value, 1 i32
        t36 = cast t35 to &Promise<Sqlite>.fail
        declare e &String
        t37 = attr t36, 0 i32
        e = t37
        declare attr Promise<i32>
        t38 = attr attr, 0 i32
        t38 = 2 i32
        t39 = attr attr, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        t41 = load e
        t42 = ref t41
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t40, 0 i32
        t45 = t44
        t46 = load attr
        t47 = attr open.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = attr open.value, 1 i32
            t51 = cast t50 to &Promise<Sqlite>.fail
            t52 = attr t51, 0 i32
            t53 = ref t52
            t54 = cast t53 to &Array<char>
            call operator.clean(t54)
        end
        t55 = ref path
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        return t46
    elif:
        t57 = eq t33, 0 i32
    then t57:
        declare attr Promise<i32>
        t58 = attr attr, 0 i32
        t58 = 2 i32
        t59 = attr attr, 1 i32
        t60 = cast t59 to &Promise<i32>.fail
        t61 = array "db: open pending\n"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t60, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr open.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 2 i32
        then t68:
            t69 = attr open.value, 1 i32
            t70 = cast t69 to &Promise<Sqlite>.fail
            t71 = attr t70, 0 i32
            t72 = ref t71
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
        end
        t74 = ref path
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        return t65
    elif:
        t76 = eq t33, 1 i32
    then t76:
        t77 = attr open.value, 1 i32
        t78 = cast t77 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t79 = attr t78, 0 i32
        s = t79
        t80 = load self
        t81 = attr t80, 1 i32
        t82 = load s
        t83 = ref t82
        declare copy Sqlite
        t84 = ref copy
        call operator=(t84, t83)
        t85 = load copy
        t81 = t85
        t86 = load self
        t87 = attr t86, 2 i32
        t87 = 1 u1
        declare attr Promise<i32>
        t88 = attr attr, 0 i32
        t88 = 1 i32
        t89 = attr attr, 1 i32
        t90 = cast t89 to &Promise<i32>.ok
        t91 = attr t90, 0 i32
        t91 = 0 i32
        t92 = load attr
        t93 = attr open.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 2 i32
        then t95:
            t96 = attr open.value, 1 i32
            t97 = cast t96 to &Promise<Sqlite>.fail
            t98 = attr t97, 0 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
        end
        t101 = ref path
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
        return t92
    end
    t103 = attr open.value, 0 i32
    t104 = load t103
    if:
        t105 = eq t104, 2 i32
    then t105:
        t106 = attr open.value, 1 i32
        t107 = cast t106 to &Promise<Sqlite>.fail
        t108 = attr t107, 0 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
    end
    t111 = ref path
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return 0 Promise<i32>
end
fn Db.connect(self &Db, path String) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.open(t1, t4)
    t6 = ref path
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Db.exec(self &Db, sql String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.exec(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<Rows>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<Rows>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.query(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.close(self &Db) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.ok
        t7 = attr t6, 0 i32
        t7 = 0 i32
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = ref t10
    t12 = call Sqlite.close(t11)
    declare close.value Promise<i32>
    close.value = t12
    t13 = attr close.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 2 i32
    then t15:
        t16 = attr close.value, 1 i32
        t17 = cast t16 to &Promise<i32>.fail
        declare e &String
        t18 = attr t17, 0 i32
        e = t18
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 2 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.fail
        t22 = load e
        t23 = ref t22
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t21, 0 i32
        t26 = t25
        t27 = load attr
        t28 = attr close.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 2 i32
        then t30:
            t31 = attr close.value, 1 i32
            t32 = cast t31 to &Promise<i32>.fail
            t33 = attr t32, 0 i32
            t34 = ref t33
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
        end
        return t27
    elif:
        t36 = eq t14, 0 i32
    then t36:
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = array "db: close pending\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = attr close.value, 0 i32
        t46 = load t45
        if:
            t47 = eq t46, 2 i32
        then t47:
            t48 = attr close.value, 1 i32
            t49 = cast t48 to &Promise<i32>.fail
            t50 = attr t49, 0 i32
            t51 = ref t50
            t52 = cast t51 to &Array<char>
            call operator.clean(t52)
        end
        return t44
    elif:
        t53 = eq t14, 1 i32
    then t53:
        t54 = attr close.value, 1 i32
        t55 = cast t54 to &Promise<i32>.ok
        declare _ &i32
        t56 = attr t55, 0 i32
        _ = t56
        t57 = load self
        t58 = attr t57, 2 i32
        t58 = 0 u1
        declare attr Promise<i32>
        t59 = attr attr, 0 i32
        t59 = 1 i32
        t60 = attr attr, 1 i32
        t61 = cast t60 to &Promise<i32>.ok
        t62 = attr t61, 0 i32
        t62 = 0 i32
        t63 = load attr
        t64 = attr close.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr close.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
        return t63
    end
    t72 = attr close.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr close.value, 1 i32
        t76 = cast t75 to &Promise<i32>.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return 0 Promise<i32>
end
fn Db.shutdown(self &Db) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = call Db.close(t1)
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare db Db
    t15 = call Db.create(0 i32)
    db = t15
    t16 = ref db
    t17 = array "agg-008.db"
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Db.connect(t16, t19)
    declare connect.value Promise<i32>
    connect.value = t20
    t21 = attr connect.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 2 i32
    then t23:
        t24 = attr connect.value, 1 i32
        t25 = cast t24 to &Promise<i32>.fail
        declare _ &String
        t26 = attr t25, 0 i32
        _ = t26
        t27 = attr connect.value, 0 i32
        t28 = load t27
        if:
            t29 = eq t28, 2 i32
        then t29:
            t30 = attr connect.value, 1 i32
            t31 = cast t30 to &Promise<i32>.fail
            t32 = attr t31, 0 i32
            t33 = ref t32
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
        end
        t35 = ref os.argv
        call operator.clean(t35)
        return 1 i32
    elif:
        t36 = eq t22, 0 i32
    then t36:
        t37 = attr connect.value, 0 i32
        t38 = load t37
        if:
            t39 = eq t38, 2 i32
        then t39:
            t40 = attr connect.value, 1 i32
            t41 = cast t40 to &Promise<i32>.fail
            t42 = attr t41, 0 i32
            t43 = ref t42
            t44 = cast t43 to &Array<char>
            call operator.clean(t44)
        end
        t45 = ref os.argv
        call operator.clean(t45)
        return 2 i32
    elif:
        t46 = eq t22, 1 i32
    then t46:
        t47 = attr connect.value, 1 i32
        t48 = cast t47 to &Promise<i32>.ok
        declare _ &i32
        t49 = attr t48, 0 i32
        _ = t49
    end
    t50 = attr connect.value, 0 i32
    t51 = load t50
    if:
        t52 = eq t51, 2 i32
    then t52:
        t53 = attr connect.value, 1 i32
        t54 = cast t53 to &Promise<i32>.fail
        t55 = attr t54, 0 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
    end
    t58 = ref db
    declare attr Query
    t59 = array "create"
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = attr attr, 0 i32
    t62 = t61
    t63 = array "t"
    declare copy String
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr attr, 1 i32
    t66 = t65
    t67 = array "n integer"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 7 i32
    t70 = t69
    t71 = load attr
    t72 = call Db.execute(t58, t71)
    declare execute.value Promise<Rows>
    execute.value = t72
    t73 = attr execute.value, 0 i32
    t74 = load t73
    if:
        t75 = eq t74, 2 i32
    then t75:
        t76 = attr execute.value, 1 i32
        t77 = cast t76 to &Promise<Rows>.fail
        declare _ &String
        t78 = attr t77, 0 i32
        _ = t78
        t79 = attr execute.value, 0 i32
        t80 = load t79
        if:
            t81 = eq t80, 1 i32
        then t81:
            t82 = attr execute.value, 1 i32
            t83 = cast t82 to &Promise<Rows>.ok
            t84 = attr t83, 0 i32
            t85 = ref t84
            call operator.clean(t85)
        elif:
            t86 = eq t80, 2 i32
        then t86:
            t87 = attr execute.value, 1 i32
            t88 = cast t87 to &Promise<Rows>.fail
            t89 = attr t88, 0 i32
            t90 = ref t89
            t91 = cast t90 to &Array<char>
            call operator.clean(t91)
        end
        t92 = ref os.argv
        call operator.clean(t92)
        return 3 i32
    elif:
        t93 = eq t74, 0 i32
    then t93:
        t94 = attr execute.value, 0 i32
        t95 = load t94
        if:
            t96 = eq t95, 1 i32
        then t96:
            t97 = attr execute.value, 1 i32
            t98 = cast t97 to &Promise<Rows>.ok
            t99 = attr t98, 0 i32
            t100 = ref t99
            call operator.clean(t100)
        elif:
            t101 = eq t95, 2 i32
        then t101:
            t102 = attr execute.value, 1 i32
            t103 = cast t102 to &Promise<Rows>.fail
            t104 = attr t103, 0 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
        end
        t107 = ref os.argv
        call operator.clean(t107)
        return 4 i32
    elif:
        t108 = eq t74, 1 i32
    then t108:
        t109 = attr execute.value, 1 i32
        t110 = cast t109 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t111 = attr t110, 0 i32
        _ = t111
    end
    t112 = attr execute.value, 0 i32
    t113 = load t112
    if:
        t114 = eq t113, 1 i32
    then t114:
        t115 = attr execute.value, 1 i32
        t116 = cast t115 to &Promise<Rows>.ok
        t117 = attr t116, 0 i32
        t118 = ref t117
        call operator.clean(t118)
    elif:
        t119 = eq t113, 2 i32
    then t119:
        t120 = attr execute.value, 1 i32
        t121 = cast t120 to &Promise<Rows>.fail
        t122 = attr t121, 0 i32
        t123 = ref t122
        t124 = cast t123 to &Array<char>
        call operator.clean(t124)
    end
    declare i i32
    i = 50 i32
    while:
        t125 = load i
        t126 = gt t125, 0 i32
    then t126:
        declare q Query
        declare attr Query
        t127 = array "insert"
        declare copy String
        t128 = ref copy
        call operator=(t128, t127)
        t129 = load copy
        t130 = attr attr, 0 i32
        t130 = t129
        t131 = array "t"
        declare copy String
        t132 = ref copy
        call operator=(t132, t131)
        t133 = load copy
        t134 = attr attr, 1 i32
        t134 = t133
        t135 = array "n"
        declare copy String
        t136 = ref copy
        call operator=(t136, t135)
        t137 = load copy
        t138 = attr attr, 2 i32
        t138 = t137
        t139 = array "("
        t140 = load i
        t141 = array ")"
        t142 = format "%s%d%s", t139, t140, t141
        declare copy String
        t143 = ref copy
        call operator=(t143, t142)
        t144 = load copy
        t145 = attr attr, 4 i32
        t145 = t144
        t146 = load attr
        q = t146
        free t142
        t147 = ref db
        t148 = ref q
        declare copy Query
        t149 = ref copy
        call operator=(t149, t148)
        t150 = load copy
        t151 = call Db.execute(t147, t150)
        declare execute.value Promise<Rows>
        execute.value = t151
        t152 = attr execute.value, 0 i32
        t153 = load t152
        if:
            t154 = eq t153, 2 i32
        then t154:
            t155 = attr execute.value, 1 i32
            t156 = cast t155 to &Promise<Rows>.fail
            declare _ &String
            t157 = attr t156, 0 i32
            _ = t157
            t158 = attr execute.value, 0 i32
            t159 = load t158
            if:
                t160 = eq t159, 1 i32
            then t160:
                t161 = attr execute.value, 1 i32
                t162 = cast t161 to &Promise<Rows>.ok
                t163 = attr t162, 0 i32
                t164 = ref t163
                call operator.clean(t164)
            elif:
                t165 = eq t159, 2 i32
            then t165:
                t166 = attr execute.value, 1 i32
                t167 = cast t166 to &Promise<Rows>.fail
                t168 = attr t167, 0 i32
                t169 = ref t168
                t170 = cast t169 to &Array<char>
                call operator.clean(t170)
            end
            t171 = attr q, 7 i32
            t172 = ref t171
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
            t174 = attr q, 6 i32
            t175 = ref t174
            t176 = cast t175 to &Array<char>
            call operator.clean(t176)
            t177 = attr q, 5 i32
            t178 = ref t177
            t179 = cast t178 to &Array<char>
            call operator.clean(t179)
            t180 = attr q, 4 i32
            t181 = ref t180
            t182 = cast t181 to &Array<char>
            call operator.clean(t182)
            t183 = attr q, 3 i32
            t184 = ref t183
            t185 = cast t184 to &Array<char>
            call operator.clean(t185)
            t186 = attr q, 2 i32
            t187 = ref t186
            t188 = cast t187 to &Array<char>
            call operator.clean(t188)
            t189 = attr q, 1 i32
            t190 = ref t189
            t191 = cast t190 to &Array<char>
            call operator.clean(t191)
            t192 = attr q, 0 i32
            t193 = ref t192
            t194 = cast t193 to &Array<char>
            call operator.clean(t194)
            t195 = ref os.argv
            call operator.clean(t195)
            return 5 i32
        elif:
            t196 = eq t153, 0 i32
        then t196:
            t197 = attr execute.value, 0 i32
            t198 = load t197
            if:
                t199 = eq t198, 1 i32
            then t199:
                t200 = attr execute.value, 1 i32
                t201 = cast t200 to &Promise<Rows>.ok
                t202 = attr t201, 0 i32
                t203 = ref t202
                call operator.clean(t203)
            elif:
                t204 = eq t198, 2 i32
            then t204:
                t205 = attr execute.value, 1 i32
                t206 = cast t205 to &Promise<Rows>.fail
                t207 = attr t206, 0 i32
                t208 = ref t207
                t209 = cast t208 to &Array<char>
                call operator.clean(t209)
            end
            t210 = attr q, 7 i32
            t211 = ref t210
            t212 = cast t211 to &Array<char>
            call operator.clean(t212)
            t213 = attr q, 6 i32
            t214 = ref t213
            t215 = cast t214 to &Array<char>
            call operator.clean(t215)
            t216 = attr q, 5 i32
            t217 = ref t216
            t218 = cast t217 to &Array<char>
            call operator.clean(t218)
            t219 = attr q, 4 i32
            t220 = ref t219
            t221 = cast t220 to &Array<char>
            call operator.clean(t221)
            t222 = attr q, 3 i32
            t223 = ref t222
            t224 = cast t223 to &Array<char>
            call operator.clean(t224)
            t225 = attr q, 2 i32
            t226 = ref t225
            t227 = cast t226 to &Array<char>
            call operator.clean(t227)
            t228 = attr q, 1 i32
            t229 = ref t228
            t230 = cast t229 to &Array<char>
            call operator.clean(t230)
            t231 = attr q, 0 i32
            t232 = ref t231
            t233 = cast t232 to &Array<char>
            call operator.clean(t233)
            t234 = ref os.argv
            call operator.clean(t234)
            return 6 i32
        elif:
            t235 = eq t153, 1 i32
        then t235:
            t236 = attr execute.value, 1 i32
            t237 = cast t236 to &Promise<Rows>.ok
            declare _ &Array<Strings>
            t238 = attr t237, 0 i32
            _ = t238
        end
        t239 = attr execute.value, 0 i32
        t240 = load t239
        if:
            t241 = eq t240, 1 i32
        then t241:
            t242 = attr execute.value, 1 i32
            t243 = cast t242 to &Promise<Rows>.ok
            t244 = attr t243, 0 i32
            t245 = ref t244
            call operator.clean(t245)
        elif:
            t246 = eq t240, 2 i32
        then t246:
            t247 = attr execute.value, 1 i32
            t248 = cast t247 to &Promise<Rows>.fail
            t249 = attr t248, 0 i32
            t250 = ref t249
            t251 = cast t250 to &Array<char>
            call operator.clean(t251)
        end
        t252 = load i
        t253 = sub t252, 1 i32
        i = t253
        t254 = attr q, 7 i32
        t255 = ref t254
        t256 = cast t255 to &Array<char>
        call operator.clean(t256)
        t257 = attr q, 6 i32
        t258 = ref t257
        t259 = cast t258 to &Array<char>
        call operator.clean(t259)
        t260 = attr q, 5 i32
        t261 = ref t260
        t262 = cast t261 to &Array<char>
        call operator.clean(t262)
        t263 = attr q, 4 i32
        t264 = ref t263
        t265 = cast t264 to &Array<char>
        call operator.clean(t265)
        t266 = attr q, 3 i32
        t267 = ref t266
        t268 = cast t267 to &Array<char>
        call operator.clean(t268)
        t269 = attr q, 2 i32
        t270 = ref t269
        t271 = cast t270 to &Array<char>
        call operator.clean(t271)
        t272 = attr q, 1 i32
        t273 = ref t272
        t274 = cast t273 to &Array<char>
        call operator.clean(t274)
        t275 = attr q, 0 i32
        t276 = ref t275
        t277 = cast t276 to &Array<char>
        call operator.clean(t277)
    end
    t278 = ref db
    declare attr Query
    t279 = array "select"
    declare copy String
    t280 = ref copy
    call operator=(t280, t279)
    t281 = load copy
    t282 = attr attr, 0 i32
    t282 = t281
    t283 = array "t"
    declare copy String
    t284 = ref copy
    call operator=(t284, t283)
    t285 = load copy
    t286 = attr attr, 1 i32
    t286 = t285
    t287 = array "n"
    declare copy String
    t288 = ref copy
    call operator=(t288, t287)
    t289 = load copy
    t290 = attr attr, 2 i32
    t290 = t289
    t291 = array "n"
    declare copy String
    t292 = ref copy
    call operator=(t292, t291)
    t293 = load copy
    t294 = attr attr, 6 i32
    t294 = t293
    t295 = load attr
    t296 = call Db.execute(t278, t295)
    declare execute.value Promise<Rows>
    execute.value = t296
    t297 = attr execute.value, 0 i32
    t298 = load t297
    if:
        t299 = eq t298, 2 i32
    then t299:
        t300 = attr execute.value, 1 i32
        t301 = cast t300 to &Promise<Rows>.fail
        declare _ &String
        t302 = attr t301, 0 i32
        _ = t302
        t303 = attr execute.value, 0 i32
        t304 = load t303
        if:
            t305 = eq t304, 1 i32
        then t305:
            t306 = attr execute.value, 1 i32
            t307 = cast t306 to &Promise<Rows>.ok
            t308 = attr t307, 0 i32
            t309 = ref t308
            call operator.clean(t309)
        elif:
            t310 = eq t304, 2 i32
        then t310:
            t311 = attr execute.value, 1 i32
            t312 = cast t311 to &Promise<Rows>.fail
            t313 = attr t312, 0 i32
            t314 = ref t313
            t315 = cast t314 to &Array<char>
            call operator.clean(t315)
        end
        t316 = ref os.argv
        call operator.clean(t316)
        return 7 i32
    elif:
        t317 = eq t298, 0 i32
    then t317:
        t318 = attr execute.value, 0 i32
        t319 = load t318
        if:
            t320 = eq t319, 1 i32
        then t320:
            t321 = attr execute.value, 1 i32
            t322 = cast t321 to &Promise<Rows>.ok
            t323 = attr t322, 0 i32
            t324 = ref t323
            call operator.clean(t324)
        elif:
            t325 = eq t319, 2 i32
        then t325:
            t326 = attr execute.value, 1 i32
            t327 = cast t326 to &Promise<Rows>.fail
            t328 = attr t327, 0 i32
            t329 = ref t328
            t330 = cast t329 to &Array<char>
            call operator.clean(t330)
        end
        t331 = ref os.argv
        call operator.clean(t331)
        return 8 i32
    elif:
        t332 = eq t298, 1 i32
    then t332:
        t333 = attr execute.value, 1 i32
        t334 = cast t333 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t335 = attr t334, 0 i32
        rows = t335
        if:
            t336 = load rows
            t337 = ref t336
            t338 = call Array<Strings>.size(t337)
            t339 = nq t338, 50 i32
        then t339:
            t340 = attr execute.value, 0 i32
            t341 = load t340
            if:
                t342 = eq t341, 1 i32
            then t342:
                t343 = attr execute.value, 1 i32
                t344 = cast t343 to &Promise<Rows>.ok
                t345 = attr t344, 0 i32
                t346 = ref t345
                call operator.clean(t346)
            elif:
                t347 = eq t341, 2 i32
            then t347:
                t348 = attr execute.value, 1 i32
                t349 = cast t348 to &Promise<Rows>.fail
                t350 = attr t349, 0 i32
                t351 = ref t350
                t352 = cast t351 to &Array<char>
                call operator.clean(t352)
            end
            t353 = ref os.argv
            call operator.clean(t353)
            return 9 i32
        end
        i = 0 i32
        while:
            t354 = load i
            t355 = lt t354, 50 i32
        then t355:
            declare want String
            t356 = array ""
            t357 = load i
            t358 = add t357, 1 i32
            t359 = array ""
            t360 = format "%s%d%s", t356, t358, t359
            declare copy String
            t361 = ref copy
            call operator=(t361, t360)
            t362 = load copy
            want = t362
            free t360
            if:
                t363 = load rows
                t364 = ref t363
                t365 = load i
                t366 = call operator[](t364, t365)
                t367 = load t366
                t368 = ref t366
                t369 = call operator[](t368, 0 i32)
                t370 = load t369
                t371 = ref t369
                t372 = ref want
                t373 = call operator!=(t371, t372)
            then t373:
                t374 = attr execute.value, 0 i32
                t375 = load t374
                if:
                    t376 = eq t375, 1 i32
                then t376:
                    t377 = attr execute.value, 1 i32
                    t378 = cast t377 to &Promise<Rows>.ok
                    t379 = attr t378, 0 i32
                    t380 = ref t379
                    call operator.clean(t380)
                elif:
                    t381 = eq t375, 2 i32
                then t381:
                    t382 = attr execute.value, 1 i32
                    t383 = cast t382 to &Promise<Rows>.fail
                    t384 = attr t383, 0 i32
                    t385 = ref t384
                    t386 = cast t385 to &Array<char>
                    call operator.clean(t386)
                end
                t387 = ref want
                t388 = cast t387 to &Array<char>
                call operator.clean(t388)
                t389 = ref os.argv
                call operator.clean(t389)
                return 10 i32
            end
            t390 = load i
            t391 = add t390, 1 i32
            i = t391
            t392 = ref want
            t393 = cast t392 to &Array<char>
            call operator.clean(t393)
        end
    end
    t394 = attr execute.value, 0 i32
    t395 = load t394
    if:
        t396 = eq t395, 1 i32
    then t396:
        t397 = attr execute.value, 1 i32
        t398 = cast t397 to &Promise<Rows>.ok
        t399 = attr t398, 0 i32
        t400 = ref t399
        call operator.clean(t400)
    elif:
        t401 = eq t395, 2 i32
    then t401:
        t402 = attr execute.value, 1 i32
        t403 = cast t402 to &Promise<Rows>.fail
        t404 = attr t403, 0 i32
        t405 = ref t404
        t406 = cast t405 to &Array<char>
        call operator.clean(t406)
    end
    t407 = ref db
    t408 = call Db.shutdown(t407)
    declare shutdown.value Promise<i32>
    shutdown.value = t408
    t409 = attr shutdown.value, 0 i32
    t410 = load t409
    if:
        t411 = eq t410, 2 i32
    then t411:
        t412 = attr shutdown.value, 1 i32
        t413 = cast t412 to &Promise<i32>.fail
        t414 = attr t413, 0 i32
        t415 = ref t414
        t416 = cast t415 to &Array<char>
        call operator.clean(t416)
    end
    t417 = array "ok\n"
    call io.out(t417)
    t418 = ref os.argv
    call operator.clean(t418)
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
fn Array<Strings>.push(self &Array<Strings>, value Array<String>) void:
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
        call Array<Strings>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<String>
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
    call operator.clean(t28)
    return
end
fn Array<Strings>.grow(self &Array<Strings>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Array<String>
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Array<String>[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Array<String>[]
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
        t27 = sizeof Array<String>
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
fn Array<Strings>.reserve(self &Array<Strings>, capacity i32) void:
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
        call Array<Strings>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<Strings>.alloc(t19)
        declare alloc.value Mem<Strings>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<Strings>.ok
            declare grown &Array<String>[]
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
                t39 = call Raw<Strings>.copy(t32, t35, t38)
                declare copy.value Mem<Strings>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<Strings>.ok
                    declare p &Array<String>[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<Strings>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<Strings>.release(t51)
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
fn Array<Strings>.clear(self &Array<Strings>) void:
    while:
        t0 = load self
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
        call operator.clean(t15)
        t14 = 0 Array<String>
    end
    return
end
fn Array<Strings>.size(self &Array<Strings>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator=(left &Array<Strings>, right &Array<Strings>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Strings>.reserve(t1, t4)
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
        declare copy Array<String>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Strings>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Strings>, index i32) &Array<String>:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Strings>) void:
    t0 = load list
    t1 = ref t0
    call Array<Strings>.clear(t1)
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
fn Raw<Strings>.alloc(count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Strings>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Strings>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Strings>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Strings>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Strings>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Strings>.ok
    t20 = load raw
    t21 = cast t20 to Array<String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Strings>.copy(dst Array<String>[], src Array<String>[], count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Strings>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Strings>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<String>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Strings>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Strings>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Strings>.release(data Array<String>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 009 — execute: where filters rows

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
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Rows>.pending()
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Sqlite(handle i8[])
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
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
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
    declare i i32
    i = 0 i32
    while:
        t7 = load i
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        if:
            t12 = load left
            t13 = attr t12, 0 i32
            t14 = load t13
            t15 = load i
            t16 = access t14, t15
            t17 = load t16
            t18 = load right
            t19 = attr t18, 0 i32
            t20 = load t19
            t21 = load i
            t22 = access t20, t21
            t23 = load t22
            t24 = nq t17, t23
        then t24:
            return 0 u1
        end
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
    end
    return 1 u1
end
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn operator!=(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call operator==(t1, t3)
    t5 = not t4
    return t5
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call sqlite3_errmsg(t2)
    raw = t3
    if:
        t4 = load raw
        t5 = array []
        t6 = eq t4, t5
    then t6:
        t7 = array ""
        t8 = ref prefix
        t9 = call operator$(t8)
        t10 = array ": unknown error\n"
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        free t11
        t14 = ref prefix
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    declare reason String
    t16 = load raw
    t17 = call String.create(t16)
    reason = t17
    t18 = array ""
    t19 = ref prefix
    t20 = call operator$(t19)
    t21 = array ": "
    t22 = ref reason
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s%s%s", t18, t20, t21, t23, t24
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    free t25
    t28 = ref reason
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = ref prefix
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t27
end
fn Sqlite.open(path String) Promise<Sqlite>:
    declare handle i8[]
    t0 = array []
    handle = t0
    declare code i32
    t1 = ref path
    t2 = call String.chars(t1)
    t3 = ref handle
    t4 = call sqlite3_open(t2, t3)
    code = t4
    declare db Sqlite
    declare attr Sqlite
    t5 = load handle
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = load attr
    db = t7
    if:
        t8 = load code
        t9 = load sqlite.OK
        t10 = nq t8, t9
    then t10:
        declare msg String
        t11 = ref db
        t12 = array "sqlite open "
        t13 = ref path
        t14 = call operator$(t13)
        t15 = array ""
        t16 = format "%s%s%s", t12, t14, t15
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = call Sqlite.err(t11, t18)
        msg = t19
        free t16
        if:
            t20 = load handle
            t21 = array []
            t22 = nq t20, t21
        then t22:
            t23 = load handle
            t24 = call sqlite3_close(t23)
        end
        declare attr Promise<Sqlite>
        t25 = attr attr, 0 i32
        t25 = 2 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Promise<Sqlite>.fail
        t28 = ref msg
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t27, 0 i32
        t31 = t30
        t32 = load attr
        t33 = ref msg
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        return t32
    end
    declare attr Promise<Sqlite>
    t37 = attr attr, 0 i32
    t37 = 1 i32
    t38 = attr attr, 1 i32
    t39 = cast t38 to &Promise<Sqlite>.ok
    t40 = ref db
    declare copy Sqlite
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t43 = attr t39, 0 i32
    t43 = t42
    t44 = load attr
    t45 = ref path
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t44
end
fn Sqlite.close(self &Sqlite) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Promise<i32>
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<i32>.ok
        t8 = attr t7, 0 i32
        t8 = 0 i32
        t9 = load attr
        return t9
    end
    declare code i32
    t10 = load self
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = call sqlite3_close(t12)
    code = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = array []
    t15 = t16
    if:
        t17 = load code
        t18 = load sqlite.OK
        t19 = nq t17, t18
    then t19:
        declare attr Promise<i32>
        t20 = attr attr, 0 i32
        t20 = 2 i32
        t21 = attr attr, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        t23 = array "sqlite close failed\n"
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t22, 0 i32
        t26 = t25
        t27 = load attr
        return t27
    end
    declare attr Promise<i32>
    t28 = attr attr, 0 i32
    t28 = 1 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Promise<i32>.ok
    t31 = attr t30, 0 i32
    t31 = 0 i32
    t32 = load attr
    return t32
end
fn Sqlite.exec(self &Sqlite, sql String) Promise<i32>:
    declare err i8[]
    t0 = array []
    err = t0
    declare code i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = ref sql
    t5 = call String.chars(t4)
    t6 = array []
    t7 = array []
    t8 = ref err
    t9 = call sqlite3_exec(t3, t5, t6, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare msg String
        if:
            t13 = load err
            t14 = array []
            t15 = nq t13, t14
        then t15:
            t16 = load err
            t17 = call String.create(t16)
            t18 = ref msg
            t19 = cast t18 to &Array<char>
            call operator.clean(t19)
            msg = t17
            t20 = load err
            call sqlite3_free(t20)
            declare attr Promise<i32>
            t21 = attr attr, 0 i32
            t21 = 2 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Promise<i32>.fail
            t24 = array "sqlite exec: "
            t25 = ref msg
            t26 = call operator$(t25)
            t27 = array "\n"
            t28 = format "%s%s%s", t24, t26, t27
            declare copy String
            t29 = ref copy
            call operator=(t29, t28)
            t30 = load copy
            t31 = attr t23, 0 i32
            t31 = t30
            t32 = load attr
            free t28
            t33 = ref msg
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            t35 = ref sql
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            return t32
        end
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = load self
        t41 = ref t40
        t42 = array "sqlite exec"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = call Sqlite.err(t41, t44)
        t46 = attr t39, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref msg
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        return t47
    end
    declare attr Promise<i32>
    t52 = attr attr, 0 i32
    t52 = 1 i32
    t53 = attr attr, 1 i32
    t54 = cast t53 to &Promise<i32>.ok
    t55 = attr t54, 0 i32
    t55 = 0 i32
    t56 = load attr
    t57 = ref sql
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Rows>:
    declare stmt i8[]
    t0 = array []
    stmt = t0
    declare tail i8[]
    t1 = array []
    tail = t1
    declare code i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = ref sql
    t6 = call String.chars(t5)
    t7 = ref stmt
    t8 = ref tail
    t9 = call sqlite3_prepare_v2(t4, t6, -1 i32, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare attr Promise<Rows>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<Rows>.fail
        t16 = load self
        t17 = ref t16
        t18 = array "sqlite prepare "
        t19 = ref sql
        t20 = call operator$(t19)
        t21 = array ""
        t22 = format "%s%s%s", t18, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        t25 = call Sqlite.err(t17, t24)
        t26 = attr t15, 0 i32
        t26 = t25
        t27 = load attr
        free t22
        t28 = ref sql
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    declare rows Array<Strings>
    while:
    then 1 u1:
        t30 = load stmt
        t31 = call sqlite3_step(t30)
        code = t31
        if:
            t32 = load code
            t33 = load sqlite.DONE
            t34 = eq t32, t33
        then t34:
            break
        end
        if:
            t35 = load code
            t36 = load sqlite.ROW
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
            declare attr Promise<Rows>
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Promise<Rows>.fail
            t43 = load self
            t44 = ref t43
            t45 = array "sqlite step "
            t46 = ref sql
            t47 = call operator$(t46)
            t48 = array ""
            t49 = format "%s%s%s", t45, t47, t48
            declare copy String
            t50 = ref copy
            call operator=(t50, t49)
            t51 = load copy
            t52 = call Sqlite.err(t44, t51)
            t53 = attr t42, 0 i32
            t53 = t52
            t54 = load attr
            free t49
            t55 = ref rows
            call operator.clean(t55)
            t56 = ref sql
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
            return t54
        end
        declare row Array<String>
        declare cols i32
        t58 = load stmt
        t59 = call sqlite3_column_count(t58)
        cols = t59
        declare i i32
        i = 0 i32
        while:
            t60 = load i
            t61 = load cols
            t62 = lt t60, t61
        then t62:
            declare text i8[]
            t63 = load stmt
            t64 = load i
            t65 = call sqlite3_column_text(t63, t64)
            text = t65
            if:
                t66 = load text
                t67 = array []
                t68 = eq t66, t67
            then t68:
                declare cell String
                t69 = ref row
                t70 = ref cell
                declare copy String
                t71 = ref copy
                call operator=(t71, t70)
                t72 = load copy
                call Array<String>.push(t69, t72)
                t73 = ref cell
                t74 = cast t73 to &Array<char>
                call operator.clean(t74)
            else:
                t75 = ref row
                t76 = load text
                t77 = call String.create(t76)
                call Array<String>.push(t75, t77)
            end
            t78 = load i
            t79 = add t78, 1 i32
            i = t79
        end
        t80 = ref rows
        t81 = ref row
        declare copy Array<String>
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        call Array<Strings>.push(t80, t83)
        t84 = ref row
        call operator.clean(t84)
    end
    t85 = load stmt
    t86 = call sqlite3_finalize(t85)
    declare attr Promise<Rows>
    t87 = attr attr, 0 i32
    t87 = 1 i32
    t88 = attr attr, 1 i32
    t89 = cast t88 to &Promise<Rows>.ok
    t90 = ref rows
    declare copy Array<Strings>
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr t89, 0 i32
    t93 = t92
    t94 = load attr
    t95 = ref rows
    call operator.clean(t95)
    t96 = ref sql
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    return t94
end
fn operator=(left &Sqlite, right &Sqlite) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn Db.execute(self &Db, q Query) Promise<Rows>:
    declare sql String
    t0 = ref q
    t1 = call Query.sql(t0)
    sql = t1
    if:
        t2 = attr sql, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Promise<Rows>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Rows>.fail
        t8 = array "db: bad query cmd\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref sql
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        t15 = attr q, 7 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 6 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 5 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 4 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 3 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 2 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = attr q, 1 i32
        t34 = ref t33
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        t36 = attr q, 0 i32
        t37 = ref t36
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t12
    end
    if:
        t39 = attr q, 0 i32
        t40 = ref t39
        t41 = array "select"
        t42 = call operator==(t40, t41)
    then t42:
        t43 = load self
        t44 = ref t43
        t45 = ref sql
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Db.query(t44, t47)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        t51 = attr q, 7 i32
        t52 = ref t51
        t53 = cast t52 to &Array<char>
        call operator.clean(t53)
        t54 = attr q, 6 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = attr q, 5 i32
        t58 = ref t57
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = attr q, 4 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 3 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr q, 2 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr q, 1 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = attr q, 0 i32
        t73 = ref t72
        t74 = cast t73 to &Array<char>
        call operator.clean(t74)
        return t48
    end
    t75 = load self
    t76 = ref t75
    t77 = ref sql
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = call Db.exec(t76, t79)
    declare exec.value Promise<i32>
    exec.value = t80
    t81 = attr exec.value, 0 i32
    t82 = load t81
    if:
        t83 = eq t82, 2 i32
    then t83:
        t84 = attr exec.value, 1 i32
        t85 = cast t84 to &Promise<i32>.fail
        declare e &String
        t86 = attr t85, 0 i32
        e = t86
        declare attr Promise<Rows>
        t87 = attr attr, 0 i32
        t87 = 2 i32
        t88 = attr attr, 1 i32
        t89 = cast t88 to &Promise<Rows>.fail
        t90 = load e
        t91 = ref t90
        declare copy String
        t92 = ref copy
        call operator=(t92, t91)
        t93 = load copy
        t94 = attr t89, 0 i32
        t94 = t93
        t95 = load attr
        t96 = attr exec.value, 0 i32
        t97 = load t96
        if:
            t98 = eq t97, 2 i32
        then t98:
            t99 = attr exec.value, 1 i32
            t100 = cast t99 to &Promise<i32>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref sql
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
        t106 = attr q, 7 i32
        t107 = ref t106
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr q, 6 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
        t112 = attr q, 5 i32
        t113 = ref t112
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        t115 = attr q, 4 i32
        t116 = ref t115
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = attr q, 3 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = attr q, 2 i32
        t122 = ref t121
        t123 = cast t122 to &Array<char>
        call operator.clean(t123)
        t124 = attr q, 1 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr q, 0 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        return t95
    elif:
        t130 = eq t82, 0 i32
    then t130:
        declare attr Promise<Rows>
        t131 = attr attr, 0 i32
        t131 = 0 i32
        t132 = attr attr, 1 i32
        t133 = cast t132 to &Promise<Rows>.pending
        t134 = load attr
        t135 = attr exec.value, 0 i32
        t136 = load t135
        if:
            t137 = eq t136, 2 i32
        then t137:
            t138 = attr exec.value, 1 i32
            t139 = cast t138 to &Promise<i32>.fail
            t140 = attr t139, 0 i32
            t141 = ref t140
            t142 = cast t141 to &Array<char>
            call operator.clean(t142)
        end
        t143 = ref sql
        t144 = cast t143 to &Array<char>
        call operator.clean(t144)
        t145 = attr q, 7 i32
        t146 = ref t145
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 6 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 5 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 4 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 3 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 2 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 1 i32
        t164 = ref t163
        t165 = cast t164 to &Array<char>
        call operator.clean(t165)
        t166 = attr q, 0 i32
        t167 = ref t166
        t168 = cast t167 to &Array<char>
        call operator.clean(t168)
        return t134
    elif:
        t169 = eq t82, 1 i32
    then t169:
        t170 = attr exec.value, 1 i32
        t171 = cast t170 to &Promise<i32>.ok
        declare _ &i32
        t172 = attr t171, 0 i32
        _ = t172
    end
    t173 = attr exec.value, 0 i32
    t174 = load t173
    if:
        t175 = eq t174, 2 i32
    then t175:
        t176 = attr exec.value, 1 i32
        t177 = cast t176 to &Promise<i32>.fail
        t178 = attr t177, 0 i32
        t179 = ref t178
        t180 = cast t179 to &Array<char>
        call operator.clean(t180)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t181 = attr attr, 0 i32
    t181 = 1 i32
    t182 = attr attr, 1 i32
    t183 = cast t182 to &Promise<Rows>.ok
    t184 = ref empty
    declare copy Array<Strings>
    t185 = ref copy
    call operator=(t185, t184)
    t186 = load copy
    t187 = attr t183, 0 i32
    t187 = t186
    t188 = load attr
    t189 = ref empty
    call operator.clean(t189)
    t190 = ref sql
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr q, 7 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr q, 6 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr q, 5 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr q, 4 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr q, 3 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = attr q, 2 i32
    t208 = ref t207
    t209 = cast t208 to &Array<char>
    call operator.clean(t209)
    t210 = attr q, 1 i32
    t211 = ref t210
    t212 = cast t211 to &Array<char>
    call operator.clean(t212)
    t213 = attr q, 0 i32
    t214 = ref t213
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    return t188
end
fn Db.create(kind i32) Db:
    declare empty Sqlite
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref empty
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = attr attr, 2 i32
    t6 = 0 u1
    t7 = load attr
    return t7
end
fn Db.open(self &Db, path String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: POSTGRES not wired yet\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = nq t16, 0 i32
    then t17:
        declare attr Promise<i32>
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Promise<i32>.fail
        t21 = array "db: unknown driver\n"
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = attr t20, 0 i32
        t24 = t23
        t25 = load attr
        t26 = ref path
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        return t25
    end
    t28 = ref path
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = call Sqlite.open(t30)
    declare open.value Promise<Sqlite>
    open.value = t31
    t32 = attr open.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 2 i32
    then t34:
        t35 = attr open.value, 1 i32
        t36 = cast t35 to &Promise<Sqlite>.fail
        declare e &String
        t37 = attr t36, 0 i32
        e = t37
        declare attr Promise<i32>
        t38 = attr attr, 0 i32
        t38 = 2 i32
        t39 = attr attr, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        t41 = load e
        t42 = ref t41
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t40, 0 i32
        t45 = t44
        t46 = load attr
        t47 = attr open.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = attr open.value, 1 i32
            t51 = cast t50 to &Promise<Sqlite>.fail
            t52 = attr t51, 0 i32
            t53 = ref t52
            t54 = cast t53 to &Array<char>
            call operator.clean(t54)
        end
        t55 = ref path
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        return t46
    elif:
        t57 = eq t33, 0 i32
    then t57:
        declare attr Promise<i32>
        t58 = attr attr, 0 i32
        t58 = 2 i32
        t59 = attr attr, 1 i32
        t60 = cast t59 to &Promise<i32>.fail
        t61 = array "db: open pending\n"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t60, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr open.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 2 i32
        then t68:
            t69 = attr open.value, 1 i32
            t70 = cast t69 to &Promise<Sqlite>.fail
            t71 = attr t70, 0 i32
            t72 = ref t71
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
        end
        t74 = ref path
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        return t65
    elif:
        t76 = eq t33, 1 i32
    then t76:
        t77 = attr open.value, 1 i32
        t78 = cast t77 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t79 = attr t78, 0 i32
        s = t79
        t80 = load self
        t81 = attr t80, 1 i32
        t82 = load s
        t83 = ref t82
        declare copy Sqlite
        t84 = ref copy
        call operator=(t84, t83)
        t85 = load copy
        t81 = t85
        t86 = load self
        t87 = attr t86, 2 i32
        t87 = 1 u1
        declare attr Promise<i32>
        t88 = attr attr, 0 i32
        t88 = 1 i32
        t89 = attr attr, 1 i32
        t90 = cast t89 to &Promise<i32>.ok
        t91 = attr t90, 0 i32
        t91 = 0 i32
        t92 = load attr
        t93 = attr open.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 2 i32
        then t95:
            t96 = attr open.value, 1 i32
            t97 = cast t96 to &Promise<Sqlite>.fail
            t98 = attr t97, 0 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
        end
        t101 = ref path
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
        return t92
    end
    t103 = attr open.value, 0 i32
    t104 = load t103
    if:
        t105 = eq t104, 2 i32
    then t105:
        t106 = attr open.value, 1 i32
        t107 = cast t106 to &Promise<Sqlite>.fail
        t108 = attr t107, 0 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
    end
    t111 = ref path
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return 0 Promise<i32>
end
fn Db.connect(self &Db, path String) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.open(t1, t4)
    t6 = ref path
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Db.exec(self &Db, sql String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.exec(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<Rows>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<Rows>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.query(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.close(self &Db) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.ok
        t7 = attr t6, 0 i32
        t7 = 0 i32
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = ref t10
    t12 = call Sqlite.close(t11)
    declare close.value Promise<i32>
    close.value = t12
    t13 = attr close.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 2 i32
    then t15:
        t16 = attr close.value, 1 i32
        t17 = cast t16 to &Promise<i32>.fail
        declare e &String
        t18 = attr t17, 0 i32
        e = t18
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 2 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.fail
        t22 = load e
        t23 = ref t22
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t21, 0 i32
        t26 = t25
        t27 = load attr
        t28 = attr close.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 2 i32
        then t30:
            t31 = attr close.value, 1 i32
            t32 = cast t31 to &Promise<i32>.fail
            t33 = attr t32, 0 i32
            t34 = ref t33
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
        end
        return t27
    elif:
        t36 = eq t14, 0 i32
    then t36:
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = array "db: close pending\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = attr close.value, 0 i32
        t46 = load t45
        if:
            t47 = eq t46, 2 i32
        then t47:
            t48 = attr close.value, 1 i32
            t49 = cast t48 to &Promise<i32>.fail
            t50 = attr t49, 0 i32
            t51 = ref t50
            t52 = cast t51 to &Array<char>
            call operator.clean(t52)
        end
        return t44
    elif:
        t53 = eq t14, 1 i32
    then t53:
        t54 = attr close.value, 1 i32
        t55 = cast t54 to &Promise<i32>.ok
        declare _ &i32
        t56 = attr t55, 0 i32
        _ = t56
        t57 = load self
        t58 = attr t57, 2 i32
        t58 = 0 u1
        declare attr Promise<i32>
        t59 = attr attr, 0 i32
        t59 = 1 i32
        t60 = attr attr, 1 i32
        t61 = cast t60 to &Promise<i32>.ok
        t62 = attr t61, 0 i32
        t62 = 0 i32
        t63 = load attr
        t64 = attr close.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr close.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
        return t63
    end
    t72 = attr close.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr close.value, 1 i32
        t76 = cast t75 to &Promise<i32>.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return 0 Promise<i32>
end
fn Db.shutdown(self &Db) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = call Db.close(t1)
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare db Db
    t15 = call Db.create(0 i32)
    db = t15
    t16 = ref db
    t17 = array "agg-009.db"
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Db.connect(t16, t19)
    declare connect.value Promise<i32>
    connect.value = t20
    t21 = attr connect.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 2 i32
    then t23:
        t24 = attr connect.value, 1 i32
        t25 = cast t24 to &Promise<i32>.fail
        declare _ &String
        t26 = attr t25, 0 i32
        _ = t26
        t27 = attr connect.value, 0 i32
        t28 = load t27
        if:
            t29 = eq t28, 2 i32
        then t29:
            t30 = attr connect.value, 1 i32
            t31 = cast t30 to &Promise<i32>.fail
            t32 = attr t31, 0 i32
            t33 = ref t32
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
        end
        t35 = ref os.argv
        call operator.clean(t35)
        return 1 i32
    elif:
        t36 = eq t22, 0 i32
    then t36:
        t37 = attr connect.value, 0 i32
        t38 = load t37
        if:
            t39 = eq t38, 2 i32
        then t39:
            t40 = attr connect.value, 1 i32
            t41 = cast t40 to &Promise<i32>.fail
            t42 = attr t41, 0 i32
            t43 = ref t42
            t44 = cast t43 to &Array<char>
            call operator.clean(t44)
        end
        t45 = ref os.argv
        call operator.clean(t45)
        return 2 i32
    elif:
        t46 = eq t22, 1 i32
    then t46:
        t47 = attr connect.value, 1 i32
        t48 = cast t47 to &Promise<i32>.ok
        declare _ &i32
        t49 = attr t48, 0 i32
        _ = t49
    end
    t50 = attr connect.value, 0 i32
    t51 = load t50
    if:
        t52 = eq t51, 2 i32
    then t52:
        t53 = attr connect.value, 1 i32
        t54 = cast t53 to &Promise<i32>.fail
        t55 = attr t54, 0 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
    end
    t58 = ref db
    declare attr Query
    t59 = array "create"
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = attr attr, 0 i32
    t62 = t61
    t63 = array "slots"
    declare copy String
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr attr, 1 i32
    t66 = t65
    t67 = array "id integer, taken integer"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 7 i32
    t70 = t69
    t71 = load attr
    t72 = call Db.execute(t58, t71)
    declare execute.value Promise<Rows>
    execute.value = t72
    t73 = attr execute.value, 0 i32
    t74 = load t73
    if:
        t75 = eq t74, 2 i32
    then t75:
        t76 = attr execute.value, 1 i32
        t77 = cast t76 to &Promise<Rows>.fail
        declare _ &String
        t78 = attr t77, 0 i32
        _ = t78
        t79 = attr execute.value, 0 i32
        t80 = load t79
        if:
            t81 = eq t80, 1 i32
        then t81:
            t82 = attr execute.value, 1 i32
            t83 = cast t82 to &Promise<Rows>.ok
            t84 = attr t83, 0 i32
            t85 = ref t84
            call operator.clean(t85)
        elif:
            t86 = eq t80, 2 i32
        then t86:
            t87 = attr execute.value, 1 i32
            t88 = cast t87 to &Promise<Rows>.fail
            t89 = attr t88, 0 i32
            t90 = ref t89
            t91 = cast t90 to &Array<char>
            call operator.clean(t91)
        end
        t92 = ref os.argv
        call operator.clean(t92)
        return 3 i32
    elif:
        t93 = eq t74, 0 i32
    then t93:
        t94 = attr execute.value, 0 i32
        t95 = load t94
        if:
            t96 = eq t95, 1 i32
        then t96:
            t97 = attr execute.value, 1 i32
            t98 = cast t97 to &Promise<Rows>.ok
            t99 = attr t98, 0 i32
            t100 = ref t99
            call operator.clean(t100)
        elif:
            t101 = eq t95, 2 i32
        then t101:
            t102 = attr execute.value, 1 i32
            t103 = cast t102 to &Promise<Rows>.fail
            t104 = attr t103, 0 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
        end
        t107 = ref os.argv
        call operator.clean(t107)
        return 4 i32
    elif:
        t108 = eq t74, 1 i32
    then t108:
        t109 = attr execute.value, 1 i32
        t110 = cast t109 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t111 = attr t110, 0 i32
        _ = t111
    end
    t112 = attr execute.value, 0 i32
    t113 = load t112
    if:
        t114 = eq t113, 1 i32
    then t114:
        t115 = attr execute.value, 1 i32
        t116 = cast t115 to &Promise<Rows>.ok
        t117 = attr t116, 0 i32
        t118 = ref t117
        call operator.clean(t118)
    elif:
        t119 = eq t113, 2 i32
    then t119:
        t120 = attr execute.value, 1 i32
        t121 = cast t120 to &Promise<Rows>.fail
        t122 = attr t121, 0 i32
        t123 = ref t122
        t124 = cast t123 to &Array<char>
        call operator.clean(t124)
    end
    t125 = ref db
    declare attr Query
    t126 = array "insert"
    declare copy String
    t127 = ref copy
    call operator=(t127, t126)
    t128 = load copy
    t129 = attr attr, 0 i32
    t129 = t128
    t130 = array "slots"
    declare copy String
    t131 = ref copy
    call operator=(t131, t130)
    t132 = load copy
    t133 = attr attr, 1 i32
    t133 = t132
    t134 = array "id, taken"
    declare copy String
    t135 = ref copy
    call operator=(t135, t134)
    t136 = load copy
    t137 = attr attr, 2 i32
    t137 = t136
    t138 = array "(1, 0), (2, 1), (3, 0), (4, 1)"
    declare copy String
    t139 = ref copy
    call operator=(t139, t138)
    t140 = load copy
    t141 = attr attr, 4 i32
    t141 = t140
    t142 = load attr
    t143 = call Db.execute(t125, t142)
    declare execute.value Promise<Rows>
    execute.value = t143
    t144 = attr execute.value, 0 i32
    t145 = load t144
    if:
        t146 = eq t145, 2 i32
    then t146:
        t147 = attr execute.value, 1 i32
        t148 = cast t147 to &Promise<Rows>.fail
        declare _ &String
        t149 = attr t148, 0 i32
        _ = t149
        t150 = attr execute.value, 0 i32
        t151 = load t150
        if:
            t152 = eq t151, 1 i32
        then t152:
            t153 = attr execute.value, 1 i32
            t154 = cast t153 to &Promise<Rows>.ok
            t155 = attr t154, 0 i32
            t156 = ref t155
            call operator.clean(t156)
        elif:
            t157 = eq t151, 2 i32
        then t157:
            t158 = attr execute.value, 1 i32
            t159 = cast t158 to &Promise<Rows>.fail
            t160 = attr t159, 0 i32
            t161 = ref t160
            t162 = cast t161 to &Array<char>
            call operator.clean(t162)
        end
        t163 = ref os.argv
        call operator.clean(t163)
        return 5 i32
    elif:
        t164 = eq t145, 0 i32
    then t164:
        t165 = attr execute.value, 0 i32
        t166 = load t165
        if:
            t167 = eq t166, 1 i32
        then t167:
            t168 = attr execute.value, 1 i32
            t169 = cast t168 to &Promise<Rows>.ok
            t170 = attr t169, 0 i32
            t171 = ref t170
            call operator.clean(t171)
        elif:
            t172 = eq t166, 2 i32
        then t172:
            t173 = attr execute.value, 1 i32
            t174 = cast t173 to &Promise<Rows>.fail
            t175 = attr t174, 0 i32
            t176 = ref t175
            t177 = cast t176 to &Array<char>
            call operator.clean(t177)
        end
        t178 = ref os.argv
        call operator.clean(t178)
        return 6 i32
    elif:
        t179 = eq t145, 1 i32
    then t179:
        t180 = attr execute.value, 1 i32
        t181 = cast t180 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t182 = attr t181, 0 i32
        _ = t182
    end
    t183 = attr execute.value, 0 i32
    t184 = load t183
    if:
        t185 = eq t184, 1 i32
    then t185:
        t186 = attr execute.value, 1 i32
        t187 = cast t186 to &Promise<Rows>.ok
        t188 = attr t187, 0 i32
        t189 = ref t188
        call operator.clean(t189)
    elif:
        t190 = eq t184, 2 i32
    then t190:
        t191 = attr execute.value, 1 i32
        t192 = cast t191 to &Promise<Rows>.fail
        t193 = attr t192, 0 i32
        t194 = ref t193
        t195 = cast t194 to &Array<char>
        call operator.clean(t195)
    end
    t196 = ref db
    declare attr Query
    t197 = array "select"
    declare copy String
    t198 = ref copy
    call operator=(t198, t197)
    t199 = load copy
    t200 = attr attr, 0 i32
    t200 = t199
    t201 = array "slots"
    declare copy String
    t202 = ref copy
    call operator=(t202, t201)
    t203 = load copy
    t204 = attr attr, 1 i32
    t204 = t203
    t205 = array "id"
    declare copy String
    t206 = ref copy
    call operator=(t206, t205)
    t207 = load copy
    t208 = attr attr, 2 i32
    t208 = t207
    t209 = array "taken = 0"
    declare copy String
    t210 = ref copy
    call operator=(t210, t209)
    t211 = load copy
    t212 = attr attr, 3 i32
    t212 = t211
    t213 = array "id"
    declare copy String
    t214 = ref copy
    call operator=(t214, t213)
    t215 = load copy
    t216 = attr attr, 6 i32
    t216 = t215
    t217 = load attr
    t218 = call Db.execute(t196, t217)
    declare execute.value Promise<Rows>
    execute.value = t218
    t219 = attr execute.value, 0 i32
    t220 = load t219
    if:
        t221 = eq t220, 2 i32
    then t221:
        t222 = attr execute.value, 1 i32
        t223 = cast t222 to &Promise<Rows>.fail
        declare _ &String
        t224 = attr t223, 0 i32
        _ = t224
        t225 = attr execute.value, 0 i32
        t226 = load t225
        if:
            t227 = eq t226, 1 i32
        then t227:
            t228 = attr execute.value, 1 i32
            t229 = cast t228 to &Promise<Rows>.ok
            t230 = attr t229, 0 i32
            t231 = ref t230
            call operator.clean(t231)
        elif:
            t232 = eq t226, 2 i32
        then t232:
            t233 = attr execute.value, 1 i32
            t234 = cast t233 to &Promise<Rows>.fail
            t235 = attr t234, 0 i32
            t236 = ref t235
            t237 = cast t236 to &Array<char>
            call operator.clean(t237)
        end
        t238 = ref os.argv
        call operator.clean(t238)
        return 7 i32
    elif:
        t239 = eq t220, 0 i32
    then t239:
        t240 = attr execute.value, 0 i32
        t241 = load t240
        if:
            t242 = eq t241, 1 i32
        then t242:
            t243 = attr execute.value, 1 i32
            t244 = cast t243 to &Promise<Rows>.ok
            t245 = attr t244, 0 i32
            t246 = ref t245
            call operator.clean(t246)
        elif:
            t247 = eq t241, 2 i32
        then t247:
            t248 = attr execute.value, 1 i32
            t249 = cast t248 to &Promise<Rows>.fail
            t250 = attr t249, 0 i32
            t251 = ref t250
            t252 = cast t251 to &Array<char>
            call operator.clean(t252)
        end
        t253 = ref os.argv
        call operator.clean(t253)
        return 8 i32
    elif:
        t254 = eq t220, 1 i32
    then t254:
        t255 = attr execute.value, 1 i32
        t256 = cast t255 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t257 = attr t256, 0 i32
        rows = t257
        t258 = array ""
        t259 = load rows
        t260 = ref t259
        t261 = call Array<Strings>.size(t260)
        t262 = array "\n"
        t263 = format "%s%d%s", t258, t261, t262
        call io.out(t263)
        free t263
        if:
            t264 = load rows
            t265 = ref t264
            t266 = call Array<Strings>.size(t265)
            t267 = nq t266, 2 i32
        then t267:
            t268 = attr execute.value, 0 i32
            t269 = load t268
            if:
                t270 = eq t269, 1 i32
            then t270:
                t271 = attr execute.value, 1 i32
                t272 = cast t271 to &Promise<Rows>.ok
                t273 = attr t272, 0 i32
                t274 = ref t273
                call operator.clean(t274)
            elif:
                t275 = eq t269, 2 i32
            then t275:
                t276 = attr execute.value, 1 i32
                t277 = cast t276 to &Promise<Rows>.fail
                t278 = attr t277, 0 i32
                t279 = ref t278
                t280 = cast t279 to &Array<char>
                call operator.clean(t280)
            end
            t281 = ref os.argv
            call operator.clean(t281)
            return 9 i32
        end
        if:
            t282 = load rows
            t283 = ref t282
            t284 = call operator[](t283, 0 i32)
            t285 = load t284
            t286 = ref t284
            t287 = call operator[](t286, 0 i32)
            t288 = load t287
            t289 = ref t287
            t290 = array "1"
            t291 = call String.create(t290)
            declare create.value String
            create.value = t291
            t292 = ref create.value
            t293 = call operator!=(t289, t292)
        then t293:
            t294 = ref create.value
            t295 = cast t294 to &Array<char>
            call operator.clean(t295)
            t296 = attr execute.value, 0 i32
            t297 = load t296
            if:
                t298 = eq t297, 1 i32
            then t298:
                t299 = attr execute.value, 1 i32
                t300 = cast t299 to &Promise<Rows>.ok
                t301 = attr t300, 0 i32
                t302 = ref t301
                call operator.clean(t302)
            elif:
                t303 = eq t297, 2 i32
            then t303:
                t304 = attr execute.value, 1 i32
                t305 = cast t304 to &Promise<Rows>.fail
                t306 = attr t305, 0 i32
                t307 = ref t306
                t308 = cast t307 to &Array<char>
                call operator.clean(t308)
            end
            t309 = ref os.argv
            call operator.clean(t309)
            return 10 i32
        end
        t310 = ref create.value
        t311 = cast t310 to &Array<char>
        call operator.clean(t311)
        if:
            t312 = load rows
            t313 = ref t312
            t314 = call operator[](t313, 1 i32)
            t315 = load t314
            t316 = ref t314
            t317 = call operator[](t316, 0 i32)
            t318 = load t317
            t319 = ref t317
            t320 = array "3"
            t321 = call String.create(t320)
            declare create.value String
            create.value = t321
            t322 = ref create.value
            t323 = call operator!=(t319, t322)
        then t323:
            t324 = ref create.value
            t325 = cast t324 to &Array<char>
            call operator.clean(t325)
            t326 = attr execute.value, 0 i32
            t327 = load t326
            if:
                t328 = eq t327, 1 i32
            then t328:
                t329 = attr execute.value, 1 i32
                t330 = cast t329 to &Promise<Rows>.ok
                t331 = attr t330, 0 i32
                t332 = ref t331
                call operator.clean(t332)
            elif:
                t333 = eq t327, 2 i32
            then t333:
                t334 = attr execute.value, 1 i32
                t335 = cast t334 to &Promise<Rows>.fail
                t336 = attr t335, 0 i32
                t337 = ref t336
                t338 = cast t337 to &Array<char>
                call operator.clean(t338)
            end
            t339 = ref os.argv
            call operator.clean(t339)
            return 11 i32
        end
        t340 = ref create.value
        t341 = cast t340 to &Array<char>
        call operator.clean(t341)
    end
    t342 = attr execute.value, 0 i32
    t343 = load t342
    if:
        t344 = eq t343, 1 i32
    then t344:
        t345 = attr execute.value, 1 i32
        t346 = cast t345 to &Promise<Rows>.ok
        t347 = attr t346, 0 i32
        t348 = ref t347
        call operator.clean(t348)
    elif:
        t349 = eq t343, 2 i32
    then t349:
        t350 = attr execute.value, 1 i32
        t351 = cast t350 to &Promise<Rows>.fail
        t352 = attr t351, 0 i32
        t353 = ref t352
        t354 = cast t353 to &Array<char>
        call operator.clean(t354)
    end
    t355 = ref db
    t356 = call Db.shutdown(t355)
    declare shutdown.value Promise<i32>
    shutdown.value = t356
    t357 = attr shutdown.value, 0 i32
    t358 = load t357
    if:
        t359 = eq t358, 2 i32
    then t359:
        t360 = attr shutdown.value, 1 i32
        t361 = cast t360 to &Promise<i32>.fail
        t362 = attr t361, 0 i32
        t363 = ref t362
        t364 = cast t363 to &Array<char>
        call operator.clean(t364)
    end
    t365 = ref os.argv
    call operator.clean(t365)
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
fn Array<Strings>.push(self &Array<Strings>, value Array<String>) void:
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
        call Array<Strings>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<String>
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
    call operator.clean(t28)
    return
end
fn Array<Strings>.grow(self &Array<Strings>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Array<String>
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Array<String>[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Array<String>[]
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
        t27 = sizeof Array<String>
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
fn Array<Strings>.reserve(self &Array<Strings>, capacity i32) void:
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
        call Array<Strings>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<Strings>.alloc(t19)
        declare alloc.value Mem<Strings>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<Strings>.ok
            declare grown &Array<String>[]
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
                t39 = call Raw<Strings>.copy(t32, t35, t38)
                declare copy.value Mem<Strings>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<Strings>.ok
                    declare p &Array<String>[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<Strings>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<Strings>.release(t51)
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
fn Array<Strings>.clear(self &Array<Strings>) void:
    while:
        t0 = load self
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
        call operator.clean(t15)
        t14 = 0 Array<String>
    end
    return
end
fn Array<Strings>.size(self &Array<Strings>) i32:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    return t2
end
fn operator=(left &Array<Strings>, right &Array<Strings>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Strings>.reserve(t1, t4)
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
        declare copy Array<String>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Strings>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Strings>, index i32) &Array<String>:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Strings>) void:
    t0 = load list
    t1 = ref t0
    call Array<Strings>.clear(t1)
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
fn Raw<Strings>.alloc(count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Strings>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Strings>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Strings>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Strings>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Strings>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Strings>.ok
    t20 = load raw
    t21 = cast t20 to Array<String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Strings>.copy(dst Array<String>[], src Array<String>[], count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Strings>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Strings>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<String>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Strings>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Strings>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Strings>.release(data Array<String>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 010 — execute: reopen and read again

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
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Rows>.pending()
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Sqlite(handle i8[])
struct Query(cmd String, table String, cols String, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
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
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto dprintf(fd i32, format i8[], ...) i32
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
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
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
    declare i i32
    i = 0 i32
    while:
        t3 = load i
        t4 = load count
        t5 = lt t3, t4
    then t5:
        t6 = load self
        t7 = ref t6
        t8 = load text
        t9 = load i
        t10 = access t8, t9
        t11 = load t10
        t12 = cast t11 to i8
        call String.push(t7, t12)
        t13 = load i
        t14 = add t13, 1 i32
        i = t14
    end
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
fn operator==(left &String, right i8[]) u1:
    declare count i32
    t0 = load right
    t1 = call strlen(t0)
    t2 = cast t1 to i32
    count = t2
    if:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load count
        t7 = nq t5, t6
    then t7:
        return 0 u1
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = load count
        t10 = lt t8, t9
    then t10:
        if:
            t11 = load left
            t12 = attr t11, 0 i32
            t13 = load t12
            t14 = load i
            t15 = access t13, t14
            t16 = load t15
            t17 = load right
            t18 = load i
            t19 = access t17, t18
            t20 = load t19
            t21 = cast t20 to i8
            t22 = nq t16, t21
        then t22:
            return 0 u1
        end
        t23 = load i
        t24 = add t23, 1 i32
        i = t24
    end
    return 1 u1
end
fn io.out(text i8[]) void:
    t0 = array "%s"
    t1 = load text
    t2 = call dprintf(1 i32, t0, t1)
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
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call sqlite3_errmsg(t2)
    raw = t3
    if:
        t4 = load raw
        t5 = array []
        t6 = eq t4, t5
    then t6:
        t7 = array ""
        t8 = ref prefix
        t9 = call operator$(t8)
        t10 = array ": unknown error\n"
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        free t11
        t14 = ref prefix
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    declare reason String
    t16 = load raw
    t17 = call String.create(t16)
    reason = t17
    t18 = array ""
    t19 = ref prefix
    t20 = call operator$(t19)
    t21 = array ": "
    t22 = ref reason
    t23 = call operator$(t22)
    t24 = array "\n"
    t25 = format "%s%s%s%s%s", t18, t20, t21, t23, t24
    declare copy String
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    free t25
    t28 = ref reason
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = ref prefix
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t27
end
fn Sqlite.open(path String) Promise<Sqlite>:
    declare handle i8[]
    t0 = array []
    handle = t0
    declare code i32
    t1 = ref path
    t2 = call String.chars(t1)
    t3 = ref handle
    t4 = call sqlite3_open(t2, t3)
    code = t4
    declare db Sqlite
    declare attr Sqlite
    t5 = load handle
    t6 = attr attr, 0 i32
    t6 = t5
    t7 = load attr
    db = t7
    if:
        t8 = load code
        t9 = load sqlite.OK
        t10 = nq t8, t9
    then t10:
        declare msg String
        t11 = ref db
        t12 = array "sqlite open "
        t13 = ref path
        t14 = call operator$(t13)
        t15 = array ""
        t16 = format "%s%s%s", t12, t14, t15
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = call Sqlite.err(t11, t18)
        msg = t19
        free t16
        if:
            t20 = load handle
            t21 = array []
            t22 = nq t20, t21
        then t22:
            t23 = load handle
            t24 = call sqlite3_close(t23)
        end
        declare attr Promise<Sqlite>
        t25 = attr attr, 0 i32
        t25 = 2 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Promise<Sqlite>.fail
        t28 = ref msg
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = attr t27, 0 i32
        t31 = t30
        t32 = load attr
        t33 = ref msg
        t34 = cast t33 to &Array<char>
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        return t32
    end
    declare attr Promise<Sqlite>
    t37 = attr attr, 0 i32
    t37 = 1 i32
    t38 = attr attr, 1 i32
    t39 = cast t38 to &Promise<Sqlite>.ok
    t40 = ref db
    declare copy Sqlite
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t43 = attr t39, 0 i32
    t43 = t42
    t44 = load attr
    t45 = ref path
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t44
end
fn Sqlite.close(self &Sqlite) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Promise<i32>
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<i32>.ok
        t8 = attr t7, 0 i32
        t8 = 0 i32
        t9 = load attr
        return t9
    end
    declare code i32
    t10 = load self
    t11 = attr t10, 0 i32
    t12 = load t11
    t13 = call sqlite3_close(t12)
    code = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = array []
    t15 = t16
    if:
        t17 = load code
        t18 = load sqlite.OK
        t19 = nq t17, t18
    then t19:
        declare attr Promise<i32>
        t20 = attr attr, 0 i32
        t20 = 2 i32
        t21 = attr attr, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        t23 = array "sqlite close failed\n"
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t22, 0 i32
        t26 = t25
        t27 = load attr
        return t27
    end
    declare attr Promise<i32>
    t28 = attr attr, 0 i32
    t28 = 1 i32
    t29 = attr attr, 1 i32
    t30 = cast t29 to &Promise<i32>.ok
    t31 = attr t30, 0 i32
    t31 = 0 i32
    t32 = load attr
    return t32
end
fn Sqlite.exec(self &Sqlite, sql String) Promise<i32>:
    declare err i8[]
    t0 = array []
    err = t0
    declare code i32
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = ref sql
    t5 = call String.chars(t4)
    t6 = array []
    t7 = array []
    t8 = ref err
    t9 = call sqlite3_exec(t3, t5, t6, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare msg String
        if:
            t13 = load err
            t14 = array []
            t15 = nq t13, t14
        then t15:
            t16 = load err
            t17 = call String.create(t16)
            t18 = ref msg
            t19 = cast t18 to &Array<char>
            call operator.clean(t19)
            msg = t17
            t20 = load err
            call sqlite3_free(t20)
            declare attr Promise<i32>
            t21 = attr attr, 0 i32
            t21 = 2 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Promise<i32>.fail
            t24 = array "sqlite exec: "
            t25 = ref msg
            t26 = call operator$(t25)
            t27 = array "\n"
            t28 = format "%s%s%s", t24, t26, t27
            declare copy String
            t29 = ref copy
            call operator=(t29, t28)
            t30 = load copy
            t31 = attr t23, 0 i32
            t31 = t30
            t32 = load attr
            free t28
            t33 = ref msg
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            t35 = ref sql
            t36 = cast t35 to &Array<char>
            call operator.clean(t36)
            return t32
        end
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = load self
        t41 = ref t40
        t42 = array "sqlite exec"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = call Sqlite.err(t41, t44)
        t46 = attr t39, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref msg
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        return t47
    end
    declare attr Promise<i32>
    t52 = attr attr, 0 i32
    t52 = 1 i32
    t53 = attr attr, 1 i32
    t54 = cast t53 to &Promise<i32>.ok
    t55 = attr t54, 0 i32
    t55 = 0 i32
    t56 = load attr
    t57 = ref sql
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Rows>:
    declare stmt i8[]
    t0 = array []
    stmt = t0
    declare tail i8[]
    t1 = array []
    tail = t1
    declare code i32
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = ref sql
    t6 = call String.chars(t5)
    t7 = ref stmt
    t8 = ref tail
    t9 = call sqlite3_prepare_v2(t4, t6, -1 i32, t7, t8)
    code = t9
    if:
        t10 = load code
        t11 = load sqlite.OK
        t12 = nq t10, t11
    then t12:
        declare attr Promise<Rows>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<Rows>.fail
        t16 = load self
        t17 = ref t16
        t18 = array "sqlite prepare "
        t19 = ref sql
        t20 = call operator$(t19)
        t21 = array ""
        t22 = format "%s%s%s", t18, t20, t21
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        t25 = call Sqlite.err(t17, t24)
        t26 = attr t15, 0 i32
        t26 = t25
        t27 = load attr
        free t22
        t28 = ref sql
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    declare rows Array<Strings>
    while:
    then 1 u1:
        t30 = load stmt
        t31 = call sqlite3_step(t30)
        code = t31
        if:
            t32 = load code
            t33 = load sqlite.DONE
            t34 = eq t32, t33
        then t34:
            break
        end
        if:
            t35 = load code
            t36 = load sqlite.ROW
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
            declare attr Promise<Rows>
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Promise<Rows>.fail
            t43 = load self
            t44 = ref t43
            t45 = array "sqlite step "
            t46 = ref sql
            t47 = call operator$(t46)
            t48 = array ""
            t49 = format "%s%s%s", t45, t47, t48
            declare copy String
            t50 = ref copy
            call operator=(t50, t49)
            t51 = load copy
            t52 = call Sqlite.err(t44, t51)
            t53 = attr t42, 0 i32
            t53 = t52
            t54 = load attr
            free t49
            t55 = ref rows
            call operator.clean(t55)
            t56 = ref sql
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
            return t54
        end
        declare row Array<String>
        declare cols i32
        t58 = load stmt
        t59 = call sqlite3_column_count(t58)
        cols = t59
        declare i i32
        i = 0 i32
        while:
            t60 = load i
            t61 = load cols
            t62 = lt t60, t61
        then t62:
            declare text i8[]
            t63 = load stmt
            t64 = load i
            t65 = call sqlite3_column_text(t63, t64)
            text = t65
            if:
                t66 = load text
                t67 = array []
                t68 = eq t66, t67
            then t68:
                declare cell String
                t69 = ref row
                t70 = ref cell
                declare copy String
                t71 = ref copy
                call operator=(t71, t70)
                t72 = load copy
                call Array<String>.push(t69, t72)
                t73 = ref cell
                t74 = cast t73 to &Array<char>
                call operator.clean(t74)
            else:
                t75 = ref row
                t76 = load text
                t77 = call String.create(t76)
                call Array<String>.push(t75, t77)
            end
            t78 = load i
            t79 = add t78, 1 i32
            i = t79
        end
        t80 = ref rows
        t81 = ref row
        declare copy Array<String>
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        call Array<Strings>.push(t80, t83)
        t84 = ref row
        call operator.clean(t84)
    end
    t85 = load stmt
    t86 = call sqlite3_finalize(t85)
    declare attr Promise<Rows>
    t87 = attr attr, 0 i32
    t87 = 1 i32
    t88 = attr attr, 1 i32
    t89 = cast t88 to &Promise<Rows>.ok
    t90 = ref rows
    declare copy Array<Strings>
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr t89, 0 i32
    t93 = t92
    t94 = load attr
    t95 = ref rows
    call operator.clean(t95)
    t96 = ref sql
    t97 = cast t96 to &Array<char>
    call operator.clean(t97)
    return t94
end
fn operator=(left &Sqlite, right &Sqlite) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = load t3
    t1 = t4
    return
end
fn Query.cols_csv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        t5 = array "*"
        declare copy String
        t6 = ref copy
        call operator=(t6, t5)
        t7 = load copy
        return t7
    end
    t8 = load self
    t9 = attr t8, 2 i32
    t10 = ref t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    return t12
end
fn Query.sql(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = ref t1
        t3 = array "select"
        t4 = call operator==(t2, t3)
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = call Query.select_sql(t6)
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = ref t9
        t11 = array "insert"
        t12 = call operator==(t10, t11)
    then t12:
        t13 = load self
        t14 = ref t13
        t15 = call Query.insert_sql(t14)
        return t15
    end
    if:
        t16 = load self
        t17 = attr t16, 0 i32
        t18 = ref t17
        t19 = array "update"
        t20 = call operator==(t18, t19)
    then t20:
        t21 = load self
        t22 = ref t21
        t23 = call Query.update_sql(t22)
        return t23
    end
    if:
        t24 = load self
        t25 = attr t24, 0 i32
        t26 = ref t25
        t27 = array "delete"
        t28 = call operator==(t26, t27)
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = call Query.delete_sql(t30)
        return t31
    end
    if:
        t32 = load self
        t33 = attr t32, 0 i32
        t34 = ref t33
        t35 = array "create"
        t36 = call operator==(t34, t35)
    then t36:
        t37 = load self
        t38 = ref t37
        t39 = call Query.create_sql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.select_sql(self &Query) String:
    declare sql String
    t0 = array "select "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = ref t4
    t6 = call Query.cols_csv(t5)
    declare cols_csv.value String
    cols_csv.value = t6
    t7 = ref cols_csv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref cols_csv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = call String.chars(t16)
    call String.join(t13, t17)
    if:
        t18 = load self
        t19 = attr t18, 3 i32
        t20 = attr t19, 1 i32
        t21 = load t20
        t22 = gt t21, 0 i32
    then t22:
        t23 = ref sql
        t24 = array " where "
        call String.join(t23, t24)
        t25 = ref sql
        t26 = load self
        t27 = attr t26, 3 i32
        t28 = ref t27
        t29 = call String.chars(t28)
        call String.join(t25, t29)
    end
    if:
        t30 = load self
        t31 = attr t30, 6 i32
        t32 = attr t31, 1 i32
        t33 = load t32
        t34 = gt t33, 0 i32
    then t34:
        t35 = ref sql
        t36 = array " order by "
        call String.join(t35, t36)
        t37 = ref sql
        t38 = load self
        t39 = attr t38, 6 i32
        t40 = ref t39
        t41 = call String.chars(t40)
        call String.join(t37, t41)
    end
    t42 = load sql
    return t42
end
fn Query.insert_sql(self &Query) String:
    declare sql String
    t0 = array "insert into "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = ref t11
    t13 = call Query.cols_csv(t12)
    declare cols_csv.value String
    cols_csv.value = t13
    t14 = ref cols_csv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref cols_csv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 4 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.update_sql(self &Query) String:
    declare sql String
    t0 = array "update "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array " set "
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 5 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 3 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 3 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.delete_sql(self &Query) String:
    declare sql String
    t0 = array "delete from "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    if:
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 3 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.create_sql(self &Query) String:
    declare sql String
    t0 = array "create table if not exists "
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    sql = t2
    t3 = ref sql
    t4 = load self
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = call String.chars(t6)
    call String.join(t3, t7)
    t8 = ref sql
    t9 = array "("
    call String.join(t8, t9)
    t10 = ref sql
    t11 = load self
    t12 = attr t11, 7 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn Db.execute(self &Db, q Query) Promise<Rows>:
    declare sql String
    t0 = ref q
    t1 = call Query.sql(t0)
    sql = t1
    if:
        t2 = attr sql, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Promise<Rows>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Rows>.fail
        t8 = array "db: bad query cmd\n"
        declare copy String
        t9 = ref copy
        call operator=(t9, t8)
        t10 = load copy
        t11 = attr t7, 0 i32
        t11 = t10
        t12 = load attr
        t13 = ref sql
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        t15 = attr q, 7 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 6 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 5 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 4 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 3 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 2 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        t33 = attr q, 1 i32
        t34 = ref t33
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        t36 = attr q, 0 i32
        t37 = ref t36
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t12
    end
    if:
        t39 = attr q, 0 i32
        t40 = ref t39
        t41 = array "select"
        t42 = call operator==(t40, t41)
    then t42:
        t43 = load self
        t44 = ref t43
        t45 = ref sql
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = call Db.query(t44, t47)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        t51 = attr q, 7 i32
        t52 = ref t51
        t53 = cast t52 to &Array<char>
        call operator.clean(t53)
        t54 = attr q, 6 i32
        t55 = ref t54
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = attr q, 5 i32
        t58 = ref t57
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        t60 = attr q, 4 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 3 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr q, 2 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr q, 1 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = attr q, 0 i32
        t73 = ref t72
        t74 = cast t73 to &Array<char>
        call operator.clean(t74)
        return t48
    end
    t75 = load self
    t76 = ref t75
    t77 = ref sql
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = call Db.exec(t76, t79)
    declare exec.value Promise<i32>
    exec.value = t80
    t81 = attr exec.value, 0 i32
    t82 = load t81
    if:
        t83 = eq t82, 2 i32
    then t83:
        t84 = attr exec.value, 1 i32
        t85 = cast t84 to &Promise<i32>.fail
        declare e &String
        t86 = attr t85, 0 i32
        e = t86
        declare attr Promise<Rows>
        t87 = attr attr, 0 i32
        t87 = 2 i32
        t88 = attr attr, 1 i32
        t89 = cast t88 to &Promise<Rows>.fail
        t90 = load e
        t91 = ref t90
        declare copy String
        t92 = ref copy
        call operator=(t92, t91)
        t93 = load copy
        t94 = attr t89, 0 i32
        t94 = t93
        t95 = load attr
        t96 = attr exec.value, 0 i32
        t97 = load t96
        if:
            t98 = eq t97, 2 i32
        then t98:
            t99 = attr exec.value, 1 i32
            t100 = cast t99 to &Promise<i32>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref sql
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
        t106 = attr q, 7 i32
        t107 = ref t106
        t108 = cast t107 to &Array<char>
        call operator.clean(t108)
        t109 = attr q, 6 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
        t112 = attr q, 5 i32
        t113 = ref t112
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        t115 = attr q, 4 i32
        t116 = ref t115
        t117 = cast t116 to &Array<char>
        call operator.clean(t117)
        t118 = attr q, 3 i32
        t119 = ref t118
        t120 = cast t119 to &Array<char>
        call operator.clean(t120)
        t121 = attr q, 2 i32
        t122 = ref t121
        t123 = cast t122 to &Array<char>
        call operator.clean(t123)
        t124 = attr q, 1 i32
        t125 = ref t124
        t126 = cast t125 to &Array<char>
        call operator.clean(t126)
        t127 = attr q, 0 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        return t95
    elif:
        t130 = eq t82, 0 i32
    then t130:
        declare attr Promise<Rows>
        t131 = attr attr, 0 i32
        t131 = 0 i32
        t132 = attr attr, 1 i32
        t133 = cast t132 to &Promise<Rows>.pending
        t134 = load attr
        t135 = attr exec.value, 0 i32
        t136 = load t135
        if:
            t137 = eq t136, 2 i32
        then t137:
            t138 = attr exec.value, 1 i32
            t139 = cast t138 to &Promise<i32>.fail
            t140 = attr t139, 0 i32
            t141 = ref t140
            t142 = cast t141 to &Array<char>
            call operator.clean(t142)
        end
        t143 = ref sql
        t144 = cast t143 to &Array<char>
        call operator.clean(t144)
        t145 = attr q, 7 i32
        t146 = ref t145
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 6 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 5 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 4 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 3 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 2 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 1 i32
        t164 = ref t163
        t165 = cast t164 to &Array<char>
        call operator.clean(t165)
        t166 = attr q, 0 i32
        t167 = ref t166
        t168 = cast t167 to &Array<char>
        call operator.clean(t168)
        return t134
    elif:
        t169 = eq t82, 1 i32
    then t169:
        t170 = attr exec.value, 1 i32
        t171 = cast t170 to &Promise<i32>.ok
        declare _ &i32
        t172 = attr t171, 0 i32
        _ = t172
    end
    t173 = attr exec.value, 0 i32
    t174 = load t173
    if:
        t175 = eq t174, 2 i32
    then t175:
        t176 = attr exec.value, 1 i32
        t177 = cast t176 to &Promise<i32>.fail
        t178 = attr t177, 0 i32
        t179 = ref t178
        t180 = cast t179 to &Array<char>
        call operator.clean(t180)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t181 = attr attr, 0 i32
    t181 = 1 i32
    t182 = attr attr, 1 i32
    t183 = cast t182 to &Promise<Rows>.ok
    t184 = ref empty
    declare copy Array<Strings>
    t185 = ref copy
    call operator=(t185, t184)
    t186 = load copy
    t187 = attr t183, 0 i32
    t187 = t186
    t188 = load attr
    t189 = ref empty
    call operator.clean(t189)
    t190 = ref sql
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr q, 7 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr q, 6 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr q, 5 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr q, 4 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = attr q, 3 i32
    t205 = ref t204
    t206 = cast t205 to &Array<char>
    call operator.clean(t206)
    t207 = attr q, 2 i32
    t208 = ref t207
    t209 = cast t208 to &Array<char>
    call operator.clean(t209)
    t210 = attr q, 1 i32
    t211 = ref t210
    t212 = cast t211 to &Array<char>
    call operator.clean(t212)
    t213 = attr q, 0 i32
    t214 = ref t213
    t215 = cast t214 to &Array<char>
    call operator.clean(t215)
    return t188
end
fn Db.create(kind i32) Db:
    declare empty Sqlite
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref empty
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = attr attr, 2 i32
    t6 = 0 u1
    t7 = load attr
    return t7
end
fn Db.open(self &Db, path String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: POSTGRES not wired yet\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = nq t16, 0 i32
    then t17:
        declare attr Promise<i32>
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Promise<i32>.fail
        t21 = array "db: unknown driver\n"
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = attr t20, 0 i32
        t24 = t23
        t25 = load attr
        t26 = ref path
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        return t25
    end
    t28 = ref path
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = call Sqlite.open(t30)
    declare open.value Promise<Sqlite>
    open.value = t31
    t32 = attr open.value, 0 i32
    t33 = load t32
    if:
        t34 = eq t33, 2 i32
    then t34:
        t35 = attr open.value, 1 i32
        t36 = cast t35 to &Promise<Sqlite>.fail
        declare e &String
        t37 = attr t36, 0 i32
        e = t37
        declare attr Promise<i32>
        t38 = attr attr, 0 i32
        t38 = 2 i32
        t39 = attr attr, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        t41 = load e
        t42 = ref t41
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t40, 0 i32
        t45 = t44
        t46 = load attr
        t47 = attr open.value, 0 i32
        t48 = load t47
        if:
            t49 = eq t48, 2 i32
        then t49:
            t50 = attr open.value, 1 i32
            t51 = cast t50 to &Promise<Sqlite>.fail
            t52 = attr t51, 0 i32
            t53 = ref t52
            t54 = cast t53 to &Array<char>
            call operator.clean(t54)
        end
        t55 = ref path
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        return t46
    elif:
        t57 = eq t33, 0 i32
    then t57:
        declare attr Promise<i32>
        t58 = attr attr, 0 i32
        t58 = 2 i32
        t59 = attr attr, 1 i32
        t60 = cast t59 to &Promise<i32>.fail
        t61 = array "db: open pending\n"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t60, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr open.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 2 i32
        then t68:
            t69 = attr open.value, 1 i32
            t70 = cast t69 to &Promise<Sqlite>.fail
            t71 = attr t70, 0 i32
            t72 = ref t71
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
        end
        t74 = ref path
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        return t65
    elif:
        t76 = eq t33, 1 i32
    then t76:
        t77 = attr open.value, 1 i32
        t78 = cast t77 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t79 = attr t78, 0 i32
        s = t79
        t80 = load self
        t81 = attr t80, 1 i32
        t82 = load s
        t83 = ref t82
        declare copy Sqlite
        t84 = ref copy
        call operator=(t84, t83)
        t85 = load copy
        t81 = t85
        t86 = load self
        t87 = attr t86, 2 i32
        t87 = 1 u1
        declare attr Promise<i32>
        t88 = attr attr, 0 i32
        t88 = 1 i32
        t89 = attr attr, 1 i32
        t90 = cast t89 to &Promise<i32>.ok
        t91 = attr t90, 0 i32
        t91 = 0 i32
        t92 = load attr
        t93 = attr open.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 2 i32
        then t95:
            t96 = attr open.value, 1 i32
            t97 = cast t96 to &Promise<Sqlite>.fail
            t98 = attr t97, 0 i32
            t99 = ref t98
            t100 = cast t99 to &Array<char>
            call operator.clean(t100)
        end
        t101 = ref path
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
        return t92
    end
    t103 = attr open.value, 0 i32
    t104 = load t103
    if:
        t105 = eq t104, 2 i32
    then t105:
        t106 = attr open.value, 1 i32
        t107 = cast t106 to &Promise<Sqlite>.fail
        t108 = attr t107, 0 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
    end
    t111 = ref path
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return 0 Promise<i32>
end
fn Db.connect(self &Db, path String) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref path
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.open(t1, t4)
    t6 = ref path
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Db.exec(self &Db, sql String) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.exec(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<Rows>
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<Rows>.fail
        t7 = array "db: not open\n"
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = attr t6, 0 i32
        t10 = t9
        t11 = load attr
        t12 = ref sql
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return t11
    end
    t14 = load self
    t15 = attr t14, 1 i32
    t16 = ref t15
    t17 = ref sql
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Sqlite.query(t16, t19)
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return t20
end
fn Db.close(self &Db) Promise<i32>:
    if:
        t0 = load self
        t1 = attr t0, 2 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Promise<i32>
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Promise<i32>.ok
        t7 = attr t6, 0 i32
        t7 = 0 i32
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = ref t10
    t12 = call Sqlite.close(t11)
    declare close.value Promise<i32>
    close.value = t12
    t13 = attr close.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 2 i32
    then t15:
        t16 = attr close.value, 1 i32
        t17 = cast t16 to &Promise<i32>.fail
        declare e &String
        t18 = attr t17, 0 i32
        e = t18
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 2 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.fail
        t22 = load e
        t23 = ref t22
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = attr t21, 0 i32
        t26 = t25
        t27 = load attr
        t28 = attr close.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 2 i32
        then t30:
            t31 = attr close.value, 1 i32
            t32 = cast t31 to &Promise<i32>.fail
            t33 = attr t32, 0 i32
            t34 = ref t33
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
        end
        return t27
    elif:
        t36 = eq t14, 0 i32
    then t36:
        declare attr Promise<i32>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<i32>.fail
        t40 = array "db: close pending\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = attr close.value, 0 i32
        t46 = load t45
        if:
            t47 = eq t46, 2 i32
        then t47:
            t48 = attr close.value, 1 i32
            t49 = cast t48 to &Promise<i32>.fail
            t50 = attr t49, 0 i32
            t51 = ref t50
            t52 = cast t51 to &Array<char>
            call operator.clean(t52)
        end
        return t44
    elif:
        t53 = eq t14, 1 i32
    then t53:
        t54 = attr close.value, 1 i32
        t55 = cast t54 to &Promise<i32>.ok
        declare _ &i32
        t56 = attr t55, 0 i32
        _ = t56
        t57 = load self
        t58 = attr t57, 2 i32
        t58 = 0 u1
        declare attr Promise<i32>
        t59 = attr attr, 0 i32
        t59 = 1 i32
        t60 = attr attr, 1 i32
        t61 = cast t60 to &Promise<i32>.ok
        t62 = attr t61, 0 i32
        t62 = 0 i32
        t63 = load attr
        t64 = attr close.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr close.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
        return t63
    end
    t72 = attr close.value, 0 i32
    t73 = load t72
    if:
        t74 = eq t73, 2 i32
    then t74:
        t75 = attr close.value, 1 i32
        t76 = cast t75 to &Promise<i32>.fail
        t77 = attr t76, 0 i32
        t78 = ref t77
        t79 = cast t78 to &Array<char>
        call operator.clean(t79)
    end
    return 0 Promise<i32>
end
fn Db.shutdown(self &Db) Promise<i32>:
    t0 = load self
    t1 = ref t0
    t2 = call Db.close(t1)
    return t2
end
fn main() i32:
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    t0 = array "[0m"
    t1 = array "[1m"
    t2 = array "[2m"
    t3 = array "[31m"
    t4 = array "[32m"
    t5 = array "[33m"
    t6 = array "[34m"
    t7 = array "[35m"
    t8 = array "[36m"
    t9 = array "[37m"
    t10 = load ura.argc
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    t12 = load cstd.S_IRUSR
    t13 = load cstd.S_IWUSR
    t14 = or t12, t13
    declare db Db
    t15 = call Db.create(0 i32)
    db = t15
    t16 = ref db
    t17 = array "agg-010.db"
    declare copy String
    t18 = ref copy
    call operator=(t18, t17)
    t19 = load copy
    t20 = call Db.connect(t16, t19)
    declare connect.value Promise<i32>
    connect.value = t20
    t21 = attr connect.value, 0 i32
    t22 = load t21
    if:
        t23 = eq t22, 2 i32
    then t23:
        t24 = attr connect.value, 1 i32
        t25 = cast t24 to &Promise<i32>.fail
        declare _ &String
        t26 = attr t25, 0 i32
        _ = t26
        t27 = attr connect.value, 0 i32
        t28 = load t27
        if:
            t29 = eq t28, 2 i32
        then t29:
            t30 = attr connect.value, 1 i32
            t31 = cast t30 to &Promise<i32>.fail
            t32 = attr t31, 0 i32
            t33 = ref t32
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
        end
        t35 = ref os.argv
        call operator.clean(t35)
        return 1 i32
    elif:
        t36 = eq t22, 0 i32
    then t36:
        t37 = attr connect.value, 0 i32
        t38 = load t37
        if:
            t39 = eq t38, 2 i32
        then t39:
            t40 = attr connect.value, 1 i32
            t41 = cast t40 to &Promise<i32>.fail
            t42 = attr t41, 0 i32
            t43 = ref t42
            t44 = cast t43 to &Array<char>
            call operator.clean(t44)
        end
        t45 = ref os.argv
        call operator.clean(t45)
        return 2 i32
    elif:
        t46 = eq t22, 1 i32
    then t46:
        t47 = attr connect.value, 1 i32
        t48 = cast t47 to &Promise<i32>.ok
        declare _ &i32
        t49 = attr t48, 0 i32
        _ = t49
    end
    t50 = attr connect.value, 0 i32
    t51 = load t50
    if:
        t52 = eq t51, 2 i32
    then t52:
        t53 = attr connect.value, 1 i32
        t54 = cast t53 to &Promise<i32>.fail
        t55 = attr t54, 0 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
    end
    t58 = ref db
    declare attr Query
    t59 = array "create"
    declare copy String
    t60 = ref copy
    call operator=(t60, t59)
    t61 = load copy
    t62 = attr attr, 0 i32
    t62 = t61
    t63 = array "t"
    declare copy String
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr attr, 1 i32
    t66 = t65
    t67 = array "n integer"
    declare copy String
    t68 = ref copy
    call operator=(t68, t67)
    t69 = load copy
    t70 = attr attr, 7 i32
    t70 = t69
    t71 = load attr
    t72 = call Db.execute(t58, t71)
    declare execute.value Promise<Rows>
    execute.value = t72
    t73 = attr execute.value, 0 i32
    t74 = load t73
    if:
        t75 = eq t74, 2 i32
    then t75:
        t76 = attr execute.value, 1 i32
        t77 = cast t76 to &Promise<Rows>.fail
        declare _ &String
        t78 = attr t77, 0 i32
        _ = t78
        t79 = attr execute.value, 0 i32
        t80 = load t79
        if:
            t81 = eq t80, 1 i32
        then t81:
            t82 = attr execute.value, 1 i32
            t83 = cast t82 to &Promise<Rows>.ok
            t84 = attr t83, 0 i32
            t85 = ref t84
            call operator.clean(t85)
        elif:
            t86 = eq t80, 2 i32
        then t86:
            t87 = attr execute.value, 1 i32
            t88 = cast t87 to &Promise<Rows>.fail
            t89 = attr t88, 0 i32
            t90 = ref t89
            t91 = cast t90 to &Array<char>
            call operator.clean(t91)
        end
        t92 = ref os.argv
        call operator.clean(t92)
        return 3 i32
    elif:
        t93 = eq t74, 0 i32
    then t93:
        t94 = attr execute.value, 0 i32
        t95 = load t94
        if:
            t96 = eq t95, 1 i32
        then t96:
            t97 = attr execute.value, 1 i32
            t98 = cast t97 to &Promise<Rows>.ok
            t99 = attr t98, 0 i32
            t100 = ref t99
            call operator.clean(t100)
        elif:
            t101 = eq t95, 2 i32
        then t101:
            t102 = attr execute.value, 1 i32
            t103 = cast t102 to &Promise<Rows>.fail
            t104 = attr t103, 0 i32
            t105 = ref t104
            t106 = cast t105 to &Array<char>
            call operator.clean(t106)
        end
        t107 = ref os.argv
        call operator.clean(t107)
        return 4 i32
    elif:
        t108 = eq t74, 1 i32
    then t108:
        t109 = attr execute.value, 1 i32
        t110 = cast t109 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t111 = attr t110, 0 i32
        _ = t111
    end
    t112 = attr execute.value, 0 i32
    t113 = load t112
    if:
        t114 = eq t113, 1 i32
    then t114:
        t115 = attr execute.value, 1 i32
        t116 = cast t115 to &Promise<Rows>.ok
        t117 = attr t116, 0 i32
        t118 = ref t117
        call operator.clean(t118)
    elif:
        t119 = eq t113, 2 i32
    then t119:
        t120 = attr execute.value, 1 i32
        t121 = cast t120 to &Promise<Rows>.fail
        t122 = attr t121, 0 i32
        t123 = ref t122
        t124 = cast t123 to &Array<char>
        call operator.clean(t124)
    end
    t125 = ref db
    declare attr Query
    t126 = array "insert"
    declare copy String
    t127 = ref copy
    call operator=(t127, t126)
    t128 = load copy
    t129 = attr attr, 0 i32
    t129 = t128
    t130 = array "t"
    declare copy String
    t131 = ref copy
    call operator=(t131, t130)
    t132 = load copy
    t133 = attr attr, 1 i32
    t133 = t132
    t134 = array "n"
    declare copy String
    t135 = ref copy
    call operator=(t135, t134)
    t136 = load copy
    t137 = attr attr, 2 i32
    t137 = t136
    t138 = array "(42)"
    declare copy String
    t139 = ref copy
    call operator=(t139, t138)
    t140 = load copy
    t141 = attr attr, 4 i32
    t141 = t140
    t142 = load attr
    t143 = call Db.execute(t125, t142)
    declare execute.value Promise<Rows>
    execute.value = t143
    t144 = attr execute.value, 0 i32
    t145 = load t144
    if:
        t146 = eq t145, 2 i32
    then t146:
        t147 = attr execute.value, 1 i32
        t148 = cast t147 to &Promise<Rows>.fail
        declare _ &String
        t149 = attr t148, 0 i32
        _ = t149
        t150 = attr execute.value, 0 i32
        t151 = load t150
        if:
            t152 = eq t151, 1 i32
        then t152:
            t153 = attr execute.value, 1 i32
            t154 = cast t153 to &Promise<Rows>.ok
            t155 = attr t154, 0 i32
            t156 = ref t155
            call operator.clean(t156)
        elif:
            t157 = eq t151, 2 i32
        then t157:
            t158 = attr execute.value, 1 i32
            t159 = cast t158 to &Promise<Rows>.fail
            t160 = attr t159, 0 i32
            t161 = ref t160
            t162 = cast t161 to &Array<char>
            call operator.clean(t162)
        end
        t163 = ref os.argv
        call operator.clean(t163)
        return 5 i32
    elif:
        t164 = eq t145, 0 i32
    then t164:
        t165 = attr execute.value, 0 i32
        t166 = load t165
        if:
            t167 = eq t166, 1 i32
        then t167:
            t168 = attr execute.value, 1 i32
            t169 = cast t168 to &Promise<Rows>.ok
            t170 = attr t169, 0 i32
            t171 = ref t170
            call operator.clean(t171)
        elif:
            t172 = eq t166, 2 i32
        then t172:
            t173 = attr execute.value, 1 i32
            t174 = cast t173 to &Promise<Rows>.fail
            t175 = attr t174, 0 i32
            t176 = ref t175
            t177 = cast t176 to &Array<char>
            call operator.clean(t177)
        end
        t178 = ref os.argv
        call operator.clean(t178)
        return 6 i32
    elif:
        t179 = eq t145, 1 i32
    then t179:
        t180 = attr execute.value, 1 i32
        t181 = cast t180 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t182 = attr t181, 0 i32
        _ = t182
    end
    t183 = attr execute.value, 0 i32
    t184 = load t183
    if:
        t185 = eq t184, 1 i32
    then t185:
        t186 = attr execute.value, 1 i32
        t187 = cast t186 to &Promise<Rows>.ok
        t188 = attr t187, 0 i32
        t189 = ref t188
        call operator.clean(t189)
    elif:
        t190 = eq t184, 2 i32
    then t190:
        t191 = attr execute.value, 1 i32
        t192 = cast t191 to &Promise<Rows>.fail
        t193 = attr t192, 0 i32
        t194 = ref t193
        t195 = cast t194 to &Array<char>
        call operator.clean(t195)
    end
    t196 = ref db
    t197 = call Db.shutdown(t196)
    declare shutdown.value Promise<i32>
    shutdown.value = t197
    t198 = attr shutdown.value, 0 i32
    t199 = load t198
    if:
        t200 = eq t199, 2 i32
    then t200:
        t201 = attr shutdown.value, 1 i32
        t202 = cast t201 to &Promise<i32>.fail
        t203 = attr t202, 0 i32
        t204 = ref t203
        t205 = cast t204 to &Array<char>
        call operator.clean(t205)
    end
    declare db2 Db
    t206 = call Db.create(0 i32)
    db2 = t206
    t207 = ref db2
    t208 = array "agg-010.db"
    declare copy String
    t209 = ref copy
    call operator=(t209, t208)
    t210 = load copy
    t211 = call Db.connect(t207, t210)
    declare connect.value Promise<i32>
    connect.value = t211
    t212 = attr connect.value, 0 i32
    t213 = load t212
    if:
        t214 = eq t213, 2 i32
    then t214:
        t215 = attr connect.value, 1 i32
        t216 = cast t215 to &Promise<i32>.fail
        declare _ &String
        t217 = attr t216, 0 i32
        _ = t217
        t218 = attr connect.value, 0 i32
        t219 = load t218
        if:
            t220 = eq t219, 2 i32
        then t220:
            t221 = attr connect.value, 1 i32
            t222 = cast t221 to &Promise<i32>.fail
            t223 = attr t222, 0 i32
            t224 = ref t223
            t225 = cast t224 to &Array<char>
            call operator.clean(t225)
        end
        t226 = ref os.argv
        call operator.clean(t226)
        return 7 i32
    elif:
        t227 = eq t213, 0 i32
    then t227:
        t228 = attr connect.value, 0 i32
        t229 = load t228
        if:
            t230 = eq t229, 2 i32
        then t230:
            t231 = attr connect.value, 1 i32
            t232 = cast t231 to &Promise<i32>.fail
            t233 = attr t232, 0 i32
            t234 = ref t233
            t235 = cast t234 to &Array<char>
            call operator.clean(t235)
        end
        t236 = ref os.argv
        call operator.clean(t236)
        return 8 i32
    elif:
        t237 = eq t213, 1 i32
    then t237:
        t238 = attr connect.value, 1 i32
        t239 = cast t238 to &Promise<i32>.ok
        declare _ &i32
        t240 = attr t239, 0 i32
        _ = t240
    end
    t241 = attr connect.value, 0 i32
    t242 = load t241
    if:
        t243 = eq t242, 2 i32
    then t243:
        t244 = attr connect.value, 1 i32
        t245 = cast t244 to &Promise<i32>.fail
        t246 = attr t245, 0 i32
        t247 = ref t246
        t248 = cast t247 to &Array<char>
        call operator.clean(t248)
    end
    t249 = ref db2
    declare attr Query
    t250 = array "select"
    declare copy String
    t251 = ref copy
    call operator=(t251, t250)
    t252 = load copy
    t253 = attr attr, 0 i32
    t253 = t252
    t254 = array "t"
    declare copy String
    t255 = ref copy
    call operator=(t255, t254)
    t256 = load copy
    t257 = attr attr, 1 i32
    t257 = t256
    t258 = array "n"
    declare copy String
    t259 = ref copy
    call operator=(t259, t258)
    t260 = load copy
    t261 = attr attr, 2 i32
    t261 = t260
    t262 = load attr
    t263 = call Db.execute(t249, t262)
    declare execute.value Promise<Rows>
    execute.value = t263
    t264 = attr execute.value, 0 i32
    t265 = load t264
    if:
        t266 = eq t265, 2 i32
    then t266:
        t267 = attr execute.value, 1 i32
        t268 = cast t267 to &Promise<Rows>.fail
        declare _ &String
        t269 = attr t268, 0 i32
        _ = t269
        t270 = attr execute.value, 0 i32
        t271 = load t270
        if:
            t272 = eq t271, 1 i32
        then t272:
            t273 = attr execute.value, 1 i32
            t274 = cast t273 to &Promise<Rows>.ok
            t275 = attr t274, 0 i32
            t276 = ref t275
            call operator.clean(t276)
        elif:
            t277 = eq t271, 2 i32
        then t277:
            t278 = attr execute.value, 1 i32
            t279 = cast t278 to &Promise<Rows>.fail
            t280 = attr t279, 0 i32
            t281 = ref t280
            t282 = cast t281 to &Array<char>
            call operator.clean(t282)
        end
        t283 = ref os.argv
        call operator.clean(t283)
        return 9 i32
    elif:
        t284 = eq t265, 0 i32
    then t284:
        t285 = attr execute.value, 0 i32
        t286 = load t285
        if:
            t287 = eq t286, 1 i32
        then t287:
            t288 = attr execute.value, 1 i32
            t289 = cast t288 to &Promise<Rows>.ok
            t290 = attr t289, 0 i32
            t291 = ref t290
            call operator.clean(t291)
        elif:
            t292 = eq t286, 2 i32
        then t292:
            t293 = attr execute.value, 1 i32
            t294 = cast t293 to &Promise<Rows>.fail
            t295 = attr t294, 0 i32
            t296 = ref t295
            t297 = cast t296 to &Array<char>
            call operator.clean(t297)
        end
        t298 = ref os.argv
        call operator.clean(t298)
        return 10 i32
    elif:
        t299 = eq t265, 1 i32
    then t299:
        t300 = attr execute.value, 1 i32
        t301 = cast t300 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t302 = attr t301, 0 i32
        rows = t302
        t303 = array ""
        t304 = load rows
        t305 = ref t304
        t306 = call operator[](t305, 0 i32)
        t307 = load t306
        t308 = ref t306
        t309 = call operator[](t308, 0 i32)
        t310 = load t309
        t311 = ref t309
        t312 = call operator$(t311)
        t313 = array "\n"
        t314 = format "%s%s%s", t303, t312, t313
        call io.out(t314)
        free t314
    end
    t315 = attr execute.value, 0 i32
    t316 = load t315
    if:
        t317 = eq t316, 1 i32
    then t317:
        t318 = attr execute.value, 1 i32
        t319 = cast t318 to &Promise<Rows>.ok
        t320 = attr t319, 0 i32
        t321 = ref t320
        call operator.clean(t321)
    elif:
        t322 = eq t316, 2 i32
    then t322:
        t323 = attr execute.value, 1 i32
        t324 = cast t323 to &Promise<Rows>.fail
        t325 = attr t324, 0 i32
        t326 = ref t325
        t327 = cast t326 to &Array<char>
        call operator.clean(t327)
    end
    t328 = ref db2
    t329 = call Db.shutdown(t328)
    declare shutdown.value Promise<i32>
    shutdown.value = t329
    t330 = attr shutdown.value, 0 i32
    t331 = load t330
    if:
        t332 = eq t331, 2 i32
    then t332:
        t333 = attr shutdown.value, 1 i32
        t334 = cast t333 to &Promise<i32>.fail
        t335 = attr t334, 0 i32
        t336 = ref t335
        t337 = cast t336 to &Array<char>
        call operator.clean(t337)
    end
    t338 = ref os.argv
    call operator.clean(t338)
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
fn Array<Strings>.push(self &Array<Strings>, value Array<String>) void:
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
        call Array<Strings>.reserve(t8, t13)
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = load self
    t18 = attr t17, 1 i32
    t19 = load t18
    t20 = access t16, t19
    t21 = ref value
    declare copy Array<String>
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
    call operator.clean(t28)
    return
end
fn Array<Strings>.grow(self &Array<Strings>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Array<String>
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Array<String>[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Array<String>[]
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
        t27 = sizeof Array<String>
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
fn Array<Strings>.reserve(self &Array<Strings>, capacity i32) void:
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
        call Array<Strings>.grow(t14, t16, t17)
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<Strings>.alloc(t19)
        declare alloc.value Mem<Strings>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<Strings>.ok
            declare grown &Array<String>[]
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
                t39 = call Raw<Strings>.copy(t32, t35, t38)
                declare copy.value Mem<Strings>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<Strings>.ok
                    declare p &Array<String>[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<Strings>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<Strings>.release(t51)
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
fn Array<Strings>.clear(self &Array<Strings>) void:
    while:
        t0 = load self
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
        call operator.clean(t15)
        t14 = 0 Array<String>
    end
    return
end
fn operator=(left &Array<Strings>, right &Array<Strings>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Strings>.reserve(t1, t4)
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
        declare copy Array<String>
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        call Array<Strings>.push(t13, t23)
    end
    return
end
fn operator[](list &Array<Strings>, index i32) &Array<String>:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Strings>) void:
    t0 = load list
    t1 = ref t0
    call Array<Strings>.clear(t1)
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
fn Raw<Strings>.alloc(count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Strings>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Strings>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Array<String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Strings>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Strings>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Strings>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Strings>.ok
    t20 = load raw
    t21 = cast t20 to Array<String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Strings>.copy(dst Array<String>[], src Array<String>[], count i32) Mem<Strings>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Strings>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Strings>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Array<String>
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Strings>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Strings>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Strings>.release(data Array<String>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

