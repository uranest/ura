# programs ucg

## 001 — packages: core, json and http serve a booking request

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
thread_local global alloc.current &Heap
struct in_addr(s_addr u32)
struct sockaddr_in(sin_family u16, sin_port u16, sin_addr in_addr, sin_zero i64)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Range(start i32, stop i32, step i32)
struct Cond(data i8[], ready u1)
struct Thread(id i8[], live u1)
struct Array<Thread>(data Thread[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<String>.pending()
struct Promise<String>.ok(value String)
struct Promise<String>.fail(text String)
spec Promise<String>(Promise<String>.pending, Promise<String>.ok, Promise<String>.fail)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Address(raw sockaddr_in)
struct Socket(fd i32)
struct Server(socket Socket, address Address)
struct Watch(fds Array<i32>, writes Array<i32>)
struct Array<Json>(data Json[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Json>.pending()
struct Promise<Json>.ok(value Json)
struct Promise<Json>.fail(text String)
spec Promise<Json>(Promise<Json>.pending, Promise<Json>.ok, Promise<Json>.fail)
struct Json(kind i32, flag u1, num i64, digits String, text String, list Array<Json>, keys Array<String>, vals Array<Json>)
struct Maybe<&Map<String,String>>.none()
struct Maybe<&Map<String,String>>.some(value &Map<String,String>)
spec Maybe<&Map<String,String>>(Maybe<&Map<String,String>>.none, Maybe<&Map<String,String>>.some)
struct Maybe<String>.none()
struct Maybe<String>.some(value String)
spec Maybe<String>(Maybe<String>.none, Maybe<String>.some)
struct Map<String,String>(key String, value String, left Maybe<&Map<String,String>>, right Maybe<&Map<String,String>>, parent Maybe<&Map<String,String>>, red u1, root Maybe<&Map<String,String>>, count i32, seq Array<String>, heap Maybe<&Heap>)
struct Response(status i32, mime i32, data String, headers Map<String,String>, cookies Array<String>, keep u1, omit u1)
struct Promise<Http::Request>.pending()
struct Promise<Http::Request>.ok(value Request)
struct Promise<Http::Request>.fail(text String)
spec Promise<Http::Request>(Promise<Http::Request>.pending, Promise<Http::Request>.ok, Promise<Http::Request>.fail)
struct Request(method String, path String, version String, body String, socket Socket, headers Map<String,String>, params Map<String,String>, args Map<String,String>, peer String, trusted u1)
struct Frame(head i32, size i32, chunked u1, scan i32, body String, end i32, code i32, why String)
struct Peer(fd i32, ip String, raw String, out String, sent i32, shut u1, frame Frame, kept i32, seen i64, began i64, busy u1, live u1)
struct Route(method String, path String, h t0)
struct ApiNote(method String, path String, input String, output String, inputDoc Json, outputDoc Json)
struct Array<Route>(data Route[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<ApiNote>(data ApiNote[], size i32, capacity i32, heap Maybe<&Heap>)
struct Http(routes Array<Route>, notes Array<ApiNote>, server Server, ready u1, allowOrigin Array<String>, allowMethods Array<String>, allowHeaders Array<String>, onMiss t0, hasMiss u1, lock Mutex, wake Cond, watch Watch, peerMem Peer[], peerCap i32, peerCount i32, jobs Array<i32>, jobsHead i32, live u1, hands Array<Thread>, quiet u1, wakeRead i32, wakeWrite i32, bodyCap i32, ipCap i32, proxies Array<String>, acceptRest i64)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global os.argv Array<String>
global passMark String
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
struct Mem<Thread>.ok(ptr Thread[])
struct Mem<Thread>.err()
spec Mem<Thread>(Mem<Thread>.ok, Mem<Thread>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
struct Mem<Json>.ok(ptr Json[])
struct Mem<Json>.err()
spec Mem<Json>(Mem<Json>.ok, Mem<Json>.err)
struct Mem<Map<String,String>>.ok(ptr Map<String,String>[])
struct Mem<Map<String,String>>.err()
spec Mem<Map<String,String>>(Mem<Map<String,String>>.ok, Mem<Map<String,String>>.err)
struct Mem<Route>.ok(ptr Route[])
struct Mem<Route>.err()
spec Mem<Route>(Mem<Route>.ok, Mem<Route>.err)
struct Mem<ApiNote>.ok(ptr ApiNote[])
struct Mem<ApiNote>.err()
spec Mem<ApiNote>(Mem<ApiNote>.ok, Mem<ApiNote>.err)
proto strlen(text i8[]) u64
proto memcmp(a i8[], b i8[], n u64) i32
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto write(fd i32, buf i8[], len u64) i64
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
proto pthread_cond_destroy(cond i8[]) i32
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
    declare match.1612 i8[]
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
        match.1612 = t29
    end
    t30 = load match.1612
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
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr result, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = load text
    declare copy String
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    result = t10
    t11 = load result
    return t11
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
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load self
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = add t4, 2 i32
        t6 = call String.room(t1, t5)
        t7 = not t6
    then t7:
        return
    end
    t8 = load self
    t9 = attr t8, 0 i32
    t10 = load t9
    t11 = load self
    t12 = attr t11, 1 i32
    t13 = load t12
    t14 = access t10, t13
    t15 = load letter
    t14 = t15
    t16 = load self
    t17 = attr t16, 1 i32
    t18 = load t17
    t19 = add t18, 1 i32
    t17 = t19
    t20 = load self
    t21 = ref t20
    call String.endText(t21)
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
fn String.appendBytes(self &String, src i8[], count i32) void:
    if:
        t0 = load count
        t1 = le t0, 0 i32
        t2 = load src
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
    then t5:
        return
    end
    declare need i32
    t6 = load self
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = load count
    t10 = add t8, t9
    t11 = add t10, 1 i32
    need = t11
    if:
        t12 = load self
        t13 = ref t12
        t14 = load need
        t15 = call String.room(t13, t14)
        t16 = not t15
    then t16:
        return
    end
    t17 = load self
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = load self
    t21 = attr t20, 1 i32
    t22 = load t21
    t23 = access t19, t22
    t24 = ref t23
    t25 = cast t24 to i8[]
    t26 = load src
    t27 = load count
    t28 = cast t27 to u64
    t29 = call memcpy(t25, t26, t28)
    t30 = load self
    t31 = attr t30, 1 i32
    t32 = load count
    t33 = load t31
    t34 = add t33, t32
    t31 = t34
    t35 = load self
    t36 = ref t35
    call String.endText(t36)
    return
end
fn String.appendAt(self &String, text &String, start i32, count i32) void:
    if:
        t0 = load start
        t1 = lt t0, 0 i32
        t2 = load count
        t3 = le t2, 0 i32
        t4 = or t1, t3
        t5 = load start
        t6 = load text
        t7 = attr t6, 1 i32
        t8 = load t7
        t9 = ge t5, t8
        t10 = or t4, t9
    then t10:
        return
    end
    declare end i32
    t11 = load start
    t12 = load count
    t13 = add t11, t12
    end = t13
    if:
        t14 = load end
        t15 = load text
        t16 = attr t15, 1 i32
        t17 = load t16
        t18 = gt t14, t17
    then t18:
        t19 = load text
        t20 = attr t19, 1 i32
        t21 = load t20
        end = t21
    end
    t22 = load self
    t23 = ref t22
    t24 = load text
    t25 = attr t24, 0 i32
    t26 = load t25
    t27 = load start
    t28 = access t26, t27
    t29 = ref t28
    t30 = cast t29 to i8[]
    t31 = load end
    t32 = load start
    t33 = sub t31, t32
    call String.appendBytes(t23, t30, t33)
    return
end
fn String.append(self &String, text &String) void:
    t0 = load self
    t1 = ref t0
    t2 = load text
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    t6 = load text
    t7 = attr t6, 1 i32
    t8 = load t7
    call String.appendBytes(t1, t5, t8)
    return
end
fn String.join(self &String, text i8[]) void:
    if:
        t0 = load text
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    declare count i32
    t3 = load text
    t4 = call strlen(t3)
    t5 = cast t4 to i32
    count = t5
    t6 = load self
    t7 = ref t6
    t8 = load text
    t9 = load count
    call String.appendBytes(t7, t8, t9)
    return
end
fn String.lower(self &String) String:
    declare result String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr result, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = load self
    t9 = ref t8
    declare copy String
    t10 = ref copy
    call operator=(t10, t9)
    t11 = load copy
    result = t11
    t12 = attr result, 1 i32
    t13 = load t12
    t14 = call Range.new(0 i32, t13)
    declare new.value Range
    new.value = t14
    t15 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t16 = ref i.index
        t17 = ref i
        t18 = call operator.in(t15, t16, t17)
    then t18:
        declare c i8
        t19 = attr result, 0 i32
        t20 = load t19
        t21 = load i
        t22 = access t20, t21
        t23 = load t22
        c = t23
        if:
            t24 = load c
            t25 = ge t24, 65 i8
            t26 = load c
            t27 = le t26, 90 i8
            t28 = and t25, t27
        then t28:
            t29 = attr result, 0 i32
            t30 = load t29
            t31 = load i
            t32 = access t30, t31
            t33 = load c
            t34 = cast t33 to i32
            t35 = add t34, 32 i32
            t36 = cast t35 to i8
            t32 = t36
        end
    end
    t37 = load result
    return t37
end
fn String.substr(self &String, start i32, count i32) String:
    declare result String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr result, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    if:
        t8 = load start
        t9 = lt t8, 0 i32
        t10 = load count
        t11 = le t10, 0 i32
        t12 = or t9, t11
        t13 = load start
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = ge t13, t16
        t18 = or t12, t17
    then t18:
        t19 = load result
        return t19
    end
    declare end i32
    t20 = load start
    t21 = load count
    t22 = add t20, t21
    end = t22
    if:
        t23 = load end
        t24 = load self
        t25 = attr t24, 1 i32
        t26 = load t25
        t27 = gt t23, t26
    then t27:
        t28 = load self
        t29 = attr t28, 1 i32
        t30 = load t29
        end = t30
    end
    t31 = ref result
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = load t33
    t35 = load start
    t36 = access t34, t35
    t37 = ref t36
    t38 = cast t37 to i8[]
    t39 = load end
    t40 = load start
    t41 = sub t39, t40
    call String.putBytes(t31, t38, t41)
    t42 = load result
    return t42
end
fn String.trim(self &String) String:
    declare result String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr result, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    if:
        t8 = load self
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = eq t10, 0 i32
    then t11:
        t12 = load result
        return t12
    end
    declare start i32
    start = 0 i32
    while:
        t13 = load start
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = lt t13, t16
    then t17:
        declare c i8
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load start
        t22 = access t20, t21
        t23 = load t22
        c = t23
        declare space u1
        t24 = load c
        t25 = eq t24, 32 i8
        t26 = load c
        t27 = eq t26, 9 i8
        t28 = or t25, t27
        t29 = load c
        t30 = eq t29, 10 i8
        t31 = or t28, t30
        t32 = load c
        t33 = eq t32, 13 i8
        t34 = or t31, t33
        space = t34
        if:
            t35 = load space
            t36 = not t35
        then t36:
            break
        end
        t37 = load start
        t38 = add t37, 1 i32
        start = t38
    end
    declare end i32
    t39 = load self
    t40 = attr t39, 1 i32
    t41 = load t40
    end = t41
    while:
        t42 = load end
        t43 = load start
        t44 = gt t42, t43
    then t44:
        declare c i8
        t45 = load self
        t46 = attr t45, 0 i32
        t47 = load t46
        t48 = load end
        t49 = sub t48, 1 i32
        t50 = access t47, t49
        t51 = load t50
        c = t51
        declare space u1
        t52 = load c
        t53 = eq t52, 32 i8
        t54 = load c
        t55 = eq t54, 9 i8
        t56 = or t53, t55
        t57 = load c
        t58 = eq t57, 10 i8
        t59 = or t56, t58
        t60 = load c
        t61 = eq t60, 13 i8
        t62 = or t59, t61
        space = t62
        if:
            t63 = load space
            t64 = not t63
        then t64:
            break
        end
        t65 = load end
        t66 = sub t65, 1 i32
        end = t66
    end
    t67 = ref result
    t68 = load self
    t69 = attr t68, 0 i32
    t70 = load t69
    t71 = load start
    t72 = access t70, t71
    t73 = ref t72
    t74 = cast t73 to i8[]
    t75 = load end
    t76 = load start
    t77 = sub t75, t76
    call String.putBytes(t67, t74, t77)
    t78 = load result
    return t78
end
fn String.find(self &String, text i8[]) i32:
    if:
        t0 = load text
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return 0 i32
    end
    declare needle i32
    t3 = load text
    t4 = call strlen(t3)
    t5 = cast t4 to i32
    needle = t5
    if:
        t6 = load needle
        t7 = eq t6, 0 i32
    then t7:
        return 0 i32
    end
    if:
        t8 = load needle
        t9 = load self
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t8, t11
    then t12:
        return -1 i32
    end
    t13 = load self
    t14 = attr t13, 1 i32
    t15 = load t14
    t16 = load needle
    t17 = sub t15, t16
    t18 = add t17, 1 i32
    t19 = call Range.new(0 i32, t18)
    declare new.value Range
    new.value = t19
    t20 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t21 = ref i.index
        t22 = ref i
        t23 = call operator.in(t20, t21, t22)
    then t23:
        declare j i32
        j = 0 i32
        while:
            t24 = load j
            t25 = load needle
            t26 = lt t24, t25
        then t26:
            if:
                t27 = load self
                t28 = attr t27, 0 i32
                t29 = load t28
                t30 = load i
                t31 = load j
                t32 = add t30, t31
                t33 = access t29, t32
                t34 = load t33
                t35 = load text
                t36 = load j
                t37 = access t35, t36
                t38 = load t37
                t39 = cast t38 to i8
                t40 = nq t34, t39
            then t40:
                break
            end
            t41 = load j
            t42 = add t41, 1 i32
            j = t42
        end
        if:
            t43 = load j
            t44 = load needle
            t45 = eq t43, t44
        then t45:
            t46 = load i
            return t46
        end
    end
    return -1 i32
end
fn String.compare(self &String, other &String) i32:
    declare n i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    n = t2
    if:
        t3 = load other
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load n
        t7 = lt t5, t6
    then t7:
        t8 = load other
        t9 = attr t8, 1 i32
        t10 = load t9
        n = t10
    end
    t11 = load n
    t12 = call Range.new(0 i32, t11)
    declare new.value Range
    new.value = t12
    t13 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t14 = ref i.index
        t15 = ref i
        t16 = call operator.in(t13, t14, t15)
    then t16:
        declare a i32
        t17 = load self
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load i
        t21 = access t19, t20
        t22 = load t21
        t23 = cast t22 to i32
        a = t23
        declare b i32
        t24 = load other
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = load i
        t28 = access t26, t27
        t29 = load t28
        t30 = cast t29 to i32
        b = t30
        if:
            t31 = load a
            t32 = load b
            t33 = lt t31, t32
        then t33:
            return -1 i32
        end
        if:
            t34 = load a
            t35 = load b
            t36 = gt t34, t35
        then t36:
            return 1 i32
        end
    end
    if:
        t37 = load self
        t38 = attr t37, 1 i32
        t39 = load t38
        t40 = load other
        t41 = attr t40, 1 i32
        t42 = load t41
        t43 = lt t39, t42
    then t43:
        return -1 i32
    end
    if:
        t44 = load self
        t45 = attr t44, 1 i32
        t46 = load t45
        t47 = load other
        t48 = attr t47, 1 i32
        t49 = load t48
        t50 = gt t46, t49
    then t50:
        return 1 i32
    end
    return 0 i32
end
fn String.to<i64>(self &String) i64:
    if:
        t0 = load self
        t1 = attr t0, 1 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        return 0 i64
    end
    declare negative u1
    negative = 0 u1
    declare start i32
    start = 0 i32
    if:
        t4 = load self
        t5 = attr t4, 0 i32
        t6 = load t5
        t7 = access t6, 0 i32
        t8 = load t7
        t9 = eq t8, 45 i8
    then t9:
        negative = 1 u1
        start = 1 i32
    end
    declare value i64
    value = 0 i64
    t10 = load start
    t11 = load self
    t12 = attr t11, 1 i32
    t13 = load t12
    t14 = call Range.new(t10, t13)
    declare new.value Range
    new.value = t14
    t15 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t16 = ref i.index
        t17 = ref i
        t18 = call operator.in(t15, t16, t17)
    then t18:
        declare c i8
        t19 = load self
        t20 = attr t19, 0 i32
        t21 = load t20
        t22 = load i
        t23 = access t21, t22
        t24 = load t23
        c = t24
        if:
            t25 = load c
            t26 = lt t25, 48 i8
            t27 = load c
            t28 = gt t27, 57 i8
            t29 = or t26, t28
        then t29:
            break
        end
        t30 = load value
        t31 = mul t30, 10 i64
        t32 = load c
        t33 = cast t32 to i64
        t34 = cast 48 i8 to i64
        t35 = sub t33, t34
        t36 = add t31, t35
        value = t36
    end
    if:
        t37 = load negative
    then t37:
        t38 = load value
        t39 = neg t38
        return t39
    end
    t40 = load value
    return t40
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
    if:
        t7 = load left
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = eq t9, 0 i32
    then t10:
        return 1 u1
    end
    t11 = load left
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = cast t13 to i8[]
    t15 = load right
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = cast t17 to i8[]
    t19 = load left
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = cast t21 to u64
    t23 = call memcmp(t14, t18, t22)
    t24 = eq t23, 0 i32
    return t24
end
fn operator==(left &String, right i8[]) u1:
    if:
        t0 = load right
        t1 = array []
        t2 = eq t0, t1
    then t2:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = eq t5, 0 i32
        return t6
    end
    declare count i32
    t7 = load right
    t8 = call strlen(t7)
    t9 = cast t8 to i32
    count = t9
    if:
        t10 = load left
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = load count
        t14 = nq t12, t13
    then t14:
        return 0 u1
    end
    if:
        t15 = load count
        t16 = eq t15, 0 i32
    then t16:
        return 1 u1
    end
    t17 = load left
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = cast t19 to i8[]
    t21 = load right
    t22 = cast t21 to i8[]
    t23 = load count
    t24 = cast t23 to u64
    t25 = call memcmp(t20, t22, t24)
    t26 = eq t25, 0 i32
    return t26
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
fn operator<(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call String.compare(t1, t3)
    t5 = lt t4, 0 i32
    return t5
end
fn Range.new(start i32, stop i32) Range:
    declare r Range
    t0 = attr r, 0 i32
    t1 = attr r, 1 i32
    t2 = attr r, 2 i32
    declare attr Range
    t3 = load start
    t4 = attr attr, 0 i32
    t4 = t3
    t5 = load stop
    t6 = attr attr, 1 i32
    t6 = t5
    t7 = attr attr, 2 i32
    t7 = 1 i32
    t8 = load attr
    r = t8
    if:
        t9 = load stop
        t10 = load start
        t11 = lt t9, t10
    then t11:
        t12 = attr r, 2 i32
        t12 = -1 i32
    end
    t13 = load r
    return t13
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
fn io.put(fd i32, text i8[]) void:
    t0 = load fd
    t1 = load text
    t2 = cast t1 to i8[]
    t3 = load text
    t4 = cast t3 to i8[]
    t5 = call strlen(t4)
    t6 = call write(t0, t2, t5)
    return
end
fn io.out(text i8[]) void:
    t0 = load text
    call io.put(1 i32, t0)
    return
end
fn os.args() Array<String>:
    declare res Array<String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr res, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = load ura.argc
    t9 = call Range.new(0 i32, t8)
    declare new.value Range
    new.value = t9
    t10 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t11 = ref i.index
        t12 = ref i
        t13 = call operator.in(t10, t11, t12)
    then t13:
        t14 = ref res
        t15 = load ura.argv
        t16 = load i
        t17 = access t15, t16
        t18 = load t17
        t19 = call String.new(t18)
        call Array<String>.push(t14, t19)
    end
    t20 = load res
    return t20
end
fn Mutex.new() Mutex:
    declare empty Mutex
    t0 = attr empty, 0 i32
    t1 = attr empty, 1 i32
    declare data i8[]
    t2 = cast 1 i32 to u64
    t3 = cast 64 i32 to u64
    t4 = call calloc(t2, t3)
    data = t4
    if:
        t5 = load data
        t6 = array []
        t7 = eq t5, t6
    then t7:
        t8 = load empty
        return t8
    end
    if:
        t9 = load data
        t10 = array []
        t11 = call pthread_mutex_init(t9, t10)
        t12 = nq t11, 0 i32
    then t12:
        t13 = load data
        call free(t13)
        t14 = load empty
        return t14
    end
    declare attr Mutex
    t15 = load data
    t16 = attr attr, 0 i32
    t16 = t15
    t17 = attr attr, 1 i32
    t17 = 1 u1
    t18 = load attr
    t19 = ref empty
    call operator.clean(t19)
    return t18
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
fn Cond.close(self &Cond) void:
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
        t12 = call pthread_cond_destroy(t11)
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
fn operator=(left &Mutex, right &Mutex) void:
    declare same u1
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    same = t6
    if:
        t7 = load same
    then t7:
        return
    end
    if:
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
    then t10:
        t11 = load left
        t12 = ref t11
        call Mutex.close(t12)
    end
    t13 = load left
    t14 = attr t13, 0 i32
    t15 = load right
    t16 = attr t15, 0 i32
    t17 = load t16
    t14 = t17
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = load right
    t21 = attr t20, 1 i32
    t22 = load t21
    t19 = t22
    t23 = load right
    t24 = attr t23, 0 i32
    t25 = array []
    t24 = t25
    t26 = load right
    t27 = attr t26, 1 i32
    t27 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn operator=(left &Cond, right &Cond) void:
    declare same u1
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    same = t6
    if:
        t7 = load same
    then t7:
        return
    end
    if:
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
    then t10:
        t11 = load left
        t12 = ref t11
        call Cond.close(t12)
    end
    t13 = load left
    t14 = attr t13, 0 i32
    t15 = load right
    t16 = attr t15, 0 i32
    t17 = load t16
    t14 = t17
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = load right
    t21 = attr t20, 1 i32
    t22 = load t21
    t19 = t22
    t23 = load right
    t24 = attr t23, 0 i32
    t25 = array []
    t24 = t25
    t26 = load right
    t27 = attr t26, 1 i32
    t27 = 0 u1
    return
end
fn operator.clean(wake &Cond) void:
    t0 = load wake
    t1 = ref t0
    call Cond.close(t1)
    return
end
fn operator=(left &Thread, right &Thread) void:
    declare same u1
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    same = t6
    if:
        t7 = load same
    then t7:
        return
    end
    t8 = load left
    t9 = attr t8, 0 i32
    t10 = load right
    t11 = attr t10, 0 i32
    t12 = load t11
    t9 = t12
    t13 = load left
    t14 = attr t13, 1 i32
    t15 = load right
    t16 = attr t15, 1 i32
    t17 = load t16
    t14 = t17
    t18 = load right
    t19 = attr t18, 0 i32
    t20 = array []
    t19 = t20
    t21 = load right
    t22 = attr t21, 1 i32
    t22 = 0 u1
    return
end
fn operator=(left &Watch, right &Watch) void:
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load right
    t3 = attr t2, 0 i32
    t4 = ref t3
    declare copy Array<i32>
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
    declare copy Array<i32>
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 1 i32
    t19 = ref t18
    call operator.clean(t19)
    t11 = t16
    return
end
fn Json.nil() Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 0 i32
    t49 = load node
    return t49
end
fn Json.flag(value u1) Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 1 i32
    t49 = attr node, 1 i32
    t50 = load value
    t49 = t50
    t51 = load node
    return t51
end
fn Json.num(value i64) Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 2 i32
    t49 = attr node, 2 i32
    t50 = load value
    t49 = t50
    t51 = load node
    return t51
end
fn Json.decimal(raw String) Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 2 i32
    t49 = attr node, 3 i32
    t50 = ref raw
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = attr node, 3 i32
    t54 = ref t53
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t49 = t52
    t56 = attr node, 2 i32
    t57 = ref raw
    t58 = call String.to<i64>(t57)
    t56 = t58
    t59 = load node
    t60 = ref raw
    t61 = cast t60 to &Array<char>
    call operator.clean(t61)
    return t59
end
fn Json.text(value String) Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 3 i32
    t49 = attr node, 4 i32
    t50 = ref value
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = attr node, 4 i32
    t54 = ref t53
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t49 = t52
    t56 = load node
    t57 = ref value
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return t56
end
fn Json.array() Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 4 i32
    t49 = load node
    return t49
end
fn Json.object() Json:
    declare node Json
    t0 = attr node, 0 i32
    t1 = attr node, 1 i32
    t2 = attr node, 2 i32
    t3 = attr node, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr node, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr node, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr node, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr node, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = attr node, 0 i32
    t48 = 5 i32
    t49 = load node
    return t49
end
fn Json.add(self &Json, value Json) void:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = nq t2, 4 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t5 = 4 i32
    end
    t6 = load self
    t7 = attr t6, 5 i32
    t8 = ref t7
    t9 = ref value
    declare copy Json
    t10 = ref copy
    call operator=(t10, t9)
    t11 = load copy
    call Array<Json>.push(t8, t11)
    t12 = attr value, 7 i32
    t13 = ref t12
    call operator.clean(t13)
    t14 = attr value, 6 i32
    t15 = ref t14
    call operator.clean(t15)
    t16 = attr value, 5 i32
    t17 = ref t16
    call operator.clean(t17)
    t18 = attr value, 4 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t21 = attr value, 3 i32
    t22 = ref t21
    t23 = cast t22 to &Array<char>
    call operator.clean(t23)
    return
end
fn Json.put(self &Json, key String, value Json) void:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = nq t2, 5 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t5 = 5 i32
    end
    t6 = load self
    t7 = attr t6, 6 i32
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
            t15 = load self
            t16 = attr t15, 6 i32
            t17 = ref t16
            t18 = load i
            t19 = call operator[](t17, t18)
            t20 = load t19
            t21 = ref t19
            t22 = ref key
            t23 = call operator==(t21, t22)
        then t23:
            t24 = load self
            t25 = attr t24, 7 i32
            t26 = ref t25
            t27 = load i
            t28 = call operator[](t26, t27)
            t29 = load t28
            t30 = ref value
            declare copy Json
            t31 = ref copy
            call operator=(t31, t30)
            t32 = load copy
            t33 = load self
            t34 = attr t33, 7 i32
            t35 = ref t34
            t36 = load i
            t37 = call operator[](t35, t36)
            t38 = load t37
            t39 = attr t37, 7 i32
            t40 = ref t39
            call operator.clean(t40)
            t41 = attr t37, 6 i32
            t42 = ref t41
            call operator.clean(t42)
            t43 = attr t37, 5 i32
            t44 = ref t43
            call operator.clean(t44)
            t45 = attr t37, 4 i32
            t46 = ref t45
            t47 = cast t46 to &Array<char>
            call operator.clean(t47)
            t48 = attr t37, 3 i32
            t49 = ref t48
            t50 = cast t49 to &Array<char>
            call operator.clean(t50)
            t28 = t32
            t51 = attr value, 7 i32
            t52 = ref t51
            call operator.clean(t52)
            t53 = attr value, 6 i32
            t54 = ref t53
            call operator.clean(t54)
            t55 = attr value, 5 i32
            t56 = ref t55
            call operator.clean(t56)
            t57 = attr value, 4 i32
            t58 = ref t57
            t59 = cast t58 to &Array<char>
            call operator.clean(t59)
            t60 = attr value, 3 i32
            t61 = ref t60
            t62 = cast t61 to &Array<char>
            call operator.clean(t62)
            t63 = ref key
            t64 = cast t63 to &Array<char>
            call operator.clean(t64)
            return
        end
    end
    t65 = load self
    t66 = attr t65, 6 i32
    t67 = ref t66
    t68 = ref key
    declare copy String
    t69 = ref copy
    call operator=(t69, t68)
    t70 = load copy
    call Array<String>.push(t67, t70)
    t71 = load self
    t72 = attr t71, 7 i32
    t73 = ref t72
    t74 = ref value
    declare copy Json
    t75 = ref copy
    call operator=(t75, t74)
    t76 = load copy
    call Array<Json>.push(t73, t76)
    t77 = attr value, 7 i32
    t78 = ref t77
    call operator.clean(t78)
    t79 = attr value, 6 i32
    t80 = ref t79
    call operator.clean(t80)
    t81 = attr value, 5 i32
    t82 = ref t81
    call operator.clean(t82)
    t83 = attr value, 4 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t86 = attr value, 3 i32
    t87 = ref t86
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    t89 = ref key
    t90 = cast t89 to &Array<char>
    call operator.clean(t90)
    return
end
fn Json.field(self &Json, key String) Json:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = nq t2, 5 i32
    then t3:
        t4 = call Json.nil()
        t5 = ref key
        t6 = cast t5 to &Array<char>
        call operator.clean(t6)
        return t4
    end
    t7 = load self
    t8 = attr t7, 6 i32
    t9 = attr t8, 1 i32
    t10 = load t9
    t11 = call Range.new(0 i32, t10)
    declare new.value Range
    new.value = t11
    t12 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t13 = ref i.index
        t14 = ref i
        t15 = call operator.in(t12, t13, t14)
    then t15:
        if:
            t16 = load self
            t17 = attr t16, 6 i32
            t18 = ref t17
            t19 = load i
            t20 = call operator[](t18, t19)
            t21 = load t20
            t22 = ref t20
            t23 = ref key
            t24 = call operator==(t22, t23)
        then t24:
            t25 = load self
            t26 = attr t25, 7 i32
            t27 = ref t26
            t28 = load i
            t29 = call operator[](t27, t28)
            t30 = load t29
            t31 = ref t29
            declare copy Json
            t32 = ref copy
            call operator=(t32, t31)
            t33 = load copy
            t34 = ref key
            t35 = cast t34 to &Array<char>
            call operator.clean(t35)
            return t33
        end
    end
    t36 = call Json.nil()
    t37 = ref key
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    return t36
end
fn Json.textAt(self &Json, key String) String:
    declare got Json
    t0 = attr got, 0 i32
    t1 = attr got, 1 i32
    t2 = attr got, 2 i32
    t3 = attr got, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr got, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr got, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr got, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr got, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = load self
    t49 = ref t48
    t50 = ref key
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = call Json.field(t49, t52)
    got = t53
    if:
        t54 = attr got, 0 i32
        t55 = load t54
        t56 = nq t55, 3 i32
    then t56:
        t57 = array ""
        declare copy String
        t58 = ref copy
        call operator=(t58, t57)
        t59 = load copy
        t60 = attr got, 7 i32
        t61 = ref t60
        call operator.clean(t61)
        t62 = attr got, 6 i32
        t63 = ref t62
        call operator.clean(t63)
        t64 = attr got, 5 i32
        t65 = ref t64
        call operator.clean(t65)
        t66 = attr got, 4 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = attr got, 3 i32
        t70 = ref t69
        t71 = cast t70 to &Array<char>
        call operator.clean(t71)
        t72 = ref key
        t73 = cast t72 to &Array<char>
        call operator.clean(t73)
        return t59
    end
    t74 = ref got
    t75 = call Json.asText(t74)
    t76 = attr got, 7 i32
    t77 = ref t76
    call operator.clean(t77)
    t78 = attr got, 6 i32
    t79 = ref t78
    call operator.clean(t79)
    t80 = attr got, 5 i32
    t81 = ref t80
    call operator.clean(t81)
    t82 = attr got, 4 i32
    t83 = ref t82
    t84 = cast t83 to &Array<char>
    call operator.clean(t84)
    t85 = attr got, 3 i32
    t86 = ref t85
    t87 = cast t86 to &Array<char>
    call operator.clean(t87)
    t88 = ref key
    t89 = cast t88 to &Array<char>
    call operator.clean(t89)
    return t75
end
fn Json.numAt(self &Json, key String) i32:
    declare got Json
    t0 = attr got, 0 i32
    t1 = attr got, 1 i32
    t2 = attr got, 2 i32
    t3 = attr got, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr got, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr got, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr got, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr got, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = load self
    t49 = ref t48
    t50 = ref key
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = call Json.field(t49, t52)
    got = t53
    if:
        t54 = attr got, 0 i32
        t55 = load t54
        t56 = nq t55, 2 i32
    then t56:
        t57 = attr got, 7 i32
        t58 = ref t57
        call operator.clean(t58)
        t59 = attr got, 6 i32
        t60 = ref t59
        call operator.clean(t60)
        t61 = attr got, 5 i32
        t62 = ref t61
        call operator.clean(t62)
        t63 = attr got, 4 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        t66 = attr got, 3 i32
        t67 = ref t66
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        t69 = ref key
        t70 = cast t69 to &Array<char>
        call operator.clean(t70)
        return 0 i32
    end
    t71 = ref got
    t72 = call Json.asNum(t71)
    t73 = cast t72 to i32
    t74 = attr got, 7 i32
    t75 = ref t74
    call operator.clean(t75)
    t76 = attr got, 6 i32
    t77 = ref t76
    call operator.clean(t77)
    t78 = attr got, 5 i32
    t79 = ref t78
    call operator.clean(t79)
    t80 = attr got, 4 i32
    t81 = ref t80
    t82 = cast t81 to &Array<char>
    call operator.clean(t82)
    t83 = attr got, 3 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t86 = ref key
    t87 = cast t86 to &Array<char>
    call operator.clean(t87)
    return t73
end
fn Json.has(self &Json, key String) u1:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = nq t2, 5 i32
    then t3:
        t4 = ref key
        t5 = cast t4 to &Array<char>
        call operator.clean(t5)
        return 0 u1
    end
    t6 = load self
    t7 = attr t6, 6 i32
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
            t15 = load self
            t16 = attr t15, 6 i32
            t17 = ref t16
            t18 = load i
            t19 = call operator[](t17, t18)
            t20 = load t19
            t21 = ref t19
            t22 = ref key
            t23 = call operator==(t21, t22)
        then t23:
            t24 = ref key
            t25 = cast t24 to &Array<char>
            call operator.clean(t25)
            return 1 u1
        end
    end
    t26 = ref key
    t27 = cast t26 to &Array<char>
    call operator.clean(t27)
    return 0 u1
end
fn Json.miss(self &Json, keys Array<String>) Array<String>:
    declare gone Array<String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr gone, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = attr keys, 1 i32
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
        declare key String
        t15 = load alloc.current
        t16 = array []
        t17 = nq t15, t16
        if:
        then t17:
            t18 = attr key, 3 i32
            t19 = attr t18, 0 i32
            t19 = 1 i32
            t20 = attr t18, 1 i32
            t21 = cast t20 to &Maybe<&Heap>.some
            t22 = attr t21, 0 i32
            t22 = t15
        end
        t23 = ref keys
        t24 = load i
        t25 = call operator[](t23, t24)
        t26 = load t25
        t27 = ref t25
        declare copy String
        t28 = ref copy
        call operator=(t28, t27)
        t29 = load copy
        t30 = ref key
        t31 = cast t30 to &Array<char>
        call operator.clean(t31)
        key = t29
        if:
            t32 = load self
            t33 = ref t32
            t34 = ref key
            declare copy String
            t35 = ref copy
            call operator=(t35, t34)
            t36 = load copy
            t37 = call Json.has(t33, t36)
            t38 = not t37
        then t38:
            t39 = ref gone
            t40 = ref key
            declare copy String
            t41 = ref copy
            call operator=(t41, t40)
            t42 = load copy
            call Array<String>.push(t39, t42)
        end
        t43 = ref key
        t44 = cast t43 to &Array<char>
        call operator.clean(t44)
    end
    t45 = load gone
    t46 = ref keys
    call operator.clean(t46)
    return t45
end
fn Json.asText(self &Json) String:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 3 i32
    then t3:
        t4 = load self
        t5 = attr t4, 4 i32
        t6 = ref t5
        declare copy String
        t7 = ref copy
        call operator=(t7, t6)
        t8 = load copy
        return t8
    end
    t9 = array ""
    declare copy String
    t10 = ref copy
    call operator=(t10, t9)
    t11 = load copy
    return t11
end
fn Json.asNum(self &Json) i64:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 2 i32
    then t3:
        t4 = load self
        t5 = attr t4, 2 i32
        t6 = load t5
        return t6
    end
    return 0 i64
end
fn Json.needsEscape(self &Json, value &String) u1:
    t0 = load value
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
        declare c i8
        t8 = load value
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        c = t13
        if:
            t14 = load c
            t15 = eq t14, 34 i8
            t16 = load c
            t17 = eq t16, 92 i8
            t18 = or t15, t17
            t19 = load c
            t20 = eq t19, 10 i8
            t21 = or t18, t20
            t22 = load c
            t23 = eq t22, 13 i8
            t24 = or t21, t23
            t25 = load c
            t26 = eq t25, 9 i8
            t27 = or t24, t26
        then t27:
            return 1 u1
        end
        if:
            t28 = load c
            t29 = cast t28 to i32
            t30 = lt t29, 32 i32
        then t30:
            return 1 u1
        end
    end
    return 0 u1
end
fn Json.writeText(self &Json, out &String, value &String) void:
    t0 = load out
    t1 = ref t0
    call String.push(t1, 34 i8)
    if:
        t2 = load self
        t3 = ref t2
        t4 = load value
        t5 = call Json.needsEscape(t3, t4)
        t6 = not t5
    then t6:
        t7 = load out
        t8 = ref t7
        t9 = load value
        call String.append(t8, t9)
        t10 = load out
        t11 = ref t10
        call String.push(t11, 34 i8)
        return
    end
    t12 = load value
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = call Range.new(0 i32, t14)
    declare new.value Range
    new.value = t15
    t16 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t17 = ref i.index
        t18 = ref i
        t19 = call operator.in(t16, t17, t18)
    then t19:
        declare c i8
        t20 = load value
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load t24
        c = t25
        if:
            t26 = load c
            t27 = eq t26, 34 i8
            t28 = load c
            t29 = eq t28, 92 i8
            t30 = or t27, t29
        then t30:
            t31 = load out
            t32 = ref t31
            call String.push(t32, 92 i8)
            t33 = load out
            t34 = ref t33
            t35 = load c
            call String.push(t34, t35)
        elif:
            t36 = load c
            t37 = eq t36, 10 i8
        then t37:
            t38 = load out
            t39 = ref t38
            call String.push(t39, 92 i8)
            t40 = load out
            t41 = ref t40
            call String.push(t41, 110 i8)
        elif:
            t42 = load c
            t43 = eq t42, 13 i8
        then t43:
            t44 = load out
            t45 = ref t44
            call String.push(t45, 92 i8)
            t46 = load out
            t47 = ref t46
            call String.push(t47, 114 i8)
        elif:
            t48 = load c
            t49 = eq t48, 9 i8
        then t49:
            t50 = load out
            t51 = ref t50
            call String.push(t51, 92 i8)
            t52 = load out
            t53 = ref t52
            call String.push(t53, 116 i8)
        else:
            t54 = load out
            t55 = ref t54
            t56 = load c
            call String.push(t55, t56)
        end
    end
    t57 = load out
    t58 = ref t57
    call String.push(t58, 34 i8)
    return
end
fn Json.writeInt(self &Json, out &String, value i64) void:
    if:
        t0 = load value
        t1 = eq t0, 0 i64
    then t1:
        t2 = load out
        t3 = ref t2
        call String.push(t3, 48 i8)
        return
    end
    declare n i64
    t4 = load value
    n = t4
    if:
        t5 = load n
        t6 = lt t5, 0 i64
    then t6:
        t7 = load out
        t8 = ref t7
        call String.push(t8, 45 i8)
        t9 = load n
        t10 = sub 0 i64, t9
        n = t10
    end
    declare digits Array<char>
    t11 = load alloc.current
    t12 = array []
    t13 = nq t11, t12
    if:
    then t13:
        t14 = attr digits, 3 i32
        t15 = attr t14, 0 i32
        t15 = 1 i32
        t16 = attr t14, 1 i32
        t17 = cast t16 to &Maybe<&Heap>.some
        t18 = attr t17, 0 i32
        t18 = t11
    end
    while:
        t19 = load n
        t20 = gt t19, 0 i64
    then t20:
        declare d i32
        t21 = load n
        t22 = mod t21, 10 i64
        t23 = cast t22 to i32
        d = t23
        t24 = ref digits
        t25 = cast 48 i8 to i32
        t26 = load d
        t27 = add t25, t26
        t28 = cast t27 to i8
        call Array<char>.push(t24, t28)
        t29 = load n
        t30 = div t29, 10 i64
        n = t30
    end
    declare i i32
    t31 = attr digits, 1 i32
    t32 = load t31
    t33 = sub t32, 1 i32
    i = t33
    while:
        t34 = load i
        t35 = ge t34, 0 i32
    then t35:
        t36 = load out
        t37 = ref t36
        t38 = ref digits
        t39 = load i
        t40 = call operator[](t38, t39)
        t41 = load t40
        t42 = load t40
        call String.push(t37, t42)
        t43 = load i
        t44 = sub t43, 1 i32
        i = t44
    end
    t45 = ref digits
    call operator.clean(t45)
    return
end
fn Json.write(self &Json, out &String) void:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load out
        t5 = ref t4
        t6 = array "null"
        call String.join(t5, t6)
        return
    end
    if:
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = eq t9, 1 i32
    then t10:
        if:
            t11 = load self
            t12 = attr t11, 1 i32
            t13 = load t12
        then t13:
            t14 = load out
            t15 = ref t14
            t16 = array "true"
            call String.join(t15, t16)
            return
        end
        t17 = load out
        t18 = ref t17
        t19 = array "false"
        call String.join(t18, t19)
        return
    end
    if:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = eq t22, 2 i32
    then t23:
        if:
            t24 = load self
            t25 = attr t24, 3 i32
            t26 = attr t25, 1 i32
            t27 = load t26
            t28 = gt t27, 0 i32
        then t28:
            t29 = load out
            t30 = ref t29
            t31 = load self
            t32 = attr t31, 3 i32
            t33 = ref t32
            call String.append(t30, t33)
            return
        end
        t34 = load self
        t35 = ref t34
        t36 = load out
        t37 = load self
        t38 = attr t37, 2 i32
        t39 = load t38
        call Json.writeInt(t35, t36, t39)
        return
    end
    if:
        t40 = load self
        t41 = attr t40, 0 i32
        t42 = load t41
        t43 = eq t42, 3 i32
    then t43:
        t44 = load self
        t45 = ref t44
        t46 = load out
        t47 = load self
        t48 = attr t47, 4 i32
        t49 = ref t48
        call Json.writeText(t45, t46, t49)
        return
    end
    if:
        t50 = load self
        t51 = attr t50, 0 i32
        t52 = load t51
        t53 = eq t52, 4 i32
    then t53:
        t54 = load out
        t55 = ref t54
        call String.push(t55, 91 i8)
        t56 = load self
        t57 = attr t56, 5 i32
        t58 = attr t57, 1 i32
        t59 = load t58
        t60 = call Range.new(0 i32, t59)
        declare new.value Range
        new.value = t60
        t61 = ref new.value
        declare i.index i32
        i.index = 0 i32
        declare i i32
        while:
            t62 = ref i.index
            t63 = ref i
            t64 = call operator.in(t61, t62, t63)
        then t64:
            if:
                t65 = load i
                t66 = gt t65, 0 i32
            then t66:
                t67 = load out
                t68 = ref t67
                call String.push(t68, 44 i8)
            end
            t69 = load self
            t70 = attr t69, 5 i32
            t71 = ref t70
            t72 = load i
            t73 = call operator[](t71, t72)
            t74 = load t73
            t75 = ref t73
            t76 = load out
            call Json.write(t75, t76)
        end
        t77 = load out
        t78 = ref t77
        call String.push(t78, 93 i8)
        return
    end
    t79 = load out
    t80 = ref t79
    call String.push(t80, 123 i8)
    t81 = load self
    t82 = attr t81, 6 i32
    t83 = attr t82, 1 i32
    t84 = load t83
    t85 = call Range.new(0 i32, t84)
    declare new.value Range
    new.value = t85
    t86 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t87 = ref i.index
        t88 = ref i
        t89 = call operator.in(t86, t87, t88)
    then t89:
        if:
            t90 = load i
            t91 = gt t90, 0 i32
        then t91:
            t92 = load out
            t93 = ref t92
            call String.push(t93, 44 i8)
        end
        t94 = load self
        t95 = ref t94
        t96 = load out
        t97 = load self
        t98 = attr t97, 6 i32
        t99 = ref t98
        t100 = load i
        t101 = call operator[](t99, t100)
        t102 = load t101
        t103 = ref t101
        call Json.writeText(t95, t96, t103)
        t104 = load out
        t105 = ref t104
        call String.push(t105, 58 i8)
        t106 = load self
        t107 = attr t106, 7 i32
        t108 = ref t107
        t109 = load i
        t110 = call operator[](t108, t109)
        t111 = load t110
        t112 = ref t110
        t113 = load out
        call Json.write(t112, t113)
    end
    t114 = load out
    t115 = ref t114
    call String.push(t115, 125 i8)
    return
end
fn Json.encode(self &Json) String:
    declare out String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr out, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = ref out
    call String.reserve(t8, 256 i32)
    t9 = load self
    t10 = ref t9
    t11 = ref out
    call Json.write(t10, t11)
    t12 = load out
    return t12
end
fn Json.parseString(self &Json, raw String, at &i32) Promise<String>:
    if:
        t0 = load at
        t1 = load t0
        t2 = attr raw, 1 i32
        t3 = load t2
        t4 = ge t1, t3
        t5 = attr raw, 0 i32
        t6 = load t5
        t7 = load at
        t8 = load t7
        t9 = access t6, t8
        t10 = load t9
        t11 = nq t10, 34 i8
        t12 = or t4, t11
    then t12:
        declare attr Promise<String>
        t13 = attr attr, 0 i32
        t13 = 2 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Promise<String>.fail
        t16 = array "json: expected string\n"
        declare copy String
        t17 = ref copy
        call operator=(t17, t16)
        t18 = load copy
        t19 = attr t15, 0 i32
        t19 = t18
        t20 = load attr
        t21 = ref raw
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return t20
    end
    t23 = load at
    t24 = load t23
    t25 = add t24, 1 i32
    t23 = t25
    declare out String
    t26 = load alloc.current
    t27 = array []
    t28 = nq t26, t27
    if:
    then t28:
        t29 = attr out, 3 i32
        t30 = attr t29, 0 i32
        t30 = 1 i32
        t31 = attr t29, 1 i32
        t32 = cast t31 to &Maybe<&Heap>.some
        t33 = attr t32, 0 i32
        t33 = t26
    end
    declare start i32
    t34 = load at
    t35 = load t34
    start = t35
    while:
        t36 = load at
        t37 = load t36
        t38 = attr raw, 1 i32
        t39 = load t38
        t40 = lt t37, t39
    then t40:
        declare c i8
        t41 = attr raw, 0 i32
        t42 = load t41
        t43 = load at
        t44 = load t43
        t45 = access t42, t44
        t46 = load t45
        c = t46
        if:
            t47 = load c
            t48 = eq t47, 34 i8
        then t48:
            t49 = ref out
            t50 = ref raw
            t51 = load start
            t52 = load at
            t53 = load t52
            t54 = load start
            t55 = sub t53, t54
            call String.appendAt(t49, t50, t51, t55)
            t56 = load at
            t57 = load t56
            t58 = add t57, 1 i32
            t56 = t58
            declare attr Promise<String>
            t59 = attr attr, 0 i32
            t59 = 1 i32
            t60 = attr attr, 1 i32
            t61 = cast t60 to &Promise<String>.ok
            t62 = ref out
            declare copy String
            t63 = ref copy
            call operator=(t63, t62)
            t64 = load copy
            t65 = attr t61, 0 i32
            t65 = t64
            t66 = load attr
            t67 = ref out
            t68 = cast t67 to &Array<char>
            call operator.clean(t68)
            t69 = ref raw
            t70 = cast t69 to &Array<char>
            call operator.clean(t70)
            return t66
        end
        if:
            t71 = load c
            t72 = cast t71 to i32
            t73 = lt t72, 32 i32
        then t73:
            declare attr Promise<String>
            t74 = attr attr, 0 i32
            t74 = 2 i32
            t75 = attr attr, 1 i32
            t76 = cast t75 to &Promise<String>.fail
            t77 = array "json: bad string\n"
            declare copy String
            t78 = ref copy
            call operator=(t78, t77)
            t79 = load copy
            t80 = attr t76, 0 i32
            t80 = t79
            t81 = load attr
            t82 = ref out
            t83 = cast t82 to &Array<char>
            call operator.clean(t83)
            t84 = ref raw
            t85 = cast t84 to &Array<char>
            call operator.clean(t85)
            return t81
        end
        if:
            t86 = load c
            t87 = nq t86, 92 i8
        then t87:
            t88 = load at
            t89 = load t88
            t90 = add t89, 1 i32
            t88 = t90
            continue
        end
        t91 = ref out
        t92 = ref raw
        t93 = load start
        t94 = load at
        t95 = load t94
        t96 = load start
        t97 = sub t95, t96
        call String.appendAt(t91, t92, t93, t97)
        t98 = load at
        t99 = load t98
        t100 = add t99, 1 i32
        t98 = t100
        if:
            t101 = load at
            t102 = load t101
            t103 = attr raw, 1 i32
            t104 = load t103
            t105 = ge t102, t104
        then t105:
            declare attr Promise<String>
            t106 = attr attr, 0 i32
            t106 = 2 i32
            t107 = attr attr, 1 i32
            t108 = cast t107 to &Promise<String>.fail
            t109 = array "json: bad escape\n"
            declare copy String
            t110 = ref copy
            call operator=(t110, t109)
            t111 = load copy
            t112 = attr t108, 0 i32
            t112 = t111
            t113 = load attr
            t114 = ref out
            t115 = cast t114 to &Array<char>
            call operator.clean(t115)
            t116 = ref raw
            t117 = cast t116 to &Array<char>
            call operator.clean(t117)
            return t113
        end
        declare e i8
        t118 = attr raw, 0 i32
        t119 = load t118
        t120 = load at
        t121 = load t120
        t122 = access t119, t121
        t123 = load t122
        e = t123
        t124 = load at
        t125 = load t124
        t126 = add t125, 1 i32
        t124 = t126
        if:
            t127 = load e
            t128 = eq t127, 34 i8
            t129 = load e
            t130 = eq t129, 92 i8
            t131 = or t128, t130
            t132 = load e
            t133 = eq t132, 47 i8
            t134 = or t131, t133
        then t134:
            t135 = ref out
            t136 = load e
            call String.push(t135, t136)
        elif:
            t137 = load e
            t138 = eq t137, 110 i8
        then t138:
            t139 = ref out
            call String.push(t139, 10 i8)
        elif:
            t140 = load e
            t141 = eq t140, 114 i8
        then t141:
            t142 = ref out
            call String.push(t142, 13 i8)
        elif:
            t143 = load e
            t144 = eq t143, 116 i8
        then t144:
            t145 = ref out
            call String.push(t145, 9 i8)
        elif:
            t146 = load e
            t147 = eq t146, 98 i8
        then t147:
            t148 = ref out
            t149 = cast 8 i32 to i8
            call String.push(t148, t149)
        elif:
            t150 = load e
            t151 = eq t150, 102 i8
        then t151:
            t152 = ref out
            t153 = cast 12 i32 to i8
            call String.push(t152, t153)
        elif:
            t154 = load e
            t155 = eq t154, 117 i8
        then t155:
            if:
                t156 = load at
                t157 = load t156
                t158 = add t157, 4 i32
                t159 = attr raw, 1 i32
                t160 = load t159
                t161 = gt t158, t160
            then t161:
                declare attr Promise<String>
                t162 = attr attr, 0 i32
                t162 = 2 i32
                t163 = attr attr, 1 i32
                t164 = cast t163 to &Promise<String>.fail
                t165 = array "json: bad unicode escape\n"
                declare copy String
                t166 = ref copy
                call operator=(t166, t165)
                t167 = load copy
                t168 = attr t164, 0 i32
                t168 = t167
                t169 = load attr
                t170 = ref out
                t171 = cast t170 to &Array<char>
                call operator.clean(t171)
                t172 = ref raw
                t173 = cast t172 to &Array<char>
                call operator.clean(t173)
                return t169
            end
            declare code i32
            code = 0 i32
            t174 = call Range.new(0 i32, 4 i32)
            declare new.value Range
            new.value = t174
            t175 = ref new.value
            declare n.index i32
            n.index = 0 i32
            declare n i32
            while:
                t176 = ref n.index
                t177 = ref n
                t178 = call operator.in(t175, t176, t177)
            then t178:
                declare v i32
                t179 = load self
                t180 = ref t179
                t181 = attr raw, 0 i32
                t182 = load t181
                t183 = load at
                t184 = load t183
                t185 = access t182, t184
                t186 = load t185
                t187 = call Json.hexVal(t180, t186)
                v = t187
                if:
                    t188 = load v
                    t189 = lt t188, 0 i32
                then t189:
                    declare attr Promise<String>
                    t190 = attr attr, 0 i32
                    t190 = 2 i32
                    t191 = attr attr, 1 i32
                    t192 = cast t191 to &Promise<String>.fail
                    t193 = array "json: bad unicode escape\n"
                    declare copy String
                    t194 = ref copy
                    call operator=(t194, t193)
                    t195 = load copy
                    t196 = attr t192, 0 i32
                    t196 = t195
                    t197 = load attr
                    t198 = ref out
                    t199 = cast t198 to &Array<char>
                    call operator.clean(t199)
                    t200 = ref raw
                    t201 = cast t200 to &Array<char>
                    call operator.clean(t201)
                    return t197
                end
                t202 = load code
                t203 = mul t202, 16 i32
                t204 = load v
                t205 = add t203, t204
                code = t205
                t206 = load at
                t207 = load t206
                t208 = add t207, 1 i32
                t206 = t208
            end
            if:
                t209 = load code
                t210 = lt t209, 128 i32
            then t210:
                t211 = ref out
                t212 = load code
                t213 = cast t212 to i8
                call String.push(t211, t213)
            else:
                t214 = ref out
                call String.push(t214, 63 i8)
            end
        else:
            declare attr Promise<String>
            t215 = attr attr, 0 i32
            t215 = 2 i32
            t216 = attr attr, 1 i32
            t217 = cast t216 to &Promise<String>.fail
            t218 = array "json: bad escape\n"
            declare copy String
            t219 = ref copy
            call operator=(t219, t218)
            t220 = load copy
            t221 = attr t217, 0 i32
            t221 = t220
            t222 = load attr
            t223 = ref out
            t224 = cast t223 to &Array<char>
            call operator.clean(t224)
            t225 = ref raw
            t226 = cast t225 to &Array<char>
            call operator.clean(t226)
            return t222
        end
        t227 = load at
        t228 = load t227
        start = t228
    end
    declare attr Promise<String>
    t229 = attr attr, 0 i32
    t229 = 2 i32
    t230 = attr attr, 1 i32
    t231 = cast t230 to &Promise<String>.fail
    t232 = array "json: unterminated string\n"
    declare copy String
    t233 = ref copy
    call operator=(t233, t232)
    t234 = load copy
    t235 = attr t231, 0 i32
    t235 = t234
    t236 = load attr
    t237 = ref out
    t238 = cast t237 to &Array<char>
    call operator.clean(t238)
    t239 = ref raw
    t240 = cast t239 to &Array<char>
    call operator.clean(t240)
    return t236
end
fn Json.parseText(self &Json, raw String, at &i32) Promise<Json>:
    declare text String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr text, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    declare match.14535 String
    t8 = load self
    t9 = ref t8
    t10 = ref raw
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    t13 = load at
    t14 = call Json.parseString(t9, t12, t13)
    declare parseString.value Promise<String>
    parseString.value = t14
    t15 = attr parseString.value, 0 i32
    t16 = load t15
    if:
        t17 = eq t16, 2 i32
    then t17:
        t18 = attr parseString.value, 1 i32
        t19 = cast t18 to &Promise<String>.fail
        declare e &String
        t20 = attr t19, 0 i32
        e = t20
        declare attr Promise<Json>
        t21 = attr attr, 0 i32
        t21 = 2 i32
        t22 = attr attr, 1 i32
        t23 = cast t22 to &Promise<Json>.fail
        t24 = load e
        t25 = ref t24
        declare copy String
        t26 = ref copy
        call operator=(t26, t25)
        t27 = load copy
        t28 = attr t23, 0 i32
        t28 = t27
        t29 = load attr
        t30 = attr parseString.value, 0 i32
        t31 = load t30
        if:
            t32 = eq t31, 1 i32
        then t32:
            t33 = attr parseString.value, 1 i32
            t34 = cast t33 to &Promise<String>.ok
            t35 = attr t34, 0 i32
            t36 = ref t35
            t37 = cast t36 to &Array<char>
            call operator.clean(t37)
        elif:
            t38 = eq t31, 2 i32
        then t38:
            t39 = attr parseString.value, 1 i32
            t40 = cast t39 to &Promise<String>.fail
            t41 = attr t40, 0 i32
            t42 = ref t41
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
        end
        t44 = ref raw
        t45 = cast t44 to &Array<char>
        call operator.clean(t45)
        return t29
    elif:
        t46 = eq t16, 0 i32
    then t46:
        declare attr Promise<Json>
        t47 = attr attr, 0 i32
        t47 = 2 i32
        t48 = attr attr, 1 i32
        t49 = cast t48 to &Promise<Json>.fail
        t50 = array "json: parse pending\n"
        declare copy String
        t51 = ref copy
        call operator=(t51, t50)
        t52 = load copy
        t53 = attr t49, 0 i32
        t53 = t52
        t54 = load attr
        t55 = attr parseString.value, 0 i32
        t56 = load t55
        if:
            t57 = eq t56, 1 i32
        then t57:
            t58 = attr parseString.value, 1 i32
            t59 = cast t58 to &Promise<String>.ok
            t60 = attr t59, 0 i32
            t61 = ref t60
            t62 = cast t61 to &Array<char>
            call operator.clean(t62)
        elif:
            t63 = eq t56, 2 i32
        then t63:
            t64 = attr parseString.value, 1 i32
            t65 = cast t64 to &Promise<String>.fail
            t66 = attr t65, 0 i32
            t67 = ref t66
            t68 = cast t67 to &Array<char>
            call operator.clean(t68)
        end
        t69 = ref raw
        t70 = cast t69 to &Array<char>
        call operator.clean(t70)
        return t54
    elif:
        t71 = eq t16, 1 i32
    then t71:
        t72 = attr parseString.value, 1 i32
        t73 = cast t72 to &Promise<String>.ok
        declare got &String
        t74 = attr t73, 0 i32
        got = t74
        t75 = load got
        t76 = ref t75
        declare copy String
        t77 = ref copy
        call operator=(t77, t76)
        t78 = load copy
        match.14535 = t78
    end
    t79 = load match.14535
    text = t79
    t80 = attr parseString.value, 0 i32
    t81 = load t80
    if:
        t82 = eq t81, 1 i32
    then t82:
        t83 = attr parseString.value, 1 i32
        t84 = cast t83 to &Promise<String>.ok
        t85 = attr t84, 0 i32
        t86 = ref t85
        t87 = cast t86 to &Array<char>
        call operator.clean(t87)
    elif:
        t88 = eq t81, 2 i32
    then t88:
        t89 = attr parseString.value, 1 i32
        t90 = cast t89 to &Promise<String>.fail
        t91 = attr t90, 0 i32
        t92 = ref t91
        t93 = cast t92 to &Array<char>
        call operator.clean(t93)
    end
    declare attr Promise<Json>
    t94 = attr attr, 0 i32
    t94 = 1 i32
    t95 = attr attr, 1 i32
    t96 = cast t95 to &Promise<Json>.ok
    t97 = ref text
    declare copy String
    t98 = ref copy
    call operator=(t98, t97)
    t99 = load copy
    t100 = call Json.text(t99)
    t101 = attr t96, 0 i32
    t101 = t100
    t102 = load attr
    t103 = ref text
    t104 = cast t103 to &Array<char>
    call operator.clean(t104)
    t105 = ref raw
    t106 = cast t105 to &Array<char>
    call operator.clean(t106)
    return t102
end
fn Json.parseNumber(self &Json, raw String, at &i32) Promise<Json>:
    declare start i32
    t0 = load at
    t1 = load t0
    start = t1
    if:
        t2 = load at
        t3 = load t2
        t4 = attr raw, 1 i32
        t5 = load t4
        t6 = lt t3, t5
        t7 = attr raw, 0 i32
        t8 = load t7
        t9 = load at
        t10 = load t9
        t11 = access t8, t10
        t12 = load t11
        t13 = eq t12, 45 i8
        t14 = and t6, t13
    then t14:
        t15 = load at
        t16 = load t15
        t17 = add t16, 1 i32
        t15 = t17
    end
    if:
        t18 = load at
        t19 = load t18
        t20 = attr raw, 1 i32
        t21 = load t20
        t22 = ge t19, t21
        t23 = attr raw, 0 i32
        t24 = load t23
        t25 = load at
        t26 = load t25
        t27 = access t24, t26
        t28 = load t27
        t29 = lt t28, 48 i8
        t30 = or t22, t29
        t31 = attr raw, 0 i32
        t32 = load t31
        t33 = load at
        t34 = load t33
        t35 = access t32, t34
        t36 = load t35
        t37 = gt t36, 57 i8
        t38 = or t30, t37
    then t38:
        declare attr Promise<Json>
        t39 = attr attr, 0 i32
        t39 = 2 i32
        t40 = attr attr, 1 i32
        t41 = cast t40 to &Promise<Json>.fail
        t42 = array "json: bad number\n"
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t41, 0 i32
        t45 = t44
        t46 = load attr
        t47 = ref raw
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        return t46
    end
    while:
        t49 = load at
        t50 = load t49
        t51 = attr raw, 1 i32
        t52 = load t51
        t53 = lt t50, t52
        t54 = attr raw, 0 i32
        t55 = load t54
        t56 = load at
        t57 = load t56
        t58 = access t55, t57
        t59 = load t58
        t60 = ge t59, 48 i8
        t61 = and t53, t60
        t62 = attr raw, 0 i32
        t63 = load t62
        t64 = load at
        t65 = load t64
        t66 = access t63, t65
        t67 = load t66
        t68 = le t67, 57 i8
        t69 = and t61, t68
    then t69:
        t70 = load at
        t71 = load t70
        t72 = add t71, 1 i32
        t70 = t72
    end
    if:
        t73 = load at
        t74 = load t73
        t75 = attr raw, 1 i32
        t76 = load t75
        t77 = lt t74, t76
        t78 = attr raw, 0 i32
        t79 = load t78
        t80 = load at
        t81 = load t80
        t82 = access t79, t81
        t83 = load t82
        t84 = eq t83, 46 i8
        t85 = and t77, t84
    then t85:
        t86 = load at
        t87 = load t86
        t88 = add t87, 1 i32
        t86 = t88
        while:
            t89 = load at
            t90 = load t89
            t91 = attr raw, 1 i32
            t92 = load t91
            t93 = lt t90, t92
            t94 = attr raw, 0 i32
            t95 = load t94
            t96 = load at
            t97 = load t96
            t98 = access t95, t97
            t99 = load t98
            t100 = ge t99, 48 i8
            t101 = and t93, t100
            t102 = attr raw, 0 i32
            t103 = load t102
            t104 = load at
            t105 = load t104
            t106 = access t103, t105
            t107 = load t106
            t108 = le t107, 57 i8
            t109 = and t101, t108
        then t109:
            t110 = load at
            t111 = load t110
            t112 = add t111, 1 i32
            t110 = t112
        end
    end
    declare text String
    t113 = load alloc.current
    t114 = array []
    t115 = nq t113, t114
    if:
    then t115:
        t116 = attr text, 3 i32
        t117 = attr t116, 0 i32
        t117 = 1 i32
        t118 = attr t116, 1 i32
        t119 = cast t118 to &Maybe<&Heap>.some
        t120 = attr t119, 0 i32
        t120 = t113
    end
    t121 = ref raw
    t122 = load start
    t123 = load at
    t124 = load t123
    t125 = load start
    t126 = sub t124, t125
    t127 = call String.substr(t121, t122, t126)
    text = t127
    declare attr Promise<Json>
    t128 = attr attr, 0 i32
    t128 = 1 i32
    t129 = attr attr, 1 i32
    t130 = cast t129 to &Promise<Json>.ok
    t131 = ref text
    declare copy String
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = call Json.decimal(t133)
    t135 = attr t130, 0 i32
    t135 = t134
    t136 = load attr
    t137 = ref text
    t138 = cast t137 to &Array<char>
    call operator.clean(t138)
    t139 = ref raw
    t140 = cast t139 to &Array<char>
    call operator.clean(t140)
    return t136
end
fn Json.parseWord(self &Json, raw String, at &i32) Promise<Json>:
    declare c i8
    t0 = attr raw, 0 i32
    t1 = load t0
    t2 = load at
    t3 = load t2
    t4 = access t1, t3
    t5 = load t4
    c = t5
    if:
        t6 = load c
        t7 = eq t6, 116 i8
    then t7:
        if:
            t8 = load at
            t9 = load t8
            t10 = add t9, 4 i32
            t11 = attr raw, 1 i32
            t12 = load t11
            t13 = le t10, t12
            t14 = ref raw
            t15 = load at
            t16 = load t15
            t17 = call String.substr(t14, t16, 4 i32)
            declare substr.value String
            substr.value = t17
            t18 = ref substr.value
            t19 = array "true"
            t20 = call operator==(t18, t19)
            t21 = and t13, t20
        then t21:
            t22 = load at
            t23 = load t22
            t24 = add t23, 4 i32
            t22 = t24
            declare attr Promise<Json>
            t25 = attr attr, 0 i32
            t25 = 1 i32
            t26 = attr attr, 1 i32
            t27 = cast t26 to &Promise<Json>.ok
            t28 = call Json.flag(1 u1)
            t29 = attr t27, 0 i32
            t29 = t28
            t30 = load attr
            t31 = ref substr.value
            t32 = cast t31 to &Array<char>
            call operator.clean(t32)
            t33 = ref raw
            t34 = cast t33 to &Array<char>
            call operator.clean(t34)
            return t30
        end
        t35 = ref substr.value
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        declare attr Promise<Json>
        t37 = attr attr, 0 i32
        t37 = 2 i32
        t38 = attr attr, 1 i32
        t39 = cast t38 to &Promise<Json>.fail
        t40 = array "json: expected true\n"
        declare copy String
        t41 = ref copy
        call operator=(t41, t40)
        t42 = load copy
        t43 = attr t39, 0 i32
        t43 = t42
        t44 = load attr
        t45 = ref raw
        t46 = cast t45 to &Array<char>
        call operator.clean(t46)
        return t44
    end
    if:
        t47 = load c
        t48 = eq t47, 102 i8
    then t48:
        if:
            t49 = load at
            t50 = load t49
            t51 = add t50, 5 i32
            t52 = attr raw, 1 i32
            t53 = load t52
            t54 = le t51, t53
            t55 = ref raw
            t56 = load at
            t57 = load t56
            t58 = call String.substr(t55, t57, 5 i32)
            declare substr.value String
            substr.value = t58
            t59 = ref substr.value
            t60 = array "false"
            t61 = call operator==(t59, t60)
            t62 = and t54, t61
        then t62:
            t63 = load at
            t64 = load t63
            t65 = add t64, 5 i32
            t63 = t65
            declare attr Promise<Json>
            t66 = attr attr, 0 i32
            t66 = 1 i32
            t67 = attr attr, 1 i32
            t68 = cast t67 to &Promise<Json>.ok
            t69 = call Json.flag(0 u1)
            t70 = attr t68, 0 i32
            t70 = t69
            t71 = load attr
            t72 = ref substr.value
            t73 = cast t72 to &Array<char>
            call operator.clean(t73)
            t74 = ref raw
            t75 = cast t74 to &Array<char>
            call operator.clean(t75)
            return t71
        end
        t76 = ref substr.value
        t77 = cast t76 to &Array<char>
        call operator.clean(t77)
        declare attr Promise<Json>
        t78 = attr attr, 0 i32
        t78 = 2 i32
        t79 = attr attr, 1 i32
        t80 = cast t79 to &Promise<Json>.fail
        t81 = array "json: expected false\n"
        declare copy String
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        t84 = attr t80, 0 i32
        t84 = t83
        t85 = load attr
        t86 = ref raw
        t87 = cast t86 to &Array<char>
        call operator.clean(t87)
        return t85
    end
    if:
        t88 = load at
        t89 = load t88
        t90 = add t89, 4 i32
        t91 = attr raw, 1 i32
        t92 = load t91
        t93 = le t90, t92
        t94 = ref raw
        t95 = load at
        t96 = load t95
        t97 = call String.substr(t94, t96, 4 i32)
        declare substr.value String
        substr.value = t97
        t98 = ref substr.value
        t99 = array "null"
        t100 = call operator==(t98, t99)
        t101 = and t93, t100
    then t101:
        t102 = load at
        t103 = load t102
        t104 = add t103, 4 i32
        t102 = t104
        declare attr Promise<Json>
        t105 = attr attr, 0 i32
        t105 = 1 i32
        t106 = attr attr, 1 i32
        t107 = cast t106 to &Promise<Json>.ok
        t108 = call Json.nil()
        t109 = attr t107, 0 i32
        t109 = t108
        t110 = load attr
        t111 = ref substr.value
        t112 = cast t111 to &Array<char>
        call operator.clean(t112)
        t113 = ref raw
        t114 = cast t113 to &Array<char>
        call operator.clean(t114)
        return t110
    end
    t115 = ref substr.value
    t116 = cast t115 to &Array<char>
    call operator.clean(t116)
    declare attr Promise<Json>
    t117 = attr attr, 0 i32
    t117 = 2 i32
    t118 = attr attr, 1 i32
    t119 = cast t118 to &Promise<Json>.fail
    t120 = array "json: expected null\n"
    declare copy String
    t121 = ref copy
    call operator=(t121, t120)
    t122 = load copy
    t123 = attr t119, 0 i32
    t123 = t122
    t124 = load attr
    t125 = ref raw
    t126 = cast t125 to &Array<char>
    call operator.clean(t126)
    return t124
end
fn Json.parseObject(self &Json, raw String, at &i32) Promise<Json>:
    t0 = load at
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    declare node Json
    t3 = attr node, 0 i32
    t4 = attr node, 1 i32
    t5 = attr node, 2 i32
    t6 = attr node, 3 i32
    t7 = load alloc.current
    t8 = array []
    t9 = nq t7, t8
    if:
    then t9:
        t10 = attr t6, 3 i32
        t11 = attr t10, 0 i32
        t11 = 1 i32
        t12 = attr t10, 1 i32
        t13 = cast t12 to &Maybe<&Heap>.some
        t14 = attr t13, 0 i32
        t14 = t7
    end
    t15 = attr node, 4 i32
    t16 = load alloc.current
    t17 = array []
    t18 = nq t16, t17
    if:
    then t18:
        t19 = attr t15, 3 i32
        t20 = attr t19, 0 i32
        t20 = 1 i32
        t21 = attr t19, 1 i32
        t22 = cast t21 to &Maybe<&Heap>.some
        t23 = attr t22, 0 i32
        t23 = t16
    end
    t24 = attr node, 5 i32
    t25 = load alloc.current
    t26 = array []
    t27 = nq t25, t26
    if:
    then t27:
        t28 = attr t24, 3 i32
        t29 = attr t28, 0 i32
        t29 = 1 i32
        t30 = attr t28, 1 i32
        t31 = cast t30 to &Maybe<&Heap>.some
        t32 = attr t31, 0 i32
        t32 = t25
    end
    t33 = attr node, 6 i32
    t34 = load alloc.current
    t35 = array []
    t36 = nq t34, t35
    if:
    then t36:
        t37 = attr t33, 3 i32
        t38 = attr t37, 0 i32
        t38 = 1 i32
        t39 = attr t37, 1 i32
        t40 = cast t39 to &Maybe<&Heap>.some
        t41 = attr t40, 0 i32
        t41 = t34
    end
    t42 = attr node, 7 i32
    t43 = load alloc.current
    t44 = array []
    t45 = nq t43, t44
    if:
    then t45:
        t46 = attr t42, 3 i32
        t47 = attr t46, 0 i32
        t47 = 1 i32
        t48 = attr t46, 1 i32
        t49 = cast t48 to &Maybe<&Heap>.some
        t50 = attr t49, 0 i32
        t50 = t43
    end
    t51 = call Json.object()
    node = t51
    t52 = load self
    t53 = ref t52
    t54 = ref raw
    declare copy String
    t55 = ref copy
    call operator=(t55, t54)
    t56 = load copy
    t57 = load at
    call Json.skipWs(t53, t56, t57)
    if:
        t58 = load at
        t59 = load t58
        t60 = attr raw, 1 i32
        t61 = load t60
        t62 = lt t59, t61
        t63 = attr raw, 0 i32
        t64 = load t63
        t65 = load at
        t66 = load t65
        t67 = access t64, t66
        t68 = load t67
        t69 = eq t68, 125 i8
        t70 = and t62, t69
    then t70:
        t71 = load at
        t72 = load t71
        t73 = add t72, 1 i32
        t71 = t73
        declare attr Promise<Json>
        t74 = attr attr, 0 i32
        t74 = 1 i32
        t75 = attr attr, 1 i32
        t76 = cast t75 to &Promise<Json>.ok
        t77 = ref node
        declare copy Json
        t78 = ref copy
        call operator=(t78, t77)
        t79 = load copy
        t80 = attr t76, 0 i32
        t80 = t79
        t81 = load attr
        t82 = attr node, 7 i32
        t83 = ref t82
        call operator.clean(t83)
        t84 = attr node, 6 i32
        t85 = ref t84
        call operator.clean(t85)
        t86 = attr node, 5 i32
        t87 = ref t86
        call operator.clean(t87)
        t88 = attr node, 4 i32
        t89 = ref t88
        t90 = cast t89 to &Array<char>
        call operator.clean(t90)
        t91 = attr node, 3 i32
        t92 = ref t91
        t93 = cast t92 to &Array<char>
        call operator.clean(t93)
        t94 = ref raw
        t95 = cast t94 to &Array<char>
        call operator.clean(t95)
        return t81
    end
    while:
    then 1 u1:
        t96 = load self
        t97 = ref t96
        t98 = ref raw
        declare copy String
        t99 = ref copy
        call operator=(t99, t98)
        t100 = load copy
        t101 = load at
        call Json.skipWs(t97, t100, t101)
        declare key String
        t102 = load alloc.current
        t103 = array []
        t104 = nq t102, t103
        if:
        then t104:
            t105 = attr key, 3 i32
            t106 = attr t105, 0 i32
            t106 = 1 i32
            t107 = attr t105, 1 i32
            t108 = cast t107 to &Maybe<&Heap>.some
            t109 = attr t108, 0 i32
            t109 = t102
        end
        declare match.15250 String
        t110 = load self
        t111 = ref t110
        t112 = ref raw
        declare copy String
        t113 = ref copy
        call operator=(t113, t112)
        t114 = load copy
        t115 = load at
        t116 = call Json.parseString(t111, t114, t115)
        declare parseString.value Promise<String>
        parseString.value = t116
        t117 = attr parseString.value, 0 i32
        t118 = load t117
        if:
            t119 = eq t118, 2 i32
        then t119:
            t120 = attr parseString.value, 1 i32
            t121 = cast t120 to &Promise<String>.fail
            declare e &String
            t122 = attr t121, 0 i32
            e = t122
            declare attr Promise<Json>
            t123 = attr attr, 0 i32
            t123 = 2 i32
            t124 = attr attr, 1 i32
            t125 = cast t124 to &Promise<Json>.fail
            t126 = load e
            t127 = ref t126
            declare copy String
            t128 = ref copy
            call operator=(t128, t127)
            t129 = load copy
            t130 = attr t125, 0 i32
            t130 = t129
            t131 = load attr
            t132 = attr parseString.value, 0 i32
            t133 = load t132
            if:
                t134 = eq t133, 1 i32
            then t134:
                t135 = attr parseString.value, 1 i32
                t136 = cast t135 to &Promise<String>.ok
                t137 = attr t136, 0 i32
                t138 = ref t137
                t139 = cast t138 to &Array<char>
                call operator.clean(t139)
            elif:
                t140 = eq t133, 2 i32
            then t140:
                t141 = attr parseString.value, 1 i32
                t142 = cast t141 to &Promise<String>.fail
                t143 = attr t142, 0 i32
                t144 = ref t143
                t145 = cast t144 to &Array<char>
                call operator.clean(t145)
            end
            t146 = attr node, 7 i32
            t147 = ref t146
            call operator.clean(t147)
            t148 = attr node, 6 i32
            t149 = ref t148
            call operator.clean(t149)
            t150 = attr node, 5 i32
            t151 = ref t150
            call operator.clean(t151)
            t152 = attr node, 4 i32
            t153 = ref t152
            t154 = cast t153 to &Array<char>
            call operator.clean(t154)
            t155 = attr node, 3 i32
            t156 = ref t155
            t157 = cast t156 to &Array<char>
            call operator.clean(t157)
            t158 = ref raw
            t159 = cast t158 to &Array<char>
            call operator.clean(t159)
            return t131
        elif:
            t160 = eq t118, 0 i32
        then t160:
            declare attr Promise<Json>
            t161 = attr attr, 0 i32
            t161 = 2 i32
            t162 = attr attr, 1 i32
            t163 = cast t162 to &Promise<Json>.fail
            t164 = array "json: parse pending\n"
            declare copy String
            t165 = ref copy
            call operator=(t165, t164)
            t166 = load copy
            t167 = attr t163, 0 i32
            t167 = t166
            t168 = load attr
            t169 = attr parseString.value, 0 i32
            t170 = load t169
            if:
                t171 = eq t170, 1 i32
            then t171:
                t172 = attr parseString.value, 1 i32
                t173 = cast t172 to &Promise<String>.ok
                t174 = attr t173, 0 i32
                t175 = ref t174
                t176 = cast t175 to &Array<char>
                call operator.clean(t176)
            elif:
                t177 = eq t170, 2 i32
            then t177:
                t178 = attr parseString.value, 1 i32
                t179 = cast t178 to &Promise<String>.fail
                t180 = attr t179, 0 i32
                t181 = ref t180
                t182 = cast t181 to &Array<char>
                call operator.clean(t182)
            end
            t183 = attr node, 7 i32
            t184 = ref t183
            call operator.clean(t184)
            t185 = attr node, 6 i32
            t186 = ref t185
            call operator.clean(t186)
            t187 = attr node, 5 i32
            t188 = ref t187
            call operator.clean(t188)
            t189 = attr node, 4 i32
            t190 = ref t189
            t191 = cast t190 to &Array<char>
            call operator.clean(t191)
            t192 = attr node, 3 i32
            t193 = ref t192
            t194 = cast t193 to &Array<char>
            call operator.clean(t194)
            t195 = ref raw
            t196 = cast t195 to &Array<char>
            call operator.clean(t196)
            return t168
        elif:
            t197 = eq t118, 1 i32
        then t197:
            t198 = attr parseString.value, 1 i32
            t199 = cast t198 to &Promise<String>.ok
            declare got &String
            t200 = attr t199, 0 i32
            got = t200
            t201 = load got
            t202 = ref t201
            declare copy String
            t203 = ref copy
            call operator=(t203, t202)
            t204 = load copy
            match.15250 = t204
        end
        t205 = load match.15250
        key = t205
        t206 = attr parseString.value, 0 i32
        t207 = load t206
        if:
            t208 = eq t207, 1 i32
        then t208:
            t209 = attr parseString.value, 1 i32
            t210 = cast t209 to &Promise<String>.ok
            t211 = attr t210, 0 i32
            t212 = ref t211
            t213 = cast t212 to &Array<char>
            call operator.clean(t213)
        elif:
            t214 = eq t207, 2 i32
        then t214:
            t215 = attr parseString.value, 1 i32
            t216 = cast t215 to &Promise<String>.fail
            t217 = attr t216, 0 i32
            t218 = ref t217
            t219 = cast t218 to &Array<char>
            call operator.clean(t219)
        end
        t220 = load self
        t221 = ref t220
        t222 = ref raw
        declare copy String
        t223 = ref copy
        call operator=(t223, t222)
        t224 = load copy
        t225 = load at
        call Json.skipWs(t221, t224, t225)
        if:
            t226 = load at
            t227 = load t226
            t228 = attr raw, 1 i32
            t229 = load t228
            t230 = ge t227, t229
            t231 = attr raw, 0 i32
            t232 = load t231
            t233 = load at
            t234 = load t233
            t235 = access t232, t234
            t236 = load t235
            t237 = nq t236, 58 i8
            t238 = or t230, t237
        then t238:
            declare attr Promise<Json>
            t239 = attr attr, 0 i32
            t239 = 2 i32
            t240 = attr attr, 1 i32
            t241 = cast t240 to &Promise<Json>.fail
            t242 = array "json: expected ':'\n"
            declare copy String
            t243 = ref copy
            call operator=(t243, t242)
            t244 = load copy
            t245 = attr t241, 0 i32
            t245 = t244
            t246 = load attr
            t247 = ref key
            t248 = cast t247 to &Array<char>
            call operator.clean(t248)
            t249 = attr node, 7 i32
            t250 = ref t249
            call operator.clean(t250)
            t251 = attr node, 6 i32
            t252 = ref t251
            call operator.clean(t252)
            t253 = attr node, 5 i32
            t254 = ref t253
            call operator.clean(t254)
            t255 = attr node, 4 i32
            t256 = ref t255
            t257 = cast t256 to &Array<char>
            call operator.clean(t257)
            t258 = attr node, 3 i32
            t259 = ref t258
            t260 = cast t259 to &Array<char>
            call operator.clean(t260)
            t261 = ref raw
            t262 = cast t261 to &Array<char>
            call operator.clean(t262)
            return t246
        end
        t263 = load at
        t264 = load t263
        t265 = add t264, 1 i32
        t263 = t265
        declare value Json
        t266 = attr value, 0 i32
        t267 = attr value, 1 i32
        t268 = attr value, 2 i32
        t269 = attr value, 3 i32
        t270 = load alloc.current
        t271 = array []
        t272 = nq t270, t271
        if:
        then t272:
            t273 = attr t269, 3 i32
            t274 = attr t273, 0 i32
            t274 = 1 i32
            t275 = attr t273, 1 i32
            t276 = cast t275 to &Maybe<&Heap>.some
            t277 = attr t276, 0 i32
            t277 = t270
        end
        t278 = attr value, 4 i32
        t279 = load alloc.current
        t280 = array []
        t281 = nq t279, t280
        if:
        then t281:
            t282 = attr t278, 3 i32
            t283 = attr t282, 0 i32
            t283 = 1 i32
            t284 = attr t282, 1 i32
            t285 = cast t284 to &Maybe<&Heap>.some
            t286 = attr t285, 0 i32
            t286 = t279
        end
        t287 = attr value, 5 i32
        t288 = load alloc.current
        t289 = array []
        t290 = nq t288, t289
        if:
        then t290:
            t291 = attr t287, 3 i32
            t292 = attr t291, 0 i32
            t292 = 1 i32
            t293 = attr t291, 1 i32
            t294 = cast t293 to &Maybe<&Heap>.some
            t295 = attr t294, 0 i32
            t295 = t288
        end
        t296 = attr value, 6 i32
        t297 = load alloc.current
        t298 = array []
        t299 = nq t297, t298
        if:
        then t299:
            t300 = attr t296, 3 i32
            t301 = attr t300, 0 i32
            t301 = 1 i32
            t302 = attr t300, 1 i32
            t303 = cast t302 to &Maybe<&Heap>.some
            t304 = attr t303, 0 i32
            t304 = t297
        end
        t305 = attr value, 7 i32
        t306 = load alloc.current
        t307 = array []
        t308 = nq t306, t307
        if:
        then t308:
            t309 = attr t305, 3 i32
            t310 = attr t309, 0 i32
            t310 = 1 i32
            t311 = attr t309, 1 i32
            t312 = cast t311 to &Maybe<&Heap>.some
            t313 = attr t312, 0 i32
            t313 = t306
        end
        declare match.15565 Json
        t314 = load self
        t315 = ref t314
        t316 = ref raw
        declare copy String
        t317 = ref copy
        call operator=(t317, t316)
        t318 = load copy
        t319 = load at
        t320 = call Json.parseValue(t315, t318, t319)
        declare parseValue.value Promise<Json>
        parseValue.value = t320
        t321 = attr parseValue.value, 0 i32
        t322 = load t321
        if:
            t323 = eq t322, 2 i32
        then t323:
            t324 = attr parseValue.value, 1 i32
            t325 = cast t324 to &Promise<Json>.fail
            declare e &String
            t326 = attr t325, 0 i32
            e = t326
            declare attr Promise<Json>
            t327 = attr attr, 0 i32
            t327 = 2 i32
            t328 = attr attr, 1 i32
            t329 = cast t328 to &Promise<Json>.fail
            t330 = load e
            t331 = ref t330
            declare copy String
            t332 = ref copy
            call operator=(t332, t331)
            t333 = load copy
            t334 = attr t329, 0 i32
            t334 = t333
            t335 = load attr
            t336 = attr parseValue.value, 0 i32
            t337 = load t336
            if:
                t338 = eq t337, 1 i32
            then t338:
                t339 = attr parseValue.value, 1 i32
                t340 = cast t339 to &Promise<Json>.ok
                t341 = attr t340, 0 i32
                t342 = attr t341, 7 i32
                t343 = ref t342
                call operator.clean(t343)
                t344 = attr t341, 6 i32
                t345 = ref t344
                call operator.clean(t345)
                t346 = attr t341, 5 i32
                t347 = ref t346
                call operator.clean(t347)
                t348 = attr t341, 4 i32
                t349 = ref t348
                t350 = cast t349 to &Array<char>
                call operator.clean(t350)
                t351 = attr t341, 3 i32
                t352 = ref t351
                t353 = cast t352 to &Array<char>
                call operator.clean(t353)
            elif:
                t354 = eq t337, 2 i32
            then t354:
                t355 = attr parseValue.value, 1 i32
                t356 = cast t355 to &Promise<Json>.fail
                t357 = attr t356, 0 i32
                t358 = ref t357
                t359 = cast t358 to &Array<char>
                call operator.clean(t359)
            end
            t360 = ref key
            t361 = cast t360 to &Array<char>
            call operator.clean(t361)
            t362 = attr node, 7 i32
            t363 = ref t362
            call operator.clean(t363)
            t364 = attr node, 6 i32
            t365 = ref t364
            call operator.clean(t365)
            t366 = attr node, 5 i32
            t367 = ref t366
            call operator.clean(t367)
            t368 = attr node, 4 i32
            t369 = ref t368
            t370 = cast t369 to &Array<char>
            call operator.clean(t370)
            t371 = attr node, 3 i32
            t372 = ref t371
            t373 = cast t372 to &Array<char>
            call operator.clean(t373)
            t374 = ref raw
            t375 = cast t374 to &Array<char>
            call operator.clean(t375)
            return t335
        elif:
            t376 = eq t322, 0 i32
        then t376:
            declare attr Promise<Json>
            t377 = attr attr, 0 i32
            t377 = 2 i32
            t378 = attr attr, 1 i32
            t379 = cast t378 to &Promise<Json>.fail
            t380 = array "json: parse pending\n"
            declare copy String
            t381 = ref copy
            call operator=(t381, t380)
            t382 = load copy
            t383 = attr t379, 0 i32
            t383 = t382
            t384 = load attr
            t385 = attr parseValue.value, 0 i32
            t386 = load t385
            if:
                t387 = eq t386, 1 i32
            then t387:
                t388 = attr parseValue.value, 1 i32
                t389 = cast t388 to &Promise<Json>.ok
                t390 = attr t389, 0 i32
                t391 = attr t390, 7 i32
                t392 = ref t391
                call operator.clean(t392)
                t393 = attr t390, 6 i32
                t394 = ref t393
                call operator.clean(t394)
                t395 = attr t390, 5 i32
                t396 = ref t395
                call operator.clean(t396)
                t397 = attr t390, 4 i32
                t398 = ref t397
                t399 = cast t398 to &Array<char>
                call operator.clean(t399)
                t400 = attr t390, 3 i32
                t401 = ref t400
                t402 = cast t401 to &Array<char>
                call operator.clean(t402)
            elif:
                t403 = eq t386, 2 i32
            then t403:
                t404 = attr parseValue.value, 1 i32
                t405 = cast t404 to &Promise<Json>.fail
                t406 = attr t405, 0 i32
                t407 = ref t406
                t408 = cast t407 to &Array<char>
                call operator.clean(t408)
            end
            t409 = ref key
            t410 = cast t409 to &Array<char>
            call operator.clean(t410)
            t411 = attr node, 7 i32
            t412 = ref t411
            call operator.clean(t412)
            t413 = attr node, 6 i32
            t414 = ref t413
            call operator.clean(t414)
            t415 = attr node, 5 i32
            t416 = ref t415
            call operator.clean(t416)
            t417 = attr node, 4 i32
            t418 = ref t417
            t419 = cast t418 to &Array<char>
            call operator.clean(t419)
            t420 = attr node, 3 i32
            t421 = ref t420
            t422 = cast t421 to &Array<char>
            call operator.clean(t422)
            t423 = ref raw
            t424 = cast t423 to &Array<char>
            call operator.clean(t424)
            return t384
        elif:
            t425 = eq t322, 1 i32
        then t425:
            t426 = attr parseValue.value, 1 i32
            t427 = cast t426 to &Promise<Json>.ok
            declare got &Json
            t428 = attr t427, 0 i32
            got = t428
            t429 = load got
            t430 = ref t429
            declare copy Json
            t431 = ref copy
            call operator=(t431, t430)
            t432 = load copy
            match.15565 = t432
        end
        t433 = load match.15565
        value = t433
        t434 = attr parseValue.value, 0 i32
        t435 = load t434
        if:
            t436 = eq t435, 1 i32
        then t436:
            t437 = attr parseValue.value, 1 i32
            t438 = cast t437 to &Promise<Json>.ok
            t439 = attr t438, 0 i32
            t440 = attr t439, 7 i32
            t441 = ref t440
            call operator.clean(t441)
            t442 = attr t439, 6 i32
            t443 = ref t442
            call operator.clean(t443)
            t444 = attr t439, 5 i32
            t445 = ref t444
            call operator.clean(t445)
            t446 = attr t439, 4 i32
            t447 = ref t446
            t448 = cast t447 to &Array<char>
            call operator.clean(t448)
            t449 = attr t439, 3 i32
            t450 = ref t449
            t451 = cast t450 to &Array<char>
            call operator.clean(t451)
        elif:
            t452 = eq t435, 2 i32
        then t452:
            t453 = attr parseValue.value, 1 i32
            t454 = cast t453 to &Promise<Json>.fail
            t455 = attr t454, 0 i32
            t456 = ref t455
            t457 = cast t456 to &Array<char>
            call operator.clean(t457)
        end
        t458 = ref node
        t459 = ref key
        declare copy String
        t460 = ref copy
        call operator=(t460, t459)
        t461 = load copy
        t462 = ref value
        declare copy Json
        t463 = ref copy
        call operator=(t463, t462)
        t464 = load copy
        call Json.put(t458, t461, t464)
        t465 = load self
        t466 = ref t465
        t467 = ref raw
        declare copy String
        t468 = ref copy
        call operator=(t468, t467)
        t469 = load copy
        t470 = load at
        call Json.skipWs(t466, t469, t470)
        if:
            t471 = load at
            t472 = load t471
            t473 = attr raw, 1 i32
            t474 = load t473
            t475 = lt t472, t474
            t476 = attr raw, 0 i32
            t477 = load t476
            t478 = load at
            t479 = load t478
            t480 = access t477, t479
            t481 = load t480
            t482 = eq t481, 44 i8
            t483 = and t475, t482
        then t483:
            t484 = load at
            t485 = load t484
            t486 = add t485, 1 i32
            t484 = t486
            t487 = attr value, 7 i32
            t488 = ref t487
            call operator.clean(t488)
            t489 = attr value, 6 i32
            t490 = ref t489
            call operator.clean(t490)
            t491 = attr value, 5 i32
            t492 = ref t491
            call operator.clean(t492)
            t493 = attr value, 4 i32
            t494 = ref t493
            t495 = cast t494 to &Array<char>
            call operator.clean(t495)
            t496 = attr value, 3 i32
            t497 = ref t496
            t498 = cast t497 to &Array<char>
            call operator.clean(t498)
            t499 = ref key
            t500 = cast t499 to &Array<char>
            call operator.clean(t500)
            continue
        end
        if:
            t501 = load at
            t502 = load t501
            t503 = attr raw, 1 i32
            t504 = load t503
            t505 = lt t502, t504
            t506 = attr raw, 0 i32
            t507 = load t506
            t508 = load at
            t509 = load t508
            t510 = access t507, t509
            t511 = load t510
            t512 = eq t511, 125 i8
            t513 = and t505, t512
        then t513:
            t514 = load at
            t515 = load t514
            t516 = add t515, 1 i32
            t514 = t516
            declare attr Promise<Json>
            t517 = attr attr, 0 i32
            t517 = 1 i32
            t518 = attr attr, 1 i32
            t519 = cast t518 to &Promise<Json>.ok
            t520 = ref node
            declare copy Json
            t521 = ref copy
            call operator=(t521, t520)
            t522 = load copy
            t523 = attr t519, 0 i32
            t523 = t522
            t524 = load attr
            t525 = attr value, 7 i32
            t526 = ref t525
            call operator.clean(t526)
            t527 = attr value, 6 i32
            t528 = ref t527
            call operator.clean(t528)
            t529 = attr value, 5 i32
            t530 = ref t529
            call operator.clean(t530)
            t531 = attr value, 4 i32
            t532 = ref t531
            t533 = cast t532 to &Array<char>
            call operator.clean(t533)
            t534 = attr value, 3 i32
            t535 = ref t534
            t536 = cast t535 to &Array<char>
            call operator.clean(t536)
            t537 = ref key
            t538 = cast t537 to &Array<char>
            call operator.clean(t538)
            t539 = attr node, 7 i32
            t540 = ref t539
            call operator.clean(t540)
            t541 = attr node, 6 i32
            t542 = ref t541
            call operator.clean(t542)
            t543 = attr node, 5 i32
            t544 = ref t543
            call operator.clean(t544)
            t545 = attr node, 4 i32
            t546 = ref t545
            t547 = cast t546 to &Array<char>
            call operator.clean(t547)
            t548 = attr node, 3 i32
            t549 = ref t548
            t550 = cast t549 to &Array<char>
            call operator.clean(t550)
            t551 = ref raw
            t552 = cast t551 to &Array<char>
            call operator.clean(t552)
            return t524
        end
        declare attr Promise<Json>
        t553 = attr attr, 0 i32
        t553 = 2 i32
        t554 = attr attr, 1 i32
        t555 = cast t554 to &Promise<Json>.fail
        t556 = array "json: expected '}'\n"
        declare copy String
        t557 = ref copy
        call operator=(t557, t556)
        t558 = load copy
        t559 = attr t555, 0 i32
        t559 = t558
        t560 = load attr
        t561 = attr value, 7 i32
        t562 = ref t561
        call operator.clean(t562)
        t563 = attr value, 6 i32
        t564 = ref t563
        call operator.clean(t564)
        t565 = attr value, 5 i32
        t566 = ref t565
        call operator.clean(t566)
        t567 = attr value, 4 i32
        t568 = ref t567
        t569 = cast t568 to &Array<char>
        call operator.clean(t569)
        t570 = attr value, 3 i32
        t571 = ref t570
        t572 = cast t571 to &Array<char>
        call operator.clean(t572)
        t573 = ref key
        t574 = cast t573 to &Array<char>
        call operator.clean(t574)
        t575 = attr node, 7 i32
        t576 = ref t575
        call operator.clean(t576)
        t577 = attr node, 6 i32
        t578 = ref t577
        call operator.clean(t578)
        t579 = attr node, 5 i32
        t580 = ref t579
        call operator.clean(t580)
        t581 = attr node, 4 i32
        t582 = ref t581
        t583 = cast t582 to &Array<char>
        call operator.clean(t583)
        t584 = attr node, 3 i32
        t585 = ref t584
        t586 = cast t585 to &Array<char>
        call operator.clean(t586)
        t587 = ref raw
        t588 = cast t587 to &Array<char>
        call operator.clean(t588)
        return t560
    end
    t589 = attr node, 7 i32
    t590 = ref t589
    call operator.clean(t590)
    t591 = attr node, 6 i32
    t592 = ref t591
    call operator.clean(t592)
    t593 = attr node, 5 i32
    t594 = ref t593
    call operator.clean(t594)
    t595 = attr node, 4 i32
    t596 = ref t595
    t597 = cast t596 to &Array<char>
    call operator.clean(t597)
    t598 = attr node, 3 i32
    t599 = ref t598
    t600 = cast t599 to &Array<char>
    call operator.clean(t600)
    t601 = ref raw
    t602 = cast t601 to &Array<char>
    call operator.clean(t602)
    return 0 Promise<Json>
end
fn Json.parseArray(self &Json, raw String, at &i32) Promise<Json>:
    t0 = load at
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    declare node Json
    t3 = attr node, 0 i32
    t4 = attr node, 1 i32
    t5 = attr node, 2 i32
    t6 = attr node, 3 i32
    t7 = load alloc.current
    t8 = array []
    t9 = nq t7, t8
    if:
    then t9:
        t10 = attr t6, 3 i32
        t11 = attr t10, 0 i32
        t11 = 1 i32
        t12 = attr t10, 1 i32
        t13 = cast t12 to &Maybe<&Heap>.some
        t14 = attr t13, 0 i32
        t14 = t7
    end
    t15 = attr node, 4 i32
    t16 = load alloc.current
    t17 = array []
    t18 = nq t16, t17
    if:
    then t18:
        t19 = attr t15, 3 i32
        t20 = attr t19, 0 i32
        t20 = 1 i32
        t21 = attr t19, 1 i32
        t22 = cast t21 to &Maybe<&Heap>.some
        t23 = attr t22, 0 i32
        t23 = t16
    end
    t24 = attr node, 5 i32
    t25 = load alloc.current
    t26 = array []
    t27 = nq t25, t26
    if:
    then t27:
        t28 = attr t24, 3 i32
        t29 = attr t28, 0 i32
        t29 = 1 i32
        t30 = attr t28, 1 i32
        t31 = cast t30 to &Maybe<&Heap>.some
        t32 = attr t31, 0 i32
        t32 = t25
    end
    t33 = attr node, 6 i32
    t34 = load alloc.current
    t35 = array []
    t36 = nq t34, t35
    if:
    then t36:
        t37 = attr t33, 3 i32
        t38 = attr t37, 0 i32
        t38 = 1 i32
        t39 = attr t37, 1 i32
        t40 = cast t39 to &Maybe<&Heap>.some
        t41 = attr t40, 0 i32
        t41 = t34
    end
    t42 = attr node, 7 i32
    t43 = load alloc.current
    t44 = array []
    t45 = nq t43, t44
    if:
    then t45:
        t46 = attr t42, 3 i32
        t47 = attr t46, 0 i32
        t47 = 1 i32
        t48 = attr t46, 1 i32
        t49 = cast t48 to &Maybe<&Heap>.some
        t50 = attr t49, 0 i32
        t50 = t43
    end
    t51 = call Json.array()
    node = t51
    t52 = load self
    t53 = ref t52
    t54 = ref raw
    declare copy String
    t55 = ref copy
    call operator=(t55, t54)
    t56 = load copy
    t57 = load at
    call Json.skipWs(t53, t56, t57)
    if:
        t58 = load at
        t59 = load t58
        t60 = attr raw, 1 i32
        t61 = load t60
        t62 = lt t59, t61
        t63 = attr raw, 0 i32
        t64 = load t63
        t65 = load at
        t66 = load t65
        t67 = access t64, t66
        t68 = load t67
        t69 = eq t68, 93 i8
        t70 = and t62, t69
    then t70:
        t71 = load at
        t72 = load t71
        t73 = add t72, 1 i32
        t71 = t73
        declare attr Promise<Json>
        t74 = attr attr, 0 i32
        t74 = 1 i32
        t75 = attr attr, 1 i32
        t76 = cast t75 to &Promise<Json>.ok
        t77 = ref node
        declare copy Json
        t78 = ref copy
        call operator=(t78, t77)
        t79 = load copy
        t80 = attr t76, 0 i32
        t80 = t79
        t81 = load attr
        t82 = attr node, 7 i32
        t83 = ref t82
        call operator.clean(t83)
        t84 = attr node, 6 i32
        t85 = ref t84
        call operator.clean(t85)
        t86 = attr node, 5 i32
        t87 = ref t86
        call operator.clean(t87)
        t88 = attr node, 4 i32
        t89 = ref t88
        t90 = cast t89 to &Array<char>
        call operator.clean(t90)
        t91 = attr node, 3 i32
        t92 = ref t91
        t93 = cast t92 to &Array<char>
        call operator.clean(t93)
        t94 = ref raw
        t95 = cast t94 to &Array<char>
        call operator.clean(t95)
        return t81
    end
    while:
    then 1 u1:
        declare value Json
        t96 = attr value, 0 i32
        t97 = attr value, 1 i32
        t98 = attr value, 2 i32
        t99 = attr value, 3 i32
        t100 = load alloc.current
        t101 = array []
        t102 = nq t100, t101
        if:
        then t102:
            t103 = attr t99, 3 i32
            t104 = attr t103, 0 i32
            t104 = 1 i32
            t105 = attr t103, 1 i32
            t106 = cast t105 to &Maybe<&Heap>.some
            t107 = attr t106, 0 i32
            t107 = t100
        end
        t108 = attr value, 4 i32
        t109 = load alloc.current
        t110 = array []
        t111 = nq t109, t110
        if:
        then t111:
            t112 = attr t108, 3 i32
            t113 = attr t112, 0 i32
            t113 = 1 i32
            t114 = attr t112, 1 i32
            t115 = cast t114 to &Maybe<&Heap>.some
            t116 = attr t115, 0 i32
            t116 = t109
        end
        t117 = attr value, 5 i32
        t118 = load alloc.current
        t119 = array []
        t120 = nq t118, t119
        if:
        then t120:
            t121 = attr t117, 3 i32
            t122 = attr t121, 0 i32
            t122 = 1 i32
            t123 = attr t121, 1 i32
            t124 = cast t123 to &Maybe<&Heap>.some
            t125 = attr t124, 0 i32
            t125 = t118
        end
        t126 = attr value, 6 i32
        t127 = load alloc.current
        t128 = array []
        t129 = nq t127, t128
        if:
        then t129:
            t130 = attr t126, 3 i32
            t131 = attr t130, 0 i32
            t131 = 1 i32
            t132 = attr t130, 1 i32
            t133 = cast t132 to &Maybe<&Heap>.some
            t134 = attr t133, 0 i32
            t134 = t127
        end
        t135 = attr value, 7 i32
        t136 = load alloc.current
        t137 = array []
        t138 = nq t136, t137
        if:
        then t138:
            t139 = attr t135, 3 i32
            t140 = attr t139, 0 i32
            t140 = 1 i32
            t141 = attr t139, 1 i32
            t142 = cast t141 to &Maybe<&Heap>.some
            t143 = attr t142, 0 i32
            t143 = t136
        end
        declare match.16221 Json
        t144 = load self
        t145 = ref t144
        t146 = ref raw
        declare copy String
        t147 = ref copy
        call operator=(t147, t146)
        t148 = load copy
        t149 = load at
        t150 = call Json.parseValue(t145, t148, t149)
        declare parseValue.value Promise<Json>
        parseValue.value = t150
        t151 = attr parseValue.value, 0 i32
        t152 = load t151
        if:
            t153 = eq t152, 2 i32
        then t153:
            t154 = attr parseValue.value, 1 i32
            t155 = cast t154 to &Promise<Json>.fail
            declare e &String
            t156 = attr t155, 0 i32
            e = t156
            declare attr Promise<Json>
            t157 = attr attr, 0 i32
            t157 = 2 i32
            t158 = attr attr, 1 i32
            t159 = cast t158 to &Promise<Json>.fail
            t160 = load e
            t161 = ref t160
            declare copy String
            t162 = ref copy
            call operator=(t162, t161)
            t163 = load copy
            t164 = attr t159, 0 i32
            t164 = t163
            t165 = load attr
            t166 = attr parseValue.value, 0 i32
            t167 = load t166
            if:
                t168 = eq t167, 1 i32
            then t168:
                t169 = attr parseValue.value, 1 i32
                t170 = cast t169 to &Promise<Json>.ok
                t171 = attr t170, 0 i32
                t172 = attr t171, 7 i32
                t173 = ref t172
                call operator.clean(t173)
                t174 = attr t171, 6 i32
                t175 = ref t174
                call operator.clean(t175)
                t176 = attr t171, 5 i32
                t177 = ref t176
                call operator.clean(t177)
                t178 = attr t171, 4 i32
                t179 = ref t178
                t180 = cast t179 to &Array<char>
                call operator.clean(t180)
                t181 = attr t171, 3 i32
                t182 = ref t181
                t183 = cast t182 to &Array<char>
                call operator.clean(t183)
            elif:
                t184 = eq t167, 2 i32
            then t184:
                t185 = attr parseValue.value, 1 i32
                t186 = cast t185 to &Promise<Json>.fail
                t187 = attr t186, 0 i32
                t188 = ref t187
                t189 = cast t188 to &Array<char>
                call operator.clean(t189)
            end
            t190 = attr node, 7 i32
            t191 = ref t190
            call operator.clean(t191)
            t192 = attr node, 6 i32
            t193 = ref t192
            call operator.clean(t193)
            t194 = attr node, 5 i32
            t195 = ref t194
            call operator.clean(t195)
            t196 = attr node, 4 i32
            t197 = ref t196
            t198 = cast t197 to &Array<char>
            call operator.clean(t198)
            t199 = attr node, 3 i32
            t200 = ref t199
            t201 = cast t200 to &Array<char>
            call operator.clean(t201)
            t202 = ref raw
            t203 = cast t202 to &Array<char>
            call operator.clean(t203)
            return t165
        elif:
            t204 = eq t152, 0 i32
        then t204:
            declare attr Promise<Json>
            t205 = attr attr, 0 i32
            t205 = 2 i32
            t206 = attr attr, 1 i32
            t207 = cast t206 to &Promise<Json>.fail
            t208 = array "json: parse pending\n"
            declare copy String
            t209 = ref copy
            call operator=(t209, t208)
            t210 = load copy
            t211 = attr t207, 0 i32
            t211 = t210
            t212 = load attr
            t213 = attr parseValue.value, 0 i32
            t214 = load t213
            if:
                t215 = eq t214, 1 i32
            then t215:
                t216 = attr parseValue.value, 1 i32
                t217 = cast t216 to &Promise<Json>.ok
                t218 = attr t217, 0 i32
                t219 = attr t218, 7 i32
                t220 = ref t219
                call operator.clean(t220)
                t221 = attr t218, 6 i32
                t222 = ref t221
                call operator.clean(t222)
                t223 = attr t218, 5 i32
                t224 = ref t223
                call operator.clean(t224)
                t225 = attr t218, 4 i32
                t226 = ref t225
                t227 = cast t226 to &Array<char>
                call operator.clean(t227)
                t228 = attr t218, 3 i32
                t229 = ref t228
                t230 = cast t229 to &Array<char>
                call operator.clean(t230)
            elif:
                t231 = eq t214, 2 i32
            then t231:
                t232 = attr parseValue.value, 1 i32
                t233 = cast t232 to &Promise<Json>.fail
                t234 = attr t233, 0 i32
                t235 = ref t234
                t236 = cast t235 to &Array<char>
                call operator.clean(t236)
            end
            t237 = attr node, 7 i32
            t238 = ref t237
            call operator.clean(t238)
            t239 = attr node, 6 i32
            t240 = ref t239
            call operator.clean(t240)
            t241 = attr node, 5 i32
            t242 = ref t241
            call operator.clean(t242)
            t243 = attr node, 4 i32
            t244 = ref t243
            t245 = cast t244 to &Array<char>
            call operator.clean(t245)
            t246 = attr node, 3 i32
            t247 = ref t246
            t248 = cast t247 to &Array<char>
            call operator.clean(t248)
            t249 = ref raw
            t250 = cast t249 to &Array<char>
            call operator.clean(t250)
            return t212
        elif:
            t251 = eq t152, 1 i32
        then t251:
            t252 = attr parseValue.value, 1 i32
            t253 = cast t252 to &Promise<Json>.ok
            declare got &Json
            t254 = attr t253, 0 i32
            got = t254
            t255 = load got
            t256 = ref t255
            declare copy Json
            t257 = ref copy
            call operator=(t257, t256)
            t258 = load copy
            match.16221 = t258
        end
        t259 = load match.16221
        value = t259
        t260 = attr parseValue.value, 0 i32
        t261 = load t260
        if:
            t262 = eq t261, 1 i32
        then t262:
            t263 = attr parseValue.value, 1 i32
            t264 = cast t263 to &Promise<Json>.ok
            t265 = attr t264, 0 i32
            t266 = attr t265, 7 i32
            t267 = ref t266
            call operator.clean(t267)
            t268 = attr t265, 6 i32
            t269 = ref t268
            call operator.clean(t269)
            t270 = attr t265, 5 i32
            t271 = ref t270
            call operator.clean(t271)
            t272 = attr t265, 4 i32
            t273 = ref t272
            t274 = cast t273 to &Array<char>
            call operator.clean(t274)
            t275 = attr t265, 3 i32
            t276 = ref t275
            t277 = cast t276 to &Array<char>
            call operator.clean(t277)
        elif:
            t278 = eq t261, 2 i32
        then t278:
            t279 = attr parseValue.value, 1 i32
            t280 = cast t279 to &Promise<Json>.fail
            t281 = attr t280, 0 i32
            t282 = ref t281
            t283 = cast t282 to &Array<char>
            call operator.clean(t283)
        end
        t284 = ref node
        t285 = ref value
        declare copy Json
        t286 = ref copy
        call operator=(t286, t285)
        t287 = load copy
        call Json.add(t284, t287)
        t288 = load self
        t289 = ref t288
        t290 = ref raw
        declare copy String
        t291 = ref copy
        call operator=(t291, t290)
        t292 = load copy
        t293 = load at
        call Json.skipWs(t289, t292, t293)
        if:
            t294 = load at
            t295 = load t294
            t296 = attr raw, 1 i32
            t297 = load t296
            t298 = lt t295, t297
            t299 = attr raw, 0 i32
            t300 = load t299
            t301 = load at
            t302 = load t301
            t303 = access t300, t302
            t304 = load t303
            t305 = eq t304, 44 i8
            t306 = and t298, t305
        then t306:
            t307 = load at
            t308 = load t307
            t309 = add t308, 1 i32
            t307 = t309
            t310 = attr value, 7 i32
            t311 = ref t310
            call operator.clean(t311)
            t312 = attr value, 6 i32
            t313 = ref t312
            call operator.clean(t313)
            t314 = attr value, 5 i32
            t315 = ref t314
            call operator.clean(t315)
            t316 = attr value, 4 i32
            t317 = ref t316
            t318 = cast t317 to &Array<char>
            call operator.clean(t318)
            t319 = attr value, 3 i32
            t320 = ref t319
            t321 = cast t320 to &Array<char>
            call operator.clean(t321)
            continue
        end
        if:
            t322 = load at
            t323 = load t322
            t324 = attr raw, 1 i32
            t325 = load t324
            t326 = lt t323, t325
            t327 = attr raw, 0 i32
            t328 = load t327
            t329 = load at
            t330 = load t329
            t331 = access t328, t330
            t332 = load t331
            t333 = eq t332, 93 i8
            t334 = and t326, t333
        then t334:
            t335 = load at
            t336 = load t335
            t337 = add t336, 1 i32
            t335 = t337
            declare attr Promise<Json>
            t338 = attr attr, 0 i32
            t338 = 1 i32
            t339 = attr attr, 1 i32
            t340 = cast t339 to &Promise<Json>.ok
            t341 = ref node
            declare copy Json
            t342 = ref copy
            call operator=(t342, t341)
            t343 = load copy
            t344 = attr t340, 0 i32
            t344 = t343
            t345 = load attr
            t346 = attr value, 7 i32
            t347 = ref t346
            call operator.clean(t347)
            t348 = attr value, 6 i32
            t349 = ref t348
            call operator.clean(t349)
            t350 = attr value, 5 i32
            t351 = ref t350
            call operator.clean(t351)
            t352 = attr value, 4 i32
            t353 = ref t352
            t354 = cast t353 to &Array<char>
            call operator.clean(t354)
            t355 = attr value, 3 i32
            t356 = ref t355
            t357 = cast t356 to &Array<char>
            call operator.clean(t357)
            t358 = attr node, 7 i32
            t359 = ref t358
            call operator.clean(t359)
            t360 = attr node, 6 i32
            t361 = ref t360
            call operator.clean(t361)
            t362 = attr node, 5 i32
            t363 = ref t362
            call operator.clean(t363)
            t364 = attr node, 4 i32
            t365 = ref t364
            t366 = cast t365 to &Array<char>
            call operator.clean(t366)
            t367 = attr node, 3 i32
            t368 = ref t367
            t369 = cast t368 to &Array<char>
            call operator.clean(t369)
            t370 = ref raw
            t371 = cast t370 to &Array<char>
            call operator.clean(t371)
            return t345
        end
        declare attr Promise<Json>
        t372 = attr attr, 0 i32
        t372 = 2 i32
        t373 = attr attr, 1 i32
        t374 = cast t373 to &Promise<Json>.fail
        t375 = array "json: expected ']'\n"
        declare copy String
        t376 = ref copy
        call operator=(t376, t375)
        t377 = load copy
        t378 = attr t374, 0 i32
        t378 = t377
        t379 = load attr
        t380 = attr value, 7 i32
        t381 = ref t380
        call operator.clean(t381)
        t382 = attr value, 6 i32
        t383 = ref t382
        call operator.clean(t383)
        t384 = attr value, 5 i32
        t385 = ref t384
        call operator.clean(t385)
        t386 = attr value, 4 i32
        t387 = ref t386
        t388 = cast t387 to &Array<char>
        call operator.clean(t388)
        t389 = attr value, 3 i32
        t390 = ref t389
        t391 = cast t390 to &Array<char>
        call operator.clean(t391)
        t392 = attr node, 7 i32
        t393 = ref t392
        call operator.clean(t393)
        t394 = attr node, 6 i32
        t395 = ref t394
        call operator.clean(t395)
        t396 = attr node, 5 i32
        t397 = ref t396
        call operator.clean(t397)
        t398 = attr node, 4 i32
        t399 = ref t398
        t400 = cast t399 to &Array<char>
        call operator.clean(t400)
        t401 = attr node, 3 i32
        t402 = ref t401
        t403 = cast t402 to &Array<char>
        call operator.clean(t403)
        t404 = ref raw
        t405 = cast t404 to &Array<char>
        call operator.clean(t405)
        return t379
    end
    t406 = attr node, 7 i32
    t407 = ref t406
    call operator.clean(t407)
    t408 = attr node, 6 i32
    t409 = ref t408
    call operator.clean(t409)
    t410 = attr node, 5 i32
    t411 = ref t410
    call operator.clean(t411)
    t412 = attr node, 4 i32
    t413 = ref t412
    t414 = cast t413 to &Array<char>
    call operator.clean(t414)
    t415 = attr node, 3 i32
    t416 = ref t415
    t417 = cast t416 to &Array<char>
    call operator.clean(t417)
    t418 = ref raw
    t419 = cast t418 to &Array<char>
    call operator.clean(t419)
    return 0 Promise<Json>
end
fn Json.skipWs(self &Json, raw String, at &i32) void:
    while:
        t0 = load at
        t1 = load t0
        t2 = attr raw, 1 i32
        t3 = load t2
        t4 = lt t1, t3
    then t4:
        declare c i8
        t5 = attr raw, 0 i32
        t6 = load t5
        t7 = load at
        t8 = load t7
        t9 = access t6, t8
        t10 = load t9
        c = t10
        if:
            t11 = load c
            t12 = nq t11, 32 i8
            t13 = load c
            t14 = nq t13, 9 i8
            t15 = and t12, t14
            t16 = load c
            t17 = nq t16, 10 i8
            t18 = and t15, t17
            t19 = load c
            t20 = nq t19, 13 i8
            t21 = and t18, t20
        then t21:
            t22 = ref raw
            t23 = cast t22 to &Array<char>
            call operator.clean(t23)
            return
        end
        t24 = load at
        t25 = load t24
        t26 = add t25, 1 i32
        t24 = t26
    end
    t27 = ref raw
    t28 = cast t27 to &Array<char>
    call operator.clean(t28)
    return
end
fn Json.hexVal(self &Json, c i8) i32:
    if:
        t0 = load c
        t1 = ge t0, 48 i8
        t2 = load c
        t3 = le t2, 57 i8
        t4 = and t1, t3
    then t4:
        t5 = load c
        t6 = cast t5 to i32
        t7 = cast 48 i8 to i32
        t8 = sub t6, t7
        return t8
    end
    if:
        t9 = load c
        t10 = ge t9, 97 i8
        t11 = load c
        t12 = le t11, 102 i8
        t13 = and t10, t12
    then t13:
        t14 = load c
        t15 = cast t14 to i32
        t16 = cast 97 i8 to i32
        t17 = sub t15, t16
        t18 = add t17, 10 i32
        return t18
    end
    if:
        t19 = load c
        t20 = ge t19, 65 i8
        t21 = load c
        t22 = le t21, 70 i8
        t23 = and t20, t22
    then t23:
        t24 = load c
        t25 = cast t24 to i32
        t26 = cast 65 i8 to i32
        t27 = sub t25, t26
        t28 = add t27, 10 i32
        return t28
    end
    return -1 i32
end
fn Json.parseValue(self &Json, raw String, at &i32) Promise<Json>:
    t0 = load self
    t1 = ref t0
    t2 = ref raw
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = load at
    call Json.skipWs(t1, t4, t5)
    if:
        t6 = load at
        t7 = load t6
        t8 = attr raw, 1 i32
        t9 = load t8
        t10 = ge t7, t9
    then t10:
        declare attr Promise<Json>
        t11 = attr attr, 0 i32
        t11 = 2 i32
        t12 = attr attr, 1 i32
        t13 = cast t12 to &Promise<Json>.fail
        t14 = array "json: unexpected end\n"
        declare copy String
        t15 = ref copy
        call operator=(t15, t14)
        t16 = load copy
        t17 = attr t13, 0 i32
        t17 = t16
        t18 = load attr
        t19 = ref raw
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        return t18
    end
    declare c i8
    t21 = attr raw, 0 i32
    t22 = load t21
    t23 = load at
    t24 = load t23
    t25 = access t22, t24
    t26 = load t25
    c = t26
    if:
        t27 = load c
        t28 = eq t27, 34 i8
    then t28:
        t29 = load self
        t30 = ref t29
        t31 = ref raw
        declare copy String
        t32 = ref copy
        call operator=(t32, t31)
        t33 = load copy
        t34 = load at
        t35 = call Json.parseText(t30, t33, t34)
        t36 = ref raw
        t37 = cast t36 to &Array<char>
        call operator.clean(t37)
        return t35
    end
    if:
        t38 = load c
        t39 = eq t38, 123 i8
    then t39:
        t40 = load self
        t41 = ref t40
        t42 = ref raw
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = load at
        t46 = call Json.parseObject(t41, t44, t45)
        t47 = ref raw
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        return t46
    end
    if:
        t49 = load c
        t50 = eq t49, 91 i8
    then t50:
        t51 = load self
        t52 = ref t51
        t53 = ref raw
        declare copy String
        t54 = ref copy
        call operator=(t54, t53)
        t55 = load copy
        t56 = load at
        t57 = call Json.parseArray(t52, t55, t56)
        t58 = ref raw
        t59 = cast t58 to &Array<char>
        call operator.clean(t59)
        return t57
    end
    if:
        t60 = load c
        t61 = eq t60, 116 i8
        t62 = load c
        t63 = eq t62, 102 i8
        t64 = or t61, t63
        t65 = load c
        t66 = eq t65, 110 i8
        t67 = or t64, t66
    then t67:
        t68 = load self
        t69 = ref t68
        t70 = ref raw
        declare copy String
        t71 = ref copy
        call operator=(t71, t70)
        t72 = load copy
        t73 = load at
        t74 = call Json.parseWord(t69, t72, t73)
        t75 = ref raw
        t76 = cast t75 to &Array<char>
        call operator.clean(t76)
        return t74
    end
    if:
        t77 = load c
        t78 = eq t77, 45 i8
        t79 = load c
        t80 = ge t79, 48 i8
        t81 = load c
        t82 = le t81, 57 i8
        t83 = and t80, t82
        t84 = or t78, t83
    then t84:
        t85 = load self
        t86 = ref t85
        t87 = ref raw
        declare copy String
        t88 = ref copy
        call operator=(t88, t87)
        t89 = load copy
        t90 = load at
        t91 = call Json.parseNumber(t86, t89, t90)
        t92 = ref raw
        t93 = cast t92 to &Array<char>
        call operator.clean(t93)
        return t91
    end
    declare attr Promise<Json>
    t94 = attr attr, 0 i32
    t94 = 2 i32
    t95 = attr attr, 1 i32
    t96 = cast t95 to &Promise<Json>.fail
    t97 = array "json: unexpected token\n"
    declare copy String
    t98 = ref copy
    call operator=(t98, t97)
    t99 = load copy
    t100 = attr t96, 0 i32
    t100 = t99
    t101 = load attr
    t102 = ref raw
    t103 = cast t102 to &Array<char>
    call operator.clean(t103)
    return t101
end
fn Json.parse(raw String) Promise<Json>:
    declare dummy Json
    t0 = attr dummy, 0 i32
    t1 = attr dummy, 1 i32
    t2 = attr dummy, 2 i32
    t3 = attr dummy, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr dummy, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr dummy, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr dummy, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr dummy, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    declare at i32
    at = 0 i32
    declare node Json
    t48 = attr node, 0 i32
    t49 = attr node, 1 i32
    t50 = attr node, 2 i32
    t51 = attr node, 3 i32
    t52 = load alloc.current
    t53 = array []
    t54 = nq t52, t53
    if:
    then t54:
        t55 = attr t51, 3 i32
        t56 = attr t55, 0 i32
        t56 = 1 i32
        t57 = attr t55, 1 i32
        t58 = cast t57 to &Maybe<&Heap>.some
        t59 = attr t58, 0 i32
        t59 = t52
    end
    t60 = attr node, 4 i32
    t61 = load alloc.current
    t62 = array []
    t63 = nq t61, t62
    if:
    then t63:
        t64 = attr t60, 3 i32
        t65 = attr t64, 0 i32
        t65 = 1 i32
        t66 = attr t64, 1 i32
        t67 = cast t66 to &Maybe<&Heap>.some
        t68 = attr t67, 0 i32
        t68 = t61
    end
    t69 = attr node, 5 i32
    t70 = load alloc.current
    t71 = array []
    t72 = nq t70, t71
    if:
    then t72:
        t73 = attr t69, 3 i32
        t74 = attr t73, 0 i32
        t74 = 1 i32
        t75 = attr t73, 1 i32
        t76 = cast t75 to &Maybe<&Heap>.some
        t77 = attr t76, 0 i32
        t77 = t70
    end
    t78 = attr node, 6 i32
    t79 = load alloc.current
    t80 = array []
    t81 = nq t79, t80
    if:
    then t81:
        t82 = attr t78, 3 i32
        t83 = attr t82, 0 i32
        t83 = 1 i32
        t84 = attr t82, 1 i32
        t85 = cast t84 to &Maybe<&Heap>.some
        t86 = attr t85, 0 i32
        t86 = t79
    end
    t87 = attr node, 7 i32
    t88 = load alloc.current
    t89 = array []
    t90 = nq t88, t89
    if:
    then t90:
        t91 = attr t87, 3 i32
        t92 = attr t91, 0 i32
        t92 = 1 i32
        t93 = attr t91, 1 i32
        t94 = cast t93 to &Maybe<&Heap>.some
        t95 = attr t94, 0 i32
        t95 = t88
    end
    declare match.17039 Json
    t96 = ref dummy
    t97 = ref raw
    declare copy String
    t98 = ref copy
    call operator=(t98, t97)
    t99 = load copy
    t100 = ref at
    t101 = call Json.parseValue(t96, t99, t100)
    declare parseValue.value Promise<Json>
    parseValue.value = t101
    t102 = attr parseValue.value, 0 i32
    t103 = load t102
    if:
        t104 = eq t103, 2 i32
    then t104:
        t105 = attr parseValue.value, 1 i32
        t106 = cast t105 to &Promise<Json>.fail
        declare e &String
        t107 = attr t106, 0 i32
        e = t107
        declare attr Promise<Json>
        t108 = attr attr, 0 i32
        t108 = 2 i32
        t109 = attr attr, 1 i32
        t110 = cast t109 to &Promise<Json>.fail
        t111 = load e
        t112 = ref t111
        declare copy String
        t113 = ref copy
        call operator=(t113, t112)
        t114 = load copy
        t115 = attr t110, 0 i32
        t115 = t114
        t116 = load attr
        t117 = attr parseValue.value, 0 i32
        t118 = load t117
        if:
            t119 = eq t118, 1 i32
        then t119:
            t120 = attr parseValue.value, 1 i32
            t121 = cast t120 to &Promise<Json>.ok
            t122 = attr t121, 0 i32
            t123 = attr t122, 7 i32
            t124 = ref t123
            call operator.clean(t124)
            t125 = attr t122, 6 i32
            t126 = ref t125
            call operator.clean(t126)
            t127 = attr t122, 5 i32
            t128 = ref t127
            call operator.clean(t128)
            t129 = attr t122, 4 i32
            t130 = ref t129
            t131 = cast t130 to &Array<char>
            call operator.clean(t131)
            t132 = attr t122, 3 i32
            t133 = ref t132
            t134 = cast t133 to &Array<char>
            call operator.clean(t134)
        elif:
            t135 = eq t118, 2 i32
        then t135:
            t136 = attr parseValue.value, 1 i32
            t137 = cast t136 to &Promise<Json>.fail
            t138 = attr t137, 0 i32
            t139 = ref t138
            t140 = cast t139 to &Array<char>
            call operator.clean(t140)
        end
        t141 = attr dummy, 7 i32
        t142 = ref t141
        call operator.clean(t142)
        t143 = attr dummy, 6 i32
        t144 = ref t143
        call operator.clean(t144)
        t145 = attr dummy, 5 i32
        t146 = ref t145
        call operator.clean(t146)
        t147 = attr dummy, 4 i32
        t148 = ref t147
        t149 = cast t148 to &Array<char>
        call operator.clean(t149)
        t150 = attr dummy, 3 i32
        t151 = ref t150
        t152 = cast t151 to &Array<char>
        call operator.clean(t152)
        t153 = ref raw
        t154 = cast t153 to &Array<char>
        call operator.clean(t154)
        return t116
    elif:
        t155 = eq t103, 0 i32
    then t155:
        declare attr Promise<Json>
        t156 = attr attr, 0 i32
        t156 = 2 i32
        t157 = attr attr, 1 i32
        t158 = cast t157 to &Promise<Json>.fail
        t159 = array "json: parse pending\n"
        declare copy String
        t160 = ref copy
        call operator=(t160, t159)
        t161 = load copy
        t162 = attr t158, 0 i32
        t162 = t161
        t163 = load attr
        t164 = attr parseValue.value, 0 i32
        t165 = load t164
        if:
            t166 = eq t165, 1 i32
        then t166:
            t167 = attr parseValue.value, 1 i32
            t168 = cast t167 to &Promise<Json>.ok
            t169 = attr t168, 0 i32
            t170 = attr t169, 7 i32
            t171 = ref t170
            call operator.clean(t171)
            t172 = attr t169, 6 i32
            t173 = ref t172
            call operator.clean(t173)
            t174 = attr t169, 5 i32
            t175 = ref t174
            call operator.clean(t175)
            t176 = attr t169, 4 i32
            t177 = ref t176
            t178 = cast t177 to &Array<char>
            call operator.clean(t178)
            t179 = attr t169, 3 i32
            t180 = ref t179
            t181 = cast t180 to &Array<char>
            call operator.clean(t181)
        elif:
            t182 = eq t165, 2 i32
        then t182:
            t183 = attr parseValue.value, 1 i32
            t184 = cast t183 to &Promise<Json>.fail
            t185 = attr t184, 0 i32
            t186 = ref t185
            t187 = cast t186 to &Array<char>
            call operator.clean(t187)
        end
        t188 = attr dummy, 7 i32
        t189 = ref t188
        call operator.clean(t189)
        t190 = attr dummy, 6 i32
        t191 = ref t190
        call operator.clean(t191)
        t192 = attr dummy, 5 i32
        t193 = ref t192
        call operator.clean(t193)
        t194 = attr dummy, 4 i32
        t195 = ref t194
        t196 = cast t195 to &Array<char>
        call operator.clean(t196)
        t197 = attr dummy, 3 i32
        t198 = ref t197
        t199 = cast t198 to &Array<char>
        call operator.clean(t199)
        t200 = ref raw
        t201 = cast t200 to &Array<char>
        call operator.clean(t201)
        return t163
    elif:
        t202 = eq t103, 1 i32
    then t202:
        t203 = attr parseValue.value, 1 i32
        t204 = cast t203 to &Promise<Json>.ok
        declare got &Json
        t205 = attr t204, 0 i32
        got = t205
        t206 = load got
        t207 = ref t206
        declare copy Json
        t208 = ref copy
        call operator=(t208, t207)
        t209 = load copy
        match.17039 = t209
    end
    t210 = load match.17039
    node = t210
    t211 = attr parseValue.value, 0 i32
    t212 = load t211
    if:
        t213 = eq t212, 1 i32
    then t213:
        t214 = attr parseValue.value, 1 i32
        t215 = cast t214 to &Promise<Json>.ok
        t216 = attr t215, 0 i32
        t217 = attr t216, 7 i32
        t218 = ref t217
        call operator.clean(t218)
        t219 = attr t216, 6 i32
        t220 = ref t219
        call operator.clean(t220)
        t221 = attr t216, 5 i32
        t222 = ref t221
        call operator.clean(t222)
        t223 = attr t216, 4 i32
        t224 = ref t223
        t225 = cast t224 to &Array<char>
        call operator.clean(t225)
        t226 = attr t216, 3 i32
        t227 = ref t226
        t228 = cast t227 to &Array<char>
        call operator.clean(t228)
    elif:
        t229 = eq t212, 2 i32
    then t229:
        t230 = attr parseValue.value, 1 i32
        t231 = cast t230 to &Promise<Json>.fail
        t232 = attr t231, 0 i32
        t233 = ref t232
        t234 = cast t233 to &Array<char>
        call operator.clean(t234)
    end
    t235 = ref dummy
    t236 = ref raw
    declare copy String
    t237 = ref copy
    call operator=(t237, t236)
    t238 = load copy
    t239 = ref at
    call Json.skipWs(t235, t238, t239)
    if:
        t240 = load at
        t241 = attr raw, 1 i32
        t242 = load t241
        t243 = nq t240, t242
    then t243:
        declare attr Promise<Json>
        t244 = attr attr, 0 i32
        t244 = 2 i32
        t245 = attr attr, 1 i32
        t246 = cast t245 to &Promise<Json>.fail
        t247 = array "json: trailing text\n"
        declare copy String
        t248 = ref copy
        call operator=(t248, t247)
        t249 = load copy
        t250 = attr t246, 0 i32
        t250 = t249
        t251 = load attr
        t252 = attr node, 7 i32
        t253 = ref t252
        call operator.clean(t253)
        t254 = attr node, 6 i32
        t255 = ref t254
        call operator.clean(t255)
        t256 = attr node, 5 i32
        t257 = ref t256
        call operator.clean(t257)
        t258 = attr node, 4 i32
        t259 = ref t258
        t260 = cast t259 to &Array<char>
        call operator.clean(t260)
        t261 = attr node, 3 i32
        t262 = ref t261
        t263 = cast t262 to &Array<char>
        call operator.clean(t263)
        t264 = attr dummy, 7 i32
        t265 = ref t264
        call operator.clean(t265)
        t266 = attr dummy, 6 i32
        t267 = ref t266
        call operator.clean(t267)
        t268 = attr dummy, 5 i32
        t269 = ref t268
        call operator.clean(t269)
        t270 = attr dummy, 4 i32
        t271 = ref t270
        t272 = cast t271 to &Array<char>
        call operator.clean(t272)
        t273 = attr dummy, 3 i32
        t274 = ref t273
        t275 = cast t274 to &Array<char>
        call operator.clean(t275)
        t276 = ref raw
        t277 = cast t276 to &Array<char>
        call operator.clean(t277)
        return t251
    end
    declare attr Promise<Json>
    t278 = attr attr, 0 i32
    t278 = 1 i32
    t279 = attr attr, 1 i32
    t280 = cast t279 to &Promise<Json>.ok
    t281 = ref node
    declare copy Json
    t282 = ref copy
    call operator=(t282, t281)
    t283 = load copy
    t284 = attr t280, 0 i32
    t284 = t283
    t285 = load attr
    t286 = attr node, 7 i32
    t287 = ref t286
    call operator.clean(t287)
    t288 = attr node, 6 i32
    t289 = ref t288
    call operator.clean(t289)
    t290 = attr node, 5 i32
    t291 = ref t290
    call operator.clean(t291)
    t292 = attr node, 4 i32
    t293 = ref t292
    t294 = cast t293 to &Array<char>
    call operator.clean(t294)
    t295 = attr node, 3 i32
    t296 = ref t295
    t297 = cast t296 to &Array<char>
    call operator.clean(t297)
    t298 = attr dummy, 7 i32
    t299 = ref t298
    call operator.clean(t299)
    t300 = attr dummy, 6 i32
    t301 = ref t300
    call operator.clean(t301)
    t302 = attr dummy, 5 i32
    t303 = ref t302
    call operator.clean(t303)
    t304 = attr dummy, 4 i32
    t305 = ref t304
    t306 = cast t305 to &Array<char>
    call operator.clean(t306)
    t307 = attr dummy, 3 i32
    t308 = ref t307
    t309 = cast t308 to &Array<char>
    call operator.clean(t309)
    t310 = ref raw
    t311 = cast t310 to &Array<char>
    call operator.clean(t311)
    return t285
end
fn operator=(left &Json, right &Json) void:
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
    t14 = load t13
    t11 = t14
    t15 = load left
    t16 = attr t15, 3 i32
    t17 = load right
    t18 = attr t17, 3 i32
    t19 = ref t18
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = load left
    t23 = attr t22, 3 i32
    t24 = ref t23
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t16 = t21
    t26 = load left
    t27 = attr t26, 4 i32
    t28 = load right
    t29 = attr t28, 4 i32
    t30 = ref t29
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = load left
    t34 = attr t33, 4 i32
    t35 = ref t34
    t36 = cast t35 to &Array<char>
    call operator.clean(t36)
    t27 = t32
    t37 = load left
    t38 = attr t37, 5 i32
    t39 = load right
    t40 = attr t39, 5 i32
    t41 = ref t40
    declare copy Array<Json>
    t42 = ref copy
    call operator=(t42, t41)
    t43 = load copy
    t44 = load left
    t45 = attr t44, 5 i32
    t46 = ref t45
    call operator.clean(t46)
    t38 = t43
    t47 = load left
    t48 = attr t47, 6 i32
    t49 = load right
    t50 = attr t49, 6 i32
    t51 = ref t50
    declare copy Array<String>
    t52 = ref copy
    call operator=(t52, t51)
    t53 = load copy
    t54 = load left
    t55 = attr t54, 6 i32
    t56 = ref t55
    call operator.clean(t56)
    t48 = t53
    t57 = load left
    t58 = attr t57, 7 i32
    t59 = load right
    t60 = attr t59, 7 i32
    t61 = ref t60
    declare copy Array<Json>
    t62 = ref copy
    call operator=(t62, t61)
    t63 = load copy
    t64 = load left
    t65 = attr t64, 7 i32
    t66 = ref t65
    call operator.clean(t66)
    t58 = t63
    return
end
fn byteAt(text &String, i i32) i8:
    if:
        t0 = load i
        t1 = lt t0, 0 i32
        t2 = load i
        t3 = load text
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = ge t2, t5
        t7 = or t1, t6
    then t7:
        t8 = cast 0 i32 to i8
        return t8
    end
    t9 = load text
    t10 = attr t9, 0 i32
    t11 = load t10
    t12 = load i
    t13 = access t11, t12
    t14 = load t13
    return t14
end
fn headerKey(name String) String:
    t0 = ref name
    t1 = call String.trim(t0)
    declare trim.value String
    trim.value = t1
    t2 = ref trim.value
    t3 = call String.lower(t2)
    t4 = ref trim.value
    t5 = cast t4 to &Array<char>
    call operator.clean(t5)
    t6 = ref name
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t3
end
fn headerGet(bag &Map<String,String>, name String) String:
    declare match.18445 String
    t0 = load bag
    t1 = ref t0
    t2 = ref name
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call headerKey(t4)
    t6 = call Map<String,String>.get(t1, t5)
    declare get.value Maybe<String>
    get.value = t6
    t7 = attr get.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = array ""
        declare copy String
        t11 = ref copy
        call operator=(t11, t10)
        t12 = load copy
        match.18445 = t12
    elif:
        t13 = eq t8, 1 i32
    then t13:
        t14 = attr get.value, 1 i32
        t15 = cast t14 to &Maybe<String>.some
        declare __coalesce0 &String
        t16 = attr t15, 0 i32
        __coalesce0 = t16
        t17 = load __coalesce0
        t18 = ref t17
        declare copy String
        t19 = ref copy
        call operator=(t19, t18)
        t20 = load copy
        match.18445 = t20
    end
    t21 = load match.18445
    t22 = attr get.value, 0 i32
    t23 = load t22
    if:
        t24 = eq t23, 1 i32
    then t24:
        t25 = attr get.value, 1 i32
        t26 = cast t25 to &Maybe<String>.some
        t27 = attr t26, 0 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
    end
    t30 = ref name
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t21
end
fn headerAdd(bag &Map<String,String>, name String, value String) void:
    declare key String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr key, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = ref name
    declare copy String
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    t11 = call headerKey(t10)
    key = t11
    if:
        t12 = attr key, 1 i32
        t13 = load t12
        t14 = eq t13, 0 i32
    then t14:
        t15 = ref key
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        t17 = ref value
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
        t19 = ref name
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        return
    end
    if:
        t21 = load bag
        t22 = ref t21
        t23 = ref key
        declare copy String
        t24 = ref copy
        call operator=(t24, t23)
        t25 = load copy
        t26 = call Map<String,String>.contains(t22, t25)
    then t26:
        declare prev String
        t27 = load alloc.current
        t28 = array []
        t29 = nq t27, t28
        if:
        then t29:
            t30 = attr prev, 3 i32
            t31 = attr t30, 0 i32
            t31 = 1 i32
            t32 = attr t30, 1 i32
            t33 = cast t32 to &Maybe<&Heap>.some
            t34 = attr t33, 0 i32
            t34 = t27
        end
        declare match.18641 String
        t35 = load bag
        t36 = ref t35
        t37 = ref key
        declare copy String
        t38 = ref copy
        call operator=(t38, t37)
        t39 = load copy
        t40 = call Map<String,String>.get(t36, t39)
        declare get.value Maybe<String>
        get.value = t40
        t41 = attr get.value, 0 i32
        t42 = load t41
        if:
            t43 = eq t42, 0 i32
        then t43:
            t44 = array ""
            declare copy String
            t45 = ref copy
            call operator=(t45, t44)
            t46 = load copy
            match.18641 = t46
        elif:
            t47 = eq t42, 1 i32
        then t47:
            t48 = attr get.value, 1 i32
            t49 = cast t48 to &Maybe<String>.some
            declare __coalesce0 &String
            t50 = attr t49, 0 i32
            __coalesce0 = t50
            t51 = load __coalesce0
            t52 = ref t51
            declare copy String
            t53 = ref copy
            call operator=(t53, t52)
            t54 = load copy
            match.18641 = t54
        end
        t55 = load match.18641
        prev = t55
        t56 = attr get.value, 0 i32
        t57 = load t56
        if:
            t58 = eq t57, 1 i32
        then t58:
            t59 = attr get.value, 1 i32
            t60 = cast t59 to &Maybe<String>.some
            t61 = attr t60, 0 i32
            t62 = ref t61
            t63 = cast t62 to &Array<char>
            call operator.clean(t63)
        end
        if:
            t64 = ref key
            t65 = array "cookie"
            t66 = call operator==(t64, t65)
        then t66:
            t67 = load bag
            t68 = ref t67
            t69 = ref key
            declare copy String
            t70 = ref copy
            call operator=(t70, t69)
            t71 = load copy
            t72 = array ""
            t73 = ref prev
            t74 = call operator$(t73)
            t75 = array "; "
            t76 = ref value
            t77 = call operator$(t76)
            t78 = array ""
            t79 = format "%s%s%s%s%s", t72, t74, t75, t77, t78
            declare copy String
            t80 = ref copy
            call operator=(t80, t79)
            t81 = load copy
            call Map<String,String>.put(t68, t71, t81)
            free t79
        else:
            t82 = load bag
            t83 = ref t82
            t84 = ref key
            declare copy String
            t85 = ref copy
            call operator=(t85, t84)
            t86 = load copy
            t87 = array ""
            t88 = ref prev
            t89 = call operator$(t88)
            t90 = array ", "
            t91 = ref value
            t92 = call operator$(t91)
            t93 = array ""
            t94 = format "%s%s%s%s%s", t87, t89, t90, t92, t93
            declare copy String
            t95 = ref copy
            call operator=(t95, t94)
            t96 = load copy
            call Map<String,String>.put(t83, t86, t96)
            free t94
        end
        t97 = ref prev
        t98 = cast t97 to &Array<char>
        call operator.clean(t98)
    else:
        t99 = load bag
        t100 = ref t99
        t101 = ref key
        declare copy String
        t102 = ref copy
        call operator=(t102, t101)
        t103 = load copy
        t104 = ref value
        declare copy String
        t105 = ref copy
        call operator=(t105, t104)
        t106 = load copy
        call Map<String,String>.put(t100, t103, t106)
    end
    t107 = ref key
    t108 = cast t107 to &Array<char>
    call operator.clean(t108)
    t109 = ref value
    t110 = cast t109 to &Array<char>
    call operator.clean(t110)
    t111 = ref name
    t112 = cast t111 to &Array<char>
    call operator.clean(t112)
    return
end
fn hexNibble(c i8) i32:
    if:
        t0 = load c
        t1 = ge t0, 48 i8
        t2 = load c
        t3 = le t2, 57 i8
        t4 = and t1, t3
    then t4:
        t5 = load c
        t6 = cast t5 to i32
        t7 = cast 48 i8 to i32
        t8 = sub t6, t7
        return t8
    end
    if:
        t9 = load c
        t10 = ge t9, 97 i8
        t11 = load c
        t12 = le t11, 102 i8
        t13 = and t10, t12
    then t13:
        t14 = load c
        t15 = cast t14 to i32
        t16 = cast 97 i8 to i32
        t17 = sub t15, t16
        t18 = add t17, 10 i32
        return t18
    end
    if:
        t19 = load c
        t20 = ge t19, 65 i8
        t21 = load c
        t22 = le t21, 70 i8
        t23 = and t20, t22
    then t23:
        t24 = load c
        t25 = cast t24 to i32
        t26 = cast 65 i8 to i32
        t27 = sub t25, t26
        t28 = add t27, 10 i32
        return t28
    end
    return -1 i32
end
fn urlDecode(text String) String:
    declare out String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr out, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = attr text, 1 i32
        t10 = load t9
        t11 = lt t8, t10
    then t11:
        declare c i8
        t12 = attr text, 0 i32
        t13 = load t12
        t14 = load i
        t15 = access t13, t14
        t16 = load t15
        c = t16
        if:
            t17 = load c
            t18 = eq t17, 43 i8
        then t18:
            t19 = ref out
            call String.push(t19, 32 i8)
        elif:
            t20 = load c
            t21 = eq t20, 37 i8
            t22 = load i
            t23 = add t22, 2 i32
            t24 = attr text, 1 i32
            t25 = load t24
            t26 = lt t23, t25
            t27 = and t21, t26
        then t27:
            declare hi i32
            t28 = attr text, 0 i32
            t29 = load t28
            t30 = load i
            t31 = add t30, 1 i32
            t32 = access t29, t31
            t33 = load t32
            t34 = call hexNibble(t33)
            hi = t34
            declare lo i32
            t35 = attr text, 0 i32
            t36 = load t35
            t37 = load i
            t38 = add t37, 2 i32
            t39 = access t36, t38
            t40 = load t39
            t41 = call hexNibble(t40)
            lo = t41
            if:
                t42 = load hi
                t43 = ge t42, 0 i32
                t44 = load lo
                t45 = ge t44, 0 i32
                t46 = and t43, t45
            then t46:
                t47 = ref out
                t48 = load hi
                t49 = shl t48, 4 i32
                t50 = load lo
                t51 = add t49, t50
                t52 = cast t51 to i8
                call String.push(t47, t52)
                t53 = load i
                t54 = add t53, 2 i32
                i = t54
            else:
                t55 = ref out
                t56 = load c
                call String.push(t55, t56)
            end
        else:
            t57 = ref out
            t58 = load c
            call String.push(t57, t58)
        end
        t59 = load i
        t60 = add t59, 1 i32
        i = t60
    end
    t61 = load out
    t62 = ref text
    t63 = cast t62 to &Array<char>
    call operator.clean(t63)
    return t61
end
fn readQuery(path String) Map<String,String>:
    declare bag Map<String,String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr bag, 9 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = attr bag, 0 i32
    t9 = load alloc.current
    t10 = array []
    t11 = nq t9, t10
    if:
    then t11:
        t12 = attr t8, 3 i32
        t13 = attr t12, 0 i32
        t13 = 1 i32
        t14 = attr t12, 1 i32
        t15 = cast t14 to &Maybe<&Heap>.some
        t16 = attr t15, 0 i32
        t16 = t9
    end
    t17 = attr bag, 1 i32
    t18 = load alloc.current
    t19 = array []
    t20 = nq t18, t19
    if:
    then t20:
        t21 = attr t17, 3 i32
        t22 = attr t21, 0 i32
        t22 = 1 i32
        t23 = attr t21, 1 i32
        t24 = cast t23 to &Maybe<&Heap>.some
        t25 = attr t24, 0 i32
        t25 = t18
    end
    t26 = attr bag, 2 i32
    t27 = attr bag, 3 i32
    t28 = attr bag, 4 i32
    t29 = attr bag, 5 i32
    t30 = attr bag, 6 i32
    t31 = attr bag, 7 i32
    t32 = attr bag, 8 i32
    t33 = load alloc.current
    t34 = array []
    t35 = nq t33, t34
    if:
    then t35:
        t36 = attr t32, 3 i32
        t37 = attr t36, 0 i32
        t37 = 1 i32
        t38 = attr t36, 1 i32
        t39 = cast t38 to &Maybe<&Heap>.some
        t40 = attr t39, 0 i32
        t40 = t33
    end
    t41 = attr bag, 9 i32
    t42 = call Map<String,String>.new()
    bag = t42
    declare q i32
    t43 = ref path
    t44 = array "?"
    t45 = call String.find(t43, t44)
    q = t45
    if:
        t46 = load q
        t47 = lt t46, 0 i32
    then t47:
        t48 = load bag
        t49 = ref path
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        return t48
    end
    declare raw String
    t51 = load alloc.current
    t52 = array []
    t53 = nq t51, t52
    if:
    then t53:
        t54 = attr raw, 3 i32
        t55 = attr t54, 0 i32
        t55 = 1 i32
        t56 = attr t54, 1 i32
        t57 = cast t56 to &Maybe<&Heap>.some
        t58 = attr t57, 0 i32
        t58 = t51
    end
    t59 = ref path
    t60 = load q
    t61 = add t60, 1 i32
    t62 = attr path, 1 i32
    t63 = load t62
    t64 = load q
    t65 = sub t63, t64
    t66 = sub t65, 1 i32
    t67 = call String.substr(t59, t61, t66)
    raw = t67
    declare hash i32
    t68 = ref raw
    t69 = array "#"
    t70 = call String.find(t68, t69)
    hash = t70
    if:
        t71 = load hash
        t72 = ge t71, 0 i32
    then t72:
        t73 = ref raw
        t74 = load hash
        t75 = call String.substr(t73, 0 i32, t74)
        t76 = ref raw
        t77 = cast t76 to &Array<char>
        call operator.clean(t77)
        raw = t75
    end
    declare i i32
    i = 0 i32
    while:
        t78 = load i
        t79 = attr raw, 1 i32
        t80 = load t79
        t81 = le t78, t80
    then t81:
        declare start i32
        t82 = load i
        start = t82
        while:
            t83 = load i
            t84 = attr raw, 1 i32
            t85 = load t84
            t86 = lt t83, t85
            t87 = ref raw
            t88 = load i
            t89 = call byteAt(t87, t88)
            t90 = nq t89, 38 i8
            t91 = and t86, t90
        then t91:
            t92 = load i
            t93 = add t92, 1 i32
            i = t93
        end
        declare part String
        t94 = load alloc.current
        t95 = array []
        t96 = nq t94, t95
        if:
        then t96:
            t97 = attr part, 3 i32
            t98 = attr t97, 0 i32
            t98 = 1 i32
            t99 = attr t97, 1 i32
            t100 = cast t99 to &Maybe<&Heap>.some
            t101 = attr t100, 0 i32
            t101 = t94
        end
        t102 = ref raw
        t103 = load start
        t104 = load i
        t105 = load start
        t106 = sub t104, t105
        t107 = call String.substr(t102, t103, t106)
        part = t107
        if:
            t108 = attr part, 1 i32
            t109 = load t108
            t110 = gt t109, 0 i32
        then t110:
            declare eq i32
            t111 = ref part
            t112 = array "="
            t113 = call String.find(t111, t112)
            eq = t113
            if:
                t114 = load eq
                t115 = lt t114, 0 i32
            then t115:
                t116 = ref bag
                t117 = ref part
                declare copy String
                t118 = ref copy
                call operator=(t118, t117)
                t119 = load copy
                t120 = call urlDecode(t119)
                t121 = array ""
                declare copy String
                t122 = ref copy
                call operator=(t122, t121)
                t123 = load copy
                call Map<String,String>.put(t116, t120, t123)
            else:
                declare key String
                t124 = load alloc.current
                t125 = array []
                t126 = nq t124, t125
                if:
                then t126:
                    t127 = attr key, 3 i32
                    t128 = attr t127, 0 i32
                    t128 = 1 i32
                    t129 = attr t127, 1 i32
                    t130 = cast t129 to &Maybe<&Heap>.some
                    t131 = attr t130, 0 i32
                    t131 = t124
                end
                t132 = ref part
                t133 = load eq
                t134 = call String.substr(t132, 0 i32, t133)
                t135 = call urlDecode(t134)
                key = t135
                declare value String
                t136 = load alloc.current
                t137 = array []
                t138 = nq t136, t137
                if:
                then t138:
                    t139 = attr value, 3 i32
                    t140 = attr t139, 0 i32
                    t140 = 1 i32
                    t141 = attr t139, 1 i32
                    t142 = cast t141 to &Maybe<&Heap>.some
                    t143 = attr t142, 0 i32
                    t143 = t136
                end
                t144 = ref part
                t145 = load eq
                t146 = add t145, 1 i32
                t147 = attr part, 1 i32
                t148 = load t147
                t149 = load eq
                t150 = sub t148, t149
                t151 = sub t150, 1 i32
                t152 = call String.substr(t144, t146, t151)
                t153 = call urlDecode(t152)
                value = t153
                if:
                    t154 = attr key, 1 i32
                    t155 = load t154
                    t156 = gt t155, 0 i32
                then t156:
                    t157 = ref bag
                    t158 = ref key
                    declare copy String
                    t159 = ref copy
                    call operator=(t159, t158)
                    t160 = load copy
                    t161 = ref value
                    declare copy String
                    t162 = ref copy
                    call operator=(t162, t161)
                    t163 = load copy
                    call Map<String,String>.put(t157, t160, t163)
                end
                t164 = ref value
                t165 = cast t164 to &Array<char>
                call operator.clean(t165)
                t166 = ref key
                t167 = cast t166 to &Array<char>
                call operator.clean(t167)
            end
        end
        t168 = load i
        t169 = add t168, 1 i32
        i = t169
        t170 = ref part
        t171 = cast t170 to &Array<char>
        call operator.clean(t171)
    end
    t172 = load bag
    t173 = ref raw
    t174 = cast t173 to &Array<char>
    call operator.clean(t174)
    t175 = ref path
    t176 = cast t175 to &Array<char>
    call operator.clean(t176)
    return t172
end
fn Response.status(code i32) Response:
    declare heads Map<String,String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr heads, 9 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = attr heads, 0 i32
    t9 = load alloc.current
    t10 = array []
    t11 = nq t9, t10
    if:
    then t11:
        t12 = attr t8, 3 i32
        t13 = attr t12, 0 i32
        t13 = 1 i32
        t14 = attr t12, 1 i32
        t15 = cast t14 to &Maybe<&Heap>.some
        t16 = attr t15, 0 i32
        t16 = t9
    end
    t17 = attr heads, 1 i32
    t18 = load alloc.current
    t19 = array []
    t20 = nq t18, t19
    if:
    then t20:
        t21 = attr t17, 3 i32
        t22 = attr t21, 0 i32
        t22 = 1 i32
        t23 = attr t21, 1 i32
        t24 = cast t23 to &Maybe<&Heap>.some
        t25 = attr t24, 0 i32
        t25 = t18
    end
    t26 = attr heads, 2 i32
    t27 = attr heads, 3 i32
    t28 = attr heads, 4 i32
    t29 = attr heads, 5 i32
    t30 = attr heads, 6 i32
    t31 = attr heads, 7 i32
    t32 = attr heads, 8 i32
    t33 = load alloc.current
    t34 = array []
    t35 = nq t33, t34
    if:
    then t35:
        t36 = attr t32, 3 i32
        t37 = attr t36, 0 i32
        t37 = 1 i32
        t38 = attr t36, 1 i32
        t39 = cast t38 to &Maybe<&Heap>.some
        t40 = attr t39, 0 i32
        t40 = t33
    end
    t41 = attr heads, 9 i32
    t42 = call Map<String,String>.new()
    heads = t42
    declare jars Array<String>
    t43 = load alloc.current
    t44 = array []
    t45 = nq t43, t44
    if:
    then t45:
        t46 = attr jars, 3 i32
        t47 = attr t46, 0 i32
        t47 = 1 i32
        t48 = attr t46, 1 i32
        t49 = cast t48 to &Maybe<&Heap>.some
        t50 = attr t49, 0 i32
        t50 = t43
    end
    declare attr Response
    t51 = load code
    t52 = attr attr, 0 i32
    t52 = t51
    t53 = attr attr, 1 i32
    t53 = 1 i32
    t54 = array ""
    declare copy String
    t55 = ref copy
    call operator=(t55, t54)
    t56 = load copy
    t57 = attr attr, 2 i32
    t57 = t56
    t58 = ref heads
    declare copy Map<String,String>
    t59 = ref copy
    call operator=(t59, t58)
    t60 = load copy
    t61 = attr attr, 3 i32
    t61 = t60
    t62 = ref jars
    declare copy Array<String>
    t63 = ref copy
    call operator=(t63, t62)
    t64 = load copy
    t65 = attr attr, 4 i32
    t65 = t64
    t66 = attr attr, 5 i32
    t66 = 0 u1
    t67 = attr attr, 6 i32
    t67 = 0 u1
    t68 = load attr
    t69 = ref jars
    call operator.clean(t69)
    t70 = ref heads
    call operator.clean(t70)
    t71 = attr heads, 8 i32
    t72 = ref t71
    call operator.clean(t72)
    t73 = attr heads, 1 i32
    t74 = ref t73
    t75 = cast t74 to &Array<char>
    call operator.clean(t75)
    t76 = attr heads, 0 i32
    t77 = ref t76
    t78 = cast t77 to &Array<char>
    call operator.clean(t78)
    return t68
end
fn Response.ok() Response:
    t0 = call Response.status(200 i32)
    return t0
end
fn Response.created() Response:
    t0 = call Response.status(201 i32)
    return t0
end
fn Response.badRequest() Response:
    t0 = call Response.status(400 i32)
    return t0
end
fn Response.notFound() Response:
    t0 = call Response.status(404 i32)
    return t0
end
fn Response.writeJson(self &Response, body String) Response:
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
fn Response.json(self &Response, node Json) Response:
    t0 = load self
    t1 = ref t0
    t2 = ref node
    t3 = call Json.encode(t2)
    t4 = call Response.writeJson(t1, t3)
    t5 = attr node, 7 i32
    t6 = ref t5
    call operator.clean(t6)
    t7 = attr node, 6 i32
    t8 = ref t7
    call operator.clean(t8)
    t9 = attr node, 5 i32
    t10 = ref t9
    call operator.clean(t10)
    t11 = attr node, 4 i32
    t12 = ref t11
    t13 = cast t12 to &Array<char>
    call operator.clean(t13)
    t14 = attr node, 3 i32
    t15 = ref t14
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t4
end
fn Request.parse(raw String, socket Socket) Promise<Http::Request>:
    declare end i32
    t0 = ref raw
    t1 = array "\n"
    t2 = call String.find(t0, t1)
    end = t2
    if:
        t3 = load end
        t4 = lt t3, 0 i32
    then t4:
        declare attr Promise<Http::Request>
        t5 = attr attr, 0 i32
        t5 = 2 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Promise<Http::Request>.fail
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
    declare sp1 i32
    sp1 = -1 i32
    declare i i32
    i = 0 i32
    while:
        t15 = load i
        t16 = load end
        t17 = lt t15, t16
    then t17:
        if:
            t18 = attr raw, 0 i32
            t19 = load t18
            t20 = load i
            t21 = access t19, t20
            t22 = load t21
            t23 = eq t22, 32 i8
        then t23:
            t24 = load i
            sp1 = t24
            break
        end
        t25 = load i
        t26 = add t25, 1 i32
        i = t26
    end
    if:
        t27 = load sp1
        t28 = lt t27, 0 i32
    then t28:
        declare attr Promise<Http::Request>
        t29 = attr attr, 0 i32
        t29 = 2 i32
        t30 = attr attr, 1 i32
        t31 = cast t30 to &Promise<Http::Request>.fail
        t32 = array "http: missing method\n"
        declare copy String
        t33 = ref copy
        call operator=(t33, t32)
        t34 = load copy
        t35 = attr t31, 0 i32
        t35 = t34
        t36 = load attr
        t37 = ref raw
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return t36
    end
    declare sp2 i32
    sp2 = -1 i32
    t39 = load sp1
    t40 = add t39, 1 i32
    i = t40
    while:
        t41 = load i
        t42 = load end
        t43 = lt t41, t42
    then t43:
        if:
            t44 = attr raw, 0 i32
            t45 = load t44
            t46 = load i
            t47 = access t45, t46
            t48 = load t47
            t49 = eq t48, 32 i8
        then t49:
            t50 = load i
            sp2 = t50
            break
        end
        t51 = load i
        t52 = add t51, 1 i32
        i = t52
    end
    if:
        t53 = load sp2
        t54 = lt t53, 0 i32
    then t54:
        declare attr Promise<Http::Request>
        t55 = attr attr, 0 i32
        t55 = 2 i32
        t56 = attr attr, 1 i32
        t57 = cast t56 to &Promise<Http::Request>.fail
        t58 = array "http: missing path\n"
        declare copy String
        t59 = ref copy
        call operator=(t59, t58)
        t60 = load copy
        t61 = attr t57, 0 i32
        t61 = t60
        t62 = load attr
        t63 = ref raw
        t64 = cast t63 to &Array<char>
        call operator.clean(t64)
        return t62
    end
    declare method String
    t65 = load alloc.current
    t66 = array []
    t67 = nq t65, t66
    if:
    then t67:
        t68 = attr method, 3 i32
        t69 = attr t68, 0 i32
        t69 = 1 i32
        t70 = attr t68, 1 i32
        t71 = cast t70 to &Maybe<&Heap>.some
        t72 = attr t71, 0 i32
        t72 = t65
    end
    t73 = ref raw
    t74 = load sp1
    t75 = call String.substr(t73, 0 i32, t74)
    method = t75
    declare path String
    t76 = load alloc.current
    t77 = array []
    t78 = nq t76, t77
    if:
    then t78:
        t79 = attr path, 3 i32
        t80 = attr t79, 0 i32
        t80 = 1 i32
        t81 = attr t79, 1 i32
        t82 = cast t81 to &Maybe<&Heap>.some
        t83 = attr t82, 0 i32
        t83 = t76
    end
    t84 = ref raw
    t85 = load sp1
    t86 = add t85, 1 i32
    t87 = load sp2
    t88 = load sp1
    t89 = sub t87, t88
    t90 = sub t89, 1 i32
    t91 = call String.substr(t84, t86, t90)
    path = t91
    declare version String
    t92 = load alloc.current
    t93 = array []
    t94 = nq t92, t93
    if:
    then t94:
        t95 = attr version, 3 i32
        t96 = attr t95, 0 i32
        t96 = 1 i32
        t97 = attr t95, 1 i32
        t98 = cast t97 to &Maybe<&Heap>.some
        t99 = attr t98, 0 i32
        t99 = t92
    end
    t100 = ref raw
    t101 = load sp2
    t102 = add t101, 1 i32
    t103 = load end
    t104 = load sp2
    t105 = sub t103, t104
    t106 = sub t105, 1 i32
    t107 = call String.substr(t100, t102, t106)
    version = t107
    declare body String
    t108 = load alloc.current
    t109 = array []
    t110 = nq t108, t109
    if:
    then t110:
        t111 = attr body, 3 i32
        t112 = attr t111, 0 i32
        t112 = 1 i32
        t113 = attr t111, 1 i32
        t114 = cast t113 to &Maybe<&Heap>.some
        t115 = attr t114, 0 i32
        t115 = t108
    end
    declare headers Map<String,String>
    t116 = load alloc.current
    t117 = array []
    t118 = nq t116, t117
    if:
    then t118:
        t119 = attr headers, 9 i32
        t120 = attr t119, 0 i32
        t120 = 1 i32
        t121 = attr t119, 1 i32
        t122 = cast t121 to &Maybe<&Heap>.some
        t123 = attr t122, 0 i32
        t123 = t116
    end
    t124 = attr headers, 0 i32
    t125 = load alloc.current
    t126 = array []
    t127 = nq t125, t126
    if:
    then t127:
        t128 = attr t124, 3 i32
        t129 = attr t128, 0 i32
        t129 = 1 i32
        t130 = attr t128, 1 i32
        t131 = cast t130 to &Maybe<&Heap>.some
        t132 = attr t131, 0 i32
        t132 = t125
    end
    t133 = attr headers, 1 i32
    t134 = load alloc.current
    t135 = array []
    t136 = nq t134, t135
    if:
    then t136:
        t137 = attr t133, 3 i32
        t138 = attr t137, 0 i32
        t138 = 1 i32
        t139 = attr t137, 1 i32
        t140 = cast t139 to &Maybe<&Heap>.some
        t141 = attr t140, 0 i32
        t141 = t134
    end
    t142 = attr headers, 2 i32
    t143 = attr headers, 3 i32
    t144 = attr headers, 4 i32
    t145 = attr headers, 5 i32
    t146 = attr headers, 6 i32
    t147 = attr headers, 7 i32
    t148 = attr headers, 8 i32
    t149 = load alloc.current
    t150 = array []
    t151 = nq t149, t150
    if:
    then t151:
        t152 = attr t148, 3 i32
        t153 = attr t152, 0 i32
        t153 = 1 i32
        t154 = attr t152, 1 i32
        t155 = cast t154 to &Maybe<&Heap>.some
        t156 = attr t155, 0 i32
        t156 = t149
    end
    t157 = attr headers, 9 i32
    t158 = call Map<String,String>.new()
    headers = t158
    declare params Map<String,String>
    t159 = load alloc.current
    t160 = array []
    t161 = nq t159, t160
    if:
    then t161:
        t162 = attr params, 9 i32
        t163 = attr t162, 0 i32
        t163 = 1 i32
        t164 = attr t162, 1 i32
        t165 = cast t164 to &Maybe<&Heap>.some
        t166 = attr t165, 0 i32
        t166 = t159
    end
    t167 = attr params, 0 i32
    t168 = load alloc.current
    t169 = array []
    t170 = nq t168, t169
    if:
    then t170:
        t171 = attr t167, 3 i32
        t172 = attr t171, 0 i32
        t172 = 1 i32
        t173 = attr t171, 1 i32
        t174 = cast t173 to &Maybe<&Heap>.some
        t175 = attr t174, 0 i32
        t175 = t168
    end
    t176 = attr params, 1 i32
    t177 = load alloc.current
    t178 = array []
    t179 = nq t177, t178
    if:
    then t179:
        t180 = attr t176, 3 i32
        t181 = attr t180, 0 i32
        t181 = 1 i32
        t182 = attr t180, 1 i32
        t183 = cast t182 to &Maybe<&Heap>.some
        t184 = attr t183, 0 i32
        t184 = t177
    end
    t185 = attr params, 2 i32
    t186 = attr params, 3 i32
    t187 = attr params, 4 i32
    t188 = attr params, 5 i32
    t189 = attr params, 6 i32
    t190 = attr params, 7 i32
    t191 = attr params, 8 i32
    t192 = load alloc.current
    t193 = array []
    t194 = nq t192, t193
    if:
    then t194:
        t195 = attr t191, 3 i32
        t196 = attr t195, 0 i32
        t196 = 1 i32
        t197 = attr t195, 1 i32
        t198 = cast t197 to &Maybe<&Heap>.some
        t199 = attr t198, 0 i32
        t199 = t192
    end
    t200 = attr params, 9 i32
    t201 = call Map<String,String>.new()
    params = t201
    declare args Map<String,String>
    t202 = load alloc.current
    t203 = array []
    t204 = nq t202, t203
    if:
    then t204:
        t205 = attr args, 9 i32
        t206 = attr t205, 0 i32
        t206 = 1 i32
        t207 = attr t205, 1 i32
        t208 = cast t207 to &Maybe<&Heap>.some
        t209 = attr t208, 0 i32
        t209 = t202
    end
    t210 = attr args, 0 i32
    t211 = load alloc.current
    t212 = array []
    t213 = nq t211, t212
    if:
    then t213:
        t214 = attr t210, 3 i32
        t215 = attr t214, 0 i32
        t215 = 1 i32
        t216 = attr t214, 1 i32
        t217 = cast t216 to &Maybe<&Heap>.some
        t218 = attr t217, 0 i32
        t218 = t211
    end
    t219 = attr args, 1 i32
    t220 = load alloc.current
    t221 = array []
    t222 = nq t220, t221
    if:
    then t222:
        t223 = attr t219, 3 i32
        t224 = attr t223, 0 i32
        t224 = 1 i32
        t225 = attr t223, 1 i32
        t226 = cast t225 to &Maybe<&Heap>.some
        t227 = attr t226, 0 i32
        t227 = t220
    end
    t228 = attr args, 2 i32
    t229 = attr args, 3 i32
    t230 = attr args, 4 i32
    t231 = attr args, 5 i32
    t232 = attr args, 6 i32
    t233 = attr args, 7 i32
    t234 = attr args, 8 i32
    t235 = load alloc.current
    t236 = array []
    t237 = nq t235, t236
    if:
    then t237:
        t238 = attr t234, 3 i32
        t239 = attr t238, 0 i32
        t239 = 1 i32
        t240 = attr t238, 1 i32
        t241 = cast t240 to &Maybe<&Heap>.some
        t242 = attr t241, 0 i32
        t242 = t235
    end
    t243 = attr args, 9 i32
    t244 = call Map<String,String>.new()
    args = t244
    if:
        t245 = ref path
        t246 = array "?"
        t247 = call String.find(t245, t246)
        t248 = ge t247, 0 i32
    then t248:
        t249 = ref path
        declare copy String
        t250 = ref copy
        call operator=(t250, t249)
        t251 = load copy
        t252 = call readQuery(t251)
        t253 = ref args
        call operator.clean(t253)
        t254 = attr args, 8 i32
        t255 = ref t254
        call operator.clean(t255)
        t256 = attr args, 1 i32
        t257 = ref t256
        t258 = cast t257 to &Array<char>
        call operator.clean(t258)
        t259 = attr args, 0 i32
        t260 = ref t259
        t261 = cast t260 to &Array<char>
        call operator.clean(t261)
        args = t252
    end
    declare sepMark String
    t262 = load alloc.current
    t263 = array []
    t264 = nq t262, t263
    if:
    then t264:
        t265 = attr sepMark, 3 i32
        t266 = attr t265, 0 i32
        t266 = 1 i32
        t267 = attr t265, 1 i32
        t268 = cast t267 to &Maybe<&Heap>.some
        t269 = attr t268, 0 i32
        t269 = t262
    end
    t270 = array "\n\n"
    declare copy String
    t271 = ref copy
    call operator=(t271, t270)
    t272 = load copy
    sepMark = t272
    declare sep i32
    t273 = ref raw
    t274 = ref sepMark
    t275 = call operator$(t274)
    t276 = call String.find(t273, t275)
    sep = t276
    if:
        t277 = load sep
        t278 = ge t277, 0 i32
    then t278:
        t279 = ref raw
        t280 = load sep
        t281 = add t280, 4 i32
        t282 = attr raw, 1 i32
        t283 = load t282
        t284 = load sep
        t285 = sub t283, t284
        t286 = sub t285, 4 i32
        t287 = call String.substr(t279, t281, t286)
        t288 = ref body
        t289 = cast t288 to &Array<char>
        call operator.clean(t289)
        body = t287
        t290 = load end
        t291 = add t290, 2 i32
        i = t291
        while:
            t292 = load i
            t293 = load sep
            t294 = lt t292, t293
        then t294:
            declare lineEnd i32
            t295 = load i
            lineEnd = t295
            while:
                t296 = load lineEnd
                t297 = load sep
                t298 = lt t296, t297
                t299 = attr raw, 0 i32
                t300 = load t299
                t301 = load lineEnd
                t302 = access t300, t301
                t303 = load t302
                t304 = nq t303, 13 i8
                t305 = and t298, t304
            then t305:
                t306 = load lineEnd
                t307 = add t306, 1 i32
                lineEnd = t307
            end
            declare colon i32
            colon = -1 i32
            declare at i32
            t308 = load i
            at = t308
            while:
                t309 = load at
                t310 = load lineEnd
                t311 = lt t309, t310
            then t311:
                if:
                    t312 = attr raw, 0 i32
                    t313 = load t312
                    t314 = load at
                    t315 = access t313, t314
                    t316 = load t315
                    t317 = eq t316, 58 i8
                then t317:
                    t318 = load at
                    colon = t318
                    break
                end
                t319 = load at
                t320 = add t319, 1 i32
                at = t320
            end
            if:
                t321 = load colon
                t322 = load i
                t323 = gt t321, t322
            then t323:
                declare name String
                t324 = load alloc.current
                t325 = array []
                t326 = nq t324, t325
                if:
                then t326:
                    t327 = attr name, 3 i32
                    t328 = attr t327, 0 i32
                    t328 = 1 i32
                    t329 = attr t327, 1 i32
                    t330 = cast t329 to &Maybe<&Heap>.some
                    t331 = attr t330, 0 i32
                    t331 = t324
                end
                t332 = ref raw
                t333 = load i
                t334 = load colon
                t335 = load i
                t336 = sub t334, t335
                t337 = call String.substr(t332, t333, t336)
                declare substr.value String
                substr.value = t337
                t338 = ref substr.value
                t339 = call String.trim(t338)
                name = t339
                t340 = ref substr.value
                t341 = cast t340 to &Array<char>
                call operator.clean(t341)
                declare value String
                t342 = load alloc.current
                t343 = array []
                t344 = nq t342, t343
                if:
                then t344:
                    t345 = attr value, 3 i32
                    t346 = attr t345, 0 i32
                    t346 = 1 i32
                    t347 = attr t345, 1 i32
                    t348 = cast t347 to &Maybe<&Heap>.some
                    t349 = attr t348, 0 i32
                    t349 = t342
                end
                t350 = ref raw
                t351 = load colon
                t352 = add t351, 1 i32
                t353 = load lineEnd
                t354 = load colon
                t355 = sub t353, t354
                t356 = sub t355, 1 i32
                t357 = call String.substr(t350, t352, t356)
                declare substr.value String
                substr.value = t357
                t358 = ref substr.value
                t359 = call String.trim(t358)
                value = t359
                t360 = ref substr.value
                t361 = cast t360 to &Array<char>
                call operator.clean(t361)
                t362 = ref headers
                t363 = ref name
                declare copy String
                t364 = ref copy
                call operator=(t364, t363)
                t365 = load copy
                t366 = ref value
                declare copy String
                t367 = ref copy
                call operator=(t367, t366)
                t368 = load copy
                call headerAdd(t362, t365, t368)
                t369 = ref value
                t370 = cast t369 to &Array<char>
                call operator.clean(t370)
                t371 = ref name
                t372 = cast t371 to &Array<char>
                call operator.clean(t372)
            end
            if:
                t373 = load lineEnd
                t374 = add t373, 2 i32
                t375 = load sep
                t376 = le t374, t375
            then t376:
                t377 = load lineEnd
                t378 = add t377, 2 i32
                i = t378
            else:
                t379 = load sep
                i = t379
            end
        end
    end
    declare attr Promise<Http::Request>
    t380 = attr attr, 0 i32
    t380 = 1 i32
    t381 = attr attr, 1 i32
    t382 = cast t381 to &Promise<Http::Request>.ok
    declare attr Request
    t383 = ref method
    declare copy String
    t384 = ref copy
    call operator=(t384, t383)
    t385 = load copy
    t386 = attr attr, 0 i32
    t386 = t385
    t387 = ref path
    declare copy String
    t388 = ref copy
    call operator=(t388, t387)
    t389 = load copy
    t390 = attr attr, 1 i32
    t390 = t389
    t391 = ref version
    declare copy String
    t392 = ref copy
    call operator=(t392, t391)
    t393 = load copy
    t394 = attr attr, 2 i32
    t394 = t393
    t395 = ref body
    declare copy String
    t396 = ref copy
    call operator=(t396, t395)
    t397 = load copy
    t398 = attr attr, 3 i32
    t398 = t397
    t399 = load socket
    t400 = attr attr, 4 i32
    t400 = t399
    t401 = ref headers
    declare copy Map<String,String>
    t402 = ref copy
    call operator=(t402, t401)
    t403 = load copy
    t404 = attr attr, 5 i32
    t404 = t403
    t405 = ref params
    declare copy Map<String,String>
    t406 = ref copy
    call operator=(t406, t405)
    t407 = load copy
    t408 = attr attr, 6 i32
    t408 = t407
    t409 = ref args
    declare copy Map<String,String>
    t410 = ref copy
    call operator=(t410, t409)
    t411 = load copy
    t412 = attr attr, 7 i32
    t412 = t411
    t413 = load attr
    t414 = attr t382, 0 i32
    t414 = t413
    t415 = load attr
    t416 = ref sepMark
    t417 = cast t416 to &Array<char>
    call operator.clean(t417)
    t418 = ref args
    call operator.clean(t418)
    t419 = attr args, 8 i32
    t420 = ref t419
    call operator.clean(t420)
    t421 = attr args, 1 i32
    t422 = ref t421
    t423 = cast t422 to &Array<char>
    call operator.clean(t423)
    t424 = attr args, 0 i32
    t425 = ref t424
    t426 = cast t425 to &Array<char>
    call operator.clean(t426)
    t427 = ref params
    call operator.clean(t427)
    t428 = attr params, 8 i32
    t429 = ref t428
    call operator.clean(t429)
    t430 = attr params, 1 i32
    t431 = ref t430
    t432 = cast t431 to &Array<char>
    call operator.clean(t432)
    t433 = attr params, 0 i32
    t434 = ref t433
    t435 = cast t434 to &Array<char>
    call operator.clean(t435)
    t436 = ref headers
    call operator.clean(t436)
    t437 = attr headers, 8 i32
    t438 = ref t437
    call operator.clean(t438)
    t439 = attr headers, 1 i32
    t440 = ref t439
    t441 = cast t440 to &Array<char>
    call operator.clean(t441)
    t442 = attr headers, 0 i32
    t443 = ref t442
    t444 = cast t443 to &Array<char>
    call operator.clean(t444)
    t445 = ref body
    t446 = cast t445 to &Array<char>
    call operator.clean(t446)
    t447 = ref version
    t448 = cast t447 to &Array<char>
    call operator.clean(t448)
    t449 = ref path
    t450 = cast t449 to &Array<char>
    call operator.clean(t450)
    t451 = ref method
    t452 = cast t451 to &Array<char>
    call operator.clean(t452)
    t453 = ref raw
    t454 = cast t453 to &Array<char>
    call operator.clean(t454)
    return t415
end
fn Request.json(self &Request) Promise<Json>:
    t0 = load self
    t1 = attr t0, 3 i32
    t2 = ref t1
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Json.parse(t4)
    return t5
end
fn Request.doc(self &Request) Promise<Json>:
    declare got Json
    t0 = attr got, 0 i32
    t1 = attr got, 1 i32
    t2 = attr got, 2 i32
    t3 = attr got, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr got, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr got, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr got, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr got, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    declare match.30271 Json
    t48 = load self
    t49 = ref t48
    t50 = call Request.json(t49)
    declare json.value Promise<Json>
    json.value = t50
    t51 = attr json.value, 0 i32
    t52 = load t51
    if:
        t53 = eq t52, 2 i32
    then t53:
        t54 = attr json.value, 1 i32
        t55 = cast t54 to &Promise<Json>.fail
        declare e &String
        t56 = attr t55, 0 i32
        e = t56
        declare attr Promise<Json>
        t57 = attr attr, 0 i32
        t57 = 2 i32
        t58 = attr attr, 1 i32
        t59 = cast t58 to &Promise<Json>.fail
        t60 = load e
        t61 = ref t60
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = attr t59, 0 i32
        t64 = t63
        t65 = load attr
        t66 = attr json.value, 0 i32
        t67 = load t66
        if:
            t68 = eq t67, 1 i32
        then t68:
            t69 = attr json.value, 1 i32
            t70 = cast t69 to &Promise<Json>.ok
            t71 = attr t70, 0 i32
            t72 = attr t71, 7 i32
            t73 = ref t72
            call operator.clean(t73)
            t74 = attr t71, 6 i32
            t75 = ref t74
            call operator.clean(t75)
            t76 = attr t71, 5 i32
            t77 = ref t76
            call operator.clean(t77)
            t78 = attr t71, 4 i32
            t79 = ref t78
            t80 = cast t79 to &Array<char>
            call operator.clean(t80)
            t81 = attr t71, 3 i32
            t82 = ref t81
            t83 = cast t82 to &Array<char>
            call operator.clean(t83)
        elif:
            t84 = eq t67, 2 i32
        then t84:
            t85 = attr json.value, 1 i32
            t86 = cast t85 to &Promise<Json>.fail
            t87 = attr t86, 0 i32
            t88 = ref t87
            t89 = cast t88 to &Array<char>
            call operator.clean(t89)
        end
        return t65
    elif:
        t90 = eq t52, 0 i32
    then t90:
        declare attr Promise<Json>
        t91 = attr attr, 0 i32
        t91 = 0 i32
        t92 = attr attr, 1 i32
        t93 = cast t92 to &Promise<Json>.pending
        t94 = load attr
        t95 = attr json.value, 0 i32
        t96 = load t95
        if:
            t97 = eq t96, 1 i32
        then t97:
            t98 = attr json.value, 1 i32
            t99 = cast t98 to &Promise<Json>.ok
            t100 = attr t99, 0 i32
            t101 = attr t100, 7 i32
            t102 = ref t101
            call operator.clean(t102)
            t103 = attr t100, 6 i32
            t104 = ref t103
            call operator.clean(t104)
            t105 = attr t100, 5 i32
            t106 = ref t105
            call operator.clean(t106)
            t107 = attr t100, 4 i32
            t108 = ref t107
            t109 = cast t108 to &Array<char>
            call operator.clean(t109)
            t110 = attr t100, 3 i32
            t111 = ref t110
            t112 = cast t111 to &Array<char>
            call operator.clean(t112)
        elif:
            t113 = eq t96, 2 i32
        then t113:
            t114 = attr json.value, 1 i32
            t115 = cast t114 to &Promise<Json>.fail
            t116 = attr t115, 0 i32
            t117 = ref t116
            t118 = cast t117 to &Array<char>
            call operator.clean(t118)
        end
        return t94
    elif:
        t119 = eq t52, 1 i32
    then t119:
        t120 = attr json.value, 1 i32
        t121 = cast t120 to &Promise<Json>.ok
        declare node &Json
        t122 = attr t121, 0 i32
        node = t122
        t123 = load node
        t124 = ref t123
        declare copy Json
        t125 = ref copy
        call operator=(t125, t124)
        t126 = load copy
        match.30271 = t126
    end
    t127 = load match.30271
    got = t127
    t128 = attr json.value, 0 i32
    t129 = load t128
    if:
        t130 = eq t129, 1 i32
    then t130:
        t131 = attr json.value, 1 i32
        t132 = cast t131 to &Promise<Json>.ok
        t133 = attr t132, 0 i32
        t134 = attr t133, 7 i32
        t135 = ref t134
        call operator.clean(t135)
        t136 = attr t133, 6 i32
        t137 = ref t136
        call operator.clean(t137)
        t138 = attr t133, 5 i32
        t139 = ref t138
        call operator.clean(t139)
        t140 = attr t133, 4 i32
        t141 = ref t140
        t142 = cast t141 to &Array<char>
        call operator.clean(t142)
        t143 = attr t133, 3 i32
        t144 = ref t143
        t145 = cast t144 to &Array<char>
        call operator.clean(t145)
    elif:
        t146 = eq t129, 2 i32
    then t146:
        t147 = attr json.value, 1 i32
        t148 = cast t147 to &Promise<Json>.fail
        t149 = attr t148, 0 i32
        t150 = ref t149
        t151 = cast t150 to &Array<char>
        call operator.clean(t151)
    end
    if:
        t152 = attr got, 0 i32
        t153 = load t152
        t154 = nq t153, 5 i32
    then t154:
        declare attr Promise<Json>
        t155 = attr attr, 0 i32
        t155 = 2 i32
        t156 = attr attr, 1 i32
        t157 = cast t156 to &Promise<Json>.fail
        t158 = array "http: input wants an object\n"
        declare copy String
        t159 = ref copy
        call operator=(t159, t158)
        t160 = load copy
        t161 = attr t157, 0 i32
        t161 = t160
        t162 = load attr
        t163 = attr got, 7 i32
        t164 = ref t163
        call operator.clean(t164)
        t165 = attr got, 6 i32
        t166 = ref t165
        call operator.clean(t166)
        t167 = attr got, 5 i32
        t168 = ref t167
        call operator.clean(t168)
        t169 = attr got, 4 i32
        t170 = ref t169
        t171 = cast t170 to &Array<char>
        call operator.clean(t171)
        t172 = attr got, 3 i32
        t173 = ref t172
        t174 = cast t173 to &Array<char>
        call operator.clean(t174)
        return t162
    end
    declare attr Promise<Json>
    t175 = attr attr, 0 i32
    t175 = 1 i32
    t176 = attr attr, 1 i32
    t177 = cast t176 to &Promise<Json>.ok
    t178 = ref got
    declare copy Json
    t179 = ref copy
    call operator=(t179, t178)
    t180 = load copy
    t181 = attr t177, 0 i32
    t181 = t180
    t182 = load attr
    t183 = attr got, 7 i32
    t184 = ref t183
    call operator.clean(t184)
    t185 = attr got, 6 i32
    t186 = ref t185
    call operator.clean(t186)
    t187 = attr got, 5 i32
    t188 = ref t187
    call operator.clean(t188)
    t189 = attr got, 4 i32
    t190 = ref t189
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr got, 3 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    return t182
end
fn Request.param(self &Request, name String) String:
    t0 = load self
    t1 = attr t0, 6 i32
    t2 = ref t1
    t3 = ref name
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = call headerGet(t2, t5)
    t7 = ref name
    t8 = cast t7 to &Array<char>
    call operator.clean(t8)
    return t6
end
fn Request.query(self &Request, name String) String:
    declare match.33048 String
    t0 = load self
    t1 = attr t0, 7 i32
    t2 = ref t1
    t3 = ref name
    declare copy String
    t4 = ref copy
    call operator=(t4, t3)
    t5 = load copy
    t6 = call Map<String,String>.get(t2, t5)
    declare get.value Maybe<String>
    get.value = t6
    t7 = attr get.value, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 0 i32
    then t9:
        t10 = array ""
        declare copy String
        t11 = ref copy
        call operator=(t11, t10)
        t12 = load copy
        match.33048 = t12
    elif:
        t13 = eq t8, 1 i32
    then t13:
        t14 = attr get.value, 1 i32
        t15 = cast t14 to &Maybe<String>.some
        declare __coalesce0 &String
        t16 = attr t15, 0 i32
        __coalesce0 = t16
        t17 = load __coalesce0
        t18 = ref t17
        declare copy String
        t19 = ref copy
        call operator=(t19, t18)
        t20 = load copy
        match.33048 = t20
    end
    t21 = load match.33048
    t22 = attr get.value, 0 i32
    t23 = load t22
    if:
        t24 = eq t23, 1 i32
    then t24:
        t25 = attr get.value, 1 i32
        t26 = cast t25 to &Maybe<String>.some
        t27 = attr t26, 0 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
    end
    t30 = ref name
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return t21
end
fn Http.get(self &Http, path String, h t0) Http:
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
    t14 = load self
    t15 = ref t14
    declare copy Http
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = ref path
    t19 = cast t18 to &Array<char>
    call operator.clean(t19)
    return t17
end
fn Http.post(self &Http, path String, h t0) Http:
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
    t14 = load self
    t15 = ref t14
    declare copy Http
    t16 = ref copy
    call operator=(t16, t15)
    t17 = load copy
    t18 = ref path
    t19 = cast t18 to &Array<char>
    call operator.clean(t19)
    return t17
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
fn Http.splitPath(self &Http, path String) Array<String>:
    declare parts Array<String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr parts, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    declare i i32
    i = 0 i32
    while:
        t8 = load i
        t9 = attr path, 1 i32
        t10 = load t9
        t11 = lt t8, t10
    then t11:
        while:
            t12 = load i
            t13 = attr path, 1 i32
            t14 = load t13
            t15 = lt t12, t14
            t16 = ref path
            t17 = load i
            t18 = call byteAt(t16, t17)
            t19 = eq t18, 47 i8
            t20 = and t15, t19
        then t20:
            t21 = load i
            t22 = add t21, 1 i32
            i = t22
        end
        if:
            t23 = load i
            t24 = attr path, 1 i32
            t25 = load t24
            t26 = ge t23, t25
        then t26:
            break
        end
        declare start i32
        t27 = load i
        start = t27
        while:
            t28 = load i
            t29 = attr path, 1 i32
            t30 = load t29
            t31 = lt t28, t30
            t32 = ref path
            t33 = load i
            t34 = call byteAt(t32, t33)
            t35 = nq t34, 47 i8
            t36 = and t31, t35
        then t36:
            t37 = load i
            t38 = add t37, 1 i32
            i = t38
        end
        t39 = ref parts
        t40 = ref path
        t41 = load start
        t42 = load i
        t43 = load start
        t44 = sub t42, t43
        t45 = call String.substr(t40, t41, t44)
        call Array<String>.push(t39, t45)
    end
    t46 = load parts
    t47 = ref path
    t48 = cast t47 to &Array<char>
    call operator.clean(t48)
    return t46
end
fn Http.matchParams(self &Http, pattern String, path String, params &Map<String,String>) u1:
    declare want Array<String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr want, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = load self
    t9 = ref t8
    t10 = ref pattern
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    t13 = call Http.splitPath(t9, t12)
    want = t13
    declare got Array<String>
    t14 = load alloc.current
    t15 = array []
    t16 = nq t14, t15
    if:
    then t16:
        t17 = attr got, 3 i32
        t18 = attr t17, 0 i32
        t18 = 1 i32
        t19 = attr t17, 1 i32
        t20 = cast t19 to &Maybe<&Heap>.some
        t21 = attr t20, 0 i32
        t21 = t14
    end
    t22 = load self
    t23 = ref t22
    t24 = ref path
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    t27 = call Http.splitPath(t23, t26)
    got = t27
    if:
        t28 = attr want, 1 i32
        t29 = load t28
        t30 = attr got, 1 i32
        t31 = load t30
        t32 = nq t29, t31
    then t32:
        t33 = ref got
        call operator.clean(t33)
        t34 = ref want
        call operator.clean(t34)
        t35 = ref path
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        t37 = ref pattern
        t38 = cast t37 to &Array<char>
        call operator.clean(t38)
        return 0 u1
    end
    declare found Map<String,String>
    t39 = load alloc.current
    t40 = array []
    t41 = nq t39, t40
    if:
    then t41:
        t42 = attr found, 9 i32
        t43 = attr t42, 0 i32
        t43 = 1 i32
        t44 = attr t42, 1 i32
        t45 = cast t44 to &Maybe<&Heap>.some
        t46 = attr t45, 0 i32
        t46 = t39
    end
    t47 = attr found, 0 i32
    t48 = load alloc.current
    t49 = array []
    t50 = nq t48, t49
    if:
    then t50:
        t51 = attr t47, 3 i32
        t52 = attr t51, 0 i32
        t52 = 1 i32
        t53 = attr t51, 1 i32
        t54 = cast t53 to &Maybe<&Heap>.some
        t55 = attr t54, 0 i32
        t55 = t48
    end
    t56 = attr found, 1 i32
    t57 = load alloc.current
    t58 = array []
    t59 = nq t57, t58
    if:
    then t59:
        t60 = attr t56, 3 i32
        t61 = attr t60, 0 i32
        t61 = 1 i32
        t62 = attr t60, 1 i32
        t63 = cast t62 to &Maybe<&Heap>.some
        t64 = attr t63, 0 i32
        t64 = t57
    end
    t65 = attr found, 2 i32
    t66 = attr found, 3 i32
    t67 = attr found, 4 i32
    t68 = attr found, 5 i32
    t69 = attr found, 6 i32
    t70 = attr found, 7 i32
    t71 = attr found, 8 i32
    t72 = load alloc.current
    t73 = array []
    t74 = nq t72, t73
    if:
    then t74:
        t75 = attr t71, 3 i32
        t76 = attr t75, 0 i32
        t76 = 1 i32
        t77 = attr t75, 1 i32
        t78 = cast t77 to &Maybe<&Heap>.some
        t79 = attr t78, 0 i32
        t79 = t72
    end
    t80 = attr found, 9 i32
    t81 = call Map<String,String>.new()
    found = t81
    t82 = attr want, 1 i32
    t83 = load t82
    t84 = call Range.new(0 i32, t83)
    declare new.value Range
    new.value = t84
    t85 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t86 = ref i.index
        t87 = ref i
        t88 = call operator.in(t85, t86, t87)
    then t88:
        declare part String
        t89 = load alloc.current
        t90 = array []
        t91 = nq t89, t90
        if:
        then t91:
            t92 = attr part, 3 i32
            t93 = attr t92, 0 i32
            t93 = 1 i32
            t94 = attr t92, 1 i32
            t95 = cast t94 to &Maybe<&Heap>.some
            t96 = attr t95, 0 i32
            t96 = t89
        end
        t97 = ref want
        t98 = load i
        t99 = call operator[](t97, t98)
        t100 = load t99
        t101 = ref t99
        declare copy String
        t102 = ref copy
        call operator=(t102, t101)
        t103 = load copy
        part = t103
        if:
            t104 = attr part, 1 i32
            t105 = load t104
            t106 = gt t105, 0 i32
        then t106:
            if:
                t107 = attr part, 0 i32
                t108 = load t107
                t109 = access t108, 0 i32
                t110 = load t109
                t111 = eq t110, 58 i8
            then t111:
                declare name String
                t112 = load alloc.current
                t113 = array []
                t114 = nq t112, t113
                if:
                then t114:
                    t115 = attr name, 3 i32
                    t116 = attr t115, 0 i32
                    t116 = 1 i32
                    t117 = attr t115, 1 i32
                    t118 = cast t117 to &Maybe<&Heap>.some
                    t119 = attr t118, 0 i32
                    t119 = t112
                end
                t120 = ref part
                t121 = attr part, 1 i32
                t122 = load t121
                t123 = sub t122, 1 i32
                t124 = call String.substr(t120, 1 i32, t123)
                name = t124
                t125 = ref found
                t126 = ref name
                declare copy String
                t127 = ref copy
                call operator=(t127, t126)
                t128 = load copy
                t129 = ref got
                t130 = load i
                t131 = call operator[](t129, t130)
                t132 = load t131
                t133 = ref t131
                declare copy String
                t134 = ref copy
                call operator=(t134, t133)
                t135 = load copy
                call Map<String,String>.put(t125, t128, t135)
                t136 = ref name
                t137 = cast t136 to &Array<char>
                call operator.clean(t137)
            else:
                if:
                    t138 = ref part
                    t139 = ref got
                    t140 = load i
                    t141 = call operator[](t139, t140)
                    t142 = load t141
                    t143 = ref t141
                    t144 = call operator!=(t138, t143)
                then t144:
                    t145 = ref part
                    t146 = cast t145 to &Array<char>
                    call operator.clean(t146)
                    t147 = ref found
                    call operator.clean(t147)
                    t148 = attr found, 8 i32
                    t149 = ref t148
                    call operator.clean(t149)
                    t150 = attr found, 1 i32
                    t151 = ref t150
                    t152 = cast t151 to &Array<char>
                    call operator.clean(t152)
                    t153 = attr found, 0 i32
                    t154 = ref t153
                    t155 = cast t154 to &Array<char>
                    call operator.clean(t155)
                    t156 = ref got
                    call operator.clean(t156)
                    t157 = ref want
                    call operator.clean(t157)
                    t158 = ref path
                    t159 = cast t158 to &Array<char>
                    call operator.clean(t159)
                    t160 = ref pattern
                    t161 = cast t160 to &Array<char>
                    call operator.clean(t161)
                    return 0 u1
                end
            end
        else:
            if:
                t162 = ref part
                t163 = ref got
                t164 = load i
                t165 = call operator[](t163, t164)
                t166 = load t165
                t167 = ref t165
                t168 = call operator!=(t162, t167)
            then t168:
                t169 = ref part
                t170 = cast t169 to &Array<char>
                call operator.clean(t170)
                t171 = ref found
                call operator.clean(t171)
                t172 = attr found, 8 i32
                t173 = ref t172
                call operator.clean(t173)
                t174 = attr found, 1 i32
                t175 = ref t174
                t176 = cast t175 to &Array<char>
                call operator.clean(t176)
                t177 = attr found, 0 i32
                t178 = ref t177
                t179 = cast t178 to &Array<char>
                call operator.clean(t179)
                t180 = ref got
                call operator.clean(t180)
                t181 = ref want
                call operator.clean(t181)
                t182 = ref path
                t183 = cast t182 to &Array<char>
                call operator.clean(t183)
                t184 = ref pattern
                t185 = cast t184 to &Array<char>
                call operator.clean(t185)
                return 0 u1
            end
        end
        t186 = ref part
        t187 = cast t186 to &Array<char>
        call operator.clean(t187)
    end
    t188 = load params
    t189 = ref t188
    call Map<String,String>.clear(t189)
    declare names Array<String>
    t190 = load alloc.current
    t191 = array []
    t192 = nq t190, t191
    if:
    then t192:
        t193 = attr names, 3 i32
        t194 = attr t193, 0 i32
        t194 = 1 i32
        t195 = attr t193, 1 i32
        t196 = cast t195 to &Maybe<&Heap>.some
        t197 = attr t196, 0 i32
        t197 = t190
    end
    t198 = ref found
    t199 = call Map<String,String>.order(t198)
    names = t199
    t200 = attr names, 1 i32
    t201 = load t200
    t202 = call Range.new(0 i32, t201)
    declare new.value Range
    new.value = t202
    t203 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t204 = ref i.index
        t205 = ref i
        t206 = call operator.in(t203, t204, t205)
    then t206:
        if:
            t207 = ref found
            t208 = ref names
            t209 = load i
            t210 = call operator[](t208, t209)
            t211 = load t210
            t212 = ref t210
            declare copy String
            t213 = ref copy
            call operator=(t213, t212)
            t214 = load copy
            t215 = call Map<String,String>.contains(t207, t214)
        then t215:
            t216 = load params
            t217 = ref t216
            t218 = ref names
            t219 = load i
            t220 = call operator[](t218, t219)
            t221 = load t220
            t222 = ref t220
            declare copy String
            t223 = ref copy
            call operator=(t223, t222)
            t224 = load copy
            declare match.45449 String
            t225 = ref found
            t226 = ref names
            t227 = load i
            t228 = call operator[](t226, t227)
            t229 = load t228
            t230 = ref t228
            declare copy String
            t231 = ref copy
            call operator=(t231, t230)
            t232 = load copy
            t233 = call Map<String,String>.get(t225, t232)
            declare get.value Maybe<String>
            get.value = t233
            t234 = attr get.value, 0 i32
            t235 = load t234
            if:
                t236 = eq t235, 0 i32
            then t236:
                t237 = array ""
                declare copy String
                t238 = ref copy
                call operator=(t238, t237)
                t239 = load copy
                match.45449 = t239
            elif:
                t240 = eq t235, 1 i32
            then t240:
                t241 = attr get.value, 1 i32
                t242 = cast t241 to &Maybe<String>.some
                declare __coalesce0 &String
                t243 = attr t242, 0 i32
                __coalesce0 = t243
                t244 = load __coalesce0
                t245 = ref t244
                declare copy String
                t246 = ref copy
                call operator=(t246, t245)
                t247 = load copy
                match.45449 = t247
            end
            t248 = load match.45449
            call Map<String,String>.put(t217, t224, t248)
            t249 = attr get.value, 0 i32
            t250 = load t249
            if:
                t251 = eq t250, 1 i32
            then t251:
                t252 = attr get.value, 1 i32
                t253 = cast t252 to &Maybe<String>.some
                t254 = attr t253, 0 i32
                t255 = ref t254
                t256 = cast t255 to &Array<char>
                call operator.clean(t256)
            end
        end
    end
    t257 = ref names
    call operator.clean(t257)
    t258 = ref found
    call operator.clean(t258)
    t259 = attr found, 8 i32
    t260 = ref t259
    call operator.clean(t260)
    t261 = attr found, 1 i32
    t262 = ref t261
    t263 = cast t262 to &Array<char>
    call operator.clean(t263)
    t264 = attr found, 0 i32
    t265 = ref t264
    t266 = cast t265 to &Array<char>
    call operator.clean(t266)
    t267 = ref got
    call operator.clean(t267)
    t268 = ref want
    call operator.clean(t268)
    t269 = ref path
    t270 = cast t269 to &Array<char>
    call operator.clean(t270)
    t271 = ref pattern
    t272 = cast t271 to &Array<char>
    call operator.clean(t272)
    return 1 u1
end
fn Http.find(self &Http, method String, path String) i32:
    declare clean String
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr clean, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = load self
    t9 = ref t8
    t10 = ref path
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    t13 = call Http.routePath(t9, t12)
    clean = t13
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = attr t15, 1 i32
    t17 = load t16
    t18 = call Range.new(0 i32, t17)
    declare new.value Range
    new.value = t18
    t19 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t20 = ref i.index
        t21 = ref i
        t22 = call operator.in(t19, t20, t21)
    then t22:
        declare r Route
        t23 = attr r, 0 i32
        t24 = load alloc.current
        t25 = array []
        t26 = nq t24, t25
        if:
        then t26:
            t27 = attr t23, 3 i32
            t28 = attr t27, 0 i32
            t28 = 1 i32
            t29 = attr t27, 1 i32
            t30 = cast t29 to &Maybe<&Heap>.some
            t31 = attr t30, 0 i32
            t31 = t24
        end
        t32 = attr r, 1 i32
        t33 = load alloc.current
        t34 = array []
        t35 = nq t33, t34
        if:
        then t35:
            t36 = attr t32, 3 i32
            t37 = attr t36, 0 i32
            t37 = 1 i32
            t38 = attr t36, 1 i32
            t39 = cast t38 to &Maybe<&Heap>.some
            t40 = attr t39, 0 i32
            t40 = t33
        end
        t41 = attr r, 2 i32
        t42 = load self
        t43 = attr t42, 0 i32
        t44 = ref t43
        t45 = load i
        t46 = call operator[](t44, t45)
        t47 = load t46
        t48 = ref t46
        declare copy Route
        t49 = ref copy
        call operator=(t49, t48)
        t50 = load copy
        r = t50
        if:
            t51 = attr r, 0 i32
            t52 = ref t51
            t53 = ref method
            t54 = call operator==(t52, t53)
            t55 = attr r, 1 i32
            t56 = ref t55
            t57 = ref clean
            t58 = call operator==(t56, t57)
            t59 = and t54, t58
        then t59:
            t60 = load i
            t61 = attr r, 1 i32
            t62 = ref t61
            t63 = cast t62 to &Array<char>
            call operator.clean(t63)
            t64 = attr r, 0 i32
            t65 = ref t64
            t66 = cast t65 to &Array<char>
            call operator.clean(t66)
            t67 = ref clean
            t68 = cast t67 to &Array<char>
            call operator.clean(t68)
            t69 = ref path
            t70 = cast t69 to &Array<char>
            call operator.clean(t70)
            t71 = ref method
            t72 = cast t71 to &Array<char>
            call operator.clean(t72)
            return t60
        end
        t73 = attr r, 1 i32
        t74 = ref t73
        t75 = cast t74 to &Array<char>
        call operator.clean(t75)
        t76 = attr r, 0 i32
        t77 = ref t76
        t78 = cast t77 to &Array<char>
        call operator.clean(t78)
    end
    t79 = ref clean
    t80 = cast t79 to &Array<char>
    call operator.clean(t80)
    t81 = ref path
    t82 = cast t81 to &Array<char>
    call operator.clean(t82)
    t83 = ref method
    t84 = cast t83 to &Array<char>
    call operator.clean(t84)
    return -1 i32
end
fn Http.bind(self &Http, method String, path String, req &Request) i32:
    declare at i32
    t0 = load self
    t1 = ref t0
    t2 = ref method
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = ref path
    declare copy String
    t6 = ref copy
    call operator=(t6, t5)
    t7 = load copy
    t8 = call Http.find(t1, t4, t7)
    at = t8
    if:
        t9 = load at
        t10 = ge t9, 0 i32
    then t10:
        t11 = load at
        t12 = ref path
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        t14 = ref method
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t11
    end
    declare clean String
    t16 = load alloc.current
    t17 = array []
    t18 = nq t16, t17
    if:
    then t18:
        t19 = attr clean, 3 i32
        t20 = attr t19, 0 i32
        t20 = 1 i32
        t21 = attr t19, 1 i32
        t22 = cast t21 to &Maybe<&Heap>.some
        t23 = attr t22, 0 i32
        t23 = t16
    end
    t24 = load self
    t25 = ref t24
    t26 = ref path
    declare copy String
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = call Http.routePath(t25, t28)
    clean = t29
    t30 = load self
    t31 = attr t30, 0 i32
    t32 = attr t31, 1 i32
    t33 = load t32
    t34 = call Range.new(0 i32, t33)
    declare new.value Range
    new.value = t34
    t35 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t36 = ref i.index
        t37 = ref i
        t38 = call operator.in(t35, t36, t37)
    then t38:
        declare r Route
        t39 = attr r, 0 i32
        t40 = load alloc.current
        t41 = array []
        t42 = nq t40, t41
        if:
        then t42:
            t43 = attr t39, 3 i32
            t44 = attr t43, 0 i32
            t44 = 1 i32
            t45 = attr t43, 1 i32
            t46 = cast t45 to &Maybe<&Heap>.some
            t47 = attr t46, 0 i32
            t47 = t40
        end
        t48 = attr r, 1 i32
        t49 = load alloc.current
        t50 = array []
        t51 = nq t49, t50
        if:
        then t51:
            t52 = attr t48, 3 i32
            t53 = attr t52, 0 i32
            t53 = 1 i32
            t54 = attr t52, 1 i32
            t55 = cast t54 to &Maybe<&Heap>.some
            t56 = attr t55, 0 i32
            t56 = t49
        end
        t57 = attr r, 2 i32
        t58 = load self
        t59 = attr t58, 0 i32
        t60 = ref t59
        t61 = load i
        t62 = call operator[](t60, t61)
        t63 = load t62
        t64 = ref t62
        declare copy Route
        t65 = ref copy
        call operator=(t65, t64)
        t66 = load copy
        r = t66
        if:
            t67 = attr r, 0 i32
            t68 = ref t67
            t69 = ref method
            t70 = call operator==(t68, t69)
        then t70:
            if:
                t71 = load self
                t72 = ref t71
                t73 = attr r, 1 i32
                t74 = ref t73
                declare copy String
                t75 = ref copy
                call operator=(t75, t74)
                t76 = load copy
                t77 = ref clean
                declare copy String
                t78 = ref copy
                call operator=(t78, t77)
                t79 = load copy
                t80 = load req
                t81 = attr t80, 6 i32
                t82 = ref t81
                t83 = call Http.matchParams(t72, t76, t79, t82)
            then t83:
                t84 = load i
                t85 = attr r, 1 i32
                t86 = ref t85
                t87 = cast t86 to &Array<char>
                call operator.clean(t87)
                t88 = attr r, 0 i32
                t89 = ref t88
                t90 = cast t89 to &Array<char>
                call operator.clean(t90)
                t91 = ref clean
                t92 = cast t91 to &Array<char>
                call operator.clean(t92)
                t93 = ref path
                t94 = cast t93 to &Array<char>
                call operator.clean(t94)
                t95 = ref method
                t96 = cast t95 to &Array<char>
                call operator.clean(t96)
                return t84
            end
        end
        t97 = attr r, 1 i32
        t98 = ref t97
        t99 = cast t98 to &Array<char>
        call operator.clean(t99)
        t100 = attr r, 0 i32
        t101 = ref t100
        t102 = cast t101 to &Array<char>
        call operator.clean(t102)
    end
    t103 = ref clean
    t104 = cast t103 to &Array<char>
    call operator.clean(t104)
    t105 = ref path
    t106 = cast t105 to &Array<char>
    call operator.clean(t106)
    t107 = ref method
    t108 = cast t107 to &Array<char>
    call operator.clean(t108)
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
    declare copy Array<ApiNote>
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = load left
    t18 = attr t17, 1 i32
    t19 = ref t18
    call operator.clean(t19)
    t11 = t16
    t20 = load left
    t21 = attr t20, 2 i32
    t22 = load right
    t23 = attr t22, 2 i32
    t24 = ref t23
    declare copy Server
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    t21 = t26
    t27 = load left
    t28 = attr t27, 3 i32
    t29 = load right
    t30 = attr t29, 3 i32
    t31 = load t30
    t28 = t31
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
    t52 = load left
    t53 = attr t52, 6 i32
    t54 = load right
    t55 = attr t54, 6 i32
    t56 = ref t55
    declare copy Array<String>
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = load left
    t60 = attr t59, 6 i32
    t61 = ref t60
    call operator.clean(t61)
    t53 = t58
    t62 = load left
    t63 = attr t62, 7 i32
    t64 = load right
    t65 = attr t64, 7 i32
    t66 = load t65
    t63 = t66
    t67 = load left
    t68 = attr t67, 8 i32
    t69 = load right
    t70 = attr t69, 8 i32
    t71 = load t70
    t68 = t71
    t72 = load left
    t73 = attr t72, 9 i32
    t74 = load right
    t75 = attr t74, 9 i32
    t76 = ref t75
    declare copy Mutex
    t77 = ref copy
    call operator=(t77, t76)
    t78 = load copy
    t79 = load left
    t80 = attr t79, 9 i32
    t81 = ref t80
    call operator.clean(t81)
    t73 = t78
    t82 = load left
    t83 = attr t82, 10 i32
    t84 = load right
    t85 = attr t84, 10 i32
    t86 = ref t85
    declare copy Cond
    t87 = ref copy
    call operator=(t87, t86)
    t88 = load copy
    t89 = load left
    t90 = attr t89, 10 i32
    t91 = ref t90
    call operator.clean(t91)
    t83 = t88
    t92 = load left
    t93 = attr t92, 11 i32
    t94 = load right
    t95 = attr t94, 11 i32
    t96 = ref t95
    declare copy Watch
    t97 = ref copy
    call operator=(t97, t96)
    t98 = load copy
    t99 = load left
    t100 = attr t99, 11 i32
    t101 = attr t100, 1 i32
    t102 = ref t101
    call operator.clean(t102)
    t103 = attr t100, 0 i32
    t104 = ref t103
    call operator.clean(t104)
    t93 = t98
    t105 = load left
    t106 = attr t105, 12 i32
    t107 = load right
    t108 = attr t107, 12 i32
    t109 = load t108
    t106 = t109
    t110 = load left
    t111 = attr t110, 13 i32
    t112 = load right
    t113 = attr t112, 13 i32
    t114 = load t113
    t111 = t114
    t115 = load left
    t116 = attr t115, 14 i32
    t117 = load right
    t118 = attr t117, 14 i32
    t119 = load t118
    t116 = t119
    t120 = load right
    t121 = attr t120, 12 i32
    t122 = array []
    t121 = t122
    t123 = load right
    t124 = attr t123, 13 i32
    t124 = 0 i32
    t125 = load right
    t126 = attr t125, 14 i32
    t126 = 0 i32
    t127 = load left
    t128 = attr t127, 15 i32
    t129 = load right
    t130 = attr t129, 15 i32
    t131 = ref t130
    declare copy Array<i32>
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = load left
    t135 = attr t134, 15 i32
    t136 = ref t135
    call operator.clean(t136)
    t128 = t133
    t137 = load left
    t138 = attr t137, 16 i32
    t139 = load right
    t140 = attr t139, 16 i32
    t141 = load t140
    t138 = t141
    t142 = load left
    t143 = attr t142, 17 i32
    t144 = load right
    t145 = attr t144, 17 i32
    t146 = load t145
    t143 = t146
    t147 = load left
    t148 = attr t147, 18 i32
    t149 = load right
    t150 = attr t149, 18 i32
    t151 = ref t150
    declare copy Array<Thread>
    t152 = ref copy
    call operator=(t152, t151)
    t153 = load copy
    t154 = load left
    t155 = attr t154, 18 i32
    t156 = ref t155
    call operator.clean(t156)
    t148 = t153
    t157 = load left
    t158 = attr t157, 19 i32
    t159 = load right
    t160 = attr t159, 19 i32
    t161 = load t160
    t158 = t161
    t162 = load left
    t163 = attr t162, 20 i32
    t164 = load right
    t165 = attr t164, 20 i32
    t166 = load t165
    t163 = t166
    t167 = load left
    t168 = attr t167, 21 i32
    t169 = load right
    t170 = attr t169, 21 i32
    t171 = load t170
    t168 = t171
    t172 = load right
    t173 = attr t172, 20 i32
    t173 = -1 i32
    t174 = load right
    t175 = attr t174, 21 i32
    t175 = -1 i32
    t176 = load left
    t177 = attr t176, 22 i32
    t178 = load right
    t179 = attr t178, 22 i32
    t180 = load t179
    t177 = t180
    t181 = load left
    t182 = attr t181, 23 i32
    t183 = load right
    t184 = attr t183, 23 i32
    t185 = load t184
    t182 = t185
    t186 = load left
    t187 = attr t186, 24 i32
    t188 = load right
    t189 = attr t188, 24 i32
    t190 = ref t189
    declare copy Array<String>
    t191 = ref copy
    call operator=(t191, t190)
    t192 = load copy
    t193 = load left
    t194 = attr t193, 24 i32
    t195 = ref t194
    call operator.clean(t195)
    t187 = t192
    t196 = load left
    t197 = attr t196, 25 i32
    t198 = load right
    t199 = attr t198, 25 i32
    t200 = load t199
    t197 = t200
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
fn operator=(left &ApiNote, right &ApiNote) void:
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
    declare copy Json
    t49 = ref copy
    call operator=(t49, t48)
    t50 = load copy
    t51 = load left
    t52 = attr t51, 4 i32
    t53 = attr t52, 7 i32
    t54 = ref t53
    call operator.clean(t54)
    t55 = attr t52, 6 i32
    t56 = ref t55
    call operator.clean(t56)
    t57 = attr t52, 5 i32
    t58 = ref t57
    call operator.clean(t58)
    t59 = attr t52, 4 i32
    t60 = ref t59
    t61 = cast t60 to &Array<char>
    call operator.clean(t61)
    t62 = attr t52, 3 i32
    t63 = ref t62
    t64 = cast t63 to &Array<char>
    call operator.clean(t64)
    t45 = t50
    t65 = load left
    t66 = attr t65, 5 i32
    t67 = load right
    t68 = attr t67, 5 i32
    t69 = ref t68
    declare copy Json
    t70 = ref copy
    call operator=(t70, t69)
    t71 = load copy
    t72 = load left
    t73 = attr t72, 5 i32
    t74 = attr t73, 7 i32
    t75 = ref t74
    call operator.clean(t75)
    t76 = attr t73, 6 i32
    t77 = ref t76
    call operator.clean(t77)
    t78 = attr t73, 5 i32
    t79 = ref t78
    call operator.clean(t79)
    t80 = attr t73, 4 i32
    t81 = ref t80
    t82 = cast t81 to &Array<char>
    call operator.clean(t82)
    t83 = attr t73, 3 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t66 = t71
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
fn operator=(left &Request, right &Request) void:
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
    t48 = load t47
    t45 = t48
    t49 = load left
    t50 = attr t49, 5 i32
    t51 = load right
    t52 = attr t51, 5 i32
    t53 = ref t52
    declare copy Map<String,String>
    t54 = ref copy
    call operator=(t54, t53)
    t55 = load copy
    t56 = load left
    t57 = attr t56, 5 i32
    t58 = ref t57
    call operator.clean(t58)
    t59 = attr t57, 8 i32
    t60 = ref t59
    call operator.clean(t60)
    t61 = attr t57, 1 i32
    t62 = ref t61
    t63 = cast t62 to &Array<char>
    call operator.clean(t63)
    t64 = attr t57, 0 i32
    t65 = ref t64
    t66 = cast t65 to &Array<char>
    call operator.clean(t66)
    t50 = t55
    t67 = load left
    t68 = attr t67, 6 i32
    t69 = load right
    t70 = attr t69, 6 i32
    t71 = ref t70
    declare copy Map<String,String>
    t72 = ref copy
    call operator=(t72, t71)
    t73 = load copy
    t74 = load left
    t75 = attr t74, 6 i32
    t76 = ref t75
    call operator.clean(t76)
    t77 = attr t75, 8 i32
    t78 = ref t77
    call operator.clean(t78)
    t79 = attr t75, 1 i32
    t80 = ref t79
    t81 = cast t80 to &Array<char>
    call operator.clean(t81)
    t82 = attr t75, 0 i32
    t83 = ref t82
    t84 = cast t83 to &Array<char>
    call operator.clean(t84)
    t68 = t73
    t85 = load left
    t86 = attr t85, 7 i32
    t87 = load right
    t88 = attr t87, 7 i32
    t89 = ref t88
    declare copy Map<String,String>
    t90 = ref copy
    call operator=(t90, t89)
    t91 = load copy
    t92 = load left
    t93 = attr t92, 7 i32
    t94 = ref t93
    call operator.clean(t94)
    t95 = attr t93, 8 i32
    t96 = ref t95
    call operator.clean(t96)
    t97 = attr t93, 1 i32
    t98 = ref t97
    t99 = cast t98 to &Array<char>
    call operator.clean(t99)
    t100 = attr t93, 0 i32
    t101 = ref t100
    t102 = cast t101 to &Array<char>
    call operator.clean(t102)
    t86 = t91
    t103 = load left
    t104 = attr t103, 8 i32
    t105 = load right
    t106 = attr t105, 8 i32
    t107 = ref t106
    declare copy String
    t108 = ref copy
    call operator=(t108, t107)
    t109 = load copy
    t110 = load left
    t111 = attr t110, 8 i32
    t112 = ref t111
    t113 = cast t112 to &Array<char>
    call operator.clean(t113)
    t104 = t109
    t114 = load left
    t115 = attr t114, 9 i32
    t116 = load right
    t117 = attr t116, 9 i32
    t118 = load t117
    t115 = t118
    return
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
    declare copy Map<String,String>
    t26 = ref copy
    call operator=(t26, t25)
    t27 = load copy
    t28 = load left
    t29 = attr t28, 3 i32
    t30 = ref t29
    call operator.clean(t30)
    t31 = attr t29, 8 i32
    t32 = ref t31
    call operator.clean(t32)
    t33 = attr t29, 1 i32
    t34 = ref t33
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    t36 = attr t29, 0 i32
    t37 = ref t36
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    t22 = t27
    t39 = load left
    t40 = attr t39, 4 i32
    t41 = load right
    t42 = attr t41, 4 i32
    t43 = ref t42
    declare copy Array<String>
    t44 = ref copy
    call operator=(t44, t43)
    t45 = load copy
    t46 = load left
    t47 = attr t46, 4 i32
    t48 = ref t47
    call operator.clean(t48)
    t40 = t45
    t49 = load left
    t50 = attr t49, 5 i32
    t51 = load right
    t52 = attr t51, 5 i32
    t53 = load t52
    t50 = t53
    t54 = load left
    t55 = attr t54, 6 i32
    t56 = load right
    t57 = attr t56, 6 i32
    t58 = load t57
    t55 = t58
    return
end
fn problem(res Response, why String) Response:
    declare doc Json
    t0 = attr doc, 0 i32
    t1 = attr doc, 1 i32
    t2 = attr doc, 2 i32
    t3 = attr doc, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr doc, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr doc, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr doc, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr doc, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = call Json.object()
    doc = t48
    t49 = ref doc
    t50 = array "error"
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = ref why
    declare copy String
    t54 = ref copy
    call operator=(t54, t53)
    t55 = load copy
    t56 = call Json.text(t55)
    call Json.put(t49, t52, t56)
    t57 = ref res
    t58 = ref doc
    declare copy Json
    t59 = ref copy
    call operator=(t59, t58)
    t60 = load copy
    t61 = call Response.json(t57, t60)
    t62 = attr doc, 7 i32
    t63 = ref t62
    call operator.clean(t63)
    t64 = attr doc, 6 i32
    t65 = ref t64
    call operator.clean(t65)
    t66 = attr doc, 5 i32
    t67 = ref t66
    call operator.clean(t67)
    t68 = attr doc, 4 i32
    t69 = ref t68
    t70 = cast t69 to &Array<char>
    call operator.clean(t70)
    t71 = attr doc, 3 i32
    t72 = ref t71
    t73 = cast t72 to &Array<char>
    call operator.clean(t73)
    t74 = ref why
    t75 = cast t74 to &Array<char>
    call operator.clean(t75)
    t76 = attr res, 4 i32
    t77 = ref t76
    call operator.clean(t77)
    t78 = attr res, 3 i32
    t79 = ref t78
    call operator.clean(t79)
    t80 = attr t78, 8 i32
    t81 = ref t80
    call operator.clean(t81)
    t82 = attr t78, 1 i32
    t83 = ref t82
    t84 = cast t83 to &Array<char>
    call operator.clean(t84)
    t85 = attr t78, 0 i32
    t86 = ref t85
    t87 = cast t86 to &Array<char>
    call operator.clean(t87)
    t88 = attr res, 2 i32
    t89 = ref t88
    t90 = cast t89 to &Array<char>
    call operator.clean(t90)
    return t61
end
fn book(req &Request) Response:
    declare doc Json
    t0 = attr doc, 0 i32
    t1 = attr doc, 1 i32
    t2 = attr doc, 2 i32
    t3 = attr doc, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr doc, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr doc, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr doc, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr doc, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    declare match.62993 Json
    t48 = load req
    t49 = ref t48
    t50 = call Request.doc(t49)
    declare doc.value Promise<Json>
    doc.value = t50
    t51 = attr doc.value, 0 i32
    t52 = load t51
    if:
        t53 = eq t52, 2 i32
    then t53:
        t54 = attr doc.value, 1 i32
        t55 = cast t54 to &Promise<Json>.fail
        declare e &String
        t56 = attr t55, 0 i32
        e = t56
        t57 = call Response.badRequest()
        t58 = load e
        t59 = ref t58
        declare copy String
        t60 = ref copy
        call operator=(t60, t59)
        t61 = load copy
        t62 = call problem(t57, t61)
        t63 = attr doc.value, 0 i32
        t64 = load t63
        if:
            t65 = eq t64, 1 i32
        then t65:
            t66 = attr doc.value, 1 i32
            t67 = cast t66 to &Promise<Json>.ok
            t68 = attr t67, 0 i32
            t69 = attr t68, 7 i32
            t70 = ref t69
            call operator.clean(t70)
            t71 = attr t68, 6 i32
            t72 = ref t71
            call operator.clean(t72)
            t73 = attr t68, 5 i32
            t74 = ref t73
            call operator.clean(t74)
            t75 = attr t68, 4 i32
            t76 = ref t75
            t77 = cast t76 to &Array<char>
            call operator.clean(t77)
            t78 = attr t68, 3 i32
            t79 = ref t78
            t80 = cast t79 to &Array<char>
            call operator.clean(t80)
        elif:
            t81 = eq t64, 2 i32
        then t81:
            t82 = attr doc.value, 1 i32
            t83 = cast t82 to &Promise<Json>.fail
            t84 = attr t83, 0 i32
            t85 = ref t84
            t86 = cast t85 to &Array<char>
            call operator.clean(t86)
        end
        return t62
    elif:
        t87 = eq t52, 0 i32
    then t87:
        t88 = call Response.badRequest()
        t89 = array "pending"
        declare copy String
        t90 = ref copy
        call operator=(t90, t89)
        t91 = load copy
        t92 = call problem(t88, t91)
        t93 = attr doc.value, 0 i32
        t94 = load t93
        if:
            t95 = eq t94, 1 i32
        then t95:
            t96 = attr doc.value, 1 i32
            t97 = cast t96 to &Promise<Json>.ok
            t98 = attr t97, 0 i32
            t99 = attr t98, 7 i32
            t100 = ref t99
            call operator.clean(t100)
            t101 = attr t98, 6 i32
            t102 = ref t101
            call operator.clean(t102)
            t103 = attr t98, 5 i32
            t104 = ref t103
            call operator.clean(t104)
            t105 = attr t98, 4 i32
            t106 = ref t105
            t107 = cast t106 to &Array<char>
            call operator.clean(t107)
            t108 = attr t98, 3 i32
            t109 = ref t108
            t110 = cast t109 to &Array<char>
            call operator.clean(t110)
        elif:
            t111 = eq t94, 2 i32
        then t111:
            t112 = attr doc.value, 1 i32
            t113 = cast t112 to &Promise<Json>.fail
            t114 = attr t113, 0 i32
            t115 = ref t114
            t116 = cast t115 to &Array<char>
            call operator.clean(t116)
        end
        return t92
    elif:
        t117 = eq t52, 1 i32
    then t117:
        t118 = attr doc.value, 1 i32
        t119 = cast t118 to &Promise<Json>.ok
        declare got &Json
        t120 = attr t119, 0 i32
        got = t120
        t121 = load got
        t122 = ref t121
        declare copy Json
        t123 = ref copy
        call operator=(t123, t122)
        t124 = load copy
        match.62993 = t124
    end
    t125 = load match.62993
    doc = t125
    t126 = attr doc.value, 0 i32
    t127 = load t126
    if:
        t128 = eq t127, 1 i32
    then t128:
        t129 = attr doc.value, 1 i32
        t130 = cast t129 to &Promise<Json>.ok
        t131 = attr t130, 0 i32
        t132 = attr t131, 7 i32
        t133 = ref t132
        call operator.clean(t133)
        t134 = attr t131, 6 i32
        t135 = ref t134
        call operator.clean(t135)
        t136 = attr t131, 5 i32
        t137 = ref t136
        call operator.clean(t137)
        t138 = attr t131, 4 i32
        t139 = ref t138
        t140 = cast t139 to &Array<char>
        call operator.clean(t140)
        t141 = attr t131, 3 i32
        t142 = ref t141
        t143 = cast t142 to &Array<char>
        call operator.clean(t143)
    elif:
        t144 = eq t127, 2 i32
    then t144:
        t145 = attr doc.value, 1 i32
        t146 = cast t145 to &Promise<Json>.fail
        t147 = attr t146, 0 i32
        t148 = ref t147
        t149 = cast t148 to &Array<char>
        call operator.clean(t149)
    end
    if:
        t150 = ref doc
        declare list Array<String>
        t151 = array "name"
        declare copy String
        t152 = ref copy
        call operator=(t152, t151)
        t153 = load copy
        t154 = ref list
        call Array<String>.push(t154, t153)
        t155 = array "seats"
        declare copy String
        t156 = ref copy
        call operator=(t156, t155)
        t157 = load copy
        t158 = ref list
        call Array<String>.push(t158, t157)
        t159 = load list
        t160 = call Json.miss(t150, t159)
        declare miss.value Array<String>
        miss.value = t160
        t161 = attr miss.value, 1 i32
        t162 = load t161
        t163 = gt t162, 0 i32
    then t163:
        t164 = call Response.badRequest()
        t165 = array "need name and seats"
        declare copy String
        t166 = ref copy
        call operator=(t166, t165)
        t167 = load copy
        t168 = call problem(t164, t167)
        t169 = ref miss.value
        call operator.clean(t169)
        t170 = attr doc, 7 i32
        t171 = ref t170
        call operator.clean(t171)
        t172 = attr doc, 6 i32
        t173 = ref t172
        call operator.clean(t173)
        t174 = attr doc, 5 i32
        t175 = ref t174
        call operator.clean(t175)
        t176 = attr doc, 4 i32
        t177 = ref t176
        t178 = cast t177 to &Array<char>
        call operator.clean(t178)
        t179 = attr doc, 3 i32
        t180 = ref t179
        t181 = cast t180 to &Array<char>
        call operator.clean(t181)
        return t168
    end
    t182 = ref miss.value
    call operator.clean(t182)
    declare saved Json
    t183 = attr saved, 0 i32
    t184 = attr saved, 1 i32
    t185 = attr saved, 2 i32
    t186 = attr saved, 3 i32
    t187 = load alloc.current
    t188 = array []
    t189 = nq t187, t188
    if:
    then t189:
        t190 = attr t186, 3 i32
        t191 = attr t190, 0 i32
        t191 = 1 i32
        t192 = attr t190, 1 i32
        t193 = cast t192 to &Maybe<&Heap>.some
        t194 = attr t193, 0 i32
        t194 = t187
    end
    t195 = attr saved, 4 i32
    t196 = load alloc.current
    t197 = array []
    t198 = nq t196, t197
    if:
    then t198:
        t199 = attr t195, 3 i32
        t200 = attr t199, 0 i32
        t200 = 1 i32
        t201 = attr t199, 1 i32
        t202 = cast t201 to &Maybe<&Heap>.some
        t203 = attr t202, 0 i32
        t203 = t196
    end
    t204 = attr saved, 5 i32
    t205 = load alloc.current
    t206 = array []
    t207 = nq t205, t206
    if:
    then t207:
        t208 = attr t204, 3 i32
        t209 = attr t208, 0 i32
        t209 = 1 i32
        t210 = attr t208, 1 i32
        t211 = cast t210 to &Maybe<&Heap>.some
        t212 = attr t211, 0 i32
        t212 = t205
    end
    t213 = attr saved, 6 i32
    t214 = load alloc.current
    t215 = array []
    t216 = nq t214, t215
    if:
    then t216:
        t217 = attr t213, 3 i32
        t218 = attr t217, 0 i32
        t218 = 1 i32
        t219 = attr t217, 1 i32
        t220 = cast t219 to &Maybe<&Heap>.some
        t221 = attr t220, 0 i32
        t221 = t214
    end
    t222 = attr saved, 7 i32
    t223 = load alloc.current
    t224 = array []
    t225 = nq t223, t224
    if:
    then t225:
        t226 = attr t222, 3 i32
        t227 = attr t226, 0 i32
        t227 = 1 i32
        t228 = attr t226, 1 i32
        t229 = cast t228 to &Maybe<&Heap>.some
        t230 = attr t229, 0 i32
        t230 = t223
    end
    t231 = call Json.object()
    saved = t231
    t232 = ref saved
    t233 = array "name"
    declare copy String
    t234 = ref copy
    call operator=(t234, t233)
    t235 = load copy
    t236 = ref doc
    t237 = array "name"
    declare copy String
    t238 = ref copy
    call operator=(t238, t237)
    t239 = load copy
    t240 = call Json.textAt(t236, t239)
    t241 = call Json.text(t240)
    call Json.put(t232, t235, t241)
    t242 = ref saved
    t243 = array "seats"
    declare copy String
    t244 = ref copy
    call operator=(t244, t243)
    t245 = load copy
    t246 = ref doc
    t247 = array "seats"
    declare copy String
    t248 = ref copy
    call operator=(t248, t247)
    t249 = load copy
    t250 = call Json.numAt(t246, t249)
    t251 = cast t250 to i64
    t252 = call Json.num(t251)
    call Json.put(t242, t245, t252)
    t253 = call Response.created()
    declare created.value Response
    created.value = t253
    t254 = ref created.value
    t255 = ref saved
    declare copy Json
    t256 = ref copy
    call operator=(t256, t255)
    t257 = load copy
    t258 = call Response.json(t254, t257)
    t259 = attr created.value, 4 i32
    t260 = ref t259
    call operator.clean(t260)
    t261 = attr created.value, 3 i32
    t262 = ref t261
    call operator.clean(t262)
    t263 = attr t261, 8 i32
    t264 = ref t263
    call operator.clean(t264)
    t265 = attr t261, 1 i32
    t266 = ref t265
    t267 = cast t266 to &Array<char>
    call operator.clean(t267)
    t268 = attr t261, 0 i32
    t269 = ref t268
    t270 = cast t269 to &Array<char>
    call operator.clean(t270)
    t271 = attr created.value, 2 i32
    t272 = ref t271
    t273 = cast t272 to &Array<char>
    call operator.clean(t273)
    t274 = attr saved, 7 i32
    t275 = ref t274
    call operator.clean(t275)
    t276 = attr saved, 6 i32
    t277 = ref t276
    call operator.clean(t277)
    t278 = attr saved, 5 i32
    t279 = ref t278
    call operator.clean(t279)
    t280 = attr saved, 4 i32
    t281 = ref t280
    t282 = cast t281 to &Array<char>
    call operator.clean(t282)
    t283 = attr saved, 3 i32
    t284 = ref t283
    t285 = cast t284 to &Array<char>
    call operator.clean(t285)
    t286 = attr doc, 7 i32
    t287 = ref t286
    call operator.clean(t287)
    t288 = attr doc, 6 i32
    t289 = ref t288
    call operator.clean(t289)
    t290 = attr doc, 5 i32
    t291 = ref t290
    call operator.clean(t291)
    t292 = attr doc, 4 i32
    t293 = ref t292
    t294 = cast t293 to &Array<char>
    call operator.clean(t294)
    t295 = attr doc, 3 i32
    t296 = ref t295
    t297 = cast t296 to &Array<char>
    call operator.clean(t297)
    return t258
end
fn show(req &Request) Response:
    declare doc Json
    t0 = attr doc, 0 i32
    t1 = attr doc, 1 i32
    t2 = attr doc, 2 i32
    t3 = attr doc, 3 i32
    t4 = load alloc.current
    t5 = array []
    t6 = nq t4, t5
    if:
    then t6:
        t7 = attr t3, 3 i32
        t8 = attr t7, 0 i32
        t8 = 1 i32
        t9 = attr t7, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        t11 = attr t10, 0 i32
        t11 = t4
    end
    t12 = attr doc, 4 i32
    t13 = load alloc.current
    t14 = array []
    t15 = nq t13, t14
    if:
    then t15:
        t16 = attr t12, 3 i32
        t17 = attr t16, 0 i32
        t17 = 1 i32
        t18 = attr t16, 1 i32
        t19 = cast t18 to &Maybe<&Heap>.some
        t20 = attr t19, 0 i32
        t20 = t13
    end
    t21 = attr doc, 5 i32
    t22 = load alloc.current
    t23 = array []
    t24 = nq t22, t23
    if:
    then t24:
        t25 = attr t21, 3 i32
        t26 = attr t25, 0 i32
        t26 = 1 i32
        t27 = attr t25, 1 i32
        t28 = cast t27 to &Maybe<&Heap>.some
        t29 = attr t28, 0 i32
        t29 = t22
    end
    t30 = attr doc, 6 i32
    t31 = load alloc.current
    t32 = array []
    t33 = nq t31, t32
    if:
    then t33:
        t34 = attr t30, 3 i32
        t35 = attr t34, 0 i32
        t35 = 1 i32
        t36 = attr t34, 1 i32
        t37 = cast t36 to &Maybe<&Heap>.some
        t38 = attr t37, 0 i32
        t38 = t31
    end
    t39 = attr doc, 7 i32
    t40 = load alloc.current
    t41 = array []
    t42 = nq t40, t41
    if:
    then t42:
        t43 = attr t39, 3 i32
        t44 = attr t43, 0 i32
        t44 = 1 i32
        t45 = attr t43, 1 i32
        t46 = cast t45 to &Maybe<&Heap>.some
        t47 = attr t46, 0 i32
        t47 = t40
    end
    t48 = call Json.object()
    doc = t48
    t49 = ref doc
    t50 = array "id"
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = load req
    t54 = ref t53
    t55 = array "id"
    declare copy String
    t56 = ref copy
    call operator=(t56, t55)
    t57 = load copy
    t58 = call Request.param(t54, t57)
    t59 = call Json.text(t58)
    call Json.put(t49, t52, t59)
    t60 = ref doc
    t61 = array "view"
    declare copy String
    t62 = ref copy
    call operator=(t62, t61)
    t63 = load copy
    t64 = load req
    t65 = ref t64
    t66 = array "view"
    declare copy String
    t67 = ref copy
    call operator=(t67, t66)
    t68 = load copy
    t69 = call Request.query(t65, t68)
    t70 = call Json.text(t69)
    call Json.put(t60, t63, t70)
    t71 = call Response.ok()
    declare ok.value Response
    ok.value = t71
    t72 = ref ok.value
    t73 = ref doc
    declare copy Json
    t74 = ref copy
    call operator=(t74, t73)
    t75 = load copy
    t76 = call Response.json(t72, t75)
    t77 = attr ok.value, 4 i32
    t78 = ref t77
    call operator.clean(t78)
    t79 = attr ok.value, 3 i32
    t80 = ref t79
    call operator.clean(t80)
    t81 = attr t79, 8 i32
    t82 = ref t81
    call operator.clean(t82)
    t83 = attr t79, 1 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t86 = attr t79, 0 i32
    t87 = ref t86
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    t89 = attr ok.value, 2 i32
    t90 = ref t89
    t91 = cast t90 to &Array<char>
    call operator.clean(t91)
    t92 = attr doc, 7 i32
    t93 = ref t92
    call operator.clean(t93)
    t94 = attr doc, 6 i32
    t95 = ref t94
    call operator.clean(t95)
    t96 = attr doc, 5 i32
    t97 = ref t96
    call operator.clean(t97)
    t98 = attr doc, 4 i32
    t99 = ref t98
    t100 = cast t99 to &Array<char>
    call operator.clean(t100)
    t101 = attr doc, 3 i32
    t102 = ref t101
    t103 = cast t102 to &Array<char>
    call operator.clean(t103)
    return t76
end
fn send(app &Http, method String, path String, body String) Response:
    declare sock Socket
    t0 = attr sock, 0 i32
    declare raw String
    t1 = load alloc.current
    t2 = array []
    t3 = nq t1, t2
    if:
    then t3:
        t4 = attr raw, 3 i32
        t5 = attr t4, 0 i32
        t5 = 1 i32
        t6 = attr t4, 1 i32
        t7 = cast t6 to &Maybe<&Heap>.some
        t8 = attr t7, 0 i32
        t8 = t1
    end
    t9 = array ""
    t10 = ref method
    t11 = call operator$(t10)
    t12 = array " "
    t13 = ref path
    t14 = call operator$(t13)
    t15 = array " HTTP/1.1\nContent-Length: "
    t16 = attr body, 1 i32
    t17 = load t16
    t18 = array "\n\n"
    t19 = ref body
    t20 = call operator$(t19)
    t21 = array ""
    t22 = format "%s%s%s%s%s%d%s%s%s", t9, t11, t12, t14, t15, t17, t18, t20, t21
    declare copy String
    t23 = ref copy
    call operator=(t23, t22)
    t24 = load copy
    raw = t24
    free t22
    declare req Request
    t25 = attr req, 0 i32
    t26 = load alloc.current
    t27 = array []
    t28 = nq t26, t27
    if:
    then t28:
        t29 = attr t25, 3 i32
        t30 = attr t29, 0 i32
        t30 = 1 i32
        t31 = attr t29, 1 i32
        t32 = cast t31 to &Maybe<&Heap>.some
        t33 = attr t32, 0 i32
        t33 = t26
    end
    t34 = attr req, 1 i32
    t35 = load alloc.current
    t36 = array []
    t37 = nq t35, t36
    if:
    then t37:
        t38 = attr t34, 3 i32
        t39 = attr t38, 0 i32
        t39 = 1 i32
        t40 = attr t38, 1 i32
        t41 = cast t40 to &Maybe<&Heap>.some
        t42 = attr t41, 0 i32
        t42 = t35
    end
    t43 = attr req, 2 i32
    t44 = load alloc.current
    t45 = array []
    t46 = nq t44, t45
    if:
    then t46:
        t47 = attr t43, 3 i32
        t48 = attr t47, 0 i32
        t48 = 1 i32
        t49 = attr t47, 1 i32
        t50 = cast t49 to &Maybe<&Heap>.some
        t51 = attr t50, 0 i32
        t51 = t44
    end
    t52 = attr req, 3 i32
    t53 = load alloc.current
    t54 = array []
    t55 = nq t53, t54
    if:
    then t55:
        t56 = attr t52, 3 i32
        t57 = attr t56, 0 i32
        t57 = 1 i32
        t58 = attr t56, 1 i32
        t59 = cast t58 to &Maybe<&Heap>.some
        t60 = attr t59, 0 i32
        t60 = t53
    end
    t61 = attr req, 4 i32
    t62 = attr t61, 0 i32
    t63 = attr req, 5 i32
    t64 = load alloc.current
    t65 = array []
    t66 = nq t64, t65
    if:
    then t66:
        t67 = attr t63, 9 i32
        t68 = attr t67, 0 i32
        t68 = 1 i32
        t69 = attr t67, 1 i32
        t70 = cast t69 to &Maybe<&Heap>.some
        t71 = attr t70, 0 i32
        t71 = t64
    end
    t72 = attr t63, 0 i32
    t73 = load alloc.current
    t74 = array []
    t75 = nq t73, t74
    if:
    then t75:
        t76 = attr t72, 3 i32
        t77 = attr t76, 0 i32
        t77 = 1 i32
        t78 = attr t76, 1 i32
        t79 = cast t78 to &Maybe<&Heap>.some
        t80 = attr t79, 0 i32
        t80 = t73
    end
    t81 = attr t63, 1 i32
    t82 = load alloc.current
    t83 = array []
    t84 = nq t82, t83
    if:
    then t84:
        t85 = attr t81, 3 i32
        t86 = attr t85, 0 i32
        t86 = 1 i32
        t87 = attr t85, 1 i32
        t88 = cast t87 to &Maybe<&Heap>.some
        t89 = attr t88, 0 i32
        t89 = t82
    end
    t90 = attr t63, 2 i32
    t91 = attr t63, 3 i32
    t92 = attr t63, 4 i32
    t93 = attr t63, 5 i32
    t94 = attr t63, 6 i32
    t95 = attr t63, 7 i32
    t96 = attr t63, 8 i32
    t97 = load alloc.current
    t98 = array []
    t99 = nq t97, t98
    if:
    then t99:
        t100 = attr t96, 3 i32
        t101 = attr t100, 0 i32
        t101 = 1 i32
        t102 = attr t100, 1 i32
        t103 = cast t102 to &Maybe<&Heap>.some
        t104 = attr t103, 0 i32
        t104 = t97
    end
    t105 = attr t63, 9 i32
    t106 = attr req, 6 i32
    t107 = load alloc.current
    t108 = array []
    t109 = nq t107, t108
    if:
    then t109:
        t110 = attr t106, 9 i32
        t111 = attr t110, 0 i32
        t111 = 1 i32
        t112 = attr t110, 1 i32
        t113 = cast t112 to &Maybe<&Heap>.some
        t114 = attr t113, 0 i32
        t114 = t107
    end
    t115 = attr t106, 0 i32
    t116 = load alloc.current
    t117 = array []
    t118 = nq t116, t117
    if:
    then t118:
        t119 = attr t115, 3 i32
        t120 = attr t119, 0 i32
        t120 = 1 i32
        t121 = attr t119, 1 i32
        t122 = cast t121 to &Maybe<&Heap>.some
        t123 = attr t122, 0 i32
        t123 = t116
    end
    t124 = attr t106, 1 i32
    t125 = load alloc.current
    t126 = array []
    t127 = nq t125, t126
    if:
    then t127:
        t128 = attr t124, 3 i32
        t129 = attr t128, 0 i32
        t129 = 1 i32
        t130 = attr t128, 1 i32
        t131 = cast t130 to &Maybe<&Heap>.some
        t132 = attr t131, 0 i32
        t132 = t125
    end
    t133 = attr t106, 2 i32
    t134 = attr t106, 3 i32
    t135 = attr t106, 4 i32
    t136 = attr t106, 5 i32
    t137 = attr t106, 6 i32
    t138 = attr t106, 7 i32
    t139 = attr t106, 8 i32
    t140 = load alloc.current
    t141 = array []
    t142 = nq t140, t141
    if:
    then t142:
        t143 = attr t139, 3 i32
        t144 = attr t143, 0 i32
        t144 = 1 i32
        t145 = attr t143, 1 i32
        t146 = cast t145 to &Maybe<&Heap>.some
        t147 = attr t146, 0 i32
        t147 = t140
    end
    t148 = attr t106, 9 i32
    t149 = attr req, 7 i32
    t150 = load alloc.current
    t151 = array []
    t152 = nq t150, t151
    if:
    then t152:
        t153 = attr t149, 9 i32
        t154 = attr t153, 0 i32
        t154 = 1 i32
        t155 = attr t153, 1 i32
        t156 = cast t155 to &Maybe<&Heap>.some
        t157 = attr t156, 0 i32
        t157 = t150
    end
    t158 = attr t149, 0 i32
    t159 = load alloc.current
    t160 = array []
    t161 = nq t159, t160
    if:
    then t161:
        t162 = attr t158, 3 i32
        t163 = attr t162, 0 i32
        t163 = 1 i32
        t164 = attr t162, 1 i32
        t165 = cast t164 to &Maybe<&Heap>.some
        t166 = attr t165, 0 i32
        t166 = t159
    end
    t167 = attr t149, 1 i32
    t168 = load alloc.current
    t169 = array []
    t170 = nq t168, t169
    if:
    then t170:
        t171 = attr t167, 3 i32
        t172 = attr t171, 0 i32
        t172 = 1 i32
        t173 = attr t171, 1 i32
        t174 = cast t173 to &Maybe<&Heap>.some
        t175 = attr t174, 0 i32
        t175 = t168
    end
    t176 = attr t149, 2 i32
    t177 = attr t149, 3 i32
    t178 = attr t149, 4 i32
    t179 = attr t149, 5 i32
    t180 = attr t149, 6 i32
    t181 = attr t149, 7 i32
    t182 = attr t149, 8 i32
    t183 = load alloc.current
    t184 = array []
    t185 = nq t183, t184
    if:
    then t185:
        t186 = attr t182, 3 i32
        t187 = attr t186, 0 i32
        t187 = 1 i32
        t188 = attr t186, 1 i32
        t189 = cast t188 to &Maybe<&Heap>.some
        t190 = attr t189, 0 i32
        t190 = t183
    end
    t191 = attr t149, 9 i32
    t192 = attr req, 8 i32
    t193 = load alloc.current
    t194 = array []
    t195 = nq t193, t194
    if:
    then t195:
        t196 = attr t192, 3 i32
        t197 = attr t196, 0 i32
        t197 = 1 i32
        t198 = attr t196, 1 i32
        t199 = cast t198 to &Maybe<&Heap>.some
        t200 = attr t199, 0 i32
        t200 = t193
    end
    t201 = attr req, 9 i32
    declare match.63840 Request
    t202 = ref raw
    declare copy String
    t203 = ref copy
    call operator=(t203, t202)
    t204 = load copy
    t205 = load sock
    t206 = call Request.parse(t204, t205)
    declare parse.value Promise<Http::Request>
    parse.value = t206
    t207 = attr parse.value, 0 i32
    t208 = load t207
    if:
        t209 = eq t208, 2 i32
    then t209:
        t210 = attr parse.value, 1 i32
        t211 = cast t210 to &Promise<Http::Request>.fail
        declare e &String
        t212 = attr t211, 0 i32
        e = t212
        t213 = call Response.badRequest()
        t214 = load e
        t215 = ref t214
        declare copy String
        t216 = ref copy
        call operator=(t216, t215)
        t217 = load copy
        t218 = call problem(t213, t217)
        t219 = attr parse.value, 0 i32
        t220 = load t219
        if:
            t221 = eq t220, 1 i32
        then t221:
            t222 = attr parse.value, 1 i32
            t223 = cast t222 to &Promise<Http::Request>.ok
            t224 = attr t223, 0 i32
            t225 = attr t224, 8 i32
            t226 = ref t225
            t227 = cast t226 to &Array<char>
            call operator.clean(t227)
            t228 = attr t224, 7 i32
            t229 = ref t228
            call operator.clean(t229)
            t230 = attr t228, 8 i32
            t231 = ref t230
            call operator.clean(t231)
            t232 = attr t228, 1 i32
            t233 = ref t232
            t234 = cast t233 to &Array<char>
            call operator.clean(t234)
            t235 = attr t228, 0 i32
            t236 = ref t235
            t237 = cast t236 to &Array<char>
            call operator.clean(t237)
            t238 = attr t224, 6 i32
            t239 = ref t238
            call operator.clean(t239)
            t240 = attr t238, 8 i32
            t241 = ref t240
            call operator.clean(t241)
            t242 = attr t238, 1 i32
            t243 = ref t242
            t244 = cast t243 to &Array<char>
            call operator.clean(t244)
            t245 = attr t238, 0 i32
            t246 = ref t245
            t247 = cast t246 to &Array<char>
            call operator.clean(t247)
            t248 = attr t224, 5 i32
            t249 = ref t248
            call operator.clean(t249)
            t250 = attr t248, 8 i32
            t251 = ref t250
            call operator.clean(t251)
            t252 = attr t248, 1 i32
            t253 = ref t252
            t254 = cast t253 to &Array<char>
            call operator.clean(t254)
            t255 = attr t248, 0 i32
            t256 = ref t255
            t257 = cast t256 to &Array<char>
            call operator.clean(t257)
            t258 = attr t224, 3 i32
            t259 = ref t258
            t260 = cast t259 to &Array<char>
            call operator.clean(t260)
            t261 = attr t224, 2 i32
            t262 = ref t261
            t263 = cast t262 to &Array<char>
            call operator.clean(t263)
            t264 = attr t224, 1 i32
            t265 = ref t264
            t266 = cast t265 to &Array<char>
            call operator.clean(t266)
            t267 = attr t224, 0 i32
            t268 = ref t267
            t269 = cast t268 to &Array<char>
            call operator.clean(t269)
        elif:
            t270 = eq t220, 2 i32
        then t270:
            t271 = attr parse.value, 1 i32
            t272 = cast t271 to &Promise<Http::Request>.fail
            t273 = attr t272, 0 i32
            t274 = ref t273
            t275 = cast t274 to &Array<char>
            call operator.clean(t275)
        end
        t276 = ref raw
        t277 = cast t276 to &Array<char>
        call operator.clean(t277)
        t278 = ref body
        t279 = cast t278 to &Array<char>
        call operator.clean(t279)
        t280 = ref path
        t281 = cast t280 to &Array<char>
        call operator.clean(t281)
        t282 = ref method
        t283 = cast t282 to &Array<char>
        call operator.clean(t283)
        return t218
    elif:
        t284 = eq t208, 0 i32
    then t284:
        t285 = call Response.badRequest()
        t286 = array "pending"
        declare copy String
        t287 = ref copy
        call operator=(t287, t286)
        t288 = load copy
        t289 = call problem(t285, t288)
        t290 = attr parse.value, 0 i32
        t291 = load t290
        if:
            t292 = eq t291, 1 i32
        then t292:
            t293 = attr parse.value, 1 i32
            t294 = cast t293 to &Promise<Http::Request>.ok
            t295 = attr t294, 0 i32
            t296 = attr t295, 8 i32
            t297 = ref t296
            t298 = cast t297 to &Array<char>
            call operator.clean(t298)
            t299 = attr t295, 7 i32
            t300 = ref t299
            call operator.clean(t300)
            t301 = attr t299, 8 i32
            t302 = ref t301
            call operator.clean(t302)
            t303 = attr t299, 1 i32
            t304 = ref t303
            t305 = cast t304 to &Array<char>
            call operator.clean(t305)
            t306 = attr t299, 0 i32
            t307 = ref t306
            t308 = cast t307 to &Array<char>
            call operator.clean(t308)
            t309 = attr t295, 6 i32
            t310 = ref t309
            call operator.clean(t310)
            t311 = attr t309, 8 i32
            t312 = ref t311
            call operator.clean(t312)
            t313 = attr t309, 1 i32
            t314 = ref t313
            t315 = cast t314 to &Array<char>
            call operator.clean(t315)
            t316 = attr t309, 0 i32
            t317 = ref t316
            t318 = cast t317 to &Array<char>
            call operator.clean(t318)
            t319 = attr t295, 5 i32
            t320 = ref t319
            call operator.clean(t320)
            t321 = attr t319, 8 i32
            t322 = ref t321
            call operator.clean(t322)
            t323 = attr t319, 1 i32
            t324 = ref t323
            t325 = cast t324 to &Array<char>
            call operator.clean(t325)
            t326 = attr t319, 0 i32
            t327 = ref t326
            t328 = cast t327 to &Array<char>
            call operator.clean(t328)
            t329 = attr t295, 3 i32
            t330 = ref t329
            t331 = cast t330 to &Array<char>
            call operator.clean(t331)
            t332 = attr t295, 2 i32
            t333 = ref t332
            t334 = cast t333 to &Array<char>
            call operator.clean(t334)
            t335 = attr t295, 1 i32
            t336 = ref t335
            t337 = cast t336 to &Array<char>
            call operator.clean(t337)
            t338 = attr t295, 0 i32
            t339 = ref t338
            t340 = cast t339 to &Array<char>
            call operator.clean(t340)
        elif:
            t341 = eq t291, 2 i32
        then t341:
            t342 = attr parse.value, 1 i32
            t343 = cast t342 to &Promise<Http::Request>.fail
            t344 = attr t343, 0 i32
            t345 = ref t344
            t346 = cast t345 to &Array<char>
            call operator.clean(t346)
        end
        t347 = ref raw
        t348 = cast t347 to &Array<char>
        call operator.clean(t348)
        t349 = ref body
        t350 = cast t349 to &Array<char>
        call operator.clean(t350)
        t351 = ref path
        t352 = cast t351 to &Array<char>
        call operator.clean(t352)
        t353 = ref method
        t354 = cast t353 to &Array<char>
        call operator.clean(t354)
        return t289
    elif:
        t355 = eq t208, 1 i32
    then t355:
        t356 = attr parse.value, 1 i32
        t357 = cast t356 to &Promise<Http::Request>.ok
        declare got &Request
        t358 = attr t357, 0 i32
        got = t358
        t359 = load got
        t360 = ref t359
        declare copy Request
        t361 = ref copy
        call operator=(t361, t360)
        t362 = load copy
        match.63840 = t362
    end
    t363 = load match.63840
    req = t363
    t364 = attr parse.value, 0 i32
    t365 = load t364
    if:
        t366 = eq t365, 1 i32
    then t366:
        t367 = attr parse.value, 1 i32
        t368 = cast t367 to &Promise<Http::Request>.ok
        t369 = attr t368, 0 i32
        t370 = attr t369, 8 i32
        t371 = ref t370
        t372 = cast t371 to &Array<char>
        call operator.clean(t372)
        t373 = attr t369, 7 i32
        t374 = ref t373
        call operator.clean(t374)
        t375 = attr t373, 8 i32
        t376 = ref t375
        call operator.clean(t376)
        t377 = attr t373, 1 i32
        t378 = ref t377
        t379 = cast t378 to &Array<char>
        call operator.clean(t379)
        t380 = attr t373, 0 i32
        t381 = ref t380
        t382 = cast t381 to &Array<char>
        call operator.clean(t382)
        t383 = attr t369, 6 i32
        t384 = ref t383
        call operator.clean(t384)
        t385 = attr t383, 8 i32
        t386 = ref t385
        call operator.clean(t386)
        t387 = attr t383, 1 i32
        t388 = ref t387
        t389 = cast t388 to &Array<char>
        call operator.clean(t389)
        t390 = attr t383, 0 i32
        t391 = ref t390
        t392 = cast t391 to &Array<char>
        call operator.clean(t392)
        t393 = attr t369, 5 i32
        t394 = ref t393
        call operator.clean(t394)
        t395 = attr t393, 8 i32
        t396 = ref t395
        call operator.clean(t396)
        t397 = attr t393, 1 i32
        t398 = ref t397
        t399 = cast t398 to &Array<char>
        call operator.clean(t399)
        t400 = attr t393, 0 i32
        t401 = ref t400
        t402 = cast t401 to &Array<char>
        call operator.clean(t402)
        t403 = attr t369, 3 i32
        t404 = ref t403
        t405 = cast t404 to &Array<char>
        call operator.clean(t405)
        t406 = attr t369, 2 i32
        t407 = ref t406
        t408 = cast t407 to &Array<char>
        call operator.clean(t408)
        t409 = attr t369, 1 i32
        t410 = ref t409
        t411 = cast t410 to &Array<char>
        call operator.clean(t411)
        t412 = attr t369, 0 i32
        t413 = ref t412
        t414 = cast t413 to &Array<char>
        call operator.clean(t414)
    elif:
        t415 = eq t365, 2 i32
    then t415:
        t416 = attr parse.value, 1 i32
        t417 = cast t416 to &Promise<Http::Request>.fail
        t418 = attr t417, 0 i32
        t419 = ref t418
        t420 = cast t419 to &Array<char>
        call operator.clean(t420)
    end
    declare at i32
    t421 = load app
    t422 = ref t421
    t423 = attr req, 0 i32
    t424 = ref t423
    declare copy String
    t425 = ref copy
    call operator=(t425, t424)
    t426 = load copy
    t427 = attr req, 1 i32
    t428 = ref t427
    declare copy String
    t429 = ref copy
    call operator=(t429, t428)
    t430 = load copy
    t431 = ref req
    t432 = call Http.bind(t422, t426, t430, t431)
    at = t432
    if:
        t433 = load at
        t434 = lt t433, 0 i32
    then t434:
        t435 = call Response.notFound()
        t436 = array "no route"
        declare copy String
        t437 = ref copy
        call operator=(t437, t436)
        t438 = load copy
        t439 = call problem(t435, t438)
        t440 = attr req, 8 i32
        t441 = ref t440
        t442 = cast t441 to &Array<char>
        call operator.clean(t442)
        t443 = attr req, 7 i32
        t444 = ref t443
        call operator.clean(t444)
        t445 = attr t443, 8 i32
        t446 = ref t445
        call operator.clean(t446)
        t447 = attr t443, 1 i32
        t448 = ref t447
        t449 = cast t448 to &Array<char>
        call operator.clean(t449)
        t450 = attr t443, 0 i32
        t451 = ref t450
        t452 = cast t451 to &Array<char>
        call operator.clean(t452)
        t453 = attr req, 6 i32
        t454 = ref t453
        call operator.clean(t454)
        t455 = attr t453, 8 i32
        t456 = ref t455
        call operator.clean(t456)
        t457 = attr t453, 1 i32
        t458 = ref t457
        t459 = cast t458 to &Array<char>
        call operator.clean(t459)
        t460 = attr t453, 0 i32
        t461 = ref t460
        t462 = cast t461 to &Array<char>
        call operator.clean(t462)
        t463 = attr req, 5 i32
        t464 = ref t463
        call operator.clean(t464)
        t465 = attr t463, 8 i32
        t466 = ref t465
        call operator.clean(t466)
        t467 = attr t463, 1 i32
        t468 = ref t467
        t469 = cast t468 to &Array<char>
        call operator.clean(t469)
        t470 = attr t463, 0 i32
        t471 = ref t470
        t472 = cast t471 to &Array<char>
        call operator.clean(t472)
        t473 = attr req, 3 i32
        t474 = ref t473
        t475 = cast t474 to &Array<char>
        call operator.clean(t475)
        t476 = attr req, 2 i32
        t477 = ref t476
        t478 = cast t477 to &Array<char>
        call operator.clean(t478)
        t479 = attr req, 1 i32
        t480 = ref t479
        t481 = cast t480 to &Array<char>
        call operator.clean(t481)
        t482 = attr req, 0 i32
        t483 = ref t482
        t484 = cast t483 to &Array<char>
        call operator.clean(t484)
        t485 = ref raw
        t486 = cast t485 to &Array<char>
        call operator.clean(t486)
        t487 = ref body
        t488 = cast t487 to &Array<char>
        call operator.clean(t488)
        t489 = ref path
        t490 = cast t489 to &Array<char>
        call operator.clean(t490)
        t491 = ref method
        t492 = cast t491 to &Array<char>
        call operator.clean(t492)
        return t439
    end
    declare handler t0
    t493 = load app
    t494 = attr t493, 0 i32
    t495 = ref t494
    t496 = load at
    t497 = call operator[](t495, t496)
    t498 = load t497
    t499 = attr t497, 2 i32
    t500 = load t499
    handler = t500
    t501 = ref req
    t502 = load handler
    t503 = call (null)(t501)
    t504 = attr req, 8 i32
    t505 = ref t504
    t506 = cast t505 to &Array<char>
    call operator.clean(t506)
    t507 = attr req, 7 i32
    t508 = ref t507
    call operator.clean(t508)
    t509 = attr t507, 8 i32
    t510 = ref t509
    call operator.clean(t510)
    t511 = attr t507, 1 i32
    t512 = ref t511
    t513 = cast t512 to &Array<char>
    call operator.clean(t513)
    t514 = attr t507, 0 i32
    t515 = ref t514
    t516 = cast t515 to &Array<char>
    call operator.clean(t516)
    t517 = attr req, 6 i32
    t518 = ref t517
    call operator.clean(t518)
    t519 = attr t517, 8 i32
    t520 = ref t519
    call operator.clean(t520)
    t521 = attr t517, 1 i32
    t522 = ref t521
    t523 = cast t522 to &Array<char>
    call operator.clean(t523)
    t524 = attr t517, 0 i32
    t525 = ref t524
    t526 = cast t525 to &Array<char>
    call operator.clean(t526)
    t527 = attr req, 5 i32
    t528 = ref t527
    call operator.clean(t528)
    t529 = attr t527, 8 i32
    t530 = ref t529
    call operator.clean(t530)
    t531 = attr t527, 1 i32
    t532 = ref t531
    t533 = cast t532 to &Array<char>
    call operator.clean(t533)
    t534 = attr t527, 0 i32
    t535 = ref t534
    t536 = cast t535 to &Array<char>
    call operator.clean(t536)
    t537 = attr req, 3 i32
    t538 = ref t537
    t539 = cast t538 to &Array<char>
    call operator.clean(t539)
    t540 = attr req, 2 i32
    t541 = ref t540
    t542 = cast t541 to &Array<char>
    call operator.clean(t542)
    t543 = attr req, 1 i32
    t544 = ref t543
    t545 = cast t544 to &Array<char>
    call operator.clean(t545)
    t546 = attr req, 0 i32
    t547 = ref t546
    t548 = cast t547 to &Array<char>
    call operator.clean(t548)
    t549 = ref raw
    t550 = cast t549 to &Array<char>
    call operator.clean(t550)
    t551 = ref body
    t552 = cast t551 to &Array<char>
    call operator.clean(t552)
    t553 = ref path
    t554 = cast t553 to &Array<char>
    call operator.clean(t554)
    t555 = ref method
    t556 = cast t555 to &Array<char>
    call operator.clean(t556)
    return t503
end
fn report(res Response) void:
    t0 = array ""
    t1 = attr res, 0 i32
    t2 = load t1
    t3 = array " "
    t4 = attr res, 2 i32
    t5 = ref t4
    t6 = call operator$(t5)
    t7 = array "\n"
    t8 = format "%s%d%s%s%s", t0, t2, t3, t6, t7
    call io.out(t8)
    free t8
    t9 = attr res, 4 i32
    t10 = ref t9
    call operator.clean(t10)
    t11 = attr res, 3 i32
    t12 = ref t11
    call operator.clean(t12)
    t13 = attr t11, 8 i32
    t14 = ref t13
    call operator.clean(t14)
    t15 = attr t11, 1 i32
    t16 = ref t15
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = attr t11, 0 i32
    t19 = ref t18
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    t21 = attr res, 2 i32
    t22 = ref t21
    t23 = cast t22 to &Array<char>
    call operator.clean(t23)
    return
end
fn main() i32:
    t0 = sub -9223372036854775807 i64, 1 i64
    t1 = sub -9223372036854775807 i64, 1 i64
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t2 = load max.i256Type
    t3 = sub -1 i256, t2
    t4 = array "[0m"
    t5 = array "[1m"
    t6 = array "[2m"
    t7 = array "[31m"
    t8 = array "[32m"
    t9 = array "[33m"
    t10 = array "[34m"
    t11 = array "[35m"
    t12 = array "[36m"
    t13 = array "[37m"
    t14 = load ura.argc
    t15 = call os.args()
    os.argv = t15
    t16 = array [1116352408 u32, 1899447441 u32, 3049323471 u32, 3921009573 u32, 961987163 u32, 1508970993 u32, 2453635748 u32, 2870763221 u32, 3624381080 u32, 310598401 u32, 607225278 u32, 1426881987 u32, 1925078388 u32, 2162078206 u32, 2614888103 u32, 3248222580 u32, 3835390401 u32, 4022224774 u32, 264347078 u32, 604807628 u32, 770255983 u32, 1249150122 u32, 1555081692 u32, 1996064986 u32, 2554220882 u32, 2821834349 u32, 2952996808 u32, 3210313671 u32, 3336571891 u32, 3584528711 u32, 113926993 u32, 338241895 u32, 666307205 u32, 773529912 u32, 1294757372 u32, 1396182291 u32, 1695183700 u32, 1986661051 u32, 2177026350 u32, 2456956037 u32, 2730485921 u32, 2820302411 u32, 3259730800 u32, 3345764771 u32, 3516065817 u32, 3600352804 u32, 4094571909 u32, 275423344 u32, 430227734 u32, 506948616 u32, 659060556 u32, 883997877 u32, 958139571 u32, 1322822218 u32, 1537002063 u32, 1747873779 u32, 1955562222 u32, 2024104815 u32, 2227730452 u32, 2361852424 u32, 2428436474 u32, 2756734187 u32, 3204031479 u32, 3329325298 u32]
    t17 = array [1779033703 u32, 3144134277 u32, 1013904242 u32, 2773480762 u32, 1359893119 u32, 2600822924 u32, 528734635 u32, 1541459225 u32]
    t18 = load cstd.S_IRUSR
    t19 = load cstd.S_IWUSR
    t20 = or t18, t19
    t21 = array "$pbkdf2-sha256$"
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    passMark = t23
    declare app Http
    t24 = attr app, 0 i32
    t25 = load alloc.current
    t26 = array []
    t27 = nq t25, t26
    if:
    then t27:
        t28 = attr t24, 3 i32
        t29 = attr t28, 0 i32
        t29 = 1 i32
        t30 = attr t28, 1 i32
        t31 = cast t30 to &Maybe<&Heap>.some
        t32 = attr t31, 0 i32
        t32 = t25
    end
    t33 = attr app, 1 i32
    t34 = load alloc.current
    t35 = array []
    t36 = nq t34, t35
    if:
    then t36:
        t37 = attr t33, 3 i32
        t38 = attr t37, 0 i32
        t38 = 1 i32
        t39 = attr t37, 1 i32
        t40 = cast t39 to &Maybe<&Heap>.some
        t41 = attr t40, 0 i32
        t41 = t34
    end
    t42 = attr app, 2 i32
    t43 = attr t42, 0 i32
    t44 = attr t43, 0 i32
    t45 = attr t42, 1 i32
    t46 = attr t45, 0 i32
    t47 = attr t46, 0 i32
    t48 = attr t46, 1 i32
    t49 = attr t46, 2 i32
    t50 = attr t49, 0 i32
    t51 = attr t46, 3 i32
    t52 = attr app, 3 i32
    t53 = attr app, 4 i32
    t54 = load alloc.current
    t55 = array []
    t56 = nq t54, t55
    if:
    then t56:
        t57 = attr t53, 3 i32
        t58 = attr t57, 0 i32
        t58 = 1 i32
        t59 = attr t57, 1 i32
        t60 = cast t59 to &Maybe<&Heap>.some
        t61 = attr t60, 0 i32
        t61 = t54
    end
    t62 = attr app, 5 i32
    t63 = load alloc.current
    t64 = array []
    t65 = nq t63, t64
    if:
    then t65:
        t66 = attr t62, 3 i32
        t67 = attr t66, 0 i32
        t67 = 1 i32
        t68 = attr t66, 1 i32
        t69 = cast t68 to &Maybe<&Heap>.some
        t70 = attr t69, 0 i32
        t70 = t63
    end
    t71 = attr app, 6 i32
    t72 = load alloc.current
    t73 = array []
    t74 = nq t72, t73
    if:
    then t74:
        t75 = attr t71, 3 i32
        t76 = attr t75, 0 i32
        t76 = 1 i32
        t77 = attr t75, 1 i32
        t78 = cast t77 to &Maybe<&Heap>.some
        t79 = attr t78, 0 i32
        t79 = t72
    end
    t80 = attr app, 7 i32
    t81 = attr app, 8 i32
    t82 = attr app, 9 i32
    t83 = attr t82, 0 i32
    t84 = attr t82, 1 i32
    t85 = attr app, 10 i32
    t86 = attr t85, 0 i32
    t87 = attr t85, 1 i32
    t88 = attr app, 11 i32
    t89 = attr t88, 0 i32
    t90 = load alloc.current
    t91 = array []
    t92 = nq t90, t91
    if:
    then t92:
        t93 = attr t89, 3 i32
        t94 = attr t93, 0 i32
        t94 = 1 i32
        t95 = attr t93, 1 i32
        t96 = cast t95 to &Maybe<&Heap>.some
        t97 = attr t96, 0 i32
        t97 = t90
    end
    t98 = attr t88, 1 i32
    t99 = load alloc.current
    t100 = array []
    t101 = nq t99, t100
    if:
    then t101:
        t102 = attr t98, 3 i32
        t103 = attr t102, 0 i32
        t103 = 1 i32
        t104 = attr t102, 1 i32
        t105 = cast t104 to &Maybe<&Heap>.some
        t106 = attr t105, 0 i32
        t106 = t99
    end
    t107 = attr app, 12 i32
    t108 = attr app, 13 i32
    t109 = attr app, 14 i32
    t110 = attr app, 15 i32
    t111 = load alloc.current
    t112 = array []
    t113 = nq t111, t112
    if:
    then t113:
        t114 = attr t110, 3 i32
        t115 = attr t114, 0 i32
        t115 = 1 i32
        t116 = attr t114, 1 i32
        t117 = cast t116 to &Maybe<&Heap>.some
        t118 = attr t117, 0 i32
        t118 = t111
    end
    t119 = attr app, 16 i32
    t120 = attr app, 17 i32
    t121 = attr app, 18 i32
    t122 = load alloc.current
    t123 = array []
    t124 = nq t122, t123
    if:
    then t124:
        t125 = attr t121, 3 i32
        t126 = attr t125, 0 i32
        t126 = 1 i32
        t127 = attr t125, 1 i32
        t128 = cast t127 to &Maybe<&Heap>.some
        t129 = attr t128, 0 i32
        t129 = t122
    end
    t130 = attr app, 19 i32
    t131 = attr app, 20 i32
    t132 = attr app, 21 i32
    t133 = attr app, 22 i32
    t134 = attr app, 23 i32
    t135 = attr app, 24 i32
    t136 = load alloc.current
    t137 = array []
    t138 = nq t136, t137
    if:
    then t138:
        t139 = attr t135, 3 i32
        t140 = attr t139, 0 i32
        t140 = 1 i32
        t141 = attr t139, 1 i32
        t142 = cast t141 to &Maybe<&Heap>.some
        t143 = attr t142, 0 i32
        t143 = t136
    end
    t144 = attr app, 25 i32
    t145 = ref app
    t146 = array "/book"
    declare copy String
    t147 = ref copy
    call operator=(t147, t146)
    t148 = load copy
    t149 = call Http.post(t145, t148, book)
    declare post.value Http
    post.value = t149
    t150 = attr post.value, 24 i32
    t151 = ref t150
    call operator.clean(t151)
    t152 = attr post.value, 18 i32
    t153 = ref t152
    call operator.clean(t153)
    t154 = attr post.value, 15 i32
    t155 = ref t154
    call operator.clean(t155)
    t156 = attr post.value, 11 i32
    t157 = attr t156, 1 i32
    t158 = ref t157
    call operator.clean(t158)
    t159 = attr t156, 0 i32
    t160 = ref t159
    call operator.clean(t160)
    t161 = attr post.value, 10 i32
    t162 = ref t161
    call operator.clean(t162)
    t163 = attr post.value, 9 i32
    t164 = ref t163
    call operator.clean(t164)
    t165 = attr post.value, 6 i32
    t166 = ref t165
    call operator.clean(t166)
    t167 = attr post.value, 5 i32
    t168 = ref t167
    call operator.clean(t168)
    t169 = attr post.value, 4 i32
    t170 = ref t169
    call operator.clean(t170)
    t171 = attr post.value, 1 i32
    t172 = ref t171
    call operator.clean(t172)
    t173 = attr post.value, 0 i32
    t174 = ref t173
    call operator.clean(t174)
    t175 = ref app
    t176 = array "/book/:id"
    declare copy String
    t177 = ref copy
    call operator=(t177, t176)
    t178 = load copy
    t179 = call Http.get(t175, t178, show)
    declare get.value Http
    get.value = t179
    t180 = attr get.value, 24 i32
    t181 = ref t180
    call operator.clean(t181)
    t182 = attr get.value, 18 i32
    t183 = ref t182
    call operator.clean(t183)
    t184 = attr get.value, 15 i32
    t185 = ref t184
    call operator.clean(t185)
    t186 = attr get.value, 11 i32
    t187 = attr t186, 1 i32
    t188 = ref t187
    call operator.clean(t188)
    t189 = attr t186, 0 i32
    t190 = ref t189
    call operator.clean(t190)
    t191 = attr get.value, 10 i32
    t192 = ref t191
    call operator.clean(t192)
    t193 = attr get.value, 9 i32
    t194 = ref t193
    call operator.clean(t194)
    t195 = attr get.value, 6 i32
    t196 = ref t195
    call operator.clean(t196)
    t197 = attr get.value, 5 i32
    t198 = ref t197
    call operator.clean(t198)
    t199 = attr get.value, 4 i32
    t200 = ref t199
    call operator.clean(t200)
    t201 = attr get.value, 1 i32
    t202 = ref t201
    call operator.clean(t202)
    t203 = attr get.value, 0 i32
    t204 = ref t203
    call operator.clean(t204)
    declare order Json
    t205 = attr order, 0 i32
    t206 = attr order, 1 i32
    t207 = attr order, 2 i32
    t208 = attr order, 3 i32
    t209 = load alloc.current
    t210 = array []
    t211 = nq t209, t210
    if:
    then t211:
        t212 = attr t208, 3 i32
        t213 = attr t212, 0 i32
        t213 = 1 i32
        t214 = attr t212, 1 i32
        t215 = cast t214 to &Maybe<&Heap>.some
        t216 = attr t215, 0 i32
        t216 = t209
    end
    t217 = attr order, 4 i32
    t218 = load alloc.current
    t219 = array []
    t220 = nq t218, t219
    if:
    then t220:
        t221 = attr t217, 3 i32
        t222 = attr t221, 0 i32
        t222 = 1 i32
        t223 = attr t221, 1 i32
        t224 = cast t223 to &Maybe<&Heap>.some
        t225 = attr t224, 0 i32
        t225 = t218
    end
    t226 = attr order, 5 i32
    t227 = load alloc.current
    t228 = array []
    t229 = nq t227, t228
    if:
    then t229:
        t230 = attr t226, 3 i32
        t231 = attr t230, 0 i32
        t231 = 1 i32
        t232 = attr t230, 1 i32
        t233 = cast t232 to &Maybe<&Heap>.some
        t234 = attr t233, 0 i32
        t234 = t227
    end
    t235 = attr order, 6 i32
    t236 = load alloc.current
    t237 = array []
    t238 = nq t236, t237
    if:
    then t238:
        t239 = attr t235, 3 i32
        t240 = attr t239, 0 i32
        t240 = 1 i32
        t241 = attr t239, 1 i32
        t242 = cast t241 to &Maybe<&Heap>.some
        t243 = attr t242, 0 i32
        t243 = t236
    end
    t244 = attr order, 7 i32
    t245 = load alloc.current
    t246 = array []
    t247 = nq t245, t246
    if:
    then t247:
        t248 = attr t244, 3 i32
        t249 = attr t248, 0 i32
        t249 = 1 i32
        t250 = attr t248, 1 i32
        t251 = cast t250 to &Maybe<&Heap>.some
        t252 = attr t251, 0 i32
        t252 = t245
    end
    t253 = call Json.object()
    order = t253
    t254 = ref order
    t255 = array "name"
    declare copy String
    t256 = ref copy
    call operator=(t256, t255)
    t257 = load copy
    t258 = array "ada"
    declare copy String
    t259 = ref copy
    call operator=(t259, t258)
    t260 = load copy
    t261 = call Json.text(t260)
    call Json.put(t254, t257, t261)
    t262 = ref order
    t263 = array "seats"
    declare copy String
    t264 = ref copy
    call operator=(t264, t263)
    t265 = load copy
    t266 = call Json.num(2 i64)
    call Json.put(t262, t265, t266)
    t267 = ref app
    t268 = array "POST"
    declare copy String
    t269 = ref copy
    call operator=(t269, t268)
    t270 = load copy
    t271 = array "/book"
    declare copy String
    t272 = ref copy
    call operator=(t272, t271)
    t273 = load copy
    t274 = ref order
    t275 = call Json.encode(t274)
    t276 = call send(t267, t270, t273, t275)
    call report(t276)
    t277 = ref app
    t278 = array "POST"
    declare copy String
    t279 = ref copy
    call operator=(t279, t278)
    t280 = load copy
    t281 = array "/book"
    declare copy String
    t282 = ref copy
    call operator=(t282, t281)
    t283 = load copy
    t284 = array "{\"name\":\"ada\"}"
    declare copy String
    t285 = ref copy
    call operator=(t285, t284)
    t286 = load copy
    t287 = call send(t277, t280, t283, t286)
    call report(t287)
    t288 = ref app
    t289 = array "GET"
    declare copy String
    t290 = ref copy
    call operator=(t290, t289)
    t291 = load copy
    t292 = array "/book/7?view=full"
    declare copy String
    t293 = ref copy
    call operator=(t293, t292)
    t294 = load copy
    t295 = array "{}"
    declare copy String
    t296 = ref copy
    call operator=(t296, t295)
    t297 = load copy
    t298 = call send(t288, t291, t294, t297)
    call report(t298)
    t299 = ref app
    t300 = array "DELETE"
    declare copy String
    t301 = ref copy
    call operator=(t301, t300)
    t302 = load copy
    t303 = array "/book"
    declare copy String
    t304 = ref copy
    call operator=(t304, t303)
    t305 = load copy
    t306 = array "{}"
    declare copy String
    t307 = ref copy
    call operator=(t307, t306)
    t308 = load copy
    t309 = call send(t299, t302, t305, t308)
    call report(t309)
    t310 = attr order, 7 i32
    t311 = ref t310
    call operator.clean(t311)
    t312 = attr order, 6 i32
    t313 = ref t312
    call operator.clean(t313)
    t314 = attr order, 5 i32
    t315 = ref t314
    call operator.clean(t315)
    t316 = attr order, 4 i32
    t317 = ref t316
    t318 = cast t317 to &Array<char>
    call operator.clean(t318)
    t319 = attr order, 3 i32
    t320 = ref t319
    t321 = cast t320 to &Array<char>
    call operator.clean(t321)
    t322 = attr app, 24 i32
    t323 = ref t322
    call operator.clean(t323)
    t324 = attr app, 18 i32
    t325 = ref t324
    call operator.clean(t325)
    t326 = attr app, 15 i32
    t327 = ref t326
    call operator.clean(t327)
    t328 = attr app, 11 i32
    t329 = attr t328, 1 i32
    t330 = ref t329
    call operator.clean(t330)
    t331 = attr t328, 0 i32
    t332 = ref t331
    call operator.clean(t332)
    t333 = attr app, 10 i32
    t334 = ref t333
    call operator.clean(t334)
    t335 = attr app, 9 i32
    t336 = ref t335
    call operator.clean(t336)
    t337 = attr app, 6 i32
    t338 = ref t337
    call operator.clean(t338)
    t339 = attr app, 5 i32
    t340 = ref t339
    call operator.clean(t340)
    t341 = attr app, 4 i32
    t342 = ref t341
    call operator.clean(t342)
    t343 = attr app, 1 i32
    t344 = ref t343
    call operator.clean(t344)
    t345 = attr app, 0 i32
    t346 = ref t345
    call operator.clean(t346)
    t347 = ref passMark
    t348 = cast t347 to &Array<char>
    call operator.clean(t348)
    t349 = ref os.argv
    call operator.clean(t349)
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
    declare match.65268 HeapChunk[]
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
        match.65268 = t29
    end
    t30 = load match.65268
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
fn Array<char>.grow(self &Array<char>, h &Heap, capacity i32) void:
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
        call Array<char>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.66223 i8[]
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
        match.66223 = t29
    end
    t30 = load match.66223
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
    declare match.67027 String[]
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
        match.67027 = t29
    end
    t30 = load match.67027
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
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy String
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<String>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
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
fn Array<Thread>.grow(self &Array<Thread>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Thread
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Thread[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Thread[]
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
        t27 = sizeof Thread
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
fn Array<Thread>.reserve(self &Array<Thread>, capacity i32) void:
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
        call Array<Thread>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Thread[]
    declare match.69018 Thread[]
    t19 = load capacity
    t20 = call Raw<Thread>.alloc(t19)
    declare alloc.value Mem<Thread>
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
        t26 = cast t25 to &Mem<Thread>.ok
        declare ptr &Thread[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.69018 = t29
    end
    t30 = load match.69018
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
        t42 = call Raw<Thread>.copy(t35, t38, t41)
        declare copy.value Mem<Thread>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Thread>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Thread>.ok
            declare p &Thread[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Thread>.release(t53)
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
fn Array<Thread>.push(self &Array<Thread>, value Thread) void:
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
        call Array<Thread>.reserve(t8, t13)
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
    t28 = ref value
    declare copy Thread
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t27 = t30
    t31 = load self
    t32 = attr t31, 1 i32
    t33 = load t32
    t34 = add t33, 1 i32
    t32 = t34
    return
end
fn Array<Thread>.clear(self &Array<Thread>) void:
    while:
        t0 = load self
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
fn operator=(left &Array<Thread>, right &Array<Thread>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Thread>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy Thread
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Thread>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
    end
    return
end
fn operator.clean(list &Array<Thread>) void:
    t0 = load list
    t1 = ref t0
    call Array<Thread>.clear(t1)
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
fn Array<i32>.grow(self &Array<i32>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i32
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i32[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i32[]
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
        t27 = sizeof i32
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
        call Array<i32>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i32[]
    declare match.69888 i32[]
    t19 = load capacity
    t20 = call Raw<i32>.alloc(t19)
    declare alloc.value Mem<i32>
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
        t26 = cast t25 to &Mem<i32>.ok
        declare ptr &i32[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.69888 = t29
    end
    t30 = load match.69888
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
        t42 = call Raw<i32>.copy(t35, t38, t41)
        declare copy.value Mem<i32>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i32>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i32>.ok
            declare p &i32[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i32>.release(t53)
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
fn operator=(left &Array<i32>, right &Array<i32>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<i32>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = load t23
        call Array<i32>.push(t16, t24)
        if:
            t25 = load left
            t26 = attr t25, 1 i32
            t27 = load t26
            t28 = load was
            t29 = eq t27, t28
        then t29:
            return
        end
    end
    return
end
fn operator.clean(list &Array<i32>) void:
    t0 = load list
    t1 = ref t0
    call Array<i32>.clear(t1)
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
fn Array<Json>.grow(self &Array<Json>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Json
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Json[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Json[]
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
        t27 = sizeof Json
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
fn Array<Json>.reserve(self &Array<Json>, capacity i32) void:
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
        call Array<Json>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Json[]
    declare match.72726 Json[]
    t19 = load capacity
    t20 = call Raw<Json>.alloc(t19)
    declare alloc.value Mem<Json>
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
        t26 = cast t25 to &Mem<Json>.ok
        declare ptr &Json[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.72726 = t29
    end
    t30 = load match.72726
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
        t42 = call Raw<Json>.copy(t35, t38, t41)
        declare copy.value Mem<Json>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Json>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Json>.ok
            declare p &Json[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Json>.release(t53)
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
fn Array<Json>.push(self &Array<Json>, value Json) void:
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
        call Array<Json>.reserve(t8, t13)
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
        t21 = attr value, 7 i32
        t22 = ref t21
        call operator.clean(t22)
        t23 = attr value, 6 i32
        t24 = ref t23
        call operator.clean(t24)
        t25 = attr value, 5 i32
        t26 = ref t25
        call operator.clean(t26)
        t27 = attr value, 4 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr value, 3 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        return
    end
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = load t34
    t36 = load self
    t37 = attr t36, 1 i32
    t38 = load t37
    t39 = access t35, t38
    t40 = ref value
    declare copy Json
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t39 = t42
    t43 = load self
    t44 = attr t43, 1 i32
    t45 = load t44
    t46 = add t45, 1 i32
    t44 = t46
    t47 = attr value, 7 i32
    t48 = ref t47
    call operator.clean(t48)
    t49 = attr value, 6 i32
    t50 = ref t49
    call operator.clean(t50)
    t51 = attr value, 5 i32
    t52 = ref t51
    call operator.clean(t52)
    t53 = attr value, 4 i32
    t54 = ref t53
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = attr value, 3 i32
    t57 = ref t56
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return
end
fn Array<Json>.clear(self &Array<Json>) void:
    while:
        t0 = load self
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
        t15 = attr t14, 7 i32
        t16 = ref t15
        call operator.clean(t16)
        t17 = attr t14, 6 i32
        t18 = ref t17
        call operator.clean(t18)
        t19 = attr t14, 5 i32
        t20 = ref t19
        call operator.clean(t20)
        t21 = attr t14, 4 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr t14, 3 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t14 = 0 Json
    end
    return
end
fn operator=(left &Array<Json>, right &Array<Json>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Json>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy Json
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Json>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
    end
    return
end
fn operator[](list &Array<Json>, index i32) &Json:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Json>) void:
    t0 = load list
    t1 = ref t0
    call Array<Json>.clear(t1)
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
fn Map<String,String>.new() Map<String,String>:
    declare empty Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.none
    t3 = load attr
    empty = t3
    declare noHeap Maybe<&Heap>
    declare attr Maybe<&Heap>
    t4 = attr attr, 0 i32
    t4 = 0 i32
    t5 = attr attr, 1 i32
    t6 = cast t5 to &Maybe<&Heap>.none
    t7 = load attr
    noHeap = t7
    declare attr Map<String,String>
    t8 = load empty
    t9 = attr attr, 2 i32
    t9 = t8
    t10 = load empty
    t11 = attr attr, 3 i32
    t11 = t10
    t12 = load empty
    t13 = attr attr, 4 i32
    t13 = t12
    t14 = attr attr, 5 i32
    t14 = 0 u1
    t15 = load empty
    t16 = attr attr, 6 i32
    t16 = t15
    t17 = attr attr, 7 i32
    t17 = 0 i32
    t18 = load noHeap
    t19 = attr attr, 9 i32
    t19 = t18
    t20 = load attr
    return t20
end
fn Map<String,String>.find(self &Map<String,String>, key String) Maybe<&Map<String,String>>:
    declare edge Maybe<&Map<String,String>>
    t0 = load self
    t1 = attr t0, 6 i32
    t2 = load t1
    edge = t2
    declare walking u1
    walking = 1 u1
    while:
        t3 = load walking
    then t3:
        t4 = attr edge, 0 i32
        t5 = load t4
        if:
            t6 = eq t5, 0 i32
        then t6:
            walking = 0 u1
        elif:
            t7 = eq t5, 1 i32
        then t7:
            t8 = attr edge, 1 i32
            t9 = cast t8 to &Maybe<&Map<String,String>>.some
            declare node &&Map<String,String>
            t10 = attr t9, 0 i32
            node = t10
            if:
                t11 = ref key
                t12 = load node
                t13 = load t12
                t14 = attr t13, 0 i32
                t15 = ref t14
                t16 = call operator==(t11, t15)
            then t16:
                t17 = load edge
                t18 = ref key
                t19 = cast t18 to &Array<char>
                call operator.clean(t19)
                return t17
            end
            if:
                t20 = ref key
                t21 = load node
                t22 = load t21
                t23 = attr t22, 0 i32
                t24 = ref t23
                t25 = call operator<(t20, t24)
            then t25:
                t26 = load node
                t27 = load t26
                t28 = attr t27, 2 i32
                t29 = load t28
                edge = t29
            else:
                t30 = load node
                t31 = load t30
                t32 = attr t31, 3 i32
                t33 = load t32
                edge = t33
            end
        end
    end
    declare attr Maybe<&Map<String,String>>
    t34 = attr attr, 0 i32
    t34 = 0 i32
    t35 = attr attr, 1 i32
    t36 = cast t35 to &Maybe<&Map<String,String>>.none
    t37 = load attr
    t38 = ref key
    t39 = cast t38 to &Array<char>
    call operator.clean(t39)
    return t37
end
fn Map<String,String>.alloc(self &Map<String,String>, key String, value String) Maybe<&Map<String,String>>:
    declare held Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.none
    t3 = load attr
    held = t3
    t4 = load self
    t5 = attr t4, 9 i32
    t6 = attr t5, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr t5, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        declare h &&Heap
        t11 = attr t10, 0 i32
        h = t11
        declare bytes u64
        t12 = sizeof Map<String,String>
        bytes = t12
        declare raw i8[]
        t13 = load h
        t14 = load t13
        t15 = load bytes
        t16 = cast t15 to i32
        t17 = call Heap.alloc(t14, t16)
        raw = t17
        if:
            t18 = load raw
            t19 = array []
            t20 = eq t18, t19
        then t20:
            declare attr Maybe<&Map<String,String>>
            t21 = attr attr, 0 i32
            t21 = 0 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Maybe<&Map<String,String>>.none
            t24 = load attr
            t25 = ref value
            t26 = cast t25 to &Array<char>
            call operator.clean(t26)
            t27 = ref key
            t28 = cast t27 to &Array<char>
            call operator.clean(t28)
            return t24
        end
        declare heapItem &Map<String,String>
        t29 = load raw
        t30 = cast t29 to &Map<String,String>
        heapItem = t30
        declare attr Maybe<&Map<String,String>>
        t31 = attr attr, 0 i32
        t31 = 1 i32
        t32 = attr attr, 1 i32
        t33 = cast t32 to &Maybe<&Map<String,String>>.some
        t34 = load heapItem
        t35 = attr t33, 0 i32
        t35 = t34
        t36 = load attr
        held = t36
    elif:
        t37 = eq t7, 0 i32
    then t37:
        t38 = call Raw<Map<String,String>>.one()
        held = t38
    end
    declare node &Map<String,String>
    declare match.74374 &Map<String,String>
    t39 = attr held, 0 i32
    t40 = load t39
    if:
        t41 = eq t40, 0 i32
    then t41:
        declare attr Maybe<&Map<String,String>>
        t42 = attr attr, 0 i32
        t42 = 0 i32
        t43 = attr attr, 1 i32
        t44 = cast t43 to &Maybe<&Map<String,String>>.none
        t45 = load attr
        t46 = ref value
        t47 = cast t46 to &Array<char>
        call operator.clean(t47)
        t48 = ref key
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        return t45
    elif:
        t50 = eq t40, 1 i32
    then t50:
        t51 = attr held, 1 i32
        t52 = cast t51 to &Maybe<&Map<String,String>>.some
        declare got &&Map<String,String>
        t53 = attr t52, 0 i32
        got = t53
        t54 = load got
        t55 = load t54
        match.74374 = t55
    end
    t56 = load match.74374
    node = t56
    declare empty Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t57 = attr attr, 0 i32
    t57 = 0 i32
    t58 = attr attr, 1 i32
    t59 = cast t58 to &Maybe<&Map<String,String>>.none
    t60 = load attr
    empty = t60
    declare filled Map<String,String>
    t61 = load alloc.current
    t62 = array []
    t63 = nq t61, t62
    if:
    then t63:
        t64 = attr filled, 9 i32
        t65 = attr t64, 0 i32
        t65 = 1 i32
        t66 = attr t64, 1 i32
        t67 = cast t66 to &Maybe<&Heap>.some
        t68 = attr t67, 0 i32
        t68 = t61
    end
    t69 = attr filled, 0 i32
    t70 = load alloc.current
    t71 = array []
    t72 = nq t70, t71
    if:
    then t72:
        t73 = attr t69, 3 i32
        t74 = attr t73, 0 i32
        t74 = 1 i32
        t75 = attr t73, 1 i32
        t76 = cast t75 to &Maybe<&Heap>.some
        t77 = attr t76, 0 i32
        t77 = t70
    end
    t78 = attr filled, 1 i32
    t79 = load alloc.current
    t80 = array []
    t81 = nq t79, t80
    if:
    then t81:
        t82 = attr t78, 3 i32
        t83 = attr t82, 0 i32
        t83 = 1 i32
        t84 = attr t82, 1 i32
        t85 = cast t84 to &Maybe<&Heap>.some
        t86 = attr t85, 0 i32
        t86 = t79
    end
    t87 = attr filled, 2 i32
    t88 = attr filled, 3 i32
    t89 = attr filled, 4 i32
    t90 = attr filled, 5 i32
    t91 = attr filled, 6 i32
    t92 = attr filled, 7 i32
    t93 = attr filled, 8 i32
    t94 = load alloc.current
    t95 = array []
    t96 = nq t94, t95
    if:
    then t96:
        t97 = attr t93, 3 i32
        t98 = attr t97, 0 i32
        t98 = 1 i32
        t99 = attr t97, 1 i32
        t100 = cast t99 to &Maybe<&Heap>.some
        t101 = attr t100, 0 i32
        t101 = t94
    end
    t102 = attr filled, 9 i32
    declare attr Map<String,String>
    t103 = ref key
    declare copy String
    t104 = ref copy
    call operator=(t104, t103)
    t105 = load copy
    t106 = attr attr, 0 i32
    t106 = t105
    t107 = ref value
    declare copy String
    t108 = ref copy
    call operator=(t108, t107)
    t109 = load copy
    t110 = attr attr, 1 i32
    t110 = t109
    t111 = load empty
    t112 = attr attr, 2 i32
    t112 = t111
    t113 = load empty
    t114 = attr attr, 3 i32
    t114 = t113
    t115 = load empty
    t116 = attr attr, 4 i32
    t116 = t115
    t117 = attr attr, 5 i32
    t117 = 1 u1
    t118 = load empty
    t119 = attr attr, 6 i32
    t119 = t118
    t120 = attr attr, 7 i32
    t120 = 0 i32
    t121 = load self
    t122 = attr t121, 9 i32
    t123 = load t122
    t124 = attr attr, 9 i32
    t124 = t123
    t125 = load attr
    filled = t125
    t126 = load node
    t127 = attr t126, 0 i32
    t128 = attr filled, 0 i32
    t129 = ref t128
    declare copy String
    t130 = ref copy
    call operator=(t130, t129)
    t131 = load copy
    t132 = load node
    t133 = attr t132, 0 i32
    t134 = ref t133
    t135 = cast t134 to &Array<char>
    call operator.clean(t135)
    t127 = t131
    t136 = load node
    t137 = attr t136, 1 i32
    t138 = attr filled, 1 i32
    t139 = ref t138
    declare copy String
    t140 = ref copy
    call operator=(t140, t139)
    t141 = load copy
    t142 = load node
    t143 = attr t142, 1 i32
    t144 = ref t143
    t145 = cast t144 to &Array<char>
    call operator.clean(t145)
    t137 = t141
    t146 = load node
    t147 = attr t146, 2 i32
    t148 = attr filled, 2 i32
    t149 = load t148
    t147 = t149
    t150 = load node
    t151 = attr t150, 3 i32
    t152 = attr filled, 3 i32
    t153 = load t152
    t151 = t153
    t154 = load node
    t155 = attr t154, 4 i32
    t156 = attr filled, 4 i32
    t157 = load t156
    t155 = t157
    t158 = load node
    t159 = attr t158, 5 i32
    t160 = attr filled, 5 i32
    t161 = load t160
    t159 = t161
    t162 = load node
    t163 = attr t162, 6 i32
    t164 = attr filled, 6 i32
    t165 = load t164
    t163 = t165
    t166 = load node
    t167 = attr t166, 7 i32
    t168 = attr filled, 7 i32
    t169 = load t168
    t167 = t169
    t170 = load node
    t171 = attr t170, 9 i32
    t172 = attr filled, 9 i32
    t173 = load t172
    t171 = t173
    declare got Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t174 = attr attr, 0 i32
    t174 = 1 i32
    t175 = attr attr, 1 i32
    t176 = cast t175 to &Maybe<&Map<String,String>>.some
    t177 = load node
    t178 = attr t176, 0 i32
    t178 = t177
    t179 = load attr
    got = t179
    t180 = load got
    t181 = ref filled
    call operator.clean(t181)
    t182 = attr filled, 8 i32
    t183 = ref t182
    call operator.clean(t183)
    t184 = attr filled, 1 i32
    t185 = ref t184
    t186 = cast t185 to &Array<char>
    call operator.clean(t186)
    t187 = attr filled, 0 i32
    t188 = ref t187
    t189 = cast t188 to &Array<char>
    call operator.clean(t189)
    t190 = ref value
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = ref key
    t193 = cast t192 to &Array<char>
    call operator.clean(t193)
    return t180
end
fn Map<String,String>.recycle(self &Map<String,String>, node &Map<String,String>) void:
    t0 = load node
    t1 = attr t0, 0 i32
    t2 = ref t1
    t3 = cast t2 to &Array<char>
    call operator.clean(t3)
    t1 = 0 String
    t4 = load node
    t5 = attr t4, 1 i32
    t6 = ref t5
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    t5 = 0 String
    t8 = load self
    t9 = attr t8, 9 i32
    t10 = attr t9, 0 i32
    t11 = load t10
    if:
        t12 = eq t11, 1 i32
    then t12:
        t13 = attr t9, 1 i32
        t14 = cast t13 to &Maybe<&Heap>.some
        declare h &&Heap
        t15 = attr t14, 0 i32
        h = t15
        t16 = load h
        t17 = load t16
        t18 = load node
        t19 = ref t18
        t20 = cast t19 to i8[]
        call Heap.free(t17, t20)
    elif:
        t21 = eq t11, 0 i32
    then t21:
        t22 = load node
        t23 = ref t22
        t24 = cast t23 to Map<String,String>[]
        call Raw<Map<String,String>>.release(t24)
    end
    return
end
fn Map<String,String>.drop(self &Map<String,String>, edge Maybe<&Map<String,String>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        return
    elif:
        t3 = eq t1, 1 i32
    then t3:
        t4 = attr edge, 1 i32
        t5 = cast t4 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t6 = attr t5, 0 i32
        node = t6
        t7 = load self
        t8 = ref t7
        t9 = load node
        t10 = load t9
        t11 = attr t10, 2 i32
        t12 = load t11
        call Map<String,String>.drop(t8, t12)
        t13 = load self
        t14 = ref t13
        t15 = load node
        t16 = load t15
        t17 = attr t16, 3 i32
        t18 = load t17
        call Map<String,String>.drop(t14, t18)
        t19 = load self
        t20 = ref t19
        t21 = load node
        t22 = load t21
        call Map<String,String>.recycle(t20, t22)
    end
    return
end
fn Map<String,String>.put(self &Map<String,String>, key String, value String) void:
    t0 = load self
    t1 = ref t0
    t2 = ref key
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Map<String,String>.find(t1, t4)
    declare find.value Maybe<&Map<String,String>>
    find.value = t5
    t6 = attr find.value, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr find.value, 1 i32
        t10 = cast t9 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t11 = attr t10, 0 i32
        node = t11
        t12 = load node
        t13 = load t12
        t14 = attr t13, 1 i32
        t15 = ref value
        declare copy String
        t16 = ref copy
        call operator=(t16, t15)
        t17 = load copy
        t18 = load node
        t19 = load t18
        t20 = attr t19, 1 i32
        t21 = ref t20
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        t14 = t17
        t23 = ref value
        t24 = cast t23 to &Array<char>
        call operator.clean(t24)
        t25 = ref key
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        return
    elif:
        t27 = eq t7, 0 i32
    then t27:
    end
    t28 = load self
    t29 = ref t28
    t30 = ref key
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = ref value
    declare copy String
    t34 = ref copy
    call operator=(t34, t33)
    t35 = load copy
    t36 = call Map<String,String>.alloc(t29, t32, t35)
    declare alloc.value Maybe<&Map<String,String>>
    alloc.value = t36
    t37 = attr alloc.value, 0 i32
    t38 = load t37
    if:
        t39 = eq t38, 0 i32
    then t39:
        t40 = ref value
        t41 = cast t40 to &Array<char>
        call operator.clean(t41)
        t42 = ref key
        t43 = cast t42 to &Array<char>
        call operator.clean(t43)
        return
    elif:
        t44 = eq t38, 1 i32
    then t44:
        t45 = attr alloc.value, 1 i32
        t46 = cast t45 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t47 = attr t46, 0 i32
        node = t47
        t48 = load self
        t49 = ref t48
        t50 = load node
        t51 = load t50
        call Map<String,String>.bstLink(t49, t51)
        t52 = load self
        t53 = ref t52
        t54 = load node
        t55 = load t54
        call Map<String,String>.insertFix(t53, t55)
        t56 = load self
        t57 = attr t56, 7 i32
        t58 = load t57
        t59 = add t58, 1 i32
        t57 = t59
        t60 = load self
        t61 = attr t60, 8 i32
        t62 = ref t61
        t63 = ref key
        declare copy String
        t64 = ref copy
        call operator=(t64, t63)
        t65 = load copy
        call Array<String>.push(t62, t65)
    end
    t66 = ref value
    t67 = cast t66 to &Array<char>
    call operator.clean(t67)
    t68 = ref key
    t69 = cast t68 to &Array<char>
    call operator.clean(t69)
    return
end
fn Map<String,String>.clear(self &Map<String,String>) void:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 6 i32
    t4 = load t3
    call Map<String,String>.drop(t1, t4)
    t5 = load self
    t6 = attr t5, 6 i32
    declare attr Maybe<&Map<String,String>>
    t7 = attr attr, 0 i32
    t7 = 0 i32
    t8 = attr attr, 1 i32
    t9 = cast t8 to &Maybe<&Map<String,String>>.none
    t10 = load attr
    t6 = t10
    t11 = load self
    t12 = attr t11, 7 i32
    t12 = 0 i32
    t13 = load self
    t14 = attr t13, 8 i32
    t15 = ref t14
    call Array<String>.clear(t15)
    return
end
fn Map<String,String>.take(self &Map<String,String>, edge Maybe<&Map<String,String>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        return
    elif:
        t3 = eq t1, 1 i32
    then t3:
        t4 = attr edge, 1 i32
        t5 = cast t4 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t6 = attr t5, 0 i32
        node = t6
        t7 = load self
        t8 = ref t7
        t9 = load node
        t10 = load t9
        t11 = attr t10, 2 i32
        t12 = load t11
        call Map<String,String>.take(t8, t12)
        t13 = load self
        t14 = ref t13
        t15 = load node
        t16 = load t15
        t17 = attr t16, 0 i32
        t18 = ref t17
        declare copy String
        t19 = ref copy
        call operator=(t19, t18)
        t20 = load copy
        t21 = load node
        t22 = load t21
        t23 = attr t22, 1 i32
        t24 = ref t23
        declare copy String
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Map<String,String>.put(t14, t20, t26)
        t27 = load self
        t28 = ref t27
        t29 = load node
        t30 = load t29
        t31 = attr t30, 3 i32
        t32 = load t31
        call Map<String,String>.take(t28, t32)
    end
    return
end
fn Map<String,String>.steal(self &Map<String,String>, src &Map<String,String>) void:
    t0 = load self
    t1 = ref t0
    call Map<String,String>.clear(t1)
    t2 = load self
    t3 = attr t2, 9 i32
    t4 = attr t3, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 0 i32
    then t6:
        t7 = load self
        t8 = attr t7, 9 i32
        t9 = load src
        t10 = attr t9, 9 i32
        t11 = load t10
        t8 = t11
    elif:
        t12 = eq t5, 1 i32
    then t12:
        t13 = attr t3, 1 i32
        t14 = cast t13 to &Maybe<&Heap>.some
        declare _ &&Heap
        t15 = attr t14, 0 i32
        _ = t15
    end
    t16 = load self
    t17 = attr t16, 6 i32
    t18 = load src
    t19 = attr t18, 6 i32
    t20 = load t19
    t17 = t20
    t21 = load self
    t22 = attr t21, 7 i32
    t23 = load src
    t24 = attr t23, 7 i32
    t25 = load t24
    t22 = t25
    t26 = load self
    t27 = attr t26, 8 i32
    t28 = load src
    t29 = attr t28, 8 i32
    t30 = ref t29
    declare copy Array<String>
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = load self
    t34 = attr t33, 8 i32
    t35 = ref t34
    call operator.clean(t35)
    t27 = t32
    t36 = load src
    t37 = attr t36, 6 i32
    declare attr Maybe<&Map<String,String>>
    t38 = attr attr, 0 i32
    t38 = 0 i32
    t39 = attr attr, 1 i32
    t40 = cast t39 to &Maybe<&Map<String,String>>.none
    t41 = load attr
    t37 = t41
    t42 = load src
    t43 = attr t42, 7 i32
    t43 = 0 i32
    t44 = load src
    t45 = attr t44, 8 i32
    t46 = ref t45
    call Array<String>.clear(t46)
    return
end
fn Map<String,String>.contains(self &Map<String,String>, key String) u1:
    t0 = load self
    t1 = ref t0
    t2 = ref key
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Map<String,String>.find(t1, t4)
    declare find.value Maybe<&Map<String,String>>
    find.value = t5
    t6 = attr find.value, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr find.value, 1 i32
        t10 = cast t9 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t11 = attr t10, 0 i32
        node = t11
        t12 = ref key
        t13 = cast t12 to &Array<char>
        call operator.clean(t13)
        return 1 u1
    elif:
        t14 = eq t7, 0 i32
    then t14:
        t15 = ref key
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        return 0 u1
    end
    t17 = ref key
    t18 = cast t17 to &Array<char>
    call operator.clean(t18)
    return 0 u1
end
fn Map<String,String>.get(self &Map<String,String>, key String) Maybe<String>:
    t0 = load self
    t1 = ref t0
    t2 = ref key
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Map<String,String>.find(t1, t4)
    declare find.value Maybe<&Map<String,String>>
    find.value = t5
    t6 = attr find.value, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr find.value, 1 i32
        t10 = cast t9 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t11 = attr t10, 0 i32
        node = t11
        declare attr Maybe<String>
        t12 = attr attr, 0 i32
        t12 = 1 i32
        t13 = attr attr, 1 i32
        t14 = cast t13 to &Maybe<String>.some
        t15 = load node
        t16 = load t15
        t17 = attr t16, 1 i32
        t18 = ref t17
        declare copy String
        t19 = ref copy
        call operator=(t19, t18)
        t20 = load copy
        t21 = attr t14, 0 i32
        t21 = t20
        t22 = load attr
        t23 = ref key
        t24 = cast t23 to &Array<char>
        call operator.clean(t24)
        return t22
    elif:
        t25 = eq t7, 0 i32
    then t25:
        declare attr Maybe<String>
        t26 = attr attr, 0 i32
        t26 = 0 i32
        t27 = attr attr, 1 i32
        t28 = cast t27 to &Maybe<String>.none
        t29 = load attr
        t30 = ref key
        t31 = cast t30 to &Array<char>
        call operator.clean(t31)
        return t29
    end
    t32 = ref key
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return 0 Maybe<String>
end
fn Map<String,String>.order(self &Map<String,String>) Array<String>:
    declare out Array<String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr out, 3 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = load self
    t9 = attr t8, 8 i32
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = call Range.new(0 i32, t11)
    declare new.value Range
    new.value = t12
    t13 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t14 = ref i.index
        t15 = ref i
        t16 = call operator.in(t13, t14, t15)
    then t16:
        declare key String
        t17 = load alloc.current
        t18 = array []
        t19 = nq t17, t18
        if:
        then t19:
            t20 = attr key, 3 i32
            t21 = attr t20, 0 i32
            t21 = 1 i32
            t22 = attr t20, 1 i32
            t23 = cast t22 to &Maybe<&Heap>.some
            t24 = attr t23, 0 i32
            t24 = t17
        end
        t25 = load self
        t26 = attr t25, 8 i32
        t27 = ref t26
        t28 = load i
        t29 = call operator[](t27, t28)
        t30 = load t29
        t31 = ref t29
        declare copy String
        t32 = ref copy
        call operator=(t32, t31)
        t33 = load copy
        t34 = ref key
        t35 = cast t34 to &Array<char>
        call operator.clean(t35)
        key = t33
        t36 = ref out
        t37 = ref key
        declare copy String
        t38 = ref copy
        call operator=(t38, t37)
        t39 = load copy
        call Array<String>.push(t36, t39)
        t40 = ref key
        t41 = cast t40 to &Array<char>
        call operator.clean(t41)
    end
    t42 = load out
    return t42
end
fn Map<String,String>.isRed(self &Map<String,String>, edge Maybe<&Map<String,String>>) u1:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load node
        t7 = load t6
        t8 = attr t7, 5 i32
        t9 = load t8
        return t9
    elif:
        t10 = eq t1, 0 i32
    then t10:
        return 0 u1
    end
    return 0 u1
end
fn Map<String,String>.missing(self &Map<String,String>, edge Maybe<&Map<String,String>>) u1:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        return 1 u1
    elif:
        t3 = eq t1, 1 i32
    then t3:
        t4 = attr edge, 1 i32
        t5 = cast t4 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t6 = attr t5, 0 i32
        node = t6
        return 0 u1
    end
    return 0 u1
end
fn Map<String,String>.isNode(self &Map<String,String>, edge Maybe<&Map<String,String>>, node &Map<String,String>) u1:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare item &&Map<String,String>
        t5 = attr t4, 0 i32
        item = t5
        t6 = load item
        t7 = load t6
        t8 = load node
        t9 = ref t8
        t10 = eq t7, t9
        return t10
    elif:
        t11 = eq t1, 0 i32
    then t11:
        return 0 u1
    end
    return 0 u1
end
fn Map<String,String>.same(self &Map<String,String>, a Maybe<&Map<String,String>>, b Maybe<&Map<String,String>>) u1:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load a
        t3 = call Map<String,String>.missing(t1, t2)
    then t3:
        t4 = load self
        t5 = ref t4
        t6 = load b
        t7 = call Map<String,String>.missing(t5, t6)
        return t7
    end
    t8 = attr a, 0 i32
    t9 = load t8
    if:
        t10 = eq t9, 1 i32
    then t10:
        t11 = attr a, 1 i32
        t12 = cast t11 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t13 = attr t12, 0 i32
        node = t13
        t14 = load self
        t15 = ref t14
        t16 = load b
        t17 = load node
        t18 = load t17
        t19 = call Map<String,String>.isNode(t15, t16, t18)
        return t19
    elif:
        t20 = eq t9, 0 i32
    then t20:
        return 0 u1
    end
    return 0 u1
end
fn Map<String,String>.parentOf(self &Map<String,String>, edge Maybe<&Map<String,String>>) Maybe<&Map<String,String>>:
    declare found Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.none
    t3 = load attr
    found = t3
    t4 = attr edge, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr edge, 1 i32
        t8 = cast t7 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t9 = attr t8, 0 i32
        node = t9
        t10 = load node
        t11 = load t10
        t12 = attr t11, 4 i32
        t13 = load t12
        found = t13
    elif:
        t14 = eq t5, 0 i32
    then t14:
    end
    t15 = load found
    return t15
end
fn Map<String,String>.leftOf(self &Map<String,String>, edge Maybe<&Map<String,String>>) Maybe<&Map<String,String>>:
    declare found Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.none
    t3 = load attr
    found = t3
    t4 = attr edge, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr edge, 1 i32
        t8 = cast t7 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t9 = attr t8, 0 i32
        node = t9
        t10 = load node
        t11 = load t10
        t12 = attr t11, 2 i32
        t13 = load t12
        found = t13
    elif:
        t14 = eq t5, 0 i32
    then t14:
    end
    t15 = load found
    return t15
end
fn Map<String,String>.rightOf(self &Map<String,String>, edge Maybe<&Map<String,String>>) Maybe<&Map<String,String>>:
    declare found Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.none
    t3 = load attr
    found = t3
    t4 = attr edge, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr edge, 1 i32
        t8 = cast t7 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t9 = attr t8, 0 i32
        node = t9
        t10 = load node
        t11 = load t10
        t12 = attr t11, 3 i32
        t13 = load t12
        found = t13
    elif:
        t14 = eq t5, 0 i32
    then t14:
    end
    t15 = load found
    return t15
end
fn Map<String,String>.paint(self &Map<String,String>, edge Maybe<&Map<String,String>>, red u1) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load node
        t7 = load t6
        t8 = attr t7, 5 i32
        t9 = load red
        t8 = t9
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,String>.setParent(self &Map<String,String>, edge Maybe<&Map<String,String>>, parent Maybe<&Map<String,String>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load node
        t7 = load t6
        t8 = attr t7, 4 i32
        t9 = load parent
        t8 = t9
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,String>.setChild(self &Map<String,String>, parent Maybe<&Map<String,String>>, old &Map<String,String>, fresh Maybe<&Map<String,String>>) void:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load parent
        t3 = call Map<String,String>.missing(t1, t2)
    then t3:
        t4 = load self
        t5 = attr t4, 6 i32
        t6 = load fresh
        t5 = t6
        return
    end
    t7 = attr parent, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr parent, 1 i32
        t11 = cast t10 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t12 = attr t11, 0 i32
        node = t12
        if:
            t13 = load self
            t14 = ref t13
            t15 = load node
            t16 = load t15
            t17 = attr t16, 2 i32
            t18 = load t17
            t19 = load old
            t20 = call Map<String,String>.isNode(t14, t18, t19)
        then t20:
            t21 = load node
            t22 = load t21
            t23 = attr t22, 2 i32
            t24 = load fresh
            t23 = t24
            return
        end
        t25 = load node
        t26 = load t25
        t27 = attr t26, 3 i32
        t28 = load fresh
        t27 = t28
    elif:
        t29 = eq t8, 0 i32
    then t29:
    end
    return
end
fn Map<String,String>.hang(self &Map<String,String>, parent Maybe<&Map<String,String>>, z &Map<String,String>) void:
    t0 = attr parent, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr parent, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t5 = attr t4, 0 i32
        node = t5
        if:
            t6 = load z
            t7 = attr t6, 0 i32
            t8 = ref t7
            t9 = load node
            t10 = load t9
            t11 = attr t10, 0 i32
            t12 = ref t11
            t13 = call operator<(t8, t12)
        then t13:
            t14 = load node
            t15 = load t14
            t16 = attr t15, 2 i32
            declare attr Maybe<&Map<String,String>>
            t17 = attr attr, 0 i32
            t17 = 1 i32
            t18 = attr attr, 1 i32
            t19 = cast t18 to &Maybe<&Map<String,String>>.some
            t20 = load z
            t21 = attr t19, 0 i32
            t21 = t20
            t22 = load attr
            t16 = t22
            return
        end
        t23 = load node
        t24 = load t23
        t25 = attr t24, 3 i32
        declare attr Maybe<&Map<String,String>>
        t26 = attr attr, 0 i32
        t26 = 1 i32
        t27 = attr attr, 1 i32
        t28 = cast t27 to &Maybe<&Map<String,String>>.some
        t29 = load z
        t30 = attr t28, 0 i32
        t30 = t29
        t31 = load attr
        t25 = t31
    elif:
        t32 = eq t1, 0 i32
    then t32:
    end
    return
end
fn Map<String,String>.rotateLeftAt(self &Map<String,String>, edge Maybe<&Map<String,String>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load self
        t7 = ref t6
        t8 = load node
        t9 = load t8
        call Map<String,String>.rotLeft(t7, t9)
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,String>.rotateRightAt(self &Map<String,String>, edge Maybe<&Map<String,String>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,String>>.some
        declare node &&Map<String,String>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load self
        t7 = ref t6
        t8 = load node
        t9 = load t8
        call Map<String,String>.rotRight(t7, t9)
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,String>.rotLeft(self &Map<String,String>, x &Map<String,String>) void:
    declare yAt Maybe<&Map<String,String>>
    t0 = load x
    t1 = attr t0, 3 i32
    t2 = load t1
    yAt = t2
    if:
        t3 = load self
        t4 = ref t3
        t5 = load yAt
        t6 = call Map<String,String>.missing(t4, t5)
    then t6:
        return
    end
    t7 = attr yAt, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr yAt, 1 i32
        t11 = cast t10 to &Maybe<&Map<String,String>>.some
        declare y &&Map<String,String>
        t12 = attr t11, 0 i32
        y = t12
        t13 = load x
        t14 = attr t13, 3 i32
        t15 = load y
        t16 = load t15
        t17 = attr t16, 2 i32
        t18 = load t17
        t14 = t18
        t19 = load self
        t20 = ref t19
        t21 = load y
        t22 = load t21
        t23 = attr t22, 2 i32
        t24 = load t23
        declare attr Maybe<&Map<String,String>>
        t25 = attr attr, 0 i32
        t25 = 1 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Maybe<&Map<String,String>>.some
        t28 = load x
        t29 = attr t27, 0 i32
        t29 = t28
        t30 = load attr
        call Map<String,String>.setParent(t20, t24, t30)
        t31 = load y
        t32 = load t31
        t33 = attr t32, 4 i32
        t34 = load x
        t35 = attr t34, 4 i32
        t36 = load t35
        t33 = t36
        t37 = load self
        t38 = ref t37
        t39 = load x
        t40 = attr t39, 4 i32
        t41 = load t40
        t42 = load x
        t43 = load yAt
        call Map<String,String>.setChild(t38, t41, t42, t43)
        t44 = load y
        t45 = load t44
        t46 = attr t45, 2 i32
        declare attr Maybe<&Map<String,String>>
        t47 = attr attr, 0 i32
        t47 = 1 i32
        t48 = attr attr, 1 i32
        t49 = cast t48 to &Maybe<&Map<String,String>>.some
        t50 = load x
        t51 = attr t49, 0 i32
        t51 = t50
        t52 = load attr
        t46 = t52
        t53 = load x
        t54 = attr t53, 4 i32
        t55 = load yAt
        t54 = t55
    elif:
        t56 = eq t8, 0 i32
    then t56:
    end
    return
end
fn Map<String,String>.rotRight(self &Map<String,String>, y &Map<String,String>) void:
    declare xAt Maybe<&Map<String,String>>
    t0 = load y
    t1 = attr t0, 2 i32
    t2 = load t1
    xAt = t2
    if:
        t3 = load self
        t4 = ref t3
        t5 = load xAt
        t6 = call Map<String,String>.missing(t4, t5)
    then t6:
        return
    end
    t7 = attr xAt, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr xAt, 1 i32
        t11 = cast t10 to &Maybe<&Map<String,String>>.some
        declare x &&Map<String,String>
        t12 = attr t11, 0 i32
        x = t12
        t13 = load y
        t14 = attr t13, 2 i32
        t15 = load x
        t16 = load t15
        t17 = attr t16, 3 i32
        t18 = load t17
        t14 = t18
        t19 = load self
        t20 = ref t19
        t21 = load x
        t22 = load t21
        t23 = attr t22, 3 i32
        t24 = load t23
        declare attr Maybe<&Map<String,String>>
        t25 = attr attr, 0 i32
        t25 = 1 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Maybe<&Map<String,String>>.some
        t28 = load y
        t29 = attr t27, 0 i32
        t29 = t28
        t30 = load attr
        call Map<String,String>.setParent(t20, t24, t30)
        t31 = load x
        t32 = load t31
        t33 = attr t32, 4 i32
        t34 = load y
        t35 = attr t34, 4 i32
        t36 = load t35
        t33 = t36
        t37 = load self
        t38 = ref t37
        t39 = load y
        t40 = attr t39, 4 i32
        t41 = load t40
        t42 = load y
        t43 = load xAt
        call Map<String,String>.setChild(t38, t41, t42, t43)
        t44 = load x
        t45 = load t44
        t46 = attr t45, 3 i32
        declare attr Maybe<&Map<String,String>>
        t47 = attr attr, 0 i32
        t47 = 1 i32
        t48 = attr attr, 1 i32
        t49 = cast t48 to &Maybe<&Map<String,String>>.some
        t50 = load y
        t51 = attr t49, 0 i32
        t51 = t50
        t52 = load attr
        t46 = t52
        t53 = load y
        t54 = attr t53, 4 i32
        t55 = load xAt
        t54 = t55
    elif:
        t56 = eq t8, 0 i32
    then t56:
    end
    return
end
fn Map<String,String>.bstLink(self &Map<String,String>, z &Map<String,String>) void:
    declare parent Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.none
    t3 = load attr
    parent = t3
    declare edge Maybe<&Map<String,String>>
    t4 = load self
    t5 = attr t4, 6 i32
    t6 = load t5
    edge = t6
    declare walking u1
    walking = 1 u1
    while:
        t7 = load walking
    then t7:
        if:
            t8 = load self
            t9 = ref t8
            t10 = load edge
            t11 = call Map<String,String>.missing(t9, t10)
        then t11:
            walking = 0 u1
            continue
        end
        t12 = load edge
        parent = t12
        t13 = attr edge, 0 i32
        t14 = load t13
        if:
            t15 = eq t14, 1 i32
        then t15:
            t16 = attr edge, 1 i32
            t17 = cast t16 to &Maybe<&Map<String,String>>.some
            declare node &&Map<String,String>
            t18 = attr t17, 0 i32
            node = t18
            if:
                t19 = load z
                t20 = attr t19, 0 i32
                t21 = ref t20
                t22 = load node
                t23 = load t22
                t24 = attr t23, 0 i32
                t25 = ref t24
                t26 = call operator<(t21, t25)
            then t26:
                t27 = load node
                t28 = load t27
                t29 = attr t28, 2 i32
                t30 = load t29
                edge = t30
            else:
                t31 = load node
                t32 = load t31
                t33 = attr t32, 3 i32
                t34 = load t33
                edge = t34
            end
        elif:
            t35 = eq t14, 0 i32
        then t35:
        end
    end
    t36 = load z
    t37 = attr t36, 4 i32
    t38 = load parent
    t37 = t38
    if:
        t39 = load self
        t40 = ref t39
        t41 = load parent
        t42 = call Map<String,String>.missing(t40, t41)
    then t42:
        t43 = load self
        t44 = attr t43, 6 i32
        declare attr Maybe<&Map<String,String>>
        t45 = attr attr, 0 i32
        t45 = 1 i32
        t46 = attr attr, 1 i32
        t47 = cast t46 to &Maybe<&Map<String,String>>.some
        t48 = load z
        t49 = attr t47, 0 i32
        t49 = t48
        t50 = load attr
        t44 = t50
        return
    end
    t51 = load self
    t52 = ref t51
    t53 = load parent
    t54 = load z
    call Map<String,String>.hang(t52, t53, t54)
    return
end
fn Map<String,String>.insertLeft(self &Map<String,String>, zAt Maybe<&Map<String,String>>, pAt Maybe<&Map<String,String>>, gAt Maybe<&Map<String,String>>) Maybe<&Map<String,String>>:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load self
        t3 = ref t2
        t4 = load gAt
        t5 = call Map<String,String>.rightOf(t3, t4)
        t6 = call Map<String,String>.isRed(t1, t5)
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load pAt
        call Map<String,String>.paint(t8, t9, 0 u1)
        t10 = load self
        t11 = ref t10
        t12 = load self
        t13 = ref t12
        t14 = load gAt
        t15 = call Map<String,String>.rightOf(t13, t14)
        call Map<String,String>.paint(t11, t15, 0 u1)
        t16 = load self
        t17 = ref t16
        t18 = load gAt
        call Map<String,String>.paint(t17, t18, 1 u1)
        t19 = load gAt
        return t19
    end
    if:
        t20 = load self
        t21 = ref t20
        t22 = load self
        t23 = ref t22
        t24 = load pAt
        t25 = call Map<String,String>.rightOf(t23, t24)
        t26 = load zAt
        t27 = call Map<String,String>.same(t21, t25, t26)
    then t27:
        t28 = load self
        t29 = ref t28
        t30 = load pAt
        call Map<String,String>.rotateLeftAt(t29, t30)
        t31 = load pAt
        zAt = t31
    end
    t32 = load self
    t33 = ref t32
    t34 = load zAt
    t35 = call Map<String,String>.parentOf(t33, t34)
    pAt = t35
    t36 = load self
    t37 = ref t36
    t38 = load pAt
    t39 = call Map<String,String>.parentOf(t37, t38)
    gAt = t39
    t40 = load self
    t41 = ref t40
    t42 = load pAt
    call Map<String,String>.paint(t41, t42, 0 u1)
    t43 = load self
    t44 = ref t43
    t45 = load gAt
    call Map<String,String>.paint(t44, t45, 1 u1)
    t46 = load self
    t47 = ref t46
    t48 = load gAt
    call Map<String,String>.rotateRightAt(t47, t48)
    declare attr Maybe<&Map<String,String>>
    t49 = attr attr, 0 i32
    t49 = 0 i32
    t50 = attr attr, 1 i32
    t51 = cast t50 to &Maybe<&Map<String,String>>.none
    t52 = load attr
    return t52
end
fn Map<String,String>.insertRight(self &Map<String,String>, zAt Maybe<&Map<String,String>>, pAt Maybe<&Map<String,String>>, gAt Maybe<&Map<String,String>>) Maybe<&Map<String,String>>:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load self
        t3 = ref t2
        t4 = load gAt
        t5 = call Map<String,String>.leftOf(t3, t4)
        t6 = call Map<String,String>.isRed(t1, t5)
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load pAt
        call Map<String,String>.paint(t8, t9, 0 u1)
        t10 = load self
        t11 = ref t10
        t12 = load self
        t13 = ref t12
        t14 = load gAt
        t15 = call Map<String,String>.leftOf(t13, t14)
        call Map<String,String>.paint(t11, t15, 0 u1)
        t16 = load self
        t17 = ref t16
        t18 = load gAt
        call Map<String,String>.paint(t17, t18, 1 u1)
        t19 = load gAt
        return t19
    end
    if:
        t20 = load self
        t21 = ref t20
        t22 = load self
        t23 = ref t22
        t24 = load pAt
        t25 = call Map<String,String>.leftOf(t23, t24)
        t26 = load zAt
        t27 = call Map<String,String>.same(t21, t25, t26)
    then t27:
        t28 = load self
        t29 = ref t28
        t30 = load pAt
        call Map<String,String>.rotateRightAt(t29, t30)
        t31 = load pAt
        zAt = t31
    end
    t32 = load self
    t33 = ref t32
    t34 = load zAt
    t35 = call Map<String,String>.parentOf(t33, t34)
    pAt = t35
    t36 = load self
    t37 = ref t36
    t38 = load pAt
    t39 = call Map<String,String>.parentOf(t37, t38)
    gAt = t39
    t40 = load self
    t41 = ref t40
    t42 = load pAt
    call Map<String,String>.paint(t41, t42, 0 u1)
    t43 = load self
    t44 = ref t43
    t45 = load gAt
    call Map<String,String>.paint(t44, t45, 1 u1)
    t46 = load self
    t47 = ref t46
    t48 = load gAt
    call Map<String,String>.rotateLeftAt(t47, t48)
    declare attr Maybe<&Map<String,String>>
    t49 = attr attr, 0 i32
    t49 = 0 i32
    t50 = attr attr, 1 i32
    t51 = cast t50 to &Maybe<&Map<String,String>>.none
    t52 = load attr
    return t52
end
fn Map<String,String>.insertFix(self &Map<String,String>, node &Map<String,String>) void:
    declare zAt Maybe<&Map<String,String>>
    declare attr Maybe<&Map<String,String>>
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,String>>.some
    t3 = load node
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    zAt = t5
    declare fixing u1
    fixing = 1 u1
    while:
        t6 = load fixing
    then t6:
        declare pAt Maybe<&Map<String,String>>
        t7 = load self
        t8 = ref t7
        t9 = load zAt
        t10 = call Map<String,String>.parentOf(t8, t9)
        pAt = t10
        if:
            t11 = load self
            t12 = ref t11
            t13 = load pAt
            t14 = call Map<String,String>.missing(t12, t13)
            t15 = load self
            t16 = ref t15
            t17 = load pAt
            t18 = call Map<String,String>.isRed(t16, t17)
            t19 = eq t18, 0 u1
            t20 = or t14, t19
        then t20:
            fixing = 0 u1
            continue
        end
        declare gAt Maybe<&Map<String,String>>
        t21 = load self
        t22 = ref t21
        t23 = load pAt
        t24 = call Map<String,String>.parentOf(t22, t23)
        gAt = t24
        if:
            t25 = load self
            t26 = ref t25
            t27 = load gAt
            t28 = call Map<String,String>.missing(t26, t27)
        then t28:
            fixing = 0 u1
            continue
        end
        if:
            t29 = load self
            t30 = ref t29
            t31 = load self
            t32 = ref t31
            t33 = load gAt
            t34 = call Map<String,String>.leftOf(t32, t33)
            t35 = load pAt
            t36 = call Map<String,String>.same(t30, t34, t35)
        then t36:
            t37 = load self
            t38 = ref t37
            t39 = load zAt
            t40 = load pAt
            t41 = load gAt
            t42 = call Map<String,String>.insertLeft(t38, t39, t40, t41)
            zAt = t42
        else:
            t43 = load self
            t44 = ref t43
            t45 = load zAt
            t46 = load pAt
            t47 = load gAt
            t48 = call Map<String,String>.insertRight(t44, t45, t46, t47)
            zAt = t48
        end
        if:
            t49 = load self
            t50 = ref t49
            t51 = load zAt
            t52 = call Map<String,String>.missing(t50, t51)
        then t52:
            fixing = 0 u1
        end
    end
    t53 = load self
    t54 = ref t53
    t55 = load self
    t56 = attr t55, 6 i32
    t57 = load t56
    call Map<String,String>.paint(t54, t57, 0 u1)
    return
end
fn operator=(left &Map<String,String>, right &Map<String,String>) void:
    declare next Map<String,String>
    t0 = load alloc.current
    t1 = array []
    t2 = nq t0, t1
    if:
    then t2:
        t3 = attr next, 9 i32
        t4 = attr t3, 0 i32
        t4 = 1 i32
        t5 = attr t3, 1 i32
        t6 = cast t5 to &Maybe<&Heap>.some
        t7 = attr t6, 0 i32
        t7 = t0
    end
    t8 = attr next, 0 i32
    t9 = load alloc.current
    t10 = array []
    t11 = nq t9, t10
    if:
    then t11:
        t12 = attr t8, 3 i32
        t13 = attr t12, 0 i32
        t13 = 1 i32
        t14 = attr t12, 1 i32
        t15 = cast t14 to &Maybe<&Heap>.some
        t16 = attr t15, 0 i32
        t16 = t9
    end
    t17 = attr next, 1 i32
    t18 = load alloc.current
    t19 = array []
    t20 = nq t18, t19
    if:
    then t20:
        t21 = attr t17, 3 i32
        t22 = attr t21, 0 i32
        t22 = 1 i32
        t23 = attr t21, 1 i32
        t24 = cast t23 to &Maybe<&Heap>.some
        t25 = attr t24, 0 i32
        t25 = t18
    end
    t26 = attr next, 2 i32
    t27 = attr next, 3 i32
    t28 = attr next, 4 i32
    t29 = attr next, 5 i32
    t30 = attr next, 6 i32
    t31 = attr next, 7 i32
    t32 = attr next, 8 i32
    t33 = load alloc.current
    t34 = array []
    t35 = nq t33, t34
    if:
    then t35:
        t36 = attr t32, 3 i32
        t37 = attr t36, 0 i32
        t37 = 1 i32
        t38 = attr t36, 1 i32
        t39 = cast t38 to &Maybe<&Heap>.some
        t40 = attr t39, 0 i32
        t40 = t33
    end
    t41 = attr next, 9 i32
    t42 = call Map<String,String>.new()
    next = t42
    t43 = ref next
    t44 = load right
    t45 = attr t44, 6 i32
    t46 = load t45
    call Map<String,String>.take(t43, t46)
    t47 = load left
    t48 = ref t47
    t49 = ref next
    call Map<String,String>.steal(t48, t49)
    t50 = ref next
    call operator.clean(t50)
    t51 = attr next, 8 i32
    t52 = ref t51
    call operator.clean(t52)
    t53 = attr next, 1 i32
    t54 = ref t53
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = attr next, 0 i32
    t57 = ref t56
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return
end
fn operator.clean(m &Map<String,String>) void:
    t0 = load m
    t1 = ref t0
    call Map<String,String>.clear(t1)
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
    declare match.80375 Route[]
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
        match.80375 = t29
    end
    t30 = load match.80375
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
    if:
        t14 = load self
        t15 = attr t14, 1 i32
        t16 = load t15
        t17 = load self
        t18 = attr t17, 2 i32
        t19 = load t18
        t20 = eq t16, t19
    then t20:
        t21 = attr value, 1 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr value, 0 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        return
    end
    t27 = load self
    t28 = attr t27, 0 i32
    t29 = load t28
    t30 = load self
    t31 = attr t30, 1 i32
    t32 = load t31
    t33 = access t29, t32
    t34 = ref value
    declare copy Route
    t35 = ref copy
    call operator=(t35, t34)
    t36 = load copy
    t33 = t36
    t37 = load self
    t38 = attr t37, 1 i32
    t39 = load t38
    t40 = add t39, 1 i32
    t38 = t40
    t41 = attr value, 1 i32
    t42 = ref t41
    t43 = cast t42 to &Array<char>
    call operator.clean(t43)
    t44 = attr value, 0 i32
    t45 = ref t44
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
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
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy Route
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Route>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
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
fn Array<ApiNote>.grow(self &Array<ApiNote>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof ApiNote
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown ApiNote[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to ApiNote[]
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
        t27 = sizeof ApiNote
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
fn Array<ApiNote>.reserve(self &Array<ApiNote>, capacity i32) void:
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
        call Array<ApiNote>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown ApiNote[]
    declare match.81585 ApiNote[]
    t19 = load capacity
    t20 = call Raw<ApiNote>.alloc(t19)
    declare alloc.value Mem<ApiNote>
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
        t26 = cast t25 to &Mem<ApiNote>.ok
        declare ptr &ApiNote[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.81585 = t29
    end
    t30 = load match.81585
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
        t42 = call Raw<ApiNote>.copy(t35, t38, t41)
        declare copy.value Mem<ApiNote>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<ApiNote>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<ApiNote>.ok
            declare p &ApiNote[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<ApiNote>.release(t53)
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
fn Array<ApiNote>.push(self &Array<ApiNote>, value ApiNote) void:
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
        call Array<ApiNote>.reserve(t8, t13)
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
        t21 = attr value, 5 i32
        t22 = attr t21, 7 i32
        t23 = ref t22
        call operator.clean(t23)
        t24 = attr t21, 6 i32
        t25 = ref t24
        call operator.clean(t25)
        t26 = attr t21, 5 i32
        t27 = ref t26
        call operator.clean(t27)
        t28 = attr t21, 4 i32
        t29 = ref t28
        t30 = cast t29 to &Array<char>
        call operator.clean(t30)
        t31 = attr t21, 3 i32
        t32 = ref t31
        t33 = cast t32 to &Array<char>
        call operator.clean(t33)
        t34 = attr value, 4 i32
        t35 = attr t34, 7 i32
        t36 = ref t35
        call operator.clean(t36)
        t37 = attr t34, 6 i32
        t38 = ref t37
        call operator.clean(t38)
        t39 = attr t34, 5 i32
        t40 = ref t39
        call operator.clean(t40)
        t41 = attr t34, 4 i32
        t42 = ref t41
        t43 = cast t42 to &Array<char>
        call operator.clean(t43)
        t44 = attr t34, 3 i32
        t45 = ref t44
        t46 = cast t45 to &Array<char>
        call operator.clean(t46)
        t47 = attr value, 3 i32
        t48 = ref t47
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = attr value, 2 i32
        t51 = ref t50
        t52 = cast t51 to &Array<char>
        call operator.clean(t52)
        t53 = attr value, 1 i32
        t54 = ref t53
        t55 = cast t54 to &Array<char>
        call operator.clean(t55)
        t56 = attr value, 0 i32
        t57 = ref t56
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
        return
    end
    t59 = load self
    t60 = attr t59, 0 i32
    t61 = load t60
    t62 = load self
    t63 = attr t62, 1 i32
    t64 = load t63
    t65 = access t61, t64
    t66 = ref value
    declare copy ApiNote
    t67 = ref copy
    call operator=(t67, t66)
    t68 = load copy
    t65 = t68
    t69 = load self
    t70 = attr t69, 1 i32
    t71 = load t70
    t72 = add t71, 1 i32
    t70 = t72
    t73 = attr value, 5 i32
    t74 = attr t73, 7 i32
    t75 = ref t74
    call operator.clean(t75)
    t76 = attr t73, 6 i32
    t77 = ref t76
    call operator.clean(t77)
    t78 = attr t73, 5 i32
    t79 = ref t78
    call operator.clean(t79)
    t80 = attr t73, 4 i32
    t81 = ref t80
    t82 = cast t81 to &Array<char>
    call operator.clean(t82)
    t83 = attr t73, 3 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t86 = attr value, 4 i32
    t87 = attr t86, 7 i32
    t88 = ref t87
    call operator.clean(t88)
    t89 = attr t86, 6 i32
    t90 = ref t89
    call operator.clean(t90)
    t91 = attr t86, 5 i32
    t92 = ref t91
    call operator.clean(t92)
    t93 = attr t86, 4 i32
    t94 = ref t93
    t95 = cast t94 to &Array<char>
    call operator.clean(t95)
    t96 = attr t86, 3 i32
    t97 = ref t96
    t98 = cast t97 to &Array<char>
    call operator.clean(t98)
    t99 = attr value, 3 i32
    t100 = ref t99
    t101 = cast t100 to &Array<char>
    call operator.clean(t101)
    t102 = attr value, 2 i32
    t103 = ref t102
    t104 = cast t103 to &Array<char>
    call operator.clean(t104)
    t105 = attr value, 1 i32
    t106 = ref t105
    t107 = cast t106 to &Array<char>
    call operator.clean(t107)
    t108 = attr value, 0 i32
    t109 = ref t108
    t110 = cast t109 to &Array<char>
    call operator.clean(t110)
    return
end
fn Array<ApiNote>.clear(self &Array<ApiNote>) void:
    while:
        t0 = load self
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
        t15 = attr t14, 5 i32
        t16 = attr t15, 7 i32
        t17 = ref t16
        call operator.clean(t17)
        t18 = attr t15, 6 i32
        t19 = ref t18
        call operator.clean(t19)
        t20 = attr t15, 5 i32
        t21 = ref t20
        call operator.clean(t21)
        t22 = attr t15, 4 i32
        t23 = ref t22
        t24 = cast t23 to &Array<char>
        call operator.clean(t24)
        t25 = attr t15, 3 i32
        t26 = ref t25
        t27 = cast t26 to &Array<char>
        call operator.clean(t27)
        t28 = attr t14, 4 i32
        t29 = attr t28, 7 i32
        t30 = ref t29
        call operator.clean(t30)
        t31 = attr t28, 6 i32
        t32 = ref t31
        call operator.clean(t32)
        t33 = attr t28, 5 i32
        t34 = ref t33
        call operator.clean(t34)
        t35 = attr t28, 4 i32
        t36 = ref t35
        t37 = cast t36 to &Array<char>
        call operator.clean(t37)
        t38 = attr t28, 3 i32
        t39 = ref t38
        t40 = cast t39 to &Array<char>
        call operator.clean(t40)
        t41 = attr t14, 3 i32
        t42 = ref t41
        t43 = cast t42 to &Array<char>
        call operator.clean(t43)
        t44 = attr t14, 2 i32
        t45 = ref t44
        t46 = cast t45 to &Array<char>
        call operator.clean(t46)
        t47 = attr t14, 1 i32
        t48 = ref t47
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = attr t14, 0 i32
        t51 = ref t50
        t52 = cast t51 to &Array<char>
        call operator.clean(t52)
        t14 = 0 ApiNote
    end
    return
end
fn operator=(left &Array<ApiNote>, right &Array<ApiNote>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<ApiNote>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy ApiNote
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<ApiNote>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
    end
    return
end
fn operator.clean(list &Array<ApiNote>) void:
    t0 = load list
    t1 = ref t0
    call Array<ApiNote>.clear(t1)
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
fn Raw<Thread>.alloc(count i32) Mem<Thread>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Thread>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Thread>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Thread
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Thread>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Thread>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Thread>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Thread>.ok
    t20 = load raw
    t21 = cast t20 to Thread[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Thread>.copy(dst Thread[], src Thread[], count i32) Mem<Thread>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Thread>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Thread>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Thread
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Thread>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Thread>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Thread>.release(data Thread[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<i32>.alloc(count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i32>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i32>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i32
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<i32>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i32>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i32>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i32>.ok
    t20 = load raw
    t21 = cast t20 to i32[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i32>.copy(dst i32[], src i32[], count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<i32>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i32>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i32
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<i32>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i32>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<i32>.release(data i32[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Json>.alloc(count i32) Mem<Json>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Json>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Json>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Json
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Json>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Json>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Json>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Json>.ok
    t20 = load raw
    t21 = cast t20 to Json[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Json>.copy(dst Json[], src Json[], count i32) Mem<Json>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Json>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Json>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Json
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Json>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Json>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Json>.release(data Json[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Map<String,String>>.alloc(count i32) Mem<Map<String,String>>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Map<String,String>>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Map<String,String>>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Map<String,String>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Map<String,String>>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Map<String,String>>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Map<String,String>>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Map<String,String>>.ok
    t20 = load raw
    t21 = cast t20 to Map<String,String>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Map<String,String>>.one() Maybe<&Map<String,String>>:
    declare slots Map<String,String>[]
    declare match.86709 Map<String,String>[]
    t0 = call Raw<Map<String,String>>.alloc(1 i32)
    declare alloc.value Mem<Map<String,String>>
    alloc.value = t0
    t1 = attr alloc.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 1 i32
    then t3:
        declare empty Maybe<&Map<String,String>>
        declare attr Maybe<&Map<String,String>>
        t4 = attr attr, 0 i32
        t4 = 0 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Maybe<&Map<String,String>>.none
        t7 = load attr
        empty = t7
        t8 = load empty
        return t8
    elif:
        t9 = eq t2, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<Map<String,String>>.ok
        declare got &Map<String,String>[]
        t12 = attr t11, 0 i32
        got = t12
        t13 = load got
        t14 = load t13
        match.86709 = t14
    end
    t15 = load match.86709
    slots = t15
    declare item &Map<String,String>
    t16 = load slots
    t17 = access t16, 0 i32
    t18 = ref t17
    item = t18
    declare attr Maybe<&Map<String,String>>
    t19 = attr attr, 0 i32
    t19 = 1 i32
    t20 = attr attr, 1 i32
    t21 = cast t20 to &Maybe<&Map<String,String>>.some
    t22 = load item
    t23 = attr t21, 0 i32
    t23 = t22
    t24 = load attr
    return t24
end
fn Raw<Map<String,String>>.release(data Map<String,String>[]) void:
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
fn Raw<ApiNote>.alloc(count i32) Mem<ApiNote>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<ApiNote>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<ApiNote>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof ApiNote
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<ApiNote>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<ApiNote>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<ApiNote>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<ApiNote>.ok
    t20 = load raw
    t21 = cast t20 to ApiNote[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<ApiNote>.copy(dst ApiNote[], src ApiNote[], count i32) Mem<ApiNote>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<ApiNote>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<ApiNote>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof ApiNote
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<ApiNote>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<ApiNote>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<ApiNote>.release(data ApiNote[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 002 — macros: os, arch, lib and bin checks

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Word(value u64)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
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
proto memcmp(a i8[], b i8[], n u64) i32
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
    declare match.1488 i8[]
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
        match.1488 = t29
    end
    t30 = load match.1488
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
fn operator==(left &String, right i8[]) u1:
    if:
        t0 = load right
        t1 = array []
        t2 = eq t0, t1
    then t2:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = eq t5, 0 i32
        return t6
    end
    declare count i32
    t7 = load right
    t8 = call strlen(t7)
    t9 = cast t8 to i32
    count = t9
    if:
        t10 = load left
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = load count
        t14 = nq t12, t13
    then t14:
        return 0 u1
    end
    if:
        t15 = load count
        t16 = eq t15, 0 i32
    then t16:
        return 1 u1
    end
    t17 = load left
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = cast t19 to i8[]
    t21 = load right
    t22 = cast t21 to i8[]
    t23 = load count
    t24 = cast t23 to u64
    t25 = call memcmp(t20, t22, t24)
    t26 = eq t25, 0 i32
    return t26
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
fn io.put(fd i32, text i8[]) void:
    t0 = load fd
    t1 = load text
    t2 = cast t1 to i8[]
    t3 = load text
    t4 = cast t3 to i8[]
    t5 = call strlen(t4)
    t6 = call write(t0, t2, t5)
    return
end
fn io.out(text i8[]) void:
    t0 = load text
    call io.put(1 i32, t0)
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
    t1 = cast 64 i32 to u64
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
fn family() String:
    t0 = array "linux"
    declare copy String
    t1 = ref copy
    call operator=(t1, t0)
    t2 = load copy
    return t2
end
fn main() i32:
    t0 = sub -9223372036854775807 i64, 1 i64
    t1 = sub -9223372036854775807 i64, 1 i64
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t2 = load max.i256Type
    t3 = sub -1 i256, t2
    t4 = array "[0m"
    t5 = array "[1m"
    t6 = array "[2m"
    t7 = array "[31m"
    t8 = array "[32m"
    t9 = array "[33m"
    t10 = array "[34m"
    t11 = array "[35m"
    t12 = array "[36m"
    t13 = array "[37m"
    t14 = load ura.argc
    t15 = call os.args()
    os.argv = t15
    t16 = load cstd.S_IRUSR
    t17 = load cstd.S_IWUSR
    t18 = or t16, t17
    if:
        t19 = call family()
        declare family.value String
        family.value = t19
        t20 = ref family.value
        t21 = array "windows"
        t22 = call operator==(t20, t21)
        t23 = call family()
        declare family.value String
        family.value = t23
        t24 = ref family.value
        t25 = array "macos"
        t26 = call operator==(t24, t25)
        t27 = or t22, t26
        t28 = call family()
        declare family.value String
        family.value = t28
        t29 = ref family.value
        t30 = array "linux"
        t31 = call operator==(t29, t30)
        t32 = or t27, t31
    then t32:
        t33 = array "known os\n"
        call io.out(t33)
    end
    t34 = ref family.value
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    t36 = ref family.value
    t37 = cast t36 to &Array<char>
    call operator.clean(t37)
    t38 = ref family.value
    t39 = cast t38 to &Array<char>
    call operator.clean(t39)
    t40 = array "known arch\n"
    call io.out(t40)
    declare word Word
    declare attr Word
    t41 = attr attr, 0 i32
    t41 = 9 u64
    t42 = load attr
    word = t42
    if:
        t43 = sizeof u64
        t44 = sizeof i8[]
        t45 = eq t43, t44
        t46 = attr word, 0 i32
        t47 = load t46
        t48 = eq t47, 9 u64
        t49 = and t45, t48
    then t49:
        t50 = array "pointer width matches\n"
        call io.out(t50)
    end
    t51 = array "lib and bin found\n"
    call io.out(t51)
    t52 = array "missing lib and bin skipped\n"
    call io.out(t52)
    declare total i32
    total = 0 i32
    t53 = load total
    t54 = add t53, 1 i32
    total = t54
    t55 = load total
    t56 = add t55, 2 i32
    total = t56
    t57 = array ""
    t58 = load total
    t59 = array "\n"
    t60 = format "%s%d%s", t57, t58, t59
    call io.out(t60)
    free t60
    t61 = ref os.argv
    call operator.clean(t61)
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
    declare match.11313 HeapChunk[]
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
        match.11313 = t29
    end
    t30 = load match.11313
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
    declare match.13063 String[]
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
        match.13063 = t29
    end
    t30 = load match.13063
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

## 003 — specs: a stack machine with match and ?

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
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Maybe<i32>.none()
struct Maybe<i32>.some(value i32)
spec Maybe<i32>(Maybe<i32>.none, Maybe<i32>.some)
struct Op.push(value i32)
struct Op.add()
struct Op.mul()
struct Op.stop()
spec Op(Op.push, Op.add, Op.mul, Op.stop)
struct Machine(stack Array<i32>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Op>(data Op[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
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
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
struct Mem<Op>.ok(ptr Op[])
struct Mem<Op>.err()
spec Mem<Op>(Mem<Op>.ok, Mem<Op>.err)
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
    declare match.1503 i8[]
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
        match.1503 = t29
    end
    t30 = load match.1503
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
fn io.put(fd i32, text i8[]) void:
    t0 = load fd
    t1 = load text
    t2 = cast t1 to i8[]
    t3 = load text
    t4 = cast t3 to i8[]
    t5 = call strlen(t4)
    t6 = call write(t0, t2, t5)
    return
end
fn io.out(text i8[]) void:
    t0 = load text
    call io.put(1 i32, t0)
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
    t1 = cast 64 i32 to u64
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
fn Machine.pop(self &Machine) Maybe<i32>:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        declare attr Maybe<i32>
        t5 = attr attr, 0 i32
        t5 = 0 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Maybe<i32>.none
        t8 = load attr
        return t8
    end
    declare value i32
    t9 = load self
    t10 = attr t9, 0 i32
    t11 = ref t10
    t12 = load self
    t13 = attr t12, 0 i32
    t14 = attr t13, 1 i32
    t15 = load t14
    t16 = sub t15, 1 i32
    t17 = call operator[](t11, t16)
    t18 = load t17
    t19 = load t17
    value = t19
    t20 = load self
    t21 = attr t20, 0 i32
    t22 = ref t21
    t23 = call Array<i32>.pop(t22)
    declare attr Maybe<i32>
    t24 = attr attr, 0 i32
    t24 = 1 i32
    t25 = attr attr, 1 i32
    t26 = cast t25 to &Maybe<i32>.some
    t27 = load value
    t28 = attr t26, 0 i32
    t28 = t27
    t29 = load attr
    return t29
end
fn Machine.step(self &Machine, op Op) Promise<i32>:
    t0 = attr op, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = attr op, 1 i32
        t4 = cast t3 to &Op.push
        declare value &i32
        t5 = attr t4, 0 i32
        value = t5
        t6 = load self
        t7 = attr t6, 0 i32
        t8 = ref t7
        t9 = load value
        t10 = load t9
        call Array<i32>.push(t8, t10)
        declare attr Promise<i32>
        t11 = attr attr, 0 i32
        t11 = 1 i32
        t12 = attr attr, 1 i32
        t13 = cast t12 to &Promise<i32>.ok
        t14 = load value
        t15 = load t14
        t16 = attr t13, 0 i32
        t16 = t15
        t17 = load attr
        return t17
    elif:
        t18 = eq t1, 3 i32
    then t18:
        declare attr Promise<i32>
        t19 = attr attr, 0 i32
        t19 = 1 i32
        t20 = attr attr, 1 i32
        t21 = cast t20 to &Promise<i32>.ok
        declare match.10959 i32
        t22 = load self
        t23 = ref t22
        t24 = call Machine.pop(t23)
        declare pop.value Maybe<i32>
        pop.value = t24
        t25 = attr pop.value, 0 i32
        t26 = load t25
        if:
            t27 = eq t26, 0 i32
        then t27:
            match.10959 = 0 i32
        elif:
            t28 = eq t26, 1 i32
        then t28:
            t29 = attr pop.value, 1 i32
            t30 = cast t29 to &Maybe<i32>.some
            declare __coalesce0 &i32
            t31 = attr t30, 0 i32
            __coalesce0 = t31
            t32 = load __coalesce0
            t33 = load t32
            match.10959 = t33
        end
        t34 = load match.10959
        t35 = attr t21, 0 i32
        t35 = t34
        t36 = load attr
        return t36
    elif:
        t37 = eq t1, 1 i32
    then t37:
        t38 = load self
        t39 = ref t38
        t40 = call Machine.combine(t39, 0 u1)
        return t40
    elif:
        t41 = eq t1, 2 i32
    then t41:
        t42 = load self
        t43 = ref t42
        t44 = call Machine.combine(t43, 1 u1)
        return t44
    end
    return 0 Promise<i32>
end
fn Machine.combine(self &Machine, times u1) Promise<i32>:
    declare right i32
    declare match.11007 i32
    t0 = load self
    t1 = ref t0
    t2 = call Machine.pop(t1)
    declare pop.value Maybe<i32>
    pop.value = t2
    t3 = attr pop.value, 0 i32
    t4 = load t3
    if:
        t5 = eq t4, 0 i32
    then t5:
        declare attr Promise<i32>
        t6 = attr attr, 0 i32
        t6 = 2 i32
        t7 = attr attr, 1 i32
        t8 = cast t7 to &Promise<i32>.fail
        t9 = array "stack is empty"
        declare copy String
        t10 = ref copy
        call operator=(t10, t9)
        t11 = load copy
        t12 = attr t8, 0 i32
        t12 = t11
        t13 = load attr
        return t13
    elif:
        t14 = eq t4, 1 i32
    then t14:
        t15 = attr pop.value, 1 i32
        t16 = cast t15 to &Maybe<i32>.some
        declare got &i32
        t17 = attr t16, 0 i32
        got = t17
        t18 = load got
        t19 = load t18
        match.11007 = t19
    end
    t20 = load match.11007
    right = t20
    declare left i32
    declare match.11047 i32
    t21 = load self
    t22 = ref t21
    t23 = call Machine.pop(t22)
    declare pop.value Maybe<i32>
    pop.value = t23
    t24 = attr pop.value, 0 i32
    t25 = load t24
    if:
        t26 = eq t25, 0 i32
    then t26:
        declare attr Promise<i32>
        t27 = attr attr, 0 i32
        t27 = 2 i32
        t28 = attr attr, 1 i32
        t29 = cast t28 to &Promise<i32>.fail
        t30 = array "stack is empty"
        declare copy String
        t31 = ref copy
        call operator=(t31, t30)
        t32 = load copy
        t33 = attr t29, 0 i32
        t33 = t32
        t34 = load attr
        return t34
    elif:
        t35 = eq t25, 1 i32
    then t35:
        t36 = attr pop.value, 1 i32
        t37 = cast t36 to &Maybe<i32>.some
        declare got &i32
        t38 = attr t37, 0 i32
        got = t38
        t39 = load got
        t40 = load t39
        match.11047 = t40
    end
    t41 = load match.11047
    left = t41
    declare value i32
    t42 = load left
    t43 = load right
    t44 = add t42, t43
    value = t44
    if:
        t45 = load times
    then t45:
        t46 = load left
        t47 = load right
        t48 = mul t46, t47
        value = t48
    end
    t49 = load self
    t50 = attr t49, 0 i32
    t51 = ref t50
    t52 = load value
    call Array<i32>.push(t51, t52)
    declare attr Promise<i32>
    t53 = attr attr, 0 i32
    t53 = 1 i32
    t54 = attr attr, 1 i32
    t55 = cast t54 to &Promise<i32>.ok
    t56 = load value
    t57 = attr t55, 0 i32
    t57 = t56
    t58 = load attr
    return t58
end
fn label(op Op) String:
    t0 = attr op, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        t3 = attr op, 1 i32
        t4 = cast t3 to &Op.push
        declare value &i32
        t5 = attr t4, 0 i32
        value = t5
        t6 = array "push "
        t7 = load value
        t8 = load t7
        t9 = array ""
        t10 = format "%s%d%s", t6, t8, t9
        declare copy String
        t11 = ref copy
        call operator=(t11, t10)
        t12 = load copy
        free t10
        return t12
    elif:
        t13 = eq t1, 1 i32
    then t13:
        t14 = array "add"
        declare copy String
        t15 = ref copy
        call operator=(t15, t14)
        t16 = load copy
        return t16
    elif:
        t17 = eq t1, 2 i32
    then t17:
        t18 = array "mul"
        declare copy String
        t19 = ref copy
        call operator=(t19, t18)
        t20 = load copy
        return t20
    elif:
        t21 = eq t1, 3 i32
    then t21:
        t22 = array "stop"
        declare copy String
        t23 = ref copy
        call operator=(t23, t22)
        t24 = load copy
        return t24
    end
    return 0 String
end
fn main() i32:
    t0 = sub -9223372036854775807 i64, 1 i64
    t1 = sub -9223372036854775807 i64, 1 i64
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t2 = load max.i256Type
    t3 = sub -1 i256, t2
    t4 = array "[0m"
    t5 = array "[1m"
    t6 = array "[2m"
    t7 = array "[31m"
    t8 = array "[32m"
    t9 = array "[33m"
    t10 = array "[34m"
    t11 = array "[35m"
    t12 = array "[36m"
    t13 = array "[37m"
    t14 = load ura.argc
    t15 = call os.args()
    os.argv = t15
    t16 = load cstd.S_IRUSR
    t17 = load cstd.S_IWUSR
    t18 = or t16, t17
    declare machine Machine
    declare program Array<Op>
    declare list Array<Op>
    declare attr Op
    t19 = attr attr, 0 i32
    t19 = 0 i32
    t20 = attr attr, 1 i32
    t21 = cast t20 to &Op.push
    t22 = attr t21, 0 i32
    t22 = 5 i32
    t23 = load attr
    t24 = ref list
    call Array<Op>.push(t24, t23)
    declare attr Op
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Op.push
    t28 = attr t27, 0 i32
    t28 = 7 i32
    t29 = load attr
    t30 = ref list
    call Array<Op>.push(t30, t29)
    declare attr Op
    t31 = attr attr, 0 i32
    t31 = 1 i32
    t32 = attr attr, 1 i32
    t33 = cast t32 to &Op.add
    t34 = load attr
    t35 = ref list
    call Array<Op>.push(t35, t34)
    t36 = load list
    program = t36
    t37 = attr program, 1 i32
    t38 = load t37
    t39 = call Range.new(0 i32, t38)
    declare new.value Range
    new.value = t39
    t40 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t41 = ref i.index
        t42 = ref i
        t43 = call operator.in(t40, t41, t42)
    then t43:
        t44 = array ""
        t45 = ref program
        t46 = load i
        t47 = call operator[](t45, t46)
        t48 = load t47
        t49 = load t47
        t50 = call label(t49)
        declare label.value String
        label.value = t50
        t51 = ref label.value
        t52 = call operator$(t51)
        t53 = array "\n"
        t54 = format "%s%s%s", t44, t52, t53
        call io.out(t54)
        free t54
        t55 = ref label.value
        t56 = cast t55 to &Array<char>
        call operator.clean(t56)
        t57 = ref machine
        t58 = ref program
        t59 = load i
        t60 = call operator[](t58, t59)
        t61 = load t60
        t62 = load t60
        t63 = call Machine.step(t57, t62)
        declare step.value Promise<i32>
        step.value = t63
        t64 = attr step.value, 0 i32
        t65 = load t64
        if:
            t66 = eq t65, 2 i32
        then t66:
            t67 = attr step.value, 1 i32
            t68 = cast t67 to &Promise<i32>.fail
            t69 = attr t68, 0 i32
            t70 = ref t69
            t71 = cast t70 to &Array<char>
            call operator.clean(t71)
        end
    end
    declare result i32
    declare match.11527 i32
    t72 = ref machine
    declare attr Op
    t73 = attr attr, 0 i32
    t73 = 3 i32
    t74 = attr attr, 1 i32
    t75 = cast t74 to &Op.stop
    t76 = load attr
    t77 = call Machine.step(t72, t76)
    declare step.value Promise<i32>
    step.value = t77
    t78 = attr step.value, 0 i32
    t79 = load t78
    if:
        t80 = eq t79, 1 i32
    then t80:
        t81 = attr step.value, 1 i32
        t82 = cast t81 to &Promise<i32>.ok
        declare got &i32
        t83 = attr t82, 0 i32
        got = t83
        t84 = load got
        t85 = load t84
        match.11527 = t85
    elif:
        t86 = eq t79, 2 i32
    then t86:
        t87 = attr step.value, 1 i32
        t88 = cast t87 to &Promise<i32>.fail
        declare e &String
        t89 = attr t88, 0 i32
        e = t89
        t90 = attr step.value, 0 i32
        t91 = load t90
        if:
            t92 = eq t91, 2 i32
        then t92:
            t93 = attr step.value, 1 i32
            t94 = cast t93 to &Promise<i32>.fail
            t95 = attr t94, 0 i32
            t96 = ref t95
            t97 = cast t96 to &Array<char>
            call operator.clean(t97)
        end
        t98 = ref program
        call operator.clean(t98)
        t99 = attr machine, 0 i32
        t100 = ref t99
        call operator.clean(t100)
        t101 = ref os.argv
        call operator.clean(t101)
        return 3 i32
    elif:
        t102 = eq t79, 0 i32
    then t102:
        match.11527 = 0 i32
    end
    t103 = load match.11527
    result = t103
    t104 = attr step.value, 0 i32
    t105 = load t104
    if:
        t106 = eq t105, 2 i32
    then t106:
        t107 = attr step.value, 1 i32
        t108 = cast t107 to &Promise<i32>.fail
        t109 = attr t108, 0 i32
        t110 = ref t109
        t111 = cast t110 to &Array<char>
        call operator.clean(t111)
    end
    t112 = array ""
    t113 = load result
    t114 = array "\n"
    t115 = format "%s%d%s", t112, t113, t114
    call io.out(t115)
    free t115
    t116 = array ""
    declare match.11605 i32
    t117 = ref machine
    t118 = call Machine.pop(t117)
    declare pop.value Maybe<i32>
    pop.value = t118
    t119 = attr pop.value, 0 i32
    t120 = load t119
    if:
        t121 = eq t120, 0 i32
    then t121:
        match.11605 = 0 i32
    elif:
        t122 = eq t120, 1 i32
    then t122:
        t123 = attr pop.value, 1 i32
        t124 = cast t123 to &Maybe<i32>.some
        declare __coalesce0 &i32
        t125 = attr t124, 0 i32
        __coalesce0 = t125
        t126 = load __coalesce0
        t127 = load t126
        match.11605 = t127
    end
    t128 = load match.11605
    t129 = array "\n"
    t130 = format "%s%d%s", t116, t128, t129
    call io.out(t130)
    free t130
    t131 = ref machine
    declare attr Op
    t132 = attr attr, 0 i32
    t132 = 2 i32
    t133 = attr attr, 1 i32
    t134 = cast t133 to &Op.mul
    t135 = load attr
    t136 = call Machine.step(t131, t135)
    declare step.value Promise<i32>
    step.value = t136
    t137 = attr step.value, 0 i32
    t138 = load t137
    if:
        t139 = eq t138, 2 i32
    then t139:
        t140 = attr step.value, 1 i32
        t141 = cast t140 to &Promise<i32>.fail
        declare e &String
        t142 = attr t141, 0 i32
        e = t142
        t143 = array "fail: "
        t144 = load e
        t145 = ref t144
        t146 = call operator$(t145)
        t147 = array "\n"
        t148 = format "%s%s%s", t143, t146, t147
        call io.out(t148)
        free t148
    elif:
        t149 = eq t138, 1 i32
    then t149:
        t150 = attr step.value, 1 i32
        t151 = cast t150 to &Promise<i32>.ok
        declare _ &i32
        t152 = attr t151, 0 i32
        _ = t152
        t153 = attr step.value, 0 i32
        t154 = load t153
        if:
            t155 = eq t154, 2 i32
        then t155:
            t156 = attr step.value, 1 i32
            t157 = cast t156 to &Promise<i32>.fail
            t158 = attr t157, 0 i32
            t159 = ref t158
            t160 = cast t159 to &Array<char>
            call operator.clean(t160)
        end
        t161 = ref program
        call operator.clean(t161)
        t162 = attr machine, 0 i32
        t163 = ref t162
        call operator.clean(t163)
        t164 = ref os.argv
        call operator.clean(t164)
        return 1 i32
    elif:
        t165 = eq t138, 0 i32
    then t165:
        t166 = attr step.value, 0 i32
        t167 = load t166
        if:
            t168 = eq t167, 2 i32
        then t168:
            t169 = attr step.value, 1 i32
            t170 = cast t169 to &Promise<i32>.fail
            t171 = attr t170, 0 i32
            t172 = ref t171
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
        end
        t174 = ref program
        call operator.clean(t174)
        t175 = attr machine, 0 i32
        t176 = ref t175
        call operator.clean(t176)
        t177 = ref os.argv
        call operator.clean(t177)
        return 2 i32
    end
    t178 = attr step.value, 0 i32
    t179 = load t178
    if:
        t180 = eq t179, 2 i32
    then t180:
        t181 = attr step.value, 1 i32
        t182 = cast t181 to &Promise<i32>.fail
        t183 = attr t182, 0 i32
        t184 = ref t183
        t185 = cast t184 to &Array<char>
        call operator.clean(t185)
    end
    t186 = ref program
    call operator.clean(t186)
    t187 = attr machine, 0 i32
    t188 = ref t187
    call operator.clean(t188)
    t189 = ref os.argv
    call operator.clean(t189)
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
    declare match.11827 HeapChunk[]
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
        match.11827 = t29
    end
    t30 = load match.11827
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
    declare match.13577 String[]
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
        match.13577 = t29
    end
    t30 = load match.13577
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
fn Array<i32>.grow(self &Array<i32>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i32
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i32[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i32[]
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
        t27 = sizeof i32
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
        call Array<i32>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i32[]
    declare match.16390 i32[]
    t19 = load capacity
    t20 = call Raw<i32>.alloc(t19)
    declare alloc.value Mem<i32>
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
        t26 = cast t25 to &Mem<i32>.ok
        declare ptr &i32[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.16390 = t29
    end
    t30 = load match.16390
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
        t42 = call Raw<i32>.copy(t35, t38, t41)
        declare copy.value Mem<i32>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i32>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i32>.ok
            declare p &i32[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i32>.release(t53)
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
fn Array<i32>.remove(self &Array<i32>, index i32) void:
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
    t8 = load index
    t9 = load self
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = sub t11, 1 i32
    t13 = call Range.new(t8, t12)
    declare new.value Range
    new.value = t13
    t14 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t15 = ref i.index
        t16 = ref i
        t17 = call operator.in(t14, t15, t16)
    then t17:
        t18 = load self
        t19 = attr t18, 0 i32
        t20 = load t19
        t21 = load i
        t22 = access t20, t21
        t23 = load self
        t24 = attr t23, 0 i32
        t25 = load t24
        t26 = load i
        t27 = add t26, 1 i32
        t28 = access t25, t27
        t29 = load t28
        t22 = t29
    end
    t30 = load self
    t31 = attr t30, 1 i32
    t32 = load t31
    t33 = sub t32, 1 i32
    t31 = t33
    return
end
fn Array<i32>.pop(self &Array<i32>, index i32) i32:
    declare value i32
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
    call Array<i32>.remove(t16, t17)
    t18 = load value
    return t18
end
fn Array<i32>.pop(self &Array<i32>) i32:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 1 i32
    t4 = load t3
    t5 = sub t4, 1 i32
    t6 = call Array<i32>.pop(t1, t5)
    return t6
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
fn Array<Op>.grow(self &Array<Op>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Op
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Op[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Op[]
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
        t27 = sizeof Op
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
fn Array<Op>.reserve(self &Array<Op>, capacity i32) void:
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
        call Array<Op>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Op[]
    declare match.19228 Op[]
    t19 = load capacity
    t20 = call Raw<Op>.alloc(t19)
    declare alloc.value Mem<Op>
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
        t26 = cast t25 to &Mem<Op>.ok
        declare ptr &Op[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.19228 = t29
    end
    t30 = load match.19228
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
        t42 = call Raw<Op>.copy(t35, t38, t41)
        declare copy.value Mem<Op>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Op>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Op>.ok
            declare p &Op[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Op>.release(t53)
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
fn Array<Op>.push(self &Array<Op>, value Op) void:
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
        call Array<Op>.reserve(t8, t13)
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
fn Array<Op>.clear(self &Array<Op>) void:
    while:
        t0 = load self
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
fn operator[](list &Array<Op>, index i32) &Op:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Op>) void:
    t0 = load list
    t1 = ref t0
    call Array<Op>.clear(t1)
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
fn Raw<i32>.alloc(count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i32>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i32>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i32
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<i32>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i32>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i32>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i32>.ok
    t20 = load raw
    t21 = cast t20 to i32[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i32>.copy(dst i32[], src i32[], count i32) Mem<i32>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<i32>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i32>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i32
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<i32>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i32>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<i32>.release(data i32[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Op>.alloc(count i32) Mem<Op>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Op>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Op>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Op
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Op>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Op>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Op>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Op>.ok
    t20 = load raw
    t21 = cast t20 to Op[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Op>.copy(dst Op[], src Op[], count i32) Mem<Op>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Op>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Op>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Op
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Op>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Op>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Op>.release(data Op[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

## 004 — apps: a book shop through db and json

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
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
struct Status.pending()
struct Status.ok()
struct Status.fail(text String)
spec Status(Status.pending, Status.ok, Status.fail)
struct Array<Json>(data Json[], size i32, capacity i32, heap Maybe<&Heap>)
struct Json(kind i32, flag u1, num i64, digits String, text String, list Array<Json>, keys Array<String>, vals Array<Json>)
struct Array<i8[]>(data i8[][], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<Sqlite>(data Sqlite[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<Sqlite::Rows>.pending()
struct Array<Strings>(data Array<String>[], size i32, capacity i32, heap Maybe<&Heap>)
struct Promise<Sqlite::Rows>.ok(value Array<Strings>)
struct Promise<Sqlite::Rows>.fail(text String)
spec Promise<Sqlite::Rows>(Promise<Sqlite::Rows>.pending, Promise<Sqlite::Rows>.ok, Promise<Sqlite::Rows>.fail)
struct Sqlite(handle i8[], lock Mutex, stmtSql Array<String>, stmtMem Array<i8[]>, readers Array<Sqlite>, readerAt i32, pool Mutex, path String)
struct Promise<Rows>.pending()
struct Promise<Rows>.ok(value Array<Strings>)
struct Promise<Rows>.fail(text String)
spec Promise<Rows>(Promise<Rows>.pending, Promise<Rows>.ok, Promise<Rows>.fail)
struct Postgres(handle i8[], changed i32)
struct QueryJoin(table String, left String, right String)
struct Array<Db::QueryJoin>(data QueryJoin[], size i32, capacity i32, heap Maybe<&Heap>)
struct Query(cmd String, table String, joins Array<Db::QueryJoin>, cols Array<String>, where String, values String, set String, order String, body String)
struct Db(kind i32, sqlite Sqlite, postgres Postgres, open u1)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Maybe<&Map<String,i32>>.none()
struct Maybe<&Map<String,i32>>.some(value &Map<String,i32>)
spec Maybe<&Map<String,i32>>(Maybe<&Map<String,i32>>.none, Maybe<&Map<String,i32>>.some)
struct Maybe<i32>.none()
struct Maybe<i32>.some(value i32)
spec Maybe<i32>(Maybe<i32>.none, Maybe<i32>.some)
struct Map<String,i32>(key String, value i32, left Maybe<&Map<String,i32>>, right Maybe<&Map<String,i32>>, parent Maybe<&Map<String,i32>>, red u1, root Maybe<&Map<String,i32>>, count i32, seq Array<String>, heap Maybe<&Heap>)
global cstd.SC_NPROCESSORS_ONLN i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global max.i256Type i256
global io.reset i8[]
global io.red i8[]
global os.argv Array<String>
global sqlite.OK i32
global sqlite.ROW i32
global sqlite.DONE i32
global sqlite.OPEN_READONLY i32
global pq.COMMAND_OK i32
global pq.TUPLES_OK i32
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
struct Mem<Json>.ok(ptr Json[])
struct Mem<Json>.err()
spec Mem<Json>(Mem<Json>.ok, Mem<Json>.err)
struct Mem<Strings>.ok(ptr Array<String>[])
struct Mem<Strings>.err()
spec Mem<Strings>(Mem<Strings>.ok, Mem<Strings>.err)
struct Mem<i8[]>.ok(ptr i8[][])
struct Mem<i8[]>.err()
spec Mem<i8[]>(Mem<i8[]>.ok, Mem<i8[]>.err)
struct Mem<Sqlite>.ok(ptr Sqlite[])
struct Mem<Sqlite>.err()
spec Mem<Sqlite>(Mem<Sqlite>.ok, Mem<Sqlite>.err)
struct Mem<Db::QueryJoin>.ok(ptr QueryJoin[])
struct Mem<Db::QueryJoin>.err()
spec Mem<Db::QueryJoin>(Mem<Db::QueryJoin>.ok, Mem<Db::QueryJoin>.err)
struct Mem<Map<String,i32>>.ok(ptr Map<String,i32>[])
struct Mem<Map<String,i32>>.err()
spec Mem<Map<String,i32>>(Mem<Map<String,i32>>.ok, Mem<Map<String,i32>>.err)
proto __errno_location() &i32
fn cstd.errno() i32:
    t0 = call __errno_location()
    t1 = load t0
    return t1
end
proto strerror(code i32) i8[]
proto strlen(text i8[]) u64
proto memcmp(a i8[], b i8[], n u64) i32
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto memset(ptr i8[], value i32, n u64) i8[]
proto remove(path i8[]) i32
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
proto exit(code i32) void
proto atoi(text i8[]) i32
proto write(fd i32, buf i8[], len u64) i64
proto isatty(fd i32) i32
proto sysconf(name i32) i64
proto pthread_mutex_init(mutex i8[], attr i8[]) i32
proto pthread_mutex_destroy(mutex i8[]) i32
proto pthread_mutex_lock(mutex i8[]) i32
proto pthread_mutex_unlock(mutex i8[]) i32
fn errnoText(call String) String:
    declare reason String
    t0 = call cstd.errno()
    t1 = call strerror(t0)
    t2 = call String.new(t1)
    reason = t2
    t3 = array ""
    t4 = ref call
    t5 = call operator$(t4)
    t6 = array ": "
    t7 = ref reason
    t8 = call operator$(t7)
    t9 = array ""
    t10 = format "%s%s%s%s%s", t3, t5, t6, t8, t9
    declare copy String
    t11 = ref copy
    call operator=(t11, t10)
    t12 = load copy
    free t10
    t13 = ref reason
    t14 = cast t13 to &Array<char>
    call operator.clean(t14)
    t15 = ref call
    t16 = cast t15 to &Array<char>
    call operator.clean(t16)
    return t12
end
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
    declare match.1581 i8[]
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
        match.1581 = t29
    end
    t30 = load match.1581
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
fn String.push(self &String, letter i8) void:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load self
        t3 = attr t2, 1 i32
        t4 = load t3
        t5 = add t4, 2 i32
        t6 = call String.room(t1, t5)
        t7 = not t6
    then t7:
        return
    end
    t8 = load self
    t9 = attr t8, 0 i32
    t10 = load t9
    t11 = load self
    t12 = attr t11, 1 i32
    t13 = load t12
    t14 = access t10, t13
    t15 = load letter
    t14 = t15
    t16 = load self
    t17 = attr t16, 1 i32
    t18 = load t17
    t19 = add t18, 1 i32
    t17 = t19
    t20 = load self
    t21 = ref t20
    call String.endText(t21)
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
fn String.appendBytes(self &String, src i8[], count i32) void:
    if:
        t0 = load count
        t1 = le t0, 0 i32
        t2 = load src
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
    then t5:
        return
    end
    declare need i32
    t6 = load self
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = load count
    t10 = add t8, t9
    t11 = add t10, 1 i32
    need = t11
    if:
        t12 = load self
        t13 = ref t12
        t14 = load need
        t15 = call String.room(t13, t14)
        t16 = not t15
    then t16:
        return
    end
    t17 = load self
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = load self
    t21 = attr t20, 1 i32
    t22 = load t21
    t23 = access t19, t22
    t24 = ref t23
    t25 = cast t24 to i8[]
    t26 = load src
    t27 = load count
    t28 = cast t27 to u64
    t29 = call memcpy(t25, t26, t28)
    t30 = load self
    t31 = attr t30, 1 i32
    t32 = load count
    t33 = load t31
    t34 = add t33, t32
    t31 = t34
    t35 = load self
    t36 = ref t35
    call String.endText(t36)
    return
end
fn String.append(self &String, text &String) void:
    t0 = load self
    t1 = ref t0
    t2 = load text
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = cast t4 to i8[]
    t6 = load text
    t7 = attr t6, 1 i32
    t8 = load t7
    call String.appendBytes(t1, t5, t8)
    return
end
fn String.join(self &String, text i8[]) void:
    if:
        t0 = load text
        t1 = array []
        t2 = eq t0, t1
    then t2:
        return
    end
    declare count i32
    t3 = load text
    t4 = call strlen(t3)
    t5 = cast t4 to i32
    count = t5
    t6 = load self
    t7 = ref t6
    t8 = load text
    t9 = load count
    call String.appendBytes(t7, t8, t9)
    return
end
fn String.chars(self &String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = cast t2 to i8[]
    return t3
end
fn String.compare(self &String, other &String) i32:
    declare n i32
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = load t1
    n = t2
    if:
        t3 = load other
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = load n
        t7 = lt t5, t6
    then t7:
        t8 = load other
        t9 = attr t8, 1 i32
        t10 = load t9
        n = t10
    end
    t11 = load n
    t12 = call Range.new(0 i32, t11)
    declare new.value Range
    new.value = t12
    t13 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t14 = ref i.index
        t15 = ref i
        t16 = call operator.in(t13, t14, t15)
    then t16:
        declare a i32
        t17 = load self
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load i
        t21 = access t19, t20
        t22 = load t21
        t23 = cast t22 to i32
        a = t23
        declare b i32
        t24 = load other
        t25 = attr t24, 0 i32
        t26 = load t25
        t27 = load i
        t28 = access t26, t27
        t29 = load t28
        t30 = cast t29 to i32
        b = t30
        if:
            t31 = load a
            t32 = load b
            t33 = lt t31, t32
        then t33:
            return -1 i32
        end
        if:
            t34 = load a
            t35 = load b
            t36 = gt t34, t35
        then t36:
            return 1 i32
        end
    end
    if:
        t37 = load self
        t38 = attr t37, 1 i32
        t39 = load t38
        t40 = load other
        t41 = attr t40, 1 i32
        t42 = load t41
        t43 = lt t39, t42
    then t43:
        return -1 i32
    end
    if:
        t44 = load self
        t45 = attr t44, 1 i32
        t46 = load t45
        t47 = load other
        t48 = attr t47, 1 i32
        t49 = load t48
        t50 = gt t46, t49
    then t50:
        return 1 i32
    end
    return 0 i32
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
    if:
        t7 = load left
        t8 = attr t7, 1 i32
        t9 = load t8
        t10 = eq t9, 0 i32
    then t10:
        return 1 u1
    end
    t11 = load left
    t12 = attr t11, 0 i32
    t13 = load t12
    t14 = cast t13 to i8[]
    t15 = load right
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = cast t17 to i8[]
    t19 = load left
    t20 = attr t19, 1 i32
    t21 = load t20
    t22 = cast t21 to u64
    t23 = call memcmp(t14, t18, t22)
    t24 = eq t23, 0 i32
    return t24
end
fn operator==(left &String, right i8[]) u1:
    if:
        t0 = load right
        t1 = array []
        t2 = eq t0, t1
    then t2:
        t3 = load left
        t4 = attr t3, 1 i32
        t5 = load t4
        t6 = eq t5, 0 i32
        return t6
    end
    declare count i32
    t7 = load right
    t8 = call strlen(t7)
    t9 = cast t8 to i32
    count = t9
    if:
        t10 = load left
        t11 = attr t10, 1 i32
        t12 = load t11
        t13 = load count
        t14 = nq t12, t13
    then t14:
        return 0 u1
    end
    if:
        t15 = load count
        t16 = eq t15, 0 i32
    then t16:
        return 1 u1
    end
    t17 = load left
    t18 = attr t17, 0 i32
    t19 = load t18
    t20 = cast t19 to i8[]
    t21 = load right
    t22 = cast t21 to i8[]
    t23 = load count
    t24 = cast t23 to u64
    t25 = call memcmp(t20, t22, t24)
    t26 = eq t25, 0 i32
    return t26
end
fn operator<(left &String, right &String) u1:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = ref t2
    t4 = call String.compare(t1, t3)
    t5 = lt t4, 0 i32
    return t5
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
fn io.put(fd i32, text i8[]) void:
    t0 = load fd
    t1 = load text
    t2 = cast t1 to i8[]
    t3 = load text
    t4 = cast t3 to i8[]
    t5 = call strlen(t4)
    t6 = call write(t0, t2, t5)
    return
end
fn io.out(text i8[]) void:
    t0 = load text
    call io.put(1 i32, t0)
    return
end
fn io.err(text i8[]) void:
    t0 = load io.red
    t1 = load text
    call io.writeLine(2 i32, t0, t1)
    return
end
fn io.fatal(why String) void:
    t0 = ref why
    t1 = call String.chars(t0)
    call io.err(t1)
    call exit(1 i32)
    t2 = ref why
    t3 = cast t2 to &Array<char>
    call operator.clean(t3)
    return
end
fn io.isTerm(fd i32) u1:
    t0 = load fd
    t1 = call isatty(t0)
    t2 = nq t1, 0 i32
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
        t4 = load color
        call io.put(t3, t4)
    end
    t5 = load fd
    t6 = load text
    call io.put(t5, t6)
    declare line String
    t7 = load text
    declare copy String
    t8 = ref copy
    call operator=(t8, t7)
    t9 = load copy
    line = t9
    declare n i32
    t10 = attr line, 1 i32
    t11 = load t10
    n = t11
    declare ends u1
    ends = 0 u1
    if:
        t12 = load n
        t13 = gt t12, 0 i32
    then t13:
        if:
            t14 = ref line
            t15 = cast t14 to &Array<char>
            t16 = load n
            t17 = sub t16, 1 i32
            t18 = call operator[](t15, t17)
            t19 = load t18
            t20 = load t18
            t21 = eq t20, 10 i8
        then t21:
            ends = 1 u1
        end
    end
    if:
        t22 = load ends
        t23 = not t22
    then t23:
        t24 = load fd
        t25 = array "\n"
        call io.put(t24, t25)
    end
    if:
        t26 = load tty
    then t26:
        t27 = load fd
        t28 = load io.reset
        call io.put(t27, t28)
    end
    t29 = ref line
    t30 = cast t29 to &Array<char>
    call operator.clean(t30)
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
fn os.cpuCount() i32:
    declare n i64
    n = 1 i64
    t0 = load cstd.SC_NPROCESSORS_ONLN
    t1 = call sysconf(t0)
    n = t1
    if:
        t2 = load n
        t3 = lt t2, 1 i64
    then t3:
        return 1 i32
    end
    t4 = load n
    t5 = cast t4 to i32
    return t5
end
fn Mutex.new() Mutex:
    declare empty Mutex
    declare data i8[]
    t0 = cast 1 i32 to u64
    t1 = cast 64 i32 to u64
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
fn operator=(left &Mutex, right &Mutex) void:
    declare same u1
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    same = t6
    if:
        t7 = load same
    then t7:
        return
    end
    if:
        t8 = load left
        t9 = attr t8, 1 i32
        t10 = load t9
    then t10:
        t11 = load left
        t12 = ref t11
        call Mutex.close(t12)
    end
    t13 = load left
    t14 = attr t13, 0 i32
    t15 = load right
    t16 = attr t15, 0 i32
    t17 = load t16
    t14 = t17
    t18 = load left
    t19 = attr t18, 1 i32
    t20 = load right
    t21 = attr t20, 1 i32
    t22 = load t21
    t19 = t22
    t23 = load right
    t24 = attr t23, 0 i32
    t25 = array []
    t24 = t25
    t26 = load right
    t27 = attr t26, 1 i32
    t27 = 0 u1
    return
end
fn operator.clean(gate &Mutex) void:
    t0 = load gate
    t1 = ref t0
    call Mutex.close(t1)
    return
end
fn fs.remove(path String) Status:
    if:
        t0 = ref path
        t1 = call String.chars(t0)
        t2 = call remove(t1)
        t3 = lt t2, 0 i32
    then t3:
        declare attr Status
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Status.fail
        t7 = array "remove "
        t8 = ref path
        t9 = call operator$(t8)
        t10 = array ""
        t11 = format "%s%s%s", t7, t9, t10
        declare copy String
        t12 = ref copy
        call operator=(t12, t11)
        t13 = load copy
        t14 = call errnoText(t13)
        t15 = attr t6, 0 i32
        t15 = t14
        t16 = load attr
        free t11
        t17 = ref path
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
        return t16
    end
    declare attr Status
    t19 = attr attr, 0 i32
    t19 = 1 i32
    t20 = attr attr, 1 i32
    t21 = cast t20 to &Status.ok
    t22 = load attr
    t23 = ref path
    t24 = cast t23 to &Array<char>
    call operator.clean(t24)
    return t22
end
fn Json.num(value i64) Json:
    declare node Json
    t0 = attr node, 0 i32
    t0 = 2 i32
    t1 = attr node, 2 i32
    t2 = load value
    t1 = t2
    t3 = load node
    return t3
end
fn Json.object() Json:
    declare node Json
    t0 = attr node, 0 i32
    t0 = 5 i32
    t1 = load node
    return t1
end
fn Json.put(self &Json, key String, value Json) void:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = nq t2, 5 i32
    then t3:
        t4 = load self
        t5 = attr t4, 0 i32
        t5 = 5 i32
    end
    t6 = load self
    t7 = attr t6, 6 i32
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
            t15 = load self
            t16 = attr t15, 6 i32
            t17 = ref t16
            t18 = load i
            t19 = call operator[](t17, t18)
            t20 = load t19
            t21 = ref t19
            t22 = ref key
            t23 = call operator==(t21, t22)
        then t23:
            t24 = load self
            t25 = attr t24, 7 i32
            t26 = ref t25
            t27 = load i
            t28 = call operator[](t26, t27)
            t29 = load t28
            t30 = ref value
            declare copy Json
            t31 = ref copy
            call operator=(t31, t30)
            t32 = load copy
            t33 = load self
            t34 = attr t33, 7 i32
            t35 = ref t34
            t36 = load i
            t37 = call operator[](t35, t36)
            t38 = load t37
            t39 = attr t37, 7 i32
            t40 = ref t39
            call operator.clean(t40)
            t41 = attr t37, 6 i32
            t42 = ref t41
            call operator.clean(t42)
            t43 = attr t37, 5 i32
            t44 = ref t43
            call operator.clean(t44)
            t45 = attr t37, 4 i32
            t46 = ref t45
            t47 = cast t46 to &Array<char>
            call operator.clean(t47)
            t48 = attr t37, 3 i32
            t49 = ref t48
            t50 = cast t49 to &Array<char>
            call operator.clean(t50)
            t28 = t32
            t51 = attr value, 7 i32
            t52 = ref t51
            call operator.clean(t52)
            t53 = attr value, 6 i32
            t54 = ref t53
            call operator.clean(t54)
            t55 = attr value, 5 i32
            t56 = ref t55
            call operator.clean(t56)
            t57 = attr value, 4 i32
            t58 = ref t57
            t59 = cast t58 to &Array<char>
            call operator.clean(t59)
            t60 = attr value, 3 i32
            t61 = ref t60
            t62 = cast t61 to &Array<char>
            call operator.clean(t62)
            t63 = ref key
            t64 = cast t63 to &Array<char>
            call operator.clean(t64)
            return
        end
    end
    t65 = load self
    t66 = attr t65, 6 i32
    t67 = ref t66
    t68 = ref key
    declare copy String
    t69 = ref copy
    call operator=(t69, t68)
    t70 = load copy
    call Array<String>.push(t67, t70)
    t71 = load self
    t72 = attr t71, 7 i32
    t73 = ref t72
    t74 = ref value
    declare copy Json
    t75 = ref copy
    call operator=(t75, t74)
    t76 = load copy
    call Array<Json>.push(t73, t76)
    t77 = attr value, 7 i32
    t78 = ref t77
    call operator.clean(t78)
    t79 = attr value, 6 i32
    t80 = ref t79
    call operator.clean(t80)
    t81 = attr value, 5 i32
    t82 = ref t81
    call operator.clean(t82)
    t83 = attr value, 4 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t86 = attr value, 3 i32
    t87 = ref t86
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    t89 = ref key
    t90 = cast t89 to &Array<char>
    call operator.clean(t90)
    return
end
fn Json.needsEscape(self &Json, value &String) u1:
    t0 = load value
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
        declare c i8
        t8 = load value
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        c = t13
        if:
            t14 = load c
            t15 = eq t14, 34 i8
            t16 = load c
            t17 = eq t16, 92 i8
            t18 = or t15, t17
            t19 = load c
            t20 = eq t19, 10 i8
            t21 = or t18, t20
            t22 = load c
            t23 = eq t22, 13 i8
            t24 = or t21, t23
            t25 = load c
            t26 = eq t25, 9 i8
            t27 = or t24, t26
        then t27:
            return 1 u1
        end
        if:
            t28 = load c
            t29 = cast t28 to i32
            t30 = lt t29, 32 i32
        then t30:
            return 1 u1
        end
    end
    return 0 u1
end
fn Json.writeText(self &Json, out &String, value &String) void:
    t0 = load out
    t1 = ref t0
    call String.push(t1, 34 i8)
    if:
        t2 = load self
        t3 = ref t2
        t4 = load value
        t5 = call Json.needsEscape(t3, t4)
        t6 = not t5
    then t6:
        t7 = load out
        t8 = ref t7
        t9 = load value
        call String.append(t8, t9)
        t10 = load out
        t11 = ref t10
        call String.push(t11, 34 i8)
        return
    end
    t12 = load value
    t13 = attr t12, 1 i32
    t14 = load t13
    t15 = call Range.new(0 i32, t14)
    declare new.value Range
    new.value = t15
    t16 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t17 = ref i.index
        t18 = ref i
        t19 = call operator.in(t16, t17, t18)
    then t19:
        declare c i8
        t20 = load value
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = load i
        t24 = access t22, t23
        t25 = load t24
        c = t25
        if:
            t26 = load c
            t27 = eq t26, 34 i8
            t28 = load c
            t29 = eq t28, 92 i8
            t30 = or t27, t29
        then t30:
            t31 = load out
            t32 = ref t31
            call String.push(t32, 92 i8)
            t33 = load out
            t34 = ref t33
            t35 = load c
            call String.push(t34, t35)
        elif:
            t36 = load c
            t37 = eq t36, 10 i8
        then t37:
            t38 = load out
            t39 = ref t38
            call String.push(t39, 92 i8)
            t40 = load out
            t41 = ref t40
            call String.push(t41, 110 i8)
        elif:
            t42 = load c
            t43 = eq t42, 13 i8
        then t43:
            t44 = load out
            t45 = ref t44
            call String.push(t45, 92 i8)
            t46 = load out
            t47 = ref t46
            call String.push(t47, 114 i8)
        elif:
            t48 = load c
            t49 = eq t48, 9 i8
        then t49:
            t50 = load out
            t51 = ref t50
            call String.push(t51, 92 i8)
            t52 = load out
            t53 = ref t52
            call String.push(t53, 116 i8)
        else:
            t54 = load out
            t55 = ref t54
            t56 = load c
            call String.push(t55, t56)
        end
    end
    t57 = load out
    t58 = ref t57
    call String.push(t58, 34 i8)
    return
end
fn Json.writeInt(self &Json, out &String, value i64) void:
    if:
        t0 = load value
        t1 = eq t0, 0 i64
    then t1:
        t2 = load out
        t3 = ref t2
        call String.push(t3, 48 i8)
        return
    end
    declare n i64
    t4 = load value
    n = t4
    if:
        t5 = load n
        t6 = lt t5, 0 i64
    then t6:
        t7 = load out
        t8 = ref t7
        call String.push(t8, 45 i8)
        t9 = load n
        t10 = sub 0 i64, t9
        n = t10
    end
    declare digits Array<char>
    while:
        t11 = load n
        t12 = gt t11, 0 i64
    then t12:
        declare d i32
        t13 = load n
        t14 = mod t13, 10 i64
        t15 = cast t14 to i32
        d = t15
        t16 = ref digits
        t17 = cast 48 i8 to i32
        t18 = load d
        t19 = add t17, t18
        t20 = cast t19 to i8
        call Array<char>.push(t16, t20)
        t21 = load n
        t22 = div t21, 10 i64
        n = t22
    end
    declare i i32
    t23 = attr digits, 1 i32
    t24 = load t23
    t25 = sub t24, 1 i32
    i = t25
    while:
        t26 = load i
        t27 = ge t26, 0 i32
    then t27:
        t28 = load out
        t29 = ref t28
        t30 = ref digits
        t31 = load i
        t32 = call operator[](t30, t31)
        t33 = load t32
        t34 = load t32
        call String.push(t29, t34)
        t35 = load i
        t36 = sub t35, 1 i32
        i = t36
    end
    t37 = ref digits
    call operator.clean(t37)
    return
end
fn Json.write(self &Json, out &String) void:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 0 i32
    then t3:
        t4 = load out
        t5 = ref t4
        t6 = array "null"
        call String.join(t5, t6)
        return
    end
    if:
        t7 = load self
        t8 = attr t7, 0 i32
        t9 = load t8
        t10 = eq t9, 1 i32
    then t10:
        if:
            t11 = load self
            t12 = attr t11, 1 i32
            t13 = load t12
        then t13:
            t14 = load out
            t15 = ref t14
            t16 = array "true"
            call String.join(t15, t16)
            return
        end
        t17 = load out
        t18 = ref t17
        t19 = array "false"
        call String.join(t18, t19)
        return
    end
    if:
        t20 = load self
        t21 = attr t20, 0 i32
        t22 = load t21
        t23 = eq t22, 2 i32
    then t23:
        if:
            t24 = load self
            t25 = attr t24, 3 i32
            t26 = attr t25, 1 i32
            t27 = load t26
            t28 = gt t27, 0 i32
        then t28:
            t29 = load out
            t30 = ref t29
            t31 = load self
            t32 = attr t31, 3 i32
            t33 = ref t32
            call String.append(t30, t33)
            return
        end
        t34 = load self
        t35 = ref t34
        t36 = load out
        t37 = load self
        t38 = attr t37, 2 i32
        t39 = load t38
        call Json.writeInt(t35, t36, t39)
        return
    end
    if:
        t40 = load self
        t41 = attr t40, 0 i32
        t42 = load t41
        t43 = eq t42, 3 i32
    then t43:
        t44 = load self
        t45 = ref t44
        t46 = load out
        t47 = load self
        t48 = attr t47, 4 i32
        t49 = ref t48
        call Json.writeText(t45, t46, t49)
        return
    end
    if:
        t50 = load self
        t51 = attr t50, 0 i32
        t52 = load t51
        t53 = eq t52, 4 i32
    then t53:
        t54 = load out
        t55 = ref t54
        call String.push(t55, 91 i8)
        t56 = load self
        t57 = attr t56, 5 i32
        t58 = attr t57, 1 i32
        t59 = load t58
        t60 = call Range.new(0 i32, t59)
        declare new.value Range
        new.value = t60
        t61 = ref new.value
        declare i.index i32
        i.index = 0 i32
        declare i i32
        while:
            t62 = ref i.index
            t63 = ref i
            t64 = call operator.in(t61, t62, t63)
        then t64:
            if:
                t65 = load i
                t66 = gt t65, 0 i32
            then t66:
                t67 = load out
                t68 = ref t67
                call String.push(t68, 44 i8)
            end
            t69 = load self
            t70 = attr t69, 5 i32
            t71 = ref t70
            t72 = load i
            t73 = call operator[](t71, t72)
            t74 = load t73
            t75 = ref t73
            t76 = load out
            call Json.write(t75, t76)
        end
        t77 = load out
        t78 = ref t77
        call String.push(t78, 93 i8)
        return
    end
    t79 = load out
    t80 = ref t79
    call String.push(t80, 123 i8)
    t81 = load self
    t82 = attr t81, 6 i32
    t83 = attr t82, 1 i32
    t84 = load t83
    t85 = call Range.new(0 i32, t84)
    declare new.value Range
    new.value = t85
    t86 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t87 = ref i.index
        t88 = ref i
        t89 = call operator.in(t86, t87, t88)
    then t89:
        if:
            t90 = load i
            t91 = gt t90, 0 i32
        then t91:
            t92 = load out
            t93 = ref t92
            call String.push(t93, 44 i8)
        end
        t94 = load self
        t95 = ref t94
        t96 = load out
        t97 = load self
        t98 = attr t97, 6 i32
        t99 = ref t98
        t100 = load i
        t101 = call operator[](t99, t100)
        t102 = load t101
        t103 = ref t101
        call Json.writeText(t95, t96, t103)
        t104 = load out
        t105 = ref t104
        call String.push(t105, 58 i8)
        t106 = load self
        t107 = attr t106, 7 i32
        t108 = ref t107
        t109 = load i
        t110 = call operator[](t108, t109)
        t111 = load t110
        t112 = ref t110
        t113 = load out
        call Json.write(t112, t113)
    end
    t114 = load out
    t115 = ref t114
    call String.push(t115, 125 i8)
    return
end
fn Json.encode(self &Json) String:
    declare out String
    t0 = ref out
    call String.reserve(t0, 256 i32)
    t1 = load self
    t2 = ref t1
    t3 = ref out
    call Json.write(t2, t3)
    t4 = load out
    return t4
end
fn operator=(left &Json, right &Json) void:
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
    t14 = load t13
    t11 = t14
    t15 = load left
    t16 = attr t15, 3 i32
    t17 = load right
    t18 = attr t17, 3 i32
    t19 = ref t18
    declare copy String
    t20 = ref copy
    call operator=(t20, t19)
    t21 = load copy
    t22 = load left
    t23 = attr t22, 3 i32
    t24 = ref t23
    t25 = cast t24 to &Array<char>
    call operator.clean(t25)
    t16 = t21
    t26 = load left
    t27 = attr t26, 4 i32
    t28 = load right
    t29 = attr t28, 4 i32
    t30 = ref t29
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = load left
    t34 = attr t33, 4 i32
    t35 = ref t34
    t36 = cast t35 to &Array<char>
    call operator.clean(t36)
    t27 = t32
    t37 = load left
    t38 = attr t37, 5 i32
    t39 = load right
    t40 = attr t39, 5 i32
    t41 = ref t40
    declare copy Array<Json>
    t42 = ref copy
    call operator=(t42, t41)
    t43 = load copy
    t44 = load left
    t45 = attr t44, 5 i32
    t46 = ref t45
    call operator.clean(t46)
    t38 = t43
    t47 = load left
    t48 = attr t47, 6 i32
    t49 = load right
    t50 = attr t49, 6 i32
    t51 = ref t50
    declare copy Array<String>
    t52 = ref copy
    call operator=(t52, t51)
    t53 = load copy
    t54 = load left
    t55 = attr t54, 6 i32
    t56 = ref t55
    call operator.clean(t56)
    t48 = t53
    t57 = load left
    t58 = attr t57, 7 i32
    t59 = load right
    t60 = attr t59, 7 i32
    t61 = ref t60
    declare copy Array<Json>
    t62 = ref copy
    call operator=(t62, t61)
    t63 = load copy
    t64 = load left
    t65 = attr t64, 7 i32
    t66 = ref t65
    call operator.clean(t66)
    t58 = t63
    return
end
proto sqlite3_open(filename i8[], ppDb &i8[]) i32
proto sqlite3_open_v2(filename i8[], ppDb &i8[], flags i32, vfs i8[]) i32
proto sqlite3_close(db i8[]) i32
proto sqlite3_exec(db i8[], sql i8[], callback i8[], arg i8[], errmsg &i8[]) i32
proto sqlite3_prepare_v2(db i8[], sql i8[], nByte i32, ppStmt &i8[], pzTail &i8[]) i32
proto sqlite3_bind_text(stmt i8[], idx i32, value i8[], n i32, destroy i8[]) i32
proto sqlite3_step(stmt i8[]) i32
proto sqlite3_reset(stmt i8[]) i32
proto sqlite3_clear_bindings(stmt i8[]) i32
proto sqlite3_finalize(stmt i8[]) i32
proto sqlite3_column_count(stmt i8[]) i32
proto sqlite3_column_text(stmt i8[], iCol i32) i8[]
proto sqlite3_column_bytes(stmt i8[], iCol i32) i32
proto sqlite3_errmsg(db i8[]) i8[]
proto sqlite3_free(p i8[]) void
fn Sqlite.err(self &Sqlite, prefix String) String:
    declare empty u1
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = array []
    t4 = eq t2, t3
    empty = t4
    if:
        t5 = load empty
    then t5:
        t6 = array ""
        t7 = ref prefix
        t8 = call operator$(t7)
        t9 = array ": closed\n"
        t10 = format "%s%s%s", t6, t8, t9
        declare copy String
        t11 = ref copy
        call operator=(t11, t10)
        t12 = load copy
        free t10
        t13 = ref prefix
        t14 = cast t13 to &Array<char>
        call operator.clean(t14)
        return t12
    end
    declare raw i8[]
    t15 = load self
    t16 = attr t15, 0 i32
    t17 = load t16
    t18 = call sqlite3_errmsg(t17)
    raw = t18
    if:
        t19 = load raw
        t20 = array []
        t21 = eq t19, t20
    then t21:
        t22 = array ""
        t23 = ref prefix
        t24 = call operator$(t23)
        t25 = array ": unknown error\n"
        t26 = format "%s%s%s", t22, t24, t25
        declare copy String
        t27 = ref copy
        call operator=(t27, t26)
        t28 = load copy
        free t26
        t29 = ref prefix
        t30 = cast t29 to &Array<char>
        call operator.clean(t30)
        return t28
    end
    declare reason String
    t31 = load raw
    t32 = call String.new(t31)
    reason = t32
    t33 = array ""
    t34 = ref prefix
    t35 = call operator$(t34)
    t36 = array ": "
    t37 = ref reason
    t38 = call operator$(t37)
    t39 = array "\n"
    t40 = format "%s%s%s%s%s", t33, t35, t36, t38, t39
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    free t40
    t43 = ref reason
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = ref prefix
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    return t42
end
fn Sqlite.tune(self &Sqlite) void:
    declare err i8[]
    t0 = array []
    err = t0
    t1 = load self
    t2 = attr t1, 0 i32
    t3 = load t2
    t4 = array "PRAGMA journal_mode=WAL"
    t5 = array []
    t6 = array []
    t7 = ref err
    t8 = call sqlite3_exec(t3, t4, t5, t6, t7)
    if:
        t9 = load err
        t10 = array []
        t11 = nq t9, t10
    then t11:
        t12 = load err
        call sqlite3_free(t12)
        t13 = array []
        err = t13
    end
    t14 = load self
    t15 = attr t14, 0 i32
    t16 = load t15
    t17 = array "PRAGMA synchronous=NORMAL"
    t18 = array []
    t19 = array []
    t20 = ref err
    t21 = call sqlite3_exec(t16, t17, t18, t19, t20)
    if:
        t22 = load err
        t23 = array []
        t24 = nq t22, t23
    then t24:
        t25 = load err
        call sqlite3_free(t25)
        t26 = array []
        err = t26
    end
    t27 = load self
    t28 = attr t27, 0 i32
    t29 = load t28
    t30 = array "PRAGMA busy_timeout=5000"
    t31 = array []
    t32 = array []
    t33 = ref err
    t34 = call sqlite3_exec(t29, t30, t31, t32, t33)
    if:
        t35 = load err
        t36 = array []
        t37 = nq t35, t36
    then t37:
        t38 = load err
        call sqlite3_free(t38)
    end
    return
end
fn Sqlite.openReaders(self &Sqlite) void:
    if:
        t0 = load self
        t1 = attr t0, 7 i32
        t2 = ref t1
        t3 = array ":memory:"
        t4 = call operator==(t2, t3)
    then t4:
        return
    end
    declare n i32
    t5 = call os.cpuCount()
    n = t5
    if:
        t6 = load n
        t7 = gt t6, 8 i32
    then t7:
        n = 8 i32
    end
    if:
        t8 = load n
        t9 = lt t8, 1 i32
    then t9:
        n = 1 i32
    end
    declare i i32
    i = 0 i32
    while:
        t10 = load i
        t11 = load n
        t12 = lt t10, t11
    then t12:
        declare handle i8[]
        t13 = array []
        handle = t13
        declare flags i32
        t14 = load sqlite.OPEN_READONLY
        flags = t14
        declare code i32
        t15 = load self
        t16 = attr t15, 7 i32
        t17 = ref t16
        t18 = call String.chars(t17)
        t19 = ref handle
        t20 = load flags
        t21 = array []
        t22 = call sqlite3_open_v2(t18, t19, t20, t21)
        code = t22
        if:
            t23 = load code
            t24 = load sqlite.OK
            t25 = eq t23, t24
            t26 = load handle
            t27 = array []
            t28 = nq t26, t27
            t29 = and t25, t28
        then t29:
            t30 = load self
            t31 = attr t30, 4 i32
            t32 = ref t31
            declare attr Sqlite
            t33 = load handle
            t34 = attr attr, 0 i32
            t34 = t33
            t35 = call Mutex.new()
            t36 = attr attr, 1 i32
            t36 = t35
            t37 = load self
            t38 = attr t37, 7 i32
            t39 = ref t38
            declare copy String
            t40 = ref copy
            call operator=(t40, t39)
            t41 = load copy
            t42 = attr attr, 7 i32
            t42 = t41
            t43 = load attr
            call Array<Sqlite>.push(t32, t43)
        else:
            if:
                t44 = load handle
                t45 = array []
                t46 = nq t44, t45
            then t46:
                t47 = load handle
                t48 = call sqlite3_close(t47)
            end
        end
        t49 = load i
        t50 = add t49, 1 i32
        i = t50
    end
    return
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
    declare lock Mutex
    t5 = call Mutex.new()
    lock = t5
    declare db Sqlite
    declare attr Sqlite
    t6 = load handle
    t7 = attr attr, 0 i32
    t7 = t6
    t8 = ref lock
    declare copy Mutex
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    t11 = attr attr, 1 i32
    t11 = t10
    t12 = ref path
    declare copy String
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = attr attr, 7 i32
    t15 = t14
    t16 = call Mutex.new()
    t17 = attr attr, 6 i32
    t17 = t16
    t18 = load attr
    db = t18
    declare failed u1
    t19 = load code
    t20 = load sqlite.OK
    t21 = nq t19, t20
    failed = t21
    if:
        t22 = load failed
    then t22:
        declare msg String
        t23 = ref db
        t24 = array "sqlite open "
        t25 = ref path
        t26 = call operator$(t25)
        t27 = array ""
        t28 = format "%s%s%s", t24, t26, t27
        declare copy String
        t29 = ref copy
        call operator=(t29, t28)
        t30 = load copy
        t31 = call Sqlite.err(t23, t30)
        msg = t31
        free t28
        t32 = ref db
        t33 = call Sqlite.close(t32)
        declare close.value Status
        close.value = t33
        t34 = attr close.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr close.value, 1 i32
            t38 = cast t37 to &Status.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        declare attr Promise<Sqlite>
        t42 = attr attr, 0 i32
        t42 = 2 i32
        t43 = attr attr, 1 i32
        t44 = cast t43 to &Promise<Sqlite>.fail
        t45 = ref msg
        declare copy String
        t46 = ref copy
        call operator=(t46, t45)
        t47 = load copy
        t48 = attr t44, 0 i32
        t48 = t47
        t49 = load attr
        t50 = ref msg
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        t52 = ref db
        call operator.clean(t52)
        t53 = attr db, 7 i32
        t54 = ref t53
        t55 = cast t54 to &Array<char>
        call operator.clean(t55)
        t56 = attr db, 6 i32
        t57 = ref t56
        call operator.clean(t57)
        t58 = attr db, 4 i32
        t59 = ref t58
        call operator.clean(t59)
        t60 = attr db, 3 i32
        t61 = ref t60
        call operator.clean(t61)
        t62 = attr db, 2 i32
        t63 = ref t62
        call operator.clean(t63)
        t64 = attr db, 1 i32
        t65 = ref t64
        call operator.clean(t65)
        t66 = ref lock
        call operator.clean(t66)
        t67 = ref path
        t68 = cast t67 to &Array<char>
        call operator.clean(t68)
        return t49
    end
    if:
        t69 = attr db, 1 i32
        t70 = attr t69, 1 i32
        t71 = load t70
        t72 = not t71
    then t72:
        t73 = ref db
        t74 = call Sqlite.close(t73)
        declare close.value Status
        close.value = t74
        t75 = attr close.value, 0 i32
        t76 = load t75
        if:
            t77 = eq t76, 2 i32
        then t77:
            t78 = attr close.value, 1 i32
            t79 = cast t78 to &Status.fail
            t80 = attr t79, 0 i32
            t81 = ref t80
            t82 = cast t81 to &Array<char>
            call operator.clean(t82)
        end
        declare attr Promise<Sqlite>
        t83 = attr attr, 0 i32
        t83 = 2 i32
        t84 = attr attr, 1 i32
        t85 = cast t84 to &Promise<Sqlite>.fail
        t86 = array "sqlite: out of memory\n"
        declare copy String
        t87 = ref copy
        call operator=(t87, t86)
        t88 = load copy
        t89 = attr t85, 0 i32
        t89 = t88
        t90 = load attr
        t91 = ref db
        call operator.clean(t91)
        t92 = attr db, 7 i32
        t93 = ref t92
        t94 = cast t93 to &Array<char>
        call operator.clean(t94)
        t95 = attr db, 6 i32
        t96 = ref t95
        call operator.clean(t96)
        t97 = attr db, 4 i32
        t98 = ref t97
        call operator.clean(t98)
        t99 = attr db, 3 i32
        t100 = ref t99
        call operator.clean(t100)
        t101 = attr db, 2 i32
        t102 = ref t101
        call operator.clean(t102)
        t103 = attr db, 1 i32
        t104 = ref t103
        call operator.clean(t104)
        t105 = ref lock
        call operator.clean(t105)
        t106 = ref path
        t107 = cast t106 to &Array<char>
        call operator.clean(t107)
        return t90
    end
    t108 = ref db
    call Sqlite.tune(t108)
    t109 = ref db
    call Sqlite.openReaders(t109)
    declare attr Promise<Sqlite>
    t110 = attr attr, 0 i32
    t110 = 1 i32
    t111 = attr attr, 1 i32
    t112 = cast t111 to &Promise<Sqlite>.ok
    t113 = ref db
    declare copy Sqlite
    t114 = ref copy
    call operator=(t114, t113)
    t115 = load copy
    t116 = attr t112, 0 i32
    t116 = t115
    t117 = load attr
    t118 = ref db
    call operator.clean(t118)
    t119 = attr db, 7 i32
    t120 = ref t119
    t121 = cast t120 to &Array<char>
    call operator.clean(t121)
    t122 = attr db, 6 i32
    t123 = ref t122
    call operator.clean(t123)
    t124 = attr db, 4 i32
    t125 = ref t124
    call operator.clean(t125)
    t126 = attr db, 3 i32
    t127 = ref t126
    call operator.clean(t127)
    t128 = attr db, 2 i32
    t129 = ref t128
    call operator.clean(t129)
    t130 = attr db, 1 i32
    t131 = ref t130
    call operator.clean(t131)
    t132 = ref lock
    call operator.clean(t132)
    t133 = ref path
    t134 = cast t133 to &Array<char>
    call operator.clean(t134)
    return t117
end
fn Sqlite.closeReaders(self &Sqlite) void:
    t0 = load self
    t1 = attr t0, 4 i32
    t2 = attr t1, 1 i32
    t3 = load t2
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
        t10 = attr t9, 4 i32
        t11 = ref t10
        t12 = load i
        t13 = call operator[](t11, t12)
        t14 = load t13
        t15 = ref t13
        t16 = call Sqlite.close(t15)
        declare close.value Status
        close.value = t16
        t17 = attr close.value, 0 i32
        t18 = load t17
        if:
            t19 = eq t18, 2 i32
        then t19:
            t20 = attr close.value, 1 i32
            t21 = cast t20 to &Status.fail
            t22 = attr t21, 0 i32
            t23 = ref t22
            t24 = cast t23 to &Array<char>
            call operator.clean(t24)
        end
    end
    t25 = load self
    t26 = attr t25, 4 i32
    t27 = ref t26
    call Array<Sqlite>.clear(t27)
    return
end
fn Sqlite.close(self &Sqlite) Status:
    t0 = load self
    t1 = ref t0
    call Sqlite.closeReaders(t1)
    declare empty u1
    t2 = load self
    t3 = attr t2, 0 i32
    t4 = load t3
    t5 = array []
    t6 = eq t4, t5
    empty = t6
    if:
        t7 = load empty
    then t7:
        if:
            t8 = load self
            t9 = attr t8, 1 i32
            t10 = attr t9, 1 i32
            t11 = load t10
        then t11:
            t12 = load self
            t13 = attr t12, 1 i32
            t14 = ref t13
            call Mutex.close(t14)
        end
        if:
            t15 = load self
            t16 = attr t15, 6 i32
            t17 = attr t16, 1 i32
            t18 = load t17
        then t18:
            t19 = load self
            t20 = attr t19, 6 i32
            t21 = ref t20
            call Mutex.close(t21)
        end
        declare attr Status
        t22 = attr attr, 0 i32
        t22 = 1 i32
        t23 = attr attr, 1 i32
        t24 = cast t23 to &Status.ok
        t25 = load attr
        return t25
    end
    t26 = load self
    t27 = ref t26
    call Sqlite.dropStmts(t27)
    declare code i32
    t28 = load self
    t29 = attr t28, 0 i32
    t30 = load t29
    t31 = call sqlite3_close(t30)
    code = t31
    t32 = load self
    t33 = attr t32, 0 i32
    t34 = array []
    t33 = t34
    if:
        t35 = load self
        t36 = attr t35, 1 i32
        t37 = attr t36, 1 i32
        t38 = load t37
    then t38:
        t39 = load self
        t40 = attr t39, 1 i32
        t41 = ref t40
        call Mutex.close(t41)
    end
    if:
        t42 = load self
        t43 = attr t42, 6 i32
        t44 = attr t43, 1 i32
        t45 = load t44
    then t45:
        t46 = load self
        t47 = attr t46, 6 i32
        t48 = ref t47
        call Mutex.close(t48)
    end
    declare failed u1
    t49 = load code
    t50 = load sqlite.OK
    t51 = nq t49, t50
    failed = t51
    if:
        t52 = load failed
    then t52:
        declare attr Status
        t53 = attr attr, 0 i32
        t53 = 2 i32
        t54 = attr attr, 1 i32
        t55 = cast t54 to &Status.fail
        t56 = array "sqlite close failed\n"
        declare copy String
        t57 = ref copy
        call operator=(t57, t56)
        t58 = load copy
        t59 = attr t55, 0 i32
        t59 = t58
        t60 = load attr
        return t60
    end
    declare attr Status
    t61 = attr attr, 0 i32
    t61 = 1 i32
    t62 = attr attr, 1 i32
    t63 = cast t62 to &Status.ok
    t64 = load attr
    return t64
end
fn Sqlite.hold(self &Sqlite) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = ref t1
    call Mutex.lock(t2)
    return
end
fn Sqlite.release(self &Sqlite) void:
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = ref t1
    call Mutex.unlock(t2)
    return
end
fn Sqlite.pickRead(self &Sqlite) i32:
    if:
        t0 = load self
        t1 = attr t0, 4 i32
        t2 = attr t1, 1 i32
        t3 = load t2
        t4 = eq t3, 0 i32
    then t4:
        return -1 i32
    end
    if:
        t5 = load self
        t6 = attr t5, 6 i32
        t7 = attr t6, 1 i32
        t8 = load t7
    then t8:
        t9 = load self
        t10 = attr t9, 6 i32
        t11 = ref t10
        call Mutex.lock(t11)
    end
    declare at i32
    t12 = load self
    t13 = attr t12, 5 i32
    t14 = load t13
    at = t14
    t15 = load self
    t16 = attr t15, 5 i32
    t17 = load t16
    t18 = add t17, 1 i32
    t16 = t18
    if:
        t19 = load self
        t20 = attr t19, 5 i32
        t21 = load t20
        t22 = load self
        t23 = attr t22, 4 i32
        t24 = attr t23, 1 i32
        t25 = load t24
        t26 = ge t21, t25
    then t26:
        t27 = load self
        t28 = attr t27, 5 i32
        t28 = 0 i32
    end
    if:
        t29 = load self
        t30 = attr t29, 6 i32
        t31 = attr t30, 1 i32
        t32 = load t31
    then t32:
        t33 = load self
        t34 = attr t33, 6 i32
        t35 = ref t34
        call Mutex.unlock(t35)
    end
    t36 = load at
    return t36
end
fn Sqlite.dropStmts(self &Sqlite) void:
    t0 = load self
    t1 = attr t0, 3 i32
    t2 = attr t1, 1 i32
    t3 = load t2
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
        declare stmt i8[]
        t9 = load self
        t10 = attr t9, 3 i32
        t11 = ref t10
        t12 = load i
        t13 = call operator[](t11, t12)
        t14 = load t13
        t15 = load t13
        stmt = t15
        if:
            t16 = load stmt
            t17 = array []
            t18 = nq t16, t17
        then t18:
            t19 = load stmt
            t20 = call sqlite3_finalize(t19)
        end
    end
    t21 = load self
    t22 = attr t21, 2 i32
    t23 = ref t22
    call Array<String>.clear(t23)
    t24 = load self
    t25 = attr t24, 3 i32
    t26 = ref t25
    call Array<i8[]>.clear(t26)
    return
end
fn Sqlite.findStmt(self &Sqlite, sql String) i32:
    t0 = load self
    t1 = attr t0, 2 i32
    t2 = attr t1, 1 i32
    t3 = load t2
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
        if:
            t9 = load self
            t10 = attr t9, 2 i32
            t11 = ref t10
            t12 = load i
            t13 = call operator[](t11, t12)
            t14 = load t13
            t15 = ref t13
            t16 = ref sql
            t17 = call operator==(t15, t16)
        then t17:
            t18 = load i
            t19 = ref sql
            t20 = cast t19 to &Array<char>
            call operator.clean(t20)
            return t18
        end
    end
    t21 = ref sql
    t22 = cast t21 to &Array<char>
    call operator.clean(t22)
    return -1 i32
end
fn Sqlite.cached(self &Sqlite, sql String) i8[]:
    declare at i32
    t0 = load self
    t1 = ref t0
    t2 = ref sql
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Sqlite.findStmt(t1, t4)
    at = t5
    if:
        t6 = load at
        t7 = ge t6, 0 i32
    then t7:
        declare stmt i8[]
        t8 = load self
        t9 = attr t8, 3 i32
        t10 = ref t9
        t11 = load at
        t12 = call operator[](t10, t11)
        t13 = load t12
        t14 = load t12
        stmt = t14
        t15 = load stmt
        t16 = call sqlite3_reset(t15)
        t17 = load stmt
        t18 = call sqlite3_clear_bindings(t17)
        t19 = load stmt
        t20 = ref sql
        t21 = cast t20 to &Array<char>
        call operator.clean(t21)
        return t19
    end
    declare stmt i8[]
    t22 = array []
    stmt = t22
    declare tail i8[]
    t23 = array []
    tail = t23
    declare code i32
    t24 = load self
    t25 = attr t24, 0 i32
    t26 = load t25
    t27 = ref sql
    t28 = call String.chars(t27)
    t29 = ref stmt
    t30 = ref tail
    t31 = call sqlite3_prepare_v2(t26, t28, -1 i32, t29, t30)
    code = t31
    if:
        t32 = load code
        t33 = load sqlite.OK
        t34 = nq t32, t33
    then t34:
        if:
            t35 = load stmt
            t36 = array []
            t37 = nq t35, t36
        then t37:
            t38 = load stmt
            t39 = call sqlite3_finalize(t38)
        end
        declare empty i8[]
        t40 = array []
        empty = t40
        t41 = load empty
        t42 = ref sql
        t43 = cast t42 to &Array<char>
        call operator.clean(t43)
        return t41
    end
    t44 = load self
    t45 = attr t44, 2 i32
    t46 = ref t45
    t47 = ref sql
    declare copy String
    t48 = ref copy
    call operator=(t48, t47)
    t49 = load copy
    call Array<String>.push(t46, t49)
    t50 = load self
    t51 = attr t50, 3 i32
    t52 = ref t51
    t53 = load stmt
    call Array<i8[]>.push(t52, t53)
    t54 = load stmt
    t55 = ref sql
    t56 = cast t55 to &Array<char>
    call operator.clean(t56)
    return t54
end
fn Sqlite.doneStmt(self &Sqlite, stmt i8[]) void:
    if:
        t0 = load stmt
        t1 = array []
        t2 = nq t0, t1
    then t2:
        t3 = load stmt
        t4 = call sqlite3_reset(t3)
        t5 = load stmt
        t6 = call sqlite3_clear_bindings(t5)
    end
    return
end
fn Sqlite.bindArgs(self &Sqlite, stmt i8[], args &Array<String>) Status:
    t0 = load args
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
        declare code i32
        t8 = load stmt
        t9 = load i
        t10 = add t9, 1 i32
        t11 = load args
        t12 = ref t11
        t13 = load i
        t14 = call operator[](t12, t13)
        t15 = load t14
        t16 = ref t14
        t17 = call operator$(t16)
        t18 = load args
        t19 = ref t18
        t20 = load i
        t21 = call operator[](t19, t20)
        t22 = load t21
        t23 = attr t21, 1 i32
        t24 = load t23
        t25 = array []
        t26 = call sqlite3_bind_text(t8, t10, t17, t24, t25)
        code = t26
        if:
            t27 = load code
            t28 = load sqlite.OK
            t29 = nq t27, t28
        then t29:
            declare attr Status
            t30 = attr attr, 0 i32
            t30 = 2 i32
            t31 = attr attr, 1 i32
            t32 = cast t31 to &Status.fail
            t33 = load self
            t34 = ref t33
            t35 = array "sqlite bind"
            declare copy String
            t36 = ref copy
            call operator=(t36, t35)
            t37 = load copy
            t38 = call Sqlite.err(t34, t37)
            t39 = attr t32, 0 i32
            t39 = t38
            t40 = load attr
            return t40
        end
    end
    declare attr Status
    t41 = attr attr, 0 i32
    t41 = 1 i32
    t42 = attr attr, 1 i32
    t43 = cast t42 to &Status.ok
    t44 = load attr
    return t44
end
fn Sqlite.readRows(self &Sqlite, stmt i8[], sql String) Promise<Sqlite::Rows>:
    declare rows Array<Strings>
    while:
    then 1 u1:
        declare code i32
        t0 = load stmt
        t1 = call sqlite3_step(t0)
        code = t1
        declare done u1
        t2 = load code
        t3 = load sqlite.DONE
        t4 = eq t2, t3
        done = t4
        if:
            t5 = load done
        then t5:
            break
        end
        declare rowOk u1
        t6 = load code
        t7 = load sqlite.ROW
        t8 = eq t6, t7
        rowOk = t8
        if:
            t9 = load rowOk
            t10 = not t9
        then t10:
            declare attr Promise<Sqlite::Rows>
            t11 = attr attr, 0 i32
            t11 = 2 i32
            t12 = attr attr, 1 i32
            t13 = cast t12 to &Promise<Sqlite::Rows>.fail
            t14 = load self
            t15 = ref t14
            t16 = array "sqlite step "
            t17 = ref sql
            t18 = call operator$(t17)
            t19 = array ""
            t20 = format "%s%s%s", t16, t18, t19
            declare copy String
            t21 = ref copy
            call operator=(t21, t20)
            t22 = load copy
            t23 = call Sqlite.err(t15, t22)
            t24 = attr t13, 0 i32
            t24 = t23
            t25 = load attr
            free t20
            t26 = ref rows
            call operator.clean(t26)
            t27 = ref sql
            t28 = cast t27 to &Array<char>
            call operator.clean(t28)
            return t25
        end
        declare row Array<String>
        declare cols i32
        t29 = load stmt
        t30 = call sqlite3_column_count(t29)
        cols = t30
        t31 = load cols
        t32 = call Range.new(0 i32, t31)
        declare new.value Range
        new.value = t32
        t33 = ref new.value
        declare i.index i32
        i.index = 0 i32
        declare i i32
        while:
            t34 = ref i.index
            t35 = ref i
            t36 = call operator.in(t33, t34, t35)
        then t36:
            declare text i8[]
            t37 = load stmt
            t38 = load i
            t39 = call sqlite3_column_text(t37, t38)
            text = t39
            declare count i32
            t40 = load stmt
            t41 = load i
            t42 = call sqlite3_column_bytes(t40, t41)
            count = t42
            declare cell String
            if:
                t43 = load text
                t44 = array []
                t45 = nq t43, t44
                t46 = load count
                t47 = gt t46, 0 i32
                t48 = and t45, t47
            then t48:
                t49 = ref cell
                t50 = load text
                t51 = load count
                call String.putBytes(t49, t50, t51)
            end
            t52 = ref row
            t53 = ref cell
            declare copy String
            t54 = ref copy
            call operator=(t54, t53)
            t55 = load copy
            call Array<String>.push(t52, t55)
            t56 = ref cell
            t57 = cast t56 to &Array<char>
            call operator.clean(t57)
        end
        t58 = ref rows
        t59 = ref row
        declare copy Array<String>
        t60 = ref copy
        call operator=(t60, t59)
        t61 = load copy
        call Array<Strings>.push(t58, t61)
        t62 = ref row
        call operator.clean(t62)
    end
    declare attr Promise<Sqlite::Rows>
    t63 = attr attr, 0 i32
    t63 = 1 i32
    t64 = attr attr, 1 i32
    t65 = cast t64 to &Promise<Sqlite::Rows>.ok
    t66 = ref rows
    declare copy Array<Strings>
    t67 = ref copy
    call operator=(t67, t66)
    t68 = load copy
    t69 = attr t65, 0 i32
    t69 = t68
    t70 = load attr
    t71 = ref rows
    call operator.clean(t71)
    t72 = ref sql
    t73 = cast t72 to &Array<char>
    call operator.clean(t73)
    return t70
end
fn Sqlite.exec(self &Sqlite, sql String) Status:
    declare empty u1
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = array []
    t4 = eq t2, t3
    empty = t4
    if:
        t5 = load empty
    then t5:
        declare attr Status
        t6 = attr attr, 0 i32
        t6 = 2 i32
        t7 = attr attr, 1 i32
        t8 = cast t7 to &Status.fail
        t9 = array "sqlite: closed\n"
        declare copy String
        t10 = ref copy
        call operator=(t10, t9)
        t11 = load copy
        t12 = attr t8, 0 i32
        t12 = t11
        t13 = load attr
        t14 = ref sql
        t15 = cast t14 to &Array<char>
        call operator.clean(t15)
        return t13
    end
    t16 = load self
    t17 = ref t16
    call Sqlite.hold(t17)
    declare err i8[]
    t18 = array []
    err = t18
    declare code i32
    t19 = load self
    t20 = attr t19, 0 i32
    t21 = load t20
    t22 = ref sql
    t23 = call String.chars(t22)
    t24 = array []
    t25 = array []
    t26 = ref err
    t27 = call sqlite3_exec(t21, t23, t24, t25, t26)
    code = t27
    declare failed u1
    t28 = load code
    t29 = load sqlite.OK
    t30 = nq t28, t29
    failed = t30
    if:
        t31 = load failed
    then t31:
        declare msg String
        declare live u1
        t32 = load err
        t33 = array []
        t34 = nq t32, t33
        live = t34
        if:
            t35 = load live
        then t35:
            t36 = load err
            t37 = call String.new(t36)
            t38 = ref msg
            t39 = cast t38 to &Array<char>
            call operator.clean(t39)
            msg = t37
            t40 = load err
            call sqlite3_free(t40)
            t41 = load self
            t42 = ref t41
            call Sqlite.release(t42)
            declare attr Status
            t43 = attr attr, 0 i32
            t43 = 2 i32
            t44 = attr attr, 1 i32
            t45 = cast t44 to &Status.fail
            t46 = array "sqlite exec: "
            t47 = ref msg
            t48 = call operator$(t47)
            t49 = array "\n"
            t50 = format "%s%s%s", t46, t48, t49
            declare copy String
            t51 = ref copy
            call operator=(t51, t50)
            t52 = load copy
            t53 = attr t45, 0 i32
            t53 = t52
            t54 = load attr
            free t50
            t55 = ref msg
            t56 = cast t55 to &Array<char>
            call operator.clean(t56)
            t57 = ref sql
            t58 = cast t57 to &Array<char>
            call operator.clean(t58)
            return t54
        end
        declare why String
        t59 = load self
        t60 = ref t59
        t61 = array "sqlite exec"
        declare copy String
        t62 = ref copy
        call operator=(t62, t61)
        t63 = load copy
        t64 = call Sqlite.err(t60, t63)
        why = t64
        t65 = load self
        t66 = ref t65
        call Sqlite.release(t66)
        declare attr Status
        t67 = attr attr, 0 i32
        t67 = 2 i32
        t68 = attr attr, 1 i32
        t69 = cast t68 to &Status.fail
        t70 = ref why
        declare copy String
        t71 = ref copy
        call operator=(t71, t70)
        t72 = load copy
        t73 = attr t69, 0 i32
        t73 = t72
        t74 = load attr
        t75 = ref why
        t76 = cast t75 to &Array<char>
        call operator.clean(t76)
        t77 = ref msg
        t78 = cast t77 to &Array<char>
        call operator.clean(t78)
        t79 = ref sql
        t80 = cast t79 to &Array<char>
        call operator.clean(t80)
        return t74
    end
    t81 = load self
    t82 = ref t81
    call Sqlite.release(t82)
    declare attr Status
    t83 = attr attr, 0 i32
    t83 = 1 i32
    t84 = attr attr, 1 i32
    t85 = cast t84 to &Status.ok
    t86 = load attr
    t87 = ref sql
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    return t86
end
fn Sqlite.dropQuery(self &Sqlite, stmt i8[], why String) Promise<Sqlite::Rows>:
    t0 = load self
    t1 = ref t0
    t2 = load stmt
    call Sqlite.doneStmt(t1, t2)
    t3 = load self
    t4 = ref t3
    call Sqlite.release(t4)
    declare attr Promise<Sqlite::Rows>
    t5 = attr attr, 0 i32
    t5 = 2 i32
    t6 = attr attr, 1 i32
    t7 = cast t6 to &Promise<Sqlite::Rows>.fail
    t8 = ref why
    declare copy String
    t9 = ref copy
    call operator=(t9, t8)
    t10 = load copy
    t11 = attr t7, 0 i32
    t11 = t10
    t12 = load attr
    t13 = ref why
    t14 = cast t13 to &Array<char>
    call operator.clean(t14)
    return t12
end
fn Sqlite.query(self &Sqlite, sql String) Promise<Sqlite::Rows>:
    t0 = load self
    t1 = ref t0
    t2 = ref sql
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    declare list Array<String>
    t5 = load list
    t6 = call Sqlite.queryParams(t1, t4, t5)
    t7 = ref sql
    t8 = cast t7 to &Array<char>
    call operator.clean(t8)
    return t6
end
fn Sqlite.runQuery(self &Sqlite, sql String, args Array<String>) Promise<Sqlite::Rows>:
    declare empty u1
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = array []
    t4 = eq t2, t3
    empty = t4
    if:
        t5 = load empty
    then t5:
        declare attr Promise<Sqlite::Rows>
        t6 = attr attr, 0 i32
        t6 = 2 i32
        t7 = attr attr, 1 i32
        t8 = cast t7 to &Promise<Sqlite::Rows>.fail
        t9 = array "sqlite: closed\n"
        declare copy String
        t10 = ref copy
        call operator=(t10, t9)
        t11 = load copy
        t12 = attr t8, 0 i32
        t12 = t11
        t13 = load attr
        t14 = ref args
        call operator.clean(t14)
        t15 = ref sql
        t16 = cast t15 to &Array<char>
        call operator.clean(t16)
        return t13
    end
    t17 = load self
    t18 = ref t17
    call Sqlite.hold(t18)
    declare stmt i8[]
    t19 = load self
    t20 = ref t19
    t21 = ref sql
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t24 = call Sqlite.cached(t20, t23)
    stmt = t24
    if:
        t25 = load stmt
        t26 = array []
        t27 = eq t25, t26
    then t27:
        declare why String
        t28 = load self
        t29 = ref t28
        t30 = array "sqlite prepare "
        t31 = ref sql
        t32 = call operator$(t31)
        t33 = array ""
        t34 = format "%s%s%s", t30, t32, t33
        declare copy String
        t35 = ref copy
        call operator=(t35, t34)
        t36 = load copy
        t37 = call Sqlite.err(t29, t36)
        why = t37
        free t34
        t38 = load self
        t39 = ref t38
        call Sqlite.release(t39)
        declare attr Promise<Sqlite::Rows>
        t40 = attr attr, 0 i32
        t40 = 2 i32
        t41 = attr attr, 1 i32
        t42 = cast t41 to &Promise<Sqlite::Rows>.fail
        t43 = ref why
        declare copy String
        t44 = ref copy
        call operator=(t44, t43)
        t45 = load copy
        t46 = attr t42, 0 i32
        t46 = t45
        t47 = load attr
        t48 = ref why
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = ref args
        call operator.clean(t50)
        t51 = ref sql
        t52 = cast t51 to &Array<char>
        call operator.clean(t52)
        return t47
    end
    t53 = load self
    t54 = ref t53
    t55 = load stmt
    t56 = ref args
    t57 = call Sqlite.bindArgs(t54, t55, t56)
    declare bindArgs.value Status
    bindArgs.value = t57
    t58 = attr bindArgs.value, 0 i32
    t59 = load t58
    if:
        t60 = eq t59, 2 i32
    then t60:
        t61 = attr bindArgs.value, 1 i32
        t62 = cast t61 to &Status.fail
        declare e &String
        t63 = attr t62, 0 i32
        e = t63
        t64 = load self
        t65 = ref t64
        t66 = load stmt
        call Sqlite.doneStmt(t65, t66)
        t67 = load self
        t68 = ref t67
        call Sqlite.release(t68)
        declare attr Promise<Sqlite::Rows>
        t69 = attr attr, 0 i32
        t69 = 2 i32
        t70 = attr attr, 1 i32
        t71 = cast t70 to &Promise<Sqlite::Rows>.fail
        t72 = load e
        t73 = ref t72
        declare copy String
        t74 = ref copy
        call operator=(t74, t73)
        t75 = load copy
        t76 = attr t71, 0 i32
        t76 = t75
        t77 = load attr
        t78 = attr bindArgs.value, 0 i32
        t79 = load t78
        if:
            t80 = eq t79, 2 i32
        then t80:
            t81 = attr bindArgs.value, 1 i32
            t82 = cast t81 to &Status.fail
            t83 = attr t82, 0 i32
            t84 = ref t83
            t85 = cast t84 to &Array<char>
            call operator.clean(t85)
        end
        t86 = ref args
        call operator.clean(t86)
        t87 = ref sql
        t88 = cast t87 to &Array<char>
        call operator.clean(t88)
        return t77
    elif:
        t89 = eq t59, 0 i32
    then t89:
        t90 = load self
        t91 = ref t90
        t92 = load stmt
        call Sqlite.doneStmt(t91, t92)
        t93 = load self
        t94 = ref t93
        call Sqlite.release(t94)
        declare attr Promise<Sqlite::Rows>
        t95 = attr attr, 0 i32
        t95 = 2 i32
        t96 = attr attr, 1 i32
        t97 = cast t96 to &Promise<Sqlite::Rows>.fail
        t98 = array "sqlite bind pending\n"
        declare copy String
        t99 = ref copy
        call operator=(t99, t98)
        t100 = load copy
        t101 = attr t97, 0 i32
        t101 = t100
        t102 = load attr
        t103 = attr bindArgs.value, 0 i32
        t104 = load t103
        if:
            t105 = eq t104, 2 i32
        then t105:
            t106 = attr bindArgs.value, 1 i32
            t107 = cast t106 to &Status.fail
            t108 = attr t107, 0 i32
            t109 = ref t108
            t110 = cast t109 to &Array<char>
            call operator.clean(t110)
        end
        t111 = ref args
        call operator.clean(t111)
        t112 = ref sql
        t113 = cast t112 to &Array<char>
        call operator.clean(t113)
        return t102
    end
    t114 = attr bindArgs.value, 0 i32
    t115 = load t114
    if:
        t116 = eq t115, 2 i32
    then t116:
        t117 = attr bindArgs.value, 1 i32
        t118 = cast t117 to &Status.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    declare rows Array<Strings>
    declare match.17063 Array<Strings>
    t122 = load self
    t123 = ref t122
    t124 = load stmt
    t125 = ref sql
    declare copy String
    t126 = ref copy
    call operator=(t126, t125)
    t127 = load copy
    t128 = call Sqlite.readRows(t123, t124, t127)
    declare readRows.value Promise<Sqlite::Rows>
    readRows.value = t128
    t129 = attr readRows.value, 0 i32
    t130 = load t129
    if:
        t131 = eq t130, 2 i32
    then t131:
        t132 = attr readRows.value, 1 i32
        t133 = cast t132 to &Promise<Sqlite::Rows>.fail
        declare e &String
        t134 = attr t133, 0 i32
        e = t134
        t135 = load self
        t136 = ref t135
        t137 = load stmt
        t138 = load e
        t139 = ref t138
        declare copy String
        t140 = ref copy
        call operator=(t140, t139)
        t141 = load copy
        t142 = call Sqlite.dropQuery(t136, t137, t141)
        t143 = attr readRows.value, 0 i32
        t144 = load t143
        if:
            t145 = eq t144, 1 i32
        then t145:
            t146 = attr readRows.value, 1 i32
            t147 = cast t146 to &Promise<Sqlite::Rows>.ok
            t148 = attr t147, 0 i32
            t149 = ref t148
            call operator.clean(t149)
        elif:
            t150 = eq t144, 2 i32
        then t150:
            t151 = attr readRows.value, 1 i32
            t152 = cast t151 to &Promise<Sqlite::Rows>.fail
            t153 = attr t152, 0 i32
            t154 = ref t153
            t155 = cast t154 to &Array<char>
            call operator.clean(t155)
        end
        t156 = ref args
        call operator.clean(t156)
        t157 = ref sql
        t158 = cast t157 to &Array<char>
        call operator.clean(t158)
        return t142
    elif:
        t159 = eq t130, 0 i32
    then t159:
        t160 = load self
        t161 = ref t160
        t162 = load stmt
        t163 = array "sqlite query pending\n"
        declare copy String
        t164 = ref copy
        call operator=(t164, t163)
        t165 = load copy
        t166 = call Sqlite.dropQuery(t161, t162, t165)
        t167 = attr readRows.value, 0 i32
        t168 = load t167
        if:
            t169 = eq t168, 1 i32
        then t169:
            t170 = attr readRows.value, 1 i32
            t171 = cast t170 to &Promise<Sqlite::Rows>.ok
            t172 = attr t171, 0 i32
            t173 = ref t172
            call operator.clean(t173)
        elif:
            t174 = eq t168, 2 i32
        then t174:
            t175 = attr readRows.value, 1 i32
            t176 = cast t175 to &Promise<Sqlite::Rows>.fail
            t177 = attr t176, 0 i32
            t178 = ref t177
            t179 = cast t178 to &Array<char>
            call operator.clean(t179)
        end
        t180 = ref args
        call operator.clean(t180)
        t181 = ref sql
        t182 = cast t181 to &Array<char>
        call operator.clean(t182)
        return t166
    elif:
        t183 = eq t130, 1 i32
    then t183:
        t184 = attr readRows.value, 1 i32
        t185 = cast t184 to &Promise<Sqlite::Rows>.ok
        declare got &Array<Strings>
        t186 = attr t185, 0 i32
        got = t186
        t187 = load got
        t188 = ref t187
        declare copy Array<Strings>
        t189 = ref copy
        call operator=(t189, t188)
        t190 = load copy
        match.17063 = t190
    end
    t191 = load match.17063
    rows = t191
    t192 = attr readRows.value, 0 i32
    t193 = load t192
    if:
        t194 = eq t193, 1 i32
    then t194:
        t195 = attr readRows.value, 1 i32
        t196 = cast t195 to &Promise<Sqlite::Rows>.ok
        t197 = attr t196, 0 i32
        t198 = ref t197
        call operator.clean(t198)
    elif:
        t199 = eq t193, 2 i32
    then t199:
        t200 = attr readRows.value, 1 i32
        t201 = cast t200 to &Promise<Sqlite::Rows>.fail
        t202 = attr t201, 0 i32
        t203 = ref t202
        t204 = cast t203 to &Array<char>
        call operator.clean(t204)
    end
    t205 = load self
    t206 = ref t205
    t207 = load stmt
    call Sqlite.doneStmt(t206, t207)
    t208 = load self
    t209 = ref t208
    call Sqlite.release(t209)
    declare attr Promise<Sqlite::Rows>
    t210 = attr attr, 0 i32
    t210 = 1 i32
    t211 = attr attr, 1 i32
    t212 = cast t211 to &Promise<Sqlite::Rows>.ok
    t213 = ref rows
    declare copy Array<Strings>
    t214 = ref copy
    call operator=(t214, t213)
    t215 = load copy
    t216 = attr t212, 0 i32
    t216 = t215
    t217 = load attr
    t218 = ref rows
    call operator.clean(t218)
    t219 = ref args
    call operator.clean(t219)
    t220 = ref sql
    t221 = cast t220 to &Array<char>
    call operator.clean(t221)
    return t217
end
fn Sqlite.queryParams(self &Sqlite, sql String, args Array<String>) Promise<Sqlite::Rows>:
    declare at i32
    t0 = load self
    t1 = ref t0
    t2 = call Sqlite.pickRead(t1)
    at = t2
    if:
        t3 = load at
        t4 = ge t3, 0 i32
    then t4:
        t5 = load self
        t6 = attr t5, 4 i32
        t7 = ref t6
        t8 = load at
        t9 = call operator[](t7, t8)
        t10 = load t9
        t11 = ref t9
        t12 = ref sql
        declare copy String
        t13 = ref copy
        call operator=(t13, t12)
        t14 = load copy
        t15 = ref args
        declare copy Array<String>
        t16 = ref copy
        call operator=(t16, t15)
        t17 = load copy
        t18 = call Sqlite.runQuery(t11, t14, t17)
        t19 = ref args
        call operator.clean(t19)
        t20 = ref sql
        t21 = cast t20 to &Array<char>
        call operator.clean(t21)
        return t18
    end
    t22 = load self
    t23 = ref t22
    t24 = ref sql
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    t27 = ref args
    declare copy Array<String>
    t28 = ref copy
    call operator=(t28, t27)
    t29 = load copy
    t30 = call Sqlite.runQuery(t23, t26, t29)
    t31 = ref args
    call operator.clean(t31)
    t32 = ref sql
    t33 = cast t32 to &Array<char>
    call operator.clean(t33)
    return t30
end
fn operator=(left &Sqlite, right &Sqlite) void:
    declare same u1
    t0 = load left
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load right
    t4 = attr t3, 0 i32
    t5 = load t4
    t6 = eq t2, t5
    same = t6
    if:
        t7 = load same
    then t7:
        return
    end
    t8 = load left
    t9 = ref t8
    t10 = call Sqlite.close(t9)
    declare close.value Status
    close.value = t10
    t11 = attr close.value, 0 i32
    t12 = load t11
    if:
        t13 = eq t12, 2 i32
    then t13:
        t14 = attr close.value, 1 i32
        t15 = cast t14 to &Status.fail
        t16 = attr t15, 0 i32
        t17 = ref t16
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
    end
    t19 = load left
    t20 = attr t19, 0 i32
    t21 = load right
    t22 = attr t21, 0 i32
    t23 = load t22
    t20 = t23
    t24 = load left
    t25 = attr t24, 1 i32
    t26 = load right
    t27 = attr t26, 1 i32
    t28 = ref t27
    declare copy Mutex
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = load left
    t32 = attr t31, 1 i32
    t33 = ref t32
    call operator.clean(t33)
    t25 = t30
    t34 = load left
    t35 = attr t34, 2 i32
    t36 = load right
    t37 = attr t36, 2 i32
    t38 = ref t37
    declare copy Array<String>
    t39 = ref copy
    call operator=(t39, t38)
    t40 = load copy
    t41 = load left
    t42 = attr t41, 2 i32
    t43 = ref t42
    call operator.clean(t43)
    t35 = t40
    t44 = load left
    t45 = attr t44, 3 i32
    t46 = load right
    t47 = attr t46, 3 i32
    t48 = ref t47
    declare copy Array<i8[]>
    t49 = ref copy
    call operator=(t49, t48)
    t50 = load copy
    t51 = load left
    t52 = attr t51, 3 i32
    t53 = ref t52
    call operator.clean(t53)
    t45 = t50
    t54 = load left
    t55 = attr t54, 4 i32
    t56 = load right
    t57 = attr t56, 4 i32
    t58 = ref t57
    declare copy Array<Sqlite>
    t59 = ref copy
    call operator=(t59, t58)
    t60 = load copy
    t61 = load left
    t62 = attr t61, 4 i32
    t63 = ref t62
    call operator.clean(t63)
    t55 = t60
    t64 = load left
    t65 = attr t64, 5 i32
    t66 = load right
    t67 = attr t66, 5 i32
    t68 = load t67
    t65 = t68
    t69 = load left
    t70 = attr t69, 6 i32
    t71 = load right
    t72 = attr t71, 6 i32
    t73 = ref t72
    declare copy Mutex
    t74 = ref copy
    call operator=(t74, t73)
    t75 = load copy
    t76 = load left
    t77 = attr t76, 6 i32
    t78 = ref t77
    call operator.clean(t78)
    t70 = t75
    t79 = load left
    t80 = attr t79, 7 i32
    t81 = load right
    t82 = attr t81, 7 i32
    t83 = ref t82
    declare copy String
    t84 = ref copy
    call operator=(t84, t83)
    t85 = load copy
    t86 = load left
    t87 = attr t86, 7 i32
    t88 = ref t87
    t89 = cast t88 to &Array<char>
    call operator.clean(t89)
    t80 = t85
    t90 = load right
    t91 = attr t90, 0 i32
    t92 = array []
    t91 = t92
    t93 = load right
    t94 = attr t93, 2 i32
    t95 = ref t94
    call Array<String>.clear(t95)
    t96 = load right
    t97 = attr t96, 3 i32
    t98 = ref t97
    call Array<i8[]>.clear(t98)
    t99 = load right
    t100 = attr t99, 4 i32
    t101 = ref t100
    call Array<Sqlite>.clear(t101)
    t102 = load right
    t103 = attr t102, 5 i32
    t103 = 0 i32
    return
end
fn operator.clean(db &Sqlite) void:
    t0 = load db
    t1 = ref t0
    t2 = call Sqlite.close(t1)
    declare close.value Status
    close.value = t2
    t3 = attr close.value, 0 i32
    t4 = load t3
    if:
        t5 = eq t4, 2 i32
    then t5:
        t6 = attr close.value, 1 i32
        t7 = cast t6 to &Status.fail
        t8 = attr t7, 0 i32
        t9 = ref t8
        t10 = cast t9 to &Array<char>
        call operator.clean(t10)
    end
    return
end
proto PQerrorMessage(conn i8[]) i8[]
proto PQfinish(conn i8[]) void
proto PQexec(conn i8[], query i8[]) i8[]
proto PQresultStatus(res i8[]) i32
proto PQresultErrorMessage(res i8[]) i8[]
proto PQntuples(res i8[]) i32
proto PQnfields(res i8[]) i32
proto PQgetvalue(res i8[], row i32, col i32) i8[]
proto PQgetlength(res i8[], row i32, col i32) i32
proto PQgetisnull(res i8[], row i32, col i32) i32
proto PQcmdTuples(res i8[]) i8[]
proto PQclear(res i8[]) void
fn Postgres.err(self &Postgres, prefix String) String:
    declare raw i8[]
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = call PQerrorMessage(t2)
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
    t17 = call String.new(t16)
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
fn Postgres.close(self &Postgres) Status:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = array []
        t4 = eq t2, t3
    then t4:
        declare attr Status
        t5 = attr attr, 0 i32
        t5 = 1 i32
        t6 = attr attr, 1 i32
        t7 = cast t6 to &Status.ok
        t8 = load attr
        return t8
    end
    t9 = load self
    t10 = attr t9, 0 i32
    t11 = load t10
    call PQfinish(t11)
    t12 = load self
    t13 = attr t12, 0 i32
    t14 = array []
    t13 = t14
    declare attr Status
    t15 = attr attr, 0 i32
    t15 = 1 i32
    t16 = attr attr, 1 i32
    t17 = cast t16 to &Status.ok
    t18 = load attr
    return t18
end
fn Postgres.resultErr(self &Postgres, res i8[], prefix String) String:
    declare raw i8[]
    t0 = load res
    t1 = call PQresultErrorMessage(t0)
    raw = t1
    if:
        t2 = load raw
        t3 = array []
        t4 = eq t2, t3
    then t4:
        t5 = load self
        t6 = ref t5
        t7 = ref prefix
        declare copy String
        t8 = ref copy
        call operator=(t8, t7)
        t9 = load copy
        t10 = call Postgres.err(t6, t9)
        t11 = ref prefix
        t12 = cast t11 to &Array<char>
        call operator.clean(t12)
        return t10
    end
    declare reason String
    t13 = load raw
    t14 = call String.new(t13)
    reason = t14
    t15 = array ""
    t16 = ref prefix
    t17 = call operator$(t16)
    t18 = array ": "
    t19 = ref reason
    t20 = call operator$(t19)
    t21 = array "\n"
    t22 = format "%s%s%s%s%s", t15, t17, t18, t20, t21
    declare copy String
    t23 = ref copy
    call operator=(t23, t22)
    t24 = load copy
    free t22
    t25 = ref reason
    t26 = cast t25 to &Array<char>
    call operator.clean(t26)
    t27 = ref prefix
    t28 = cast t27 to &Array<char>
    call operator.clean(t28)
    return t24
end
fn Postgres.takeChanged(self &Postgres, res i8[]) void:
    declare tuples i8[]
    t0 = load res
    t1 = call PQcmdTuples(t0)
    tuples = t1
    t2 = load self
    t3 = attr t2, 1 i32
    t3 = 0 i32
    if:
        t4 = load tuples
        t5 = array []
        t6 = nq t4, t5
    then t6:
        declare text String
        t7 = load tuples
        t8 = call String.new(t7)
        text = t8
        if:
            t9 = attr text, 1 i32
            t10 = load t9
            t11 = gt t10, 0 i32
        then t11:
            t12 = load self
            t13 = attr t12, 1 i32
            t14 = ref text
            t15 = call String.chars(t14)
            t16 = call atoi(t15)
            t13 = t16
        end
        t17 = ref text
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
    end
    return
end
fn Postgres.readRows(self &Postgres, res i8[]) Array<Strings>:
    declare rows Array<Strings>
    declare n i32
    t0 = load res
    t1 = call PQntuples(t0)
    n = t1
    declare cols i32
    t2 = load res
    t3 = call PQnfields(t2)
    cols = t3
    t4 = load n
    t5 = call Range.new(0 i32, t4)
    declare new.value Range
    new.value = t5
    t6 = ref new.value
    declare r.index i32
    r.index = 0 i32
    declare r i32
    while:
        t7 = ref r.index
        t8 = ref r
        t9 = call operator.in(t6, t7, t8)
    then t9:
        declare row Array<String>
        t10 = load cols
        t11 = call Range.new(0 i32, t10)
        declare new.value Range
        new.value = t11
        t12 = ref new.value
        declare c.index i32
        c.index = 0 i32
        declare c i32
        while:
            t13 = ref c.index
            t14 = ref c
            t15 = call operator.in(t12, t13, t14)
        then t15:
            if:
                t16 = load res
                t17 = load r
                t18 = load c
                t19 = call PQgetisnull(t16, t17, t18)
                t20 = nq t19, 0 i32
            then t20:
                declare cell String
                t21 = ref row
                t22 = ref cell
                declare copy String
                t23 = ref copy
                call operator=(t23, t22)
                t24 = load copy
                call Array<String>.push(t21, t24)
                t25 = ref cell
                t26 = cast t25 to &Array<char>
                call operator.clean(t26)
            else:
                declare text i8[]
                t27 = load res
                t28 = load r
                t29 = load c
                t30 = call PQgetvalue(t27, t28, t29)
                text = t30
                declare length i32
                t31 = load res
                t32 = load r
                t33 = load c
                t34 = call PQgetlength(t31, t32, t33)
                length = t34
                declare cell String
                if:
                    t35 = load text
                    t36 = array []
                    t37 = nq t35, t36
                then t37:
                    if:
                        t38 = load length
                        t39 = gt t38, 0 i32
                    then t39:
                        t40 = ref cell
                        t41 = load text
                        t42 = load length
                        call String.appendBytes(t40, t41, t42)
                    end
                end
                t43 = ref row
                t44 = ref cell
                declare copy String
                t45 = ref copy
                call operator=(t45, t44)
                t46 = load copy
                call Array<String>.push(t43, t46)
                t47 = ref cell
                t48 = cast t47 to &Array<char>
                call operator.clean(t48)
            end
        end
        t49 = ref rows
        t50 = ref row
        declare copy Array<String>
        t51 = ref copy
        call operator=(t51, t50)
        t52 = load copy
        call Array<Strings>.push(t49, t52)
        t53 = ref row
        call operator.clean(t53)
    end
    t54 = load rows
    return t54
end
fn Postgres.runSql(self &Postgres, sql String) i8[]:
    t0 = load self
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = ref sql
    t4 = call String.chars(t3)
    t5 = call PQexec(t2, t4)
    t6 = ref sql
    t7 = cast t6 to &Array<char>
    call operator.clean(t7)
    return t5
end
fn Postgres.exec(self &Postgres, sql String) Status:
    declare res i8[]
    t0 = load self
    t1 = ref t0
    t2 = ref sql
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Postgres.runSql(t1, t4)
    res = t5
    if:
        t6 = load res
        t7 = array []
        t8 = eq t6, t7
    then t8:
        declare attr Status
        t9 = attr attr, 0 i32
        t9 = 2 i32
        t10 = attr attr, 1 i32
        t11 = cast t10 to &Status.fail
        t12 = load self
        t13 = ref t12
        t14 = array "postgres exec"
        declare copy String
        t15 = ref copy
        call operator=(t15, t14)
        t16 = load copy
        t17 = call Postgres.err(t13, t16)
        t18 = attr t11, 0 i32
        t18 = t17
        t19 = load attr
        t20 = ref sql
        t21 = cast t20 to &Array<char>
        call operator.clean(t21)
        return t19
    end
    declare code i32
    t22 = load res
    t23 = call PQresultStatus(t22)
    code = t23
    if:
        t24 = load code
        t25 = load pq.COMMAND_OK
        t26 = nq t24, t25
        t27 = load code
        t28 = load pq.TUPLES_OK
        t29 = nq t27, t28
        t30 = and t26, t29
    then t30:
        declare msg String
        t31 = load self
        t32 = ref t31
        t33 = load res
        t34 = array "postgres exec"
        declare copy String
        t35 = ref copy
        call operator=(t35, t34)
        t36 = load copy
        t37 = call Postgres.resultErr(t32, t33, t36)
        msg = t37
        t38 = load res
        call PQclear(t38)
        declare attr Status
        t39 = attr attr, 0 i32
        t39 = 2 i32
        t40 = attr attr, 1 i32
        t41 = cast t40 to &Status.fail
        t42 = ref msg
        declare copy String
        t43 = ref copy
        call operator=(t43, t42)
        t44 = load copy
        t45 = attr t41, 0 i32
        t45 = t44
        t46 = load attr
        t47 = ref msg
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = ref sql
        t50 = cast t49 to &Array<char>
        call operator.clean(t50)
        return t46
    end
    t51 = load self
    t52 = ref t51
    t53 = load res
    call Postgres.takeChanged(t52, t53)
    t54 = load res
    call PQclear(t54)
    declare attr Status
    t55 = attr attr, 0 i32
    t55 = 1 i32
    t56 = attr attr, 1 i32
    t57 = cast t56 to &Status.ok
    t58 = load attr
    t59 = ref sql
    t60 = cast t59 to &Array<char>
    call operator.clean(t60)
    return t58
end
fn Postgres.query(self &Postgres, sql String) Promise<Rows>:
    declare res i8[]
    t0 = load self
    t1 = ref t0
    t2 = ref sql
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Postgres.runSql(t1, t4)
    res = t5
    if:
        t6 = load res
        t7 = array []
        t8 = eq t6, t7
    then t8:
        declare attr Promise<Rows>
        t9 = attr attr, 0 i32
        t9 = 2 i32
        t10 = attr attr, 1 i32
        t11 = cast t10 to &Promise<Rows>.fail
        t12 = load self
        t13 = ref t12
        t14 = array "postgres query "
        t15 = ref sql
        t16 = call operator$(t15)
        t17 = array ""
        t18 = format "%s%s%s", t14, t16, t17
        declare copy String
        t19 = ref copy
        call operator=(t19, t18)
        t20 = load copy
        t21 = call Postgres.err(t13, t20)
        t22 = attr t11, 0 i32
        t22 = t21
        t23 = load attr
        free t18
        t24 = ref sql
        t25 = cast t24 to &Array<char>
        call operator.clean(t25)
        return t23
    end
    declare code i32
    t26 = load res
    t27 = call PQresultStatus(t26)
    code = t27
    if:
        t28 = load code
        t29 = load pq.TUPLES_OK
        t30 = nq t28, t29
    then t30:
        declare msg String
        t31 = load self
        t32 = ref t31
        t33 = load res
        t34 = array "postgres query "
        t35 = ref sql
        t36 = call operator$(t35)
        t37 = array ""
        t38 = format "%s%s%s", t34, t36, t37
        declare copy String
        t39 = ref copy
        call operator=(t39, t38)
        t40 = load copy
        t41 = call Postgres.resultErr(t32, t33, t40)
        msg = t41
        free t38
        t42 = load res
        call PQclear(t42)
        declare attr Promise<Rows>
        t43 = attr attr, 0 i32
        t43 = 2 i32
        t44 = attr attr, 1 i32
        t45 = cast t44 to &Promise<Rows>.fail
        t46 = ref msg
        declare copy String
        t47 = ref copy
        call operator=(t47, t46)
        t48 = load copy
        t49 = attr t45, 0 i32
        t49 = t48
        t50 = load attr
        t51 = ref msg
        t52 = cast t51 to &Array<char>
        call operator.clean(t52)
        t53 = ref sql
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
        return t50
    end
    declare rows Array<Strings>
    t55 = load self
    t56 = ref t55
    t57 = load res
    t58 = call Postgres.readRows(t56, t57)
    rows = t58
    t59 = load res
    call PQclear(t59)
    declare attr Promise<Rows>
    t60 = attr attr, 0 i32
    t60 = 1 i32
    t61 = attr attr, 1 i32
    t62 = cast t61 to &Promise<Rows>.ok
    t63 = ref rows
    declare copy Array<Strings>
    t64 = ref copy
    call operator=(t64, t63)
    t65 = load copy
    t66 = attr t62, 0 i32
    t66 = t65
    t67 = load attr
    t68 = ref rows
    call operator.clean(t68)
    t69 = ref sql
    t70 = cast t69 to &Array<char>
    call operator.clean(t70)
    return t67
end
fn operator=(left &Postgres, right &Postgres) void:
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
fn Query.colsCsv(self &Query) String:
    if:
        t0 = load self
        t1 = attr t0, 3 i32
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
    declare sql String
    t8 = load self
    t9 = attr t8, 3 i32
    t10 = attr t9, 1 i32
    t11 = load t10
    t12 = call Range.new(0 i32, t11)
    declare new.value Range
    new.value = t12
    t13 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t14 = ref i.index
        t15 = ref i
        t16 = call operator.in(t13, t14, t15)
    then t16:
        if:
            t17 = load i
            t18 = gt t17, 0 i32
        then t18:
            t19 = ref sql
            t20 = array ", "
            call String.join(t19, t20)
        end
        t21 = ref sql
        t22 = load self
        t23 = attr t22, 3 i32
        t24 = ref t23
        t25 = load i
        t26 = call operator[](t24, t25)
        t27 = load t26
        t28 = ref t26
        t29 = call String.chars(t28)
        call String.join(t21, t29)
    end
    t30 = load sql
    return t30
end
fn Query.fromSql(self &Query) String:
    declare sql String
    t0 = load self
    t1 = attr t0, 1 i32
    t2 = ref t1
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    sql = t4
    t5 = load self
    t6 = attr t5, 2 i32
    t7 = attr t6, 1 i32
    t8 = load t7
    t9 = call Range.new(0 i32, t8)
    declare new.value Range
    new.value = t9
    t10 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t11 = ref i.index
        t12 = ref i
        t13 = call operator.in(t10, t11, t12)
    then t13:
        declare item QueryJoin
        t14 = load self
        t15 = attr t14, 2 i32
        t16 = ref t15
        t17 = load i
        t18 = call operator[](t16, t17)
        t19 = load t18
        t20 = ref t18
        declare copy QueryJoin
        t21 = ref copy
        call operator=(t21, t20)
        t22 = load copy
        t23 = attr item, 2 i32
        t24 = ref t23
        t25 = cast t24 to &Array<char>
        call operator.clean(t25)
        t26 = attr item, 1 i32
        t27 = ref t26
        t28 = cast t27 to &Array<char>
        call operator.clean(t28)
        t29 = attr item, 0 i32
        t30 = ref t29
        t31 = cast t30 to &Array<char>
        call operator.clean(t31)
        item = t22
        t32 = ref sql
        t33 = array " join "
        call String.join(t32, t33)
        t34 = ref sql
        t35 = attr item, 0 i32
        t36 = ref t35
        t37 = call String.chars(t36)
        call String.join(t34, t37)
        t38 = ref sql
        t39 = array " on "
        call String.join(t38, t39)
        t40 = ref sql
        t41 = attr item, 1 i32
        t42 = ref t41
        t43 = call String.chars(t42)
        call String.join(t40, t43)
        t44 = ref sql
        t45 = array " = "
        call String.join(t44, t45)
        t46 = ref sql
        t47 = attr item, 2 i32
        t48 = ref t47
        t49 = call String.chars(t48)
        call String.join(t46, t49)
        t50 = attr item, 2 i32
        t51 = ref t50
        t52 = cast t51 to &Array<char>
        call operator.clean(t52)
        t53 = attr item, 1 i32
        t54 = ref t53
        t55 = cast t54 to &Array<char>
        call operator.clean(t55)
        t56 = attr item, 0 i32
        t57 = ref t56
        t58 = cast t57 to &Array<char>
        call operator.clean(t58)
    end
    t59 = load sql
    return t59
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
        t7 = call Query.selectSql(t6)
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
        t15 = call Query.insertSql(t14)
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
        t23 = call Query.updateSql(t22)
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
        t31 = call Query.deleteSql(t30)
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
        t39 = call Query.createSql(t38)
        return t39
    end
    t40 = array ""
    declare copy String
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    return t42
end
fn Query.selectSql(self &Query) String:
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
    t6 = call Query.colsCsv(t5)
    declare colsCsv.value String
    colsCsv.value = t6
    t7 = ref colsCsv.value
    t8 = call String.chars(t7)
    call String.join(t3, t8)
    t9 = ref colsCsv.value
    t10 = cast t9 to &Array<char>
    call operator.clean(t10)
    t11 = ref sql
    t12 = array " from "
    call String.join(t11, t12)
    t13 = ref sql
    t14 = load self
    t15 = ref t14
    t16 = call Query.fromSql(t15)
    declare fromSql.value String
    fromSql.value = t16
    t17 = ref fromSql.value
    t18 = call String.chars(t17)
    call String.join(t13, t18)
    t19 = ref fromSql.value
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    if:
        t21 = load self
        t22 = attr t21, 4 i32
        t23 = attr t22, 1 i32
        t24 = load t23
        t25 = gt t24, 0 i32
    then t25:
        t26 = ref sql
        t27 = array " where "
        call String.join(t26, t27)
        t28 = ref sql
        t29 = load self
        t30 = attr t29, 4 i32
        t31 = ref t30
        t32 = call String.chars(t31)
        call String.join(t28, t32)
    end
    if:
        t33 = load self
        t34 = attr t33, 7 i32
        t35 = attr t34, 1 i32
        t36 = load t35
        t37 = gt t36, 0 i32
    then t37:
        t38 = ref sql
        t39 = array " order by "
        call String.join(t38, t39)
        t40 = ref sql
        t41 = load self
        t42 = attr t41, 7 i32
        t43 = ref t42
        t44 = call String.chars(t43)
        call String.join(t40, t44)
    end
    t45 = load sql
    return t45
end
fn Query.insertSql(self &Query) String:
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
    t13 = call Query.colsCsv(t12)
    declare colsCsv.value String
    colsCsv.value = t13
    t14 = ref colsCsv.value
    t15 = call String.chars(t14)
    call String.join(t10, t15)
    t16 = ref colsCsv.value
    t17 = cast t16 to &Array<char>
    call operator.clean(t17)
    t18 = ref sql
    t19 = array ") values "
    call String.join(t18, t19)
    t20 = ref sql
    t21 = load self
    t22 = attr t21, 5 i32
    t23 = ref t22
    t24 = call String.chars(t23)
    call String.join(t20, t24)
    t25 = load sql
    return t25
end
fn Query.updateSql(self &Query) String:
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
    t12 = attr t11, 6 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    if:
        t15 = load self
        t16 = attr t15, 4 i32
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = gt t18, 0 i32
    then t19:
        t20 = ref sql
        t21 = array " where "
        call String.join(t20, t21)
        t22 = ref sql
        t23 = load self
        t24 = attr t23, 4 i32
        t25 = ref t24
        t26 = call String.chars(t25)
        call String.join(t22, t26)
    end
    t27 = load sql
    return t27
end
fn Query.deleteSql(self &Query) String:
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
        t9 = attr t8, 4 i32
        t10 = attr t9, 1 i32
        t11 = load t10
        t12 = gt t11, 0 i32
    then t12:
        t13 = ref sql
        t14 = array " where "
        call String.join(t13, t14)
        t15 = ref sql
        t16 = load self
        t17 = attr t16, 4 i32
        t18 = ref t17
        t19 = call String.chars(t18)
        call String.join(t15, t19)
    end
    t20 = load sql
    return t20
end
fn Query.createSql(self &Query) String:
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
    t12 = attr t11, 8 i32
    t13 = ref t12
    t14 = call String.chars(t13)
    call String.join(t10, t14)
    t15 = ref sql
    t16 = array ")"
    call String.join(t15, t16)
    t17 = load sql
    return t17
end
fn Db.new(kind i32) Db:
    declare emptySqlite Sqlite
    declare emptyPostgres Postgres
    declare attr Db
    t0 = load kind
    t1 = attr attr, 0 i32
    t1 = t0
    t2 = ref emptySqlite
    declare copy Sqlite
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = attr attr, 1 i32
    t5 = t4
    t6 = ref emptyPostgres
    declare copy Postgres
    t7 = ref copy
    call operator=(t7, t6)
    t8 = load copy
    t9 = attr attr, 2 i32
    t9 = t8
    t10 = attr attr, 3 i32
    t10 = 0 u1
    t11 = load attr
    t12 = ref emptySqlite
    call operator.clean(t12)
    t13 = attr emptySqlite, 7 i32
    t14 = ref t13
    t15 = cast t14 to &Array<char>
    call operator.clean(t15)
    t16 = attr emptySqlite, 6 i32
    t17 = ref t16
    call operator.clean(t17)
    t18 = attr emptySqlite, 4 i32
    t19 = ref t18
    call operator.clean(t19)
    t20 = attr emptySqlite, 3 i32
    t21 = ref t20
    call operator.clean(t21)
    t22 = attr emptySqlite, 2 i32
    t23 = ref t22
    call operator.clean(t23)
    t24 = attr emptySqlite, 1 i32
    t25 = ref t24
    call operator.clean(t25)
    return t11
end
fn Db.open(self &Db, path String) Status:
    if:
        t0 = load self
        t1 = attr t0, 0 i32
        t2 = load t1
        t3 = eq t2, 1 i32
    then t3:
        declare attr Status
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Status.fail
        t7 = array "db: postgres open takes Login\n"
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
        declare attr Status
        t18 = attr attr, 0 i32
        t18 = 2 i32
        t19 = attr attr, 1 i32
        t20 = cast t19 to &Status.fail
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
    t28 = load self
    t29 = attr t28, 1 i32
    declare match.21964 Sqlite
    t30 = ref path
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = call Sqlite.open(t32)
    declare open.value Promise<Sqlite>
    open.value = t33
    t34 = attr open.value, 0 i32
    t35 = load t34
    if:
        t36 = eq t35, 2 i32
    then t36:
        t37 = attr open.value, 1 i32
        t38 = cast t37 to &Promise<Sqlite>.fail
        declare e &String
        t39 = attr t38, 0 i32
        e = t39
        declare attr Status
        t40 = attr attr, 0 i32
        t40 = 2 i32
        t41 = attr attr, 1 i32
        t42 = cast t41 to &Status.fail
        t43 = load e
        t44 = ref t43
        declare copy String
        t45 = ref copy
        call operator=(t45, t44)
        t46 = load copy
        t47 = attr t42, 0 i32
        t47 = t46
        t48 = load attr
        t49 = attr open.value, 0 i32
        t50 = load t49
        if:
            t51 = eq t50, 1 i32
        then t51:
            t52 = attr open.value, 1 i32
            t53 = cast t52 to &Promise<Sqlite>.ok
            t54 = attr t53, 0 i32
            t55 = ref t54
            call operator.clean(t55)
            t56 = attr t54, 7 i32
            t57 = ref t56
            t58 = cast t57 to &Array<char>
            call operator.clean(t58)
            t59 = attr t54, 6 i32
            t60 = ref t59
            call operator.clean(t60)
            t61 = attr t54, 4 i32
            t62 = ref t61
            call operator.clean(t62)
            t63 = attr t54, 3 i32
            t64 = ref t63
            call operator.clean(t64)
            t65 = attr t54, 2 i32
            t66 = ref t65
            call operator.clean(t66)
            t67 = attr t54, 1 i32
            t68 = ref t67
            call operator.clean(t68)
        elif:
            t69 = eq t50, 2 i32
        then t69:
            t70 = attr open.value, 1 i32
            t71 = cast t70 to &Promise<Sqlite>.fail
            t72 = attr t71, 0 i32
            t73 = ref t72
            t74 = cast t73 to &Array<char>
            call operator.clean(t74)
        end
        t75 = ref path
        t76 = cast t75 to &Array<char>
        call operator.clean(t76)
        return t48
    elif:
        t77 = eq t35, 0 i32
    then t77:
        declare attr Status
        t78 = attr attr, 0 i32
        t78 = 2 i32
        t79 = attr attr, 1 i32
        t80 = cast t79 to &Status.fail
        t81 = array "db: open pending\n"
        declare copy String
        t82 = ref copy
        call operator=(t82, t81)
        t83 = load copy
        t84 = attr t80, 0 i32
        t84 = t83
        t85 = load attr
        t86 = attr open.value, 0 i32
        t87 = load t86
        if:
            t88 = eq t87, 1 i32
        then t88:
            t89 = attr open.value, 1 i32
            t90 = cast t89 to &Promise<Sqlite>.ok
            t91 = attr t90, 0 i32
            t92 = ref t91
            call operator.clean(t92)
            t93 = attr t91, 7 i32
            t94 = ref t93
            t95 = cast t94 to &Array<char>
            call operator.clean(t95)
            t96 = attr t91, 6 i32
            t97 = ref t96
            call operator.clean(t97)
            t98 = attr t91, 4 i32
            t99 = ref t98
            call operator.clean(t99)
            t100 = attr t91, 3 i32
            t101 = ref t100
            call operator.clean(t101)
            t102 = attr t91, 2 i32
            t103 = ref t102
            call operator.clean(t103)
            t104 = attr t91, 1 i32
            t105 = ref t104
            call operator.clean(t105)
        elif:
            t106 = eq t87, 2 i32
        then t106:
            t107 = attr open.value, 1 i32
            t108 = cast t107 to &Promise<Sqlite>.fail
            t109 = attr t108, 0 i32
            t110 = ref t109
            t111 = cast t110 to &Array<char>
            call operator.clean(t111)
        end
        t112 = ref path
        t113 = cast t112 to &Array<char>
        call operator.clean(t113)
        return t85
    elif:
        t114 = eq t35, 1 i32
    then t114:
        t115 = attr open.value, 1 i32
        t116 = cast t115 to &Promise<Sqlite>.ok
        declare s &Sqlite
        t117 = attr t116, 0 i32
        s = t117
        t118 = load s
        t119 = ref t118
        declare copy Sqlite
        t120 = ref copy
        call operator=(t120, t119)
        t121 = load copy
        match.21964 = t121
    end
    t122 = load match.21964
    t123 = load self
    t124 = attr t123, 1 i32
    t125 = ref t124
    call operator.clean(t125)
    t126 = attr t124, 7 i32
    t127 = ref t126
    t128 = cast t127 to &Array<char>
    call operator.clean(t128)
    t129 = attr t124, 6 i32
    t130 = ref t129
    call operator.clean(t130)
    t131 = attr t124, 4 i32
    t132 = ref t131
    call operator.clean(t132)
    t133 = attr t124, 3 i32
    t134 = ref t133
    call operator.clean(t134)
    t135 = attr t124, 2 i32
    t136 = ref t135
    call operator.clean(t136)
    t137 = attr t124, 1 i32
    t138 = ref t137
    call operator.clean(t138)
    t29 = t122
    t139 = attr open.value, 0 i32
    t140 = load t139
    if:
        t141 = eq t140, 1 i32
    then t141:
        t142 = attr open.value, 1 i32
        t143 = cast t142 to &Promise<Sqlite>.ok
        t144 = attr t143, 0 i32
        t145 = ref t144
        call operator.clean(t145)
        t146 = attr t144, 7 i32
        t147 = ref t146
        t148 = cast t147 to &Array<char>
        call operator.clean(t148)
        t149 = attr t144, 6 i32
        t150 = ref t149
        call operator.clean(t150)
        t151 = attr t144, 4 i32
        t152 = ref t151
        call operator.clean(t152)
        t153 = attr t144, 3 i32
        t154 = ref t153
        call operator.clean(t154)
        t155 = attr t144, 2 i32
        t156 = ref t155
        call operator.clean(t156)
        t157 = attr t144, 1 i32
        t158 = ref t157
        call operator.clean(t158)
    elif:
        t159 = eq t140, 2 i32
    then t159:
        t160 = attr open.value, 1 i32
        t161 = cast t160 to &Promise<Sqlite>.fail
        t162 = attr t161, 0 i32
        t163 = ref t162
        t164 = cast t163 to &Array<char>
        call operator.clean(t164)
    end
    t165 = load self
    t166 = attr t165, 3 i32
    t166 = 1 u1
    declare attr Status
    t167 = attr attr, 0 i32
    t167 = 1 i32
    t168 = attr attr, 1 i32
    t169 = cast t168 to &Status.ok
    t170 = load attr
    t171 = ref path
    t172 = cast t171 to &Array<char>
    call operator.clean(t172)
    return t170
end
fn Db.close(self &Db) Status:
    if:
        t0 = load self
        t1 = attr t0, 3 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Status
        t4 = attr attr, 0 i32
        t4 = 1 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Status.ok
        t7 = load attr
        return t7
    end
    if:
        t8 = load self
        t9 = attr t8, 0 i32
        t10 = load t9
        t11 = eq t10, 1 i32
    then t11:
        t12 = load self
        t13 = attr t12, 2 i32
        t14 = ref t13
        t15 = call Postgres.close(t14)
        declare close.value Status
        close.value = t15
        t16 = attr close.value, 0 i32
        t17 = load t16
        if:
            t18 = eq t17, 2 i32
        then t18:
            t19 = attr close.value, 1 i32
            t20 = cast t19 to &Status.fail
            declare e &String
            t21 = attr t20, 0 i32
            e = t21
            declare attr Status
            t22 = attr attr, 0 i32
            t22 = 2 i32
            t23 = attr attr, 1 i32
            t24 = cast t23 to &Status.fail
            t25 = load e
            t26 = ref t25
            declare copy String
            t27 = ref copy
            call operator=(t27, t26)
            t28 = load copy
            t29 = attr t24, 0 i32
            t29 = t28
            t30 = load attr
            t31 = attr close.value, 0 i32
            t32 = load t31
            if:
                t33 = eq t32, 2 i32
            then t33:
                t34 = attr close.value, 1 i32
                t35 = cast t34 to &Status.fail
                t36 = attr t35, 0 i32
                t37 = ref t36
                t38 = cast t37 to &Array<char>
                call operator.clean(t38)
            end
            return t30
        elif:
            t39 = eq t17, 0 i32
        then t39:
            declare attr Status
            t40 = attr attr, 0 i32
            t40 = 2 i32
            t41 = attr attr, 1 i32
            t42 = cast t41 to &Status.fail
            t43 = array "db: close pending\n"
            declare copy String
            t44 = ref copy
            call operator=(t44, t43)
            t45 = load copy
            t46 = attr t42, 0 i32
            t46 = t45
            t47 = load attr
            t48 = attr close.value, 0 i32
            t49 = load t48
            if:
                t50 = eq t49, 2 i32
            then t50:
                t51 = attr close.value, 1 i32
                t52 = cast t51 to &Status.fail
                t53 = attr t52, 0 i32
                t54 = ref t53
                t55 = cast t54 to &Array<char>
                call operator.clean(t55)
            end
            return t47
        elif:
            t56 = eq t17, 1 i32
        then t56:
            t57 = load self
            t58 = attr t57, 3 i32
            t58 = 0 u1
            declare attr Status
            t59 = attr attr, 0 i32
            t59 = 1 i32
            t60 = attr attr, 1 i32
            t61 = cast t60 to &Status.ok
            t62 = load attr
            t63 = attr close.value, 0 i32
            t64 = load t63
            if:
                t65 = eq t64, 2 i32
            then t65:
                t66 = attr close.value, 1 i32
                t67 = cast t66 to &Status.fail
                t68 = attr t67, 0 i32
                t69 = ref t68
                t70 = cast t69 to &Array<char>
                call operator.clean(t70)
            end
            return t62
        end
        t71 = attr close.value, 0 i32
        t72 = load t71
        if:
            t73 = eq t72, 2 i32
        then t73:
            t74 = attr close.value, 1 i32
            t75 = cast t74 to &Status.fail
            t76 = attr t75, 0 i32
            t77 = ref t76
            t78 = cast t77 to &Array<char>
            call operator.clean(t78)
        end
    end
    t79 = load self
    t80 = attr t79, 1 i32
    t81 = ref t80
    t82 = call Sqlite.close(t81)
    declare close.value Status
    close.value = t82
    t83 = attr close.value, 0 i32
    t84 = load t83
    if:
        t85 = eq t84, 2 i32
    then t85:
        t86 = attr close.value, 1 i32
        t87 = cast t86 to &Status.fail
        declare e &String
        t88 = attr t87, 0 i32
        e = t88
        declare attr Status
        t89 = attr attr, 0 i32
        t89 = 2 i32
        t90 = attr attr, 1 i32
        t91 = cast t90 to &Status.fail
        t92 = load e
        t93 = ref t92
        declare copy String
        t94 = ref copy
        call operator=(t94, t93)
        t95 = load copy
        t96 = attr t91, 0 i32
        t96 = t95
        t97 = load attr
        t98 = attr close.value, 0 i32
        t99 = load t98
        if:
            t100 = eq t99, 2 i32
        then t100:
            t101 = attr close.value, 1 i32
            t102 = cast t101 to &Status.fail
            t103 = attr t102, 0 i32
            t104 = ref t103
            t105 = cast t104 to &Array<char>
            call operator.clean(t105)
        end
        return t97
    elif:
        t106 = eq t84, 0 i32
    then t106:
        declare attr Status
        t107 = attr attr, 0 i32
        t107 = 2 i32
        t108 = attr attr, 1 i32
        t109 = cast t108 to &Status.fail
        t110 = array "db: close pending\n"
        declare copy String
        t111 = ref copy
        call operator=(t111, t110)
        t112 = load copy
        t113 = attr t109, 0 i32
        t113 = t112
        t114 = load attr
        t115 = attr close.value, 0 i32
        t116 = load t115
        if:
            t117 = eq t116, 2 i32
        then t117:
            t118 = attr close.value, 1 i32
            t119 = cast t118 to &Status.fail
            t120 = attr t119, 0 i32
            t121 = ref t120
            t122 = cast t121 to &Array<char>
            call operator.clean(t122)
        end
        return t114
    elif:
        t123 = eq t84, 1 i32
    then t123:
        t124 = load self
        t125 = attr t124, 3 i32
        t125 = 0 u1
        declare attr Status
        t126 = attr attr, 0 i32
        t126 = 1 i32
        t127 = attr attr, 1 i32
        t128 = cast t127 to &Status.ok
        t129 = load attr
        t130 = attr close.value, 0 i32
        t131 = load t130
        if:
            t132 = eq t131, 2 i32
        then t132:
            t133 = attr close.value, 1 i32
            t134 = cast t133 to &Status.fail
            t135 = attr t134, 0 i32
            t136 = ref t135
            t137 = cast t136 to &Array<char>
            call operator.clean(t137)
        end
        return t129
    end
    t138 = attr close.value, 0 i32
    t139 = load t138
    if:
        t140 = eq t139, 2 i32
    then t140:
        t141 = attr close.value, 1 i32
        t142 = cast t141 to &Status.fail
        t143 = attr t142, 0 i32
        t144 = ref t143
        t145 = cast t144 to &Array<char>
        call operator.clean(t145)
    end
    return 0 Status
end
fn Db.fromSqlite(self &Db, src Array<Strings>) Array<Strings>:
    declare out Array<Strings>
    t0 = attr src, 1 i32
    t1 = load t0
    t2 = call Range.new(0 i32, t1)
    declare new.value Range
    new.value = t2
    t3 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t4 = ref i.index
        t5 = ref i
        t6 = call operator.in(t3, t4, t5)
    then t6:
        declare row Array<String>
        t7 = ref src
        t8 = load i
        t9 = call operator[](t7, t8)
        t10 = load t9
        t11 = attr t9, 1 i32
        t12 = load t11
        t13 = call Range.new(0 i32, t12)
        declare new.value Range
        new.value = t13
        t14 = ref new.value
        declare j.index i32
        j.index = 0 i32
        declare j i32
        while:
            t15 = ref j.index
            t16 = ref j
            t17 = call operator.in(t14, t15, t16)
        then t17:
            t18 = ref row
            t19 = ref src
            t20 = load i
            t21 = call operator[](t19, t20)
            t22 = load t21
            t23 = ref t21
            t24 = load j
            t25 = call operator[](t23, t24)
            t26 = load t25
            t27 = ref t25
            declare copy String
            t28 = ref copy
            call operator=(t28, t27)
            t29 = load copy
            call Array<String>.push(t18, t29)
        end
        t30 = ref out
        t31 = ref row
        declare copy Array<String>
        t32 = ref copy
        call operator=(t32, t31)
        t33 = load copy
        call Array<Strings>.push(t30, t33)
        t34 = ref row
        call operator.clean(t34)
    end
    t35 = load out
    t36 = ref src
    call operator.clean(t36)
    return t35
end
fn Db.exec(self &Db, sql String) Status:
    if:
        t0 = load self
        t1 = attr t0, 3 i32
        t2 = load t1
        t3 = not t2
    then t3:
        declare attr Status
        t4 = attr attr, 0 i32
        t4 = 2 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Status.fail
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
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = eq t16, 1 i32
    then t17:
        t18 = load self
        t19 = attr t18, 2 i32
        t20 = ref t19
        t21 = ref sql
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = call Postgres.exec(t20, t23)
        t25 = ref sql
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        return t24
    end
    t27 = load self
    t28 = attr t27, 1 i32
    t29 = ref t28
    t30 = ref sql
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = call Sqlite.exec(t29, t32)
    t34 = ref sql
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    return t33
end
fn Db.query(self &Db, sql String) Promise<Rows>:
    if:
        t0 = load self
        t1 = attr t0, 3 i32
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
    if:
        t14 = load self
        t15 = attr t14, 0 i32
        t16 = load t15
        t17 = eq t16, 1 i32
    then t17:
        t18 = load self
        t19 = attr t18, 2 i32
        t20 = ref t19
        t21 = ref sql
        declare copy String
        t22 = ref copy
        call operator=(t22, t21)
        t23 = load copy
        t24 = call Postgres.query(t20, t23)
        t25 = ref sql
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        return t24
    end
    declare got Array<Strings>
    declare match.22832 Array<Strings>
    t27 = load self
    t28 = attr t27, 1 i32
    t29 = ref t28
    t30 = ref sql
    declare copy String
    t31 = ref copy
    call operator=(t31, t30)
    t32 = load copy
    t33 = call Sqlite.query(t29, t32)
    declare query.value Promise<Sqlite::Rows>
    query.value = t33
    t34 = attr query.value, 0 i32
    t35 = load t34
    if:
        t36 = eq t35, 2 i32
    then t36:
        t37 = attr query.value, 1 i32
        t38 = cast t37 to &Promise<Sqlite::Rows>.fail
        declare e &String
        t39 = attr t38, 0 i32
        e = t39
        declare attr Promise<Rows>
        t40 = attr attr, 0 i32
        t40 = 2 i32
        t41 = attr attr, 1 i32
        t42 = cast t41 to &Promise<Rows>.fail
        t43 = load e
        t44 = ref t43
        declare copy String
        t45 = ref copy
        call operator=(t45, t44)
        t46 = load copy
        t47 = attr t42, 0 i32
        t47 = t46
        t48 = load attr
        t49 = attr query.value, 0 i32
        t50 = load t49
        if:
            t51 = eq t50, 1 i32
        then t51:
            t52 = attr query.value, 1 i32
            t53 = cast t52 to &Promise<Sqlite::Rows>.ok
            t54 = attr t53, 0 i32
            t55 = ref t54
            call operator.clean(t55)
        elif:
            t56 = eq t50, 2 i32
        then t56:
            t57 = attr query.value, 1 i32
            t58 = cast t57 to &Promise<Sqlite::Rows>.fail
            t59 = attr t58, 0 i32
            t60 = ref t59
            t61 = cast t60 to &Array<char>
            call operator.clean(t61)
        end
        t62 = ref sql
        t63 = cast t62 to &Array<char>
        call operator.clean(t63)
        return t48
    elif:
        t64 = eq t35, 0 i32
    then t64:
        declare attr Promise<Rows>
        t65 = attr attr, 0 i32
        t65 = 0 i32
        t66 = attr attr, 1 i32
        t67 = cast t66 to &Promise<Rows>.pending
        t68 = load attr
        t69 = attr query.value, 0 i32
        t70 = load t69
        if:
            t71 = eq t70, 1 i32
        then t71:
            t72 = attr query.value, 1 i32
            t73 = cast t72 to &Promise<Sqlite::Rows>.ok
            t74 = attr t73, 0 i32
            t75 = ref t74
            call operator.clean(t75)
        elif:
            t76 = eq t70, 2 i32
        then t76:
            t77 = attr query.value, 1 i32
            t78 = cast t77 to &Promise<Sqlite::Rows>.fail
            t79 = attr t78, 0 i32
            t80 = ref t79
            t81 = cast t80 to &Array<char>
            call operator.clean(t81)
        end
        t82 = ref sql
        t83 = cast t82 to &Array<char>
        call operator.clean(t83)
        return t68
    elif:
        t84 = eq t35, 1 i32
    then t84:
        t85 = attr query.value, 1 i32
        t86 = cast t85 to &Promise<Sqlite::Rows>.ok
        declare rows &Array<Strings>
        t87 = attr t86, 0 i32
        rows = t87
        t88 = load rows
        t89 = ref t88
        declare copy Array<Strings>
        t90 = ref copy
        call operator=(t90, t89)
        t91 = load copy
        match.22832 = t91
    end
    t92 = load match.22832
    got = t92
    t93 = attr query.value, 0 i32
    t94 = load t93
    if:
        t95 = eq t94, 1 i32
    then t95:
        t96 = attr query.value, 1 i32
        t97 = cast t96 to &Promise<Sqlite::Rows>.ok
        t98 = attr t97, 0 i32
        t99 = ref t98
        call operator.clean(t99)
    elif:
        t100 = eq t94, 2 i32
    then t100:
        t101 = attr query.value, 1 i32
        t102 = cast t101 to &Promise<Sqlite::Rows>.fail
        t103 = attr t102, 0 i32
        t104 = ref t103
        t105 = cast t104 to &Array<char>
        call operator.clean(t105)
    end
    declare attr Promise<Rows>
    t106 = attr attr, 0 i32
    t106 = 1 i32
    t107 = attr attr, 1 i32
    t108 = cast t107 to &Promise<Rows>.ok
    t109 = load self
    t110 = ref t109
    t111 = ref got
    declare copy Array<Strings>
    t112 = ref copy
    call operator=(t112, t111)
    t113 = load copy
    t114 = call Db.fromSqlite(t110, t113)
    t115 = attr t108, 0 i32
    t115 = t114
    t116 = load attr
    t117 = ref got
    call operator.clean(t117)
    t118 = ref sql
    t119 = cast t118 to &Array<char>
    call operator.clean(t119)
    return t116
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
        t15 = attr q, 8 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr q, 7 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr q, 6 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr q, 5 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr q, 4 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr q, 3 i32
        t31 = ref t30
        call operator.clean(t31)
        t32 = attr q, 2 i32
        t33 = ref t32
        call operator.clean(t33)
        t34 = attr q, 1 i32
        t35 = ref t34
        t36 = cast t35 to &Array<char>
        call operator.clean(t36)
        t37 = attr q, 0 i32
        t38 = ref t37
        t39 = cast t38 to &Array<char>
        call operator.clean(t39)
        return t12
    end
    if:
        t40 = attr q, 0 i32
        t41 = ref t40
        t42 = array "select"
        t43 = call operator==(t41, t42)
    then t43:
        t44 = load self
        t45 = ref t44
        t46 = ref sql
        declare copy String
        t47 = ref copy
        call operator=(t47, t46)
        t48 = load copy
        t49 = call Db.query(t45, t48)
        t50 = ref sql
        t51 = cast t50 to &Array<char>
        call operator.clean(t51)
        t52 = attr q, 8 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
        t55 = attr q, 7 i32
        t56 = ref t55
        t57 = cast t56 to &Array<char>
        call operator.clean(t57)
        t58 = attr q, 6 i32
        t59 = ref t58
        t60 = cast t59 to &Array<char>
        call operator.clean(t60)
        t61 = attr q, 5 i32
        t62 = ref t61
        t63 = cast t62 to &Array<char>
        call operator.clean(t63)
        t64 = attr q, 4 i32
        t65 = ref t64
        t66 = cast t65 to &Array<char>
        call operator.clean(t66)
        t67 = attr q, 3 i32
        t68 = ref t67
        call operator.clean(t68)
        t69 = attr q, 2 i32
        t70 = ref t69
        call operator.clean(t70)
        t71 = attr q, 1 i32
        t72 = ref t71
        t73 = cast t72 to &Array<char>
        call operator.clean(t73)
        t74 = attr q, 0 i32
        t75 = ref t74
        t76 = cast t75 to &Array<char>
        call operator.clean(t76)
        return t49
    end
    t77 = load self
    t78 = ref t77
    t79 = ref sql
    declare copy String
    t80 = ref copy
    call operator=(t80, t79)
    t81 = load copy
    t82 = call Db.exec(t78, t81)
    declare exec.value Status
    exec.value = t82
    t83 = attr exec.value, 0 i32
    t84 = load t83
    if:
        t85 = eq t84, 2 i32
    then t85:
        t86 = attr exec.value, 1 i32
        t87 = cast t86 to &Status.fail
        declare e &String
        t88 = attr t87, 0 i32
        e = t88
        declare attr Promise<Rows>
        t89 = attr attr, 0 i32
        t89 = 2 i32
        t90 = attr attr, 1 i32
        t91 = cast t90 to &Promise<Rows>.fail
        t92 = load e
        t93 = ref t92
        declare copy String
        t94 = ref copy
        call operator=(t94, t93)
        t95 = load copy
        t96 = attr t91, 0 i32
        t96 = t95
        t97 = load attr
        t98 = attr exec.value, 0 i32
        t99 = load t98
        if:
            t100 = eq t99, 2 i32
        then t100:
            t101 = attr exec.value, 1 i32
            t102 = cast t101 to &Status.fail
            t103 = attr t102, 0 i32
            t104 = ref t103
            t105 = cast t104 to &Array<char>
            call operator.clean(t105)
        end
        t106 = ref sql
        t107 = cast t106 to &Array<char>
        call operator.clean(t107)
        t108 = attr q, 8 i32
        t109 = ref t108
        t110 = cast t109 to &Array<char>
        call operator.clean(t110)
        t111 = attr q, 7 i32
        t112 = ref t111
        t113 = cast t112 to &Array<char>
        call operator.clean(t113)
        t114 = attr q, 6 i32
        t115 = ref t114
        t116 = cast t115 to &Array<char>
        call operator.clean(t116)
        t117 = attr q, 5 i32
        t118 = ref t117
        t119 = cast t118 to &Array<char>
        call operator.clean(t119)
        t120 = attr q, 4 i32
        t121 = ref t120
        t122 = cast t121 to &Array<char>
        call operator.clean(t122)
        t123 = attr q, 3 i32
        t124 = ref t123
        call operator.clean(t124)
        t125 = attr q, 2 i32
        t126 = ref t125
        call operator.clean(t126)
        t127 = attr q, 1 i32
        t128 = ref t127
        t129 = cast t128 to &Array<char>
        call operator.clean(t129)
        t130 = attr q, 0 i32
        t131 = ref t130
        t132 = cast t131 to &Array<char>
        call operator.clean(t132)
        return t97
    elif:
        t133 = eq t84, 0 i32
    then t133:
        declare attr Promise<Rows>
        t134 = attr attr, 0 i32
        t134 = 0 i32
        t135 = attr attr, 1 i32
        t136 = cast t135 to &Promise<Rows>.pending
        t137 = load attr
        t138 = attr exec.value, 0 i32
        t139 = load t138
        if:
            t140 = eq t139, 2 i32
        then t140:
            t141 = attr exec.value, 1 i32
            t142 = cast t141 to &Status.fail
            t143 = attr t142, 0 i32
            t144 = ref t143
            t145 = cast t144 to &Array<char>
            call operator.clean(t145)
        end
        t146 = ref sql
        t147 = cast t146 to &Array<char>
        call operator.clean(t147)
        t148 = attr q, 8 i32
        t149 = ref t148
        t150 = cast t149 to &Array<char>
        call operator.clean(t150)
        t151 = attr q, 7 i32
        t152 = ref t151
        t153 = cast t152 to &Array<char>
        call operator.clean(t153)
        t154 = attr q, 6 i32
        t155 = ref t154
        t156 = cast t155 to &Array<char>
        call operator.clean(t156)
        t157 = attr q, 5 i32
        t158 = ref t157
        t159 = cast t158 to &Array<char>
        call operator.clean(t159)
        t160 = attr q, 4 i32
        t161 = ref t160
        t162 = cast t161 to &Array<char>
        call operator.clean(t162)
        t163 = attr q, 3 i32
        t164 = ref t163
        call operator.clean(t164)
        t165 = attr q, 2 i32
        t166 = ref t165
        call operator.clean(t166)
        t167 = attr q, 1 i32
        t168 = ref t167
        t169 = cast t168 to &Array<char>
        call operator.clean(t169)
        t170 = attr q, 0 i32
        t171 = ref t170
        t172 = cast t171 to &Array<char>
        call operator.clean(t172)
        return t137
    elif:
        t173 = eq t84, 1 i32
    then t173:
    end
    t174 = attr exec.value, 0 i32
    t175 = load t174
    if:
        t176 = eq t175, 2 i32
    then t176:
        t177 = attr exec.value, 1 i32
        t178 = cast t177 to &Status.fail
        t179 = attr t178, 0 i32
        t180 = ref t179
        t181 = cast t180 to &Array<char>
        call operator.clean(t181)
    end
    declare empty Array<Strings>
    declare attr Promise<Rows>
    t182 = attr attr, 0 i32
    t182 = 1 i32
    t183 = attr attr, 1 i32
    t184 = cast t183 to &Promise<Rows>.ok
    t185 = ref empty
    declare copy Array<Strings>
    t186 = ref copy
    call operator=(t186, t185)
    t187 = load copy
    t188 = attr t184, 0 i32
    t188 = t187
    t189 = load attr
    t190 = ref empty
    call operator.clean(t190)
    t191 = ref sql
    t192 = cast t191 to &Array<char>
    call operator.clean(t192)
    t193 = attr q, 8 i32
    t194 = ref t193
    t195 = cast t194 to &Array<char>
    call operator.clean(t195)
    t196 = attr q, 7 i32
    t197 = ref t196
    t198 = cast t197 to &Array<char>
    call operator.clean(t198)
    t199 = attr q, 6 i32
    t200 = ref t199
    t201 = cast t200 to &Array<char>
    call operator.clean(t201)
    t202 = attr q, 5 i32
    t203 = ref t202
    t204 = cast t203 to &Array<char>
    call operator.clean(t204)
    t205 = attr q, 4 i32
    t206 = ref t205
    t207 = cast t206 to &Array<char>
    call operator.clean(t207)
    t208 = attr q, 3 i32
    t209 = ref t208
    call operator.clean(t209)
    t210 = attr q, 2 i32
    t211 = ref t210
    call operator.clean(t211)
    t212 = attr q, 1 i32
    t213 = ref t212
    t214 = cast t213 to &Array<char>
    call operator.clean(t214)
    t215 = attr q, 0 i32
    t216 = ref t215
    t217 = cast t216 to &Array<char>
    call operator.clean(t217)
    return t189
end
fn operator=(left &QueryJoin, right &QueryJoin) void:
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
    return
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
    declare copy Array<Db::QueryJoin>
    t27 = ref copy
    call operator=(t27, t26)
    t28 = load copy
    t29 = load left
    t30 = attr t29, 2 i32
    t31 = ref t30
    call operator.clean(t31)
    t23 = t28
    t32 = load left
    t33 = attr t32, 3 i32
    t34 = load right
    t35 = attr t34, 3 i32
    t36 = ref t35
    declare copy Array<String>
    t37 = ref copy
    call operator=(t37, t36)
    t38 = load copy
    t39 = load left
    t40 = attr t39, 3 i32
    t41 = ref t40
    call operator.clean(t41)
    t33 = t38
    t42 = load left
    t43 = attr t42, 4 i32
    t44 = load right
    t45 = attr t44, 4 i32
    t46 = ref t45
    declare copy String
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    t49 = load left
    t50 = attr t49, 4 i32
    t51 = ref t50
    t52 = cast t51 to &Array<char>
    call operator.clean(t52)
    t43 = t48
    t53 = load left
    t54 = attr t53, 5 i32
    t55 = load right
    t56 = attr t55, 5 i32
    t57 = ref t56
    declare copy String
    t58 = ref copy
    call operator=(t58, t57)
    t59 = load copy
    t60 = load left
    t61 = attr t60, 5 i32
    t62 = ref t61
    t63 = cast t62 to &Array<char>
    call operator.clean(t63)
    t54 = t59
    t64 = load left
    t65 = attr t64, 6 i32
    t66 = load right
    t67 = attr t66, 6 i32
    t68 = ref t67
    declare copy String
    t69 = ref copy
    call operator=(t69, t68)
    t70 = load copy
    t71 = load left
    t72 = attr t71, 6 i32
    t73 = ref t72
    t74 = cast t73 to &Array<char>
    call operator.clean(t74)
    t65 = t70
    t75 = load left
    t76 = attr t75, 7 i32
    t77 = load right
    t78 = attr t77, 7 i32
    t79 = ref t78
    declare copy String
    t80 = ref copy
    call operator=(t80, t79)
    t81 = load copy
    t82 = load left
    t83 = attr t82, 7 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t76 = t81
    t86 = load left
    t87 = attr t86, 8 i32
    t88 = load right
    t89 = attr t88, 8 i32
    t90 = ref t89
    declare copy String
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = load left
    t94 = attr t93, 8 i32
    t95 = ref t94
    t96 = cast t95 to &Array<char>
    call operator.clean(t96)
    t87 = t92
    return
end
fn query(db &Db, q Query) Array<Strings>:
    t0 = load db
    t1 = ref t0
    t2 = ref q
    declare copy Query
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Db.execute(t1, t4)
    declare execute.value Promise<Rows>
    execute.value = t5
    t6 = attr execute.value, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 2 i32
    then t8:
        t9 = attr execute.value, 1 i32
        t10 = cast t9 to &Promise<Rows>.fail
        declare e &String
        t11 = attr t10, 0 i32
        e = t11
        t12 = load e
        t13 = ref t12
        declare copy String
        t14 = ref copy
        call operator=(t14, t13)
        t15 = load copy
        call io.fatal(t15)
    elif:
        t16 = eq t7, 0 i32
    then t16:
        t17 = array "pending"
        declare copy String
        t18 = ref copy
        call operator=(t18, t17)
        t19 = load copy
        call io.fatal(t19)
    elif:
        t20 = eq t7, 1 i32
    then t20:
        t21 = attr execute.value, 1 i32
        t22 = cast t21 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t23 = attr t22, 0 i32
        rows = t23
        t24 = load rows
        t25 = ref t24
        declare copy Array<Strings>
        t26 = ref copy
        call operator=(t26, t25)
        t27 = load copy
        t28 = attr execute.value, 0 i32
        t29 = load t28
        if:
            t30 = eq t29, 1 i32
        then t30:
            t31 = attr execute.value, 1 i32
            t32 = cast t31 to &Promise<Rows>.ok
            t33 = attr t32, 0 i32
            t34 = ref t33
            call operator.clean(t34)
        elif:
            t35 = eq t29, 2 i32
        then t35:
            t36 = attr execute.value, 1 i32
            t37 = cast t36 to &Promise<Rows>.fail
            t38 = attr t37, 0 i32
            t39 = ref t38
            t40 = cast t39 to &Array<char>
            call operator.clean(t40)
        end
        t41 = attr q, 8 i32
        t42 = ref t41
        t43 = cast t42 to &Array<char>
        call operator.clean(t43)
        t44 = attr q, 7 i32
        t45 = ref t44
        t46 = cast t45 to &Array<char>
        call operator.clean(t46)
        t47 = attr q, 6 i32
        t48 = ref t47
        t49 = cast t48 to &Array<char>
        call operator.clean(t49)
        t50 = attr q, 5 i32
        t51 = ref t50
        t52 = cast t51 to &Array<char>
        call operator.clean(t52)
        t53 = attr q, 4 i32
        t54 = ref t53
        t55 = cast t54 to &Array<char>
        call operator.clean(t55)
        t56 = attr q, 3 i32
        t57 = ref t56
        call operator.clean(t57)
        t58 = attr q, 2 i32
        t59 = ref t58
        call operator.clean(t59)
        t60 = attr q, 1 i32
        t61 = ref t60
        t62 = cast t61 to &Array<char>
        call operator.clean(t62)
        t63 = attr q, 0 i32
        t64 = ref t63
        t65 = cast t64 to &Array<char>
        call operator.clean(t65)
        return t27
    end
    t66 = attr execute.value, 0 i32
    t67 = load t66
    if:
        t68 = eq t67, 1 i32
    then t68:
        t69 = attr execute.value, 1 i32
        t70 = cast t69 to &Promise<Rows>.ok
        t71 = attr t70, 0 i32
        t72 = ref t71
        call operator.clean(t72)
    elif:
        t73 = eq t67, 2 i32
    then t73:
        t74 = attr execute.value, 1 i32
        t75 = cast t74 to &Promise<Rows>.fail
        t76 = attr t75, 0 i32
        t77 = ref t76
        t78 = cast t77 to &Array<char>
        call operator.clean(t78)
    end
    declare empty Array<Strings>
    t79 = load empty
    t80 = attr q, 8 i32
    t81 = ref t80
    t82 = cast t81 to &Array<char>
    call operator.clean(t82)
    t83 = attr q, 7 i32
    t84 = ref t83
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    t86 = attr q, 6 i32
    t87 = ref t86
    t88 = cast t87 to &Array<char>
    call operator.clean(t88)
    t89 = attr q, 5 i32
    t90 = ref t89
    t91 = cast t90 to &Array<char>
    call operator.clean(t91)
    t92 = attr q, 4 i32
    t93 = ref t92
    t94 = cast t93 to &Array<char>
    call operator.clean(t94)
    t95 = attr q, 3 i32
    t96 = ref t95
    call operator.clean(t96)
    t97 = attr q, 2 i32
    t98 = ref t97
    call operator.clean(t98)
    t99 = attr q, 1 i32
    t100 = ref t99
    t101 = cast t100 to &Array<char>
    call operator.clean(t101)
    t102 = attr q, 0 i32
    t103 = ref t102
    t104 = cast t103 to &Array<char>
    call operator.clean(t104)
    return t79
end
fn number(text String) i32:
    declare value i32
    value = 0 i32
    t0 = attr text, 1 i32
    t1 = load t0
    t2 = call Range.new(0 i32, t1)
    declare new.value Range
    new.value = t2
    t3 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t4 = ref i.index
        t5 = ref i
        t6 = call operator.in(t3, t4, t5)
    then t6:
        t7 = load value
        t8 = mul t7, 10 i32
        t9 = attr text, 0 i32
        t10 = load t9
        t11 = load i
        t12 = access t10, t11
        t13 = load t12
        t14 = cast t13 to i32
        t15 = add t8, t14
        t16 = cast 48 i8 to i32
        t17 = sub t15, t16
        value = t17
    end
    t18 = load value
    t19 = ref text
    t20 = cast t19 to &Array<char>
    call operator.clean(t20)
    return t18
end
fn main() i32:
    t0 = sub -9223372036854775807 i64, 1 i64
    t1 = sub -9223372036854775807 i64, 1 i64
    cstd.SC_NPROCESSORS_ONLN = 84 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    max.i256Type = 57896044618658097711785492504343953926634992332820282019728792003956564819967 i256
    t2 = load max.i256Type
    t3 = sub -1 i256, t2
    t4 = array "[0m"
    io.reset = t4
    t5 = array "[1m"
    t6 = array "[2m"
    t7 = array "[31m"
    io.red = t7
    t8 = array "[32m"
    t9 = array "[33m"
    t10 = array "[34m"
    t11 = array "[35m"
    t12 = array "[36m"
    t13 = array "[37m"
    t14 = load ura.argc
    t15 = call os.args()
    os.argv = t15
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    sqlite.OPEN_READONLY = 1 i32
    pq.COMMAND_OK = 1 i32
    pq.TUPLES_OK = 2 i32
    t16 = load cstd.S_IRUSR
    t17 = load cstd.S_IWUSR
    t18 = or t16, t17
    declare db Db
    t19 = call Db.new(0 i32)
    db = t19
    t20 = ref db
    t21 = array "shop.db"
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t24 = call Db.open(t20, t23)
    declare open.value Status
    open.value = t24
    t25 = attr open.value, 0 i32
    t26 = load t25
    if:
        t27 = eq t26, 2 i32
    then t27:
        t28 = attr open.value, 1 i32
        t29 = cast t28 to &Status.fail
        declare e &String
        t30 = attr t29, 0 i32
        e = t30
        t31 = load e
        t32 = ref t31
        declare copy String
        t33 = ref copy
        call operator=(t33, t32)
        t34 = load copy
        call io.fatal(t34)
    elif:
        t35 = eq t26, 0 i32
    then t35:
        t36 = attr open.value, 0 i32
        t37 = load t36
        if:
            t38 = eq t37, 2 i32
        then t38:
            t39 = attr open.value, 1 i32
            t40 = cast t39 to &Status.fail
            t41 = attr t40, 0 i32
            t42 = ref t41
            t43 = cast t42 to &Array<char>
            call operator.clean(t43)
        end
        t44 = attr db, 1 i32
        t45 = ref t44
        call operator.clean(t45)
        t46 = attr t44, 7 i32
        t47 = ref t46
        t48 = cast t47 to &Array<char>
        call operator.clean(t48)
        t49 = attr t44, 6 i32
        t50 = ref t49
        call operator.clean(t50)
        t51 = attr t44, 4 i32
        t52 = ref t51
        call operator.clean(t52)
        t53 = attr t44, 3 i32
        t54 = ref t53
        call operator.clean(t54)
        t55 = attr t44, 2 i32
        t56 = ref t55
        call operator.clean(t56)
        t57 = attr t44, 1 i32
        t58 = ref t57
        call operator.clean(t58)
        t59 = ref os.argv
        call operator.clean(t59)
        return 1 i32
    end
    t60 = attr open.value, 0 i32
    t61 = load t60
    if:
        t62 = eq t61, 2 i32
    then t62:
        t63 = attr open.value, 1 i32
        t64 = cast t63 to &Status.fail
        t65 = attr t64, 0 i32
        t66 = ref t65
        t67 = cast t66 to &Array<char>
        call operator.clean(t67)
    end
    t68 = ref db
    declare attr Query
    t69 = array "create"
    declare copy String
    t70 = ref copy
    call operator=(t70, t69)
    t71 = load copy
    t72 = attr attr, 0 i32
    t72 = t71
    t73 = array "books"
    declare copy String
    t74 = ref copy
    call operator=(t74, t73)
    t75 = load copy
    t76 = attr attr, 1 i32
    t76 = t75
    t77 = array "title text, price integer"
    declare copy String
    t78 = ref copy
    call operator=(t78, t77)
    t79 = load copy
    t80 = attr attr, 8 i32
    t80 = t79
    t81 = load attr
    t82 = call query(t68, t81)
    declare query.value Array<Strings>
    query.value = t82
    t83 = ref query.value
    call operator.clean(t83)
    declare stock Map<String,i32>
    t84 = call Map<String,i32>.new()
    stock = t84
    t85 = ref stock
    t86 = array "dune"
    declare copy String
    t87 = ref copy
    call operator=(t87, t86)
    t88 = load copy
    call Map<String,i32>.put(t85, t88, 12 i32)
    t89 = ref stock
    t90 = array "emma"
    declare copy String
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    call Map<String,i32>.put(t89, t92, 8 i32)
    t93 = ref stock
    t94 = array "ulysses"
    declare copy String
    t95 = ref copy
    call operator=(t95, t94)
    t96 = load copy
    call Map<String,i32>.put(t93, t96, 30 i32)
    declare titles Array<String>
    declare list Array<String>
    t97 = array "dune"
    declare copy String
    t98 = ref copy
    call operator=(t98, t97)
    t99 = load copy
    t100 = ref list
    call Array<String>.push(t100, t99)
    t101 = array "emma"
    declare copy String
    t102 = ref copy
    call operator=(t102, t101)
    t103 = load copy
    t104 = ref list
    call Array<String>.push(t104, t103)
    t105 = array "ulysses"
    declare copy String
    t106 = ref copy
    call operator=(t106, t105)
    t107 = load copy
    t108 = ref list
    call Array<String>.push(t108, t107)
    t109 = load list
    titles = t109
    t110 = attr titles, 1 i32
    t111 = load t110
    t112 = call Range.new(0 i32, t111)
    declare new.value Range
    new.value = t112
    t113 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t114 = ref i.index
        t115 = ref i
        t116 = call operator.in(t113, t114, t115)
    then t116:
        declare title String
        t117 = ref titles
        t118 = load i
        t119 = call operator[](t117, t118)
        t120 = load t119
        t121 = ref t119
        declare copy String
        t122 = ref copy
        call operator=(t122, t121)
        t123 = load copy
        title = t123
        declare price i32
        declare match.24963 i32
        t124 = ref stock
        t125 = ref title
        declare copy String
        t126 = ref copy
        call operator=(t126, t125)
        t127 = load copy
        t128 = call Map<String,i32>.get(t124, t127)
        declare get.value Maybe<i32>
        get.value = t128
        t129 = attr get.value, 0 i32
        t130 = load t129
        if:
            t131 = eq t130, 0 i32
        then t131:
            match.24963 = 0 i32
        elif:
            t132 = eq t130, 1 i32
        then t132:
            t133 = attr get.value, 1 i32
            t134 = cast t133 to &Maybe<i32>.some
            declare __coalesce0 &i32
            t135 = attr t134, 0 i32
            __coalesce0 = t135
            t136 = load __coalesce0
            t137 = load t136
            match.24963 = t137
        end
        t138 = load match.24963
        price = t138
        t139 = ref db
        declare attr Query
        t140 = array "insert"
        declare copy String
        t141 = ref copy
        call operator=(t141, t140)
        t142 = load copy
        t143 = attr attr, 0 i32
        t143 = t142
        t144 = array "books"
        declare copy String
        t145 = ref copy
        call operator=(t145, t144)
        t146 = load copy
        t147 = attr attr, 1 i32
        t147 = t146
        declare list Array<String>
        t148 = array "title"
        declare copy String
        t149 = ref copy
        call operator=(t149, t148)
        t150 = load copy
        t151 = ref list
        call Array<String>.push(t151, t150)
        t152 = array "price"
        declare copy String
        t153 = ref copy
        call operator=(t153, t152)
        t154 = load copy
        t155 = ref list
        call Array<String>.push(t155, t154)
        t156 = load list
        t157 = attr attr, 3 i32
        t157 = t156
        t158 = array "('"
        t159 = ref title
        t160 = call operator$(t159)
        t161 = array "', "
        t162 = load price
        t163 = array ")"
        t164 = format "%s%s%s%d%s", t158, t160, t161, t162, t163
        declare copy String
        t165 = ref copy
        call operator=(t165, t164)
        t166 = load copy
        t167 = attr attr, 5 i32
        t167 = t166
        t168 = load attr
        t169 = call query(t139, t168)
        declare query.value Array<Strings>
        query.value = t169
        t170 = ref query.value
        call operator.clean(t170)
        free t164
        t171 = ref title
        t172 = cast t171 to &Array<char>
        call operator.clean(t172)
    end
    declare all Array<Strings>
    t173 = ref db
    declare attr Query
    t174 = array "select"
    declare copy String
    t175 = ref copy
    call operator=(t175, t174)
    t176 = load copy
    t177 = attr attr, 0 i32
    t177 = t176
    t178 = array "books"
    declare copy String
    t179 = ref copy
    call operator=(t179, t178)
    t180 = load copy
    t181 = attr attr, 1 i32
    t181 = t180
    t182 = load attr
    t183 = call query(t173, t182)
    all = t183
    t184 = array ""
    t185 = attr all, 1 i32
    t186 = load t185
    t187 = array " books\n"
    t188 = format "%s%d%s", t184, t186, t187
    call io.out(t188)
    free t188
    t189 = ref db
    declare attr Query
    t190 = array "delete"
    declare copy String
    t191 = ref copy
    call operator=(t191, t190)
    t192 = load copy
    t193 = attr attr, 0 i32
    t193 = t192
    t194 = array "books"
    declare copy String
    t195 = ref copy
    call operator=(t195, t194)
    t196 = load copy
    t197 = attr attr, 1 i32
    t197 = t196
    t198 = array "price > 20"
    declare copy String
    t199 = ref copy
    call operator=(t199, t198)
    t200 = load copy
    t201 = attr attr, 4 i32
    t201 = t200
    t202 = load attr
    t203 = call query(t189, t202)
    declare query.value Array<Strings>
    query.value = t203
    t204 = ref query.value
    call operator.clean(t204)
    declare left Array<Strings>
    t205 = ref db
    declare attr Query
    t206 = array "select"
    declare copy String
    t207 = ref copy
    call operator=(t207, t206)
    t208 = load copy
    t209 = attr attr, 0 i32
    t209 = t208
    t210 = array "books"
    declare copy String
    t211 = ref copy
    call operator=(t211, t210)
    t212 = load copy
    t213 = attr attr, 1 i32
    t213 = t212
    declare list Array<String>
    t214 = array "title"
    declare copy String
    t215 = ref copy
    call operator=(t215, t214)
    t216 = load copy
    t217 = ref list
    call Array<String>.push(t217, t216)
    t218 = array "price"
    declare copy String
    t219 = ref copy
    call operator=(t219, t218)
    t220 = load copy
    t221 = ref list
    call Array<String>.push(t221, t220)
    t222 = load list
    t223 = attr attr, 3 i32
    t223 = t222
    t224 = array "title"
    declare copy String
    t225 = ref copy
    call operator=(t225, t224)
    t226 = load copy
    t227 = attr attr, 7 i32
    t227 = t226
    t228 = load attr
    t229 = call query(t205, t228)
    left = t229
    declare total i32
    total = 0 i32
    t230 = attr left, 1 i32
    t231 = load t230
    t232 = call Range.new(0 i32, t231)
    declare new.value Range
    new.value = t232
    t233 = ref new.value
    declare i.index i32
    i.index = 0 i32
    declare i i32
    while:
        t234 = ref i.index
        t235 = ref i
        t236 = call operator.in(t233, t234, t235)
    then t236:
        t237 = array ""
        t238 = ref left
        t239 = load i
        t240 = call operator[](t238, t239)
        t241 = load t240
        t242 = ref t240
        t243 = call operator[](t242, 0 i32)
        t244 = load t243
        t245 = ref t243
        t246 = call operator$(t245)
        t247 = array " "
        t248 = ref left
        t249 = load i
        t250 = call operator[](t248, t249)
        t251 = load t250
        t252 = ref t250
        t253 = call operator[](t252, 1 i32)
        t254 = load t253
        t255 = ref t253
        t256 = call operator$(t255)
        t257 = array "\n"
        t258 = format "%s%s%s%s%s", t237, t246, t247, t256, t257
        call io.out(t258)
        free t258
        t259 = ref left
        t260 = load i
        t261 = call operator[](t259, t260)
        t262 = load t261
        t263 = ref t261
        t264 = call operator[](t263, 1 i32)
        t265 = load t264
        t266 = ref t264
        declare copy String
        t267 = ref copy
        call operator=(t267, t266)
        t268 = load copy
        t269 = call number(t268)
        t270 = load total
        t271 = add t270, t269
        total = t271
    end
    declare summary Json
    t272 = call Json.object()
    summary = t272
    t273 = ref summary
    t274 = array "left"
    declare copy String
    t275 = ref copy
    call operator=(t275, t274)
    t276 = load copy
    t277 = attr left, 1 i32
    t278 = load t277
    t279 = cast t278 to i64
    t280 = call Json.num(t279)
    call Json.put(t273, t276, t280)
    t281 = ref summary
    t282 = array "total"
    declare copy String
    t283 = ref copy
    call operator=(t283, t282)
    t284 = load copy
    t285 = load total
    t286 = cast t285 to i64
    t287 = call Json.num(t286)
    call Json.put(t281, t284, t287)
    t288 = array ""
    t289 = ref summary
    t290 = call Json.encode(t289)
    declare encode.value String
    encode.value = t290
    t291 = ref encode.value
    t292 = call operator$(t291)
    t293 = array "\n"
    t294 = format "%s%s%s", t288, t292, t293
    call io.out(t294)
    free t294
    t295 = ref encode.value
    t296 = cast t295 to &Array<char>
    call operator.clean(t296)
    t297 = ref db
    t298 = call Db.close(t297)
    declare close.value Status
    close.value = t298
    t299 = attr close.value, 0 i32
    t300 = load t299
    if:
        t301 = eq t300, 2 i32
    then t301:
        t302 = attr close.value, 1 i32
        t303 = cast t302 to &Status.fail
        t304 = attr t303, 0 i32
        t305 = ref t304
        t306 = cast t305 to &Array<char>
        call operator.clean(t306)
    end
    t307 = array "shop.db"
    declare copy String
    t308 = ref copy
    call operator=(t308, t307)
    t309 = load copy
    t310 = call fs.remove(t309)
    declare remove.value Status
    remove.value = t310
    t311 = attr remove.value, 0 i32
    t312 = load t311
    if:
        t313 = eq t312, 2 i32
    then t313:
        t314 = attr remove.value, 1 i32
        t315 = cast t314 to &Status.fail
        t316 = attr t315, 0 i32
        t317 = ref t316
        t318 = cast t317 to &Array<char>
        call operator.clean(t318)
    end
    t319 = attr summary, 7 i32
    t320 = ref t319
    call operator.clean(t320)
    t321 = attr summary, 6 i32
    t322 = ref t321
    call operator.clean(t322)
    t323 = attr summary, 5 i32
    t324 = ref t323
    call operator.clean(t324)
    t325 = attr summary, 4 i32
    t326 = ref t325
    t327 = cast t326 to &Array<char>
    call operator.clean(t327)
    t328 = attr summary, 3 i32
    t329 = ref t328
    t330 = cast t329 to &Array<char>
    call operator.clean(t330)
    t331 = ref left
    call operator.clean(t331)
    t332 = ref all
    call operator.clean(t332)
    t333 = ref titles
    call operator.clean(t333)
    t334 = ref stock
    call operator.clean(t334)
    t335 = attr stock, 8 i32
    t336 = ref t335
    call operator.clean(t336)
    t337 = attr stock, 0 i32
    t338 = ref t337
    t339 = cast t338 to &Array<char>
    call operator.clean(t339)
    t340 = attr db, 1 i32
    t341 = ref t340
    call operator.clean(t341)
    t342 = attr t340, 7 i32
    t343 = ref t342
    t344 = cast t343 to &Array<char>
    call operator.clean(t344)
    t345 = attr t340, 6 i32
    t346 = ref t345
    call operator.clean(t346)
    t347 = attr t340, 4 i32
    t348 = ref t347
    call operator.clean(t348)
    t349 = attr t340, 3 i32
    t350 = ref t349
    call operator.clean(t350)
    t351 = attr t340, 2 i32
    t352 = ref t351
    call operator.clean(t352)
    t353 = attr t340, 1 i32
    t354 = ref t353
    call operator.clean(t354)
    t355 = ref os.argv
    call operator.clean(t355)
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
    declare match.25434 HeapChunk[]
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
        match.25434 = t29
    end
    t30 = load match.25434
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
fn Array<char>.grow(self &Array<char>, h &Heap, capacity i32) void:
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
        call Array<char>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[]
    declare match.26380 i8[]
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
        match.26380 = t29
    end
    t30 = load match.26380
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
    declare match.27184 String[]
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
        match.27184 = t29
    end
    t30 = load match.27184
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
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy String
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<String>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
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
fn Array<Json>.grow(self &Array<Json>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Json
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Json[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Json[]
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
        t27 = sizeof Json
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
fn Array<Json>.reserve(self &Array<Json>, capacity i32) void:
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
        call Array<Json>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Json[]
    declare match.32835 Json[]
    t19 = load capacity
    t20 = call Raw<Json>.alloc(t19)
    declare alloc.value Mem<Json>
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
        t26 = cast t25 to &Mem<Json>.ok
        declare ptr &Json[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.32835 = t29
    end
    t30 = load match.32835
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
        t42 = call Raw<Json>.copy(t35, t38, t41)
        declare copy.value Mem<Json>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Json>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Json>.ok
            declare p &Json[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Json>.release(t53)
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
fn Array<Json>.push(self &Array<Json>, value Json) void:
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
        call Array<Json>.reserve(t8, t13)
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
        t21 = attr value, 7 i32
        t22 = ref t21
        call operator.clean(t22)
        t23 = attr value, 6 i32
        t24 = ref t23
        call operator.clean(t24)
        t25 = attr value, 5 i32
        t26 = ref t25
        call operator.clean(t26)
        t27 = attr value, 4 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        t30 = attr value, 3 i32
        t31 = ref t30
        t32 = cast t31 to &Array<char>
        call operator.clean(t32)
        return
    end
    t33 = load self
    t34 = attr t33, 0 i32
    t35 = load t34
    t36 = load self
    t37 = attr t36, 1 i32
    t38 = load t37
    t39 = access t35, t38
    t40 = ref value
    declare copy Json
    t41 = ref copy
    call operator=(t41, t40)
    t42 = load copy
    t39 = t42
    t43 = load self
    t44 = attr t43, 1 i32
    t45 = load t44
    t46 = add t45, 1 i32
    t44 = t46
    t47 = attr value, 7 i32
    t48 = ref t47
    call operator.clean(t48)
    t49 = attr value, 6 i32
    t50 = ref t49
    call operator.clean(t50)
    t51 = attr value, 5 i32
    t52 = ref t51
    call operator.clean(t52)
    t53 = attr value, 4 i32
    t54 = ref t53
    t55 = cast t54 to &Array<char>
    call operator.clean(t55)
    t56 = attr value, 3 i32
    t57 = ref t56
    t58 = cast t57 to &Array<char>
    call operator.clean(t58)
    return
end
fn Array<Json>.clear(self &Array<Json>) void:
    while:
        t0 = load self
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
        t15 = attr t14, 7 i32
        t16 = ref t15
        call operator.clean(t16)
        t17 = attr t14, 6 i32
        t18 = ref t17
        call operator.clean(t18)
        t19 = attr t14, 5 i32
        t20 = ref t19
        call operator.clean(t20)
        t21 = attr t14, 4 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr t14, 3 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t14 = 0 Json
    end
    return
end
fn operator=(left &Array<Json>, right &Array<Json>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Json>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy Json
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Json>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
    end
    return
end
fn operator[](list &Array<Json>, index i32) &Json:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Json>) void:
    t0 = load list
    t1 = ref t0
    call Array<Json>.clear(t1)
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
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Array<String>[]
    declare match.34174 Array<String>[]
    t19 = load capacity
    t20 = call Raw<Strings>.alloc(t19)
    declare alloc.value Mem<Strings>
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
        t26 = cast t25 to &Mem<Strings>.ok
        declare ptr &Array<String>[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.34174 = t29
    end
    t30 = load match.34174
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
        t42 = call Raw<Strings>.copy(t35, t38, t41)
        declare copy.value Mem<Strings>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Strings>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Strings>.ok
            declare p &Array<String>[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Strings>.release(t53)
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
        call operator.clean(t21)
        return
    end
    t22 = load self
    t23 = attr t22, 0 i32
    t24 = load t23
    t25 = load self
    t26 = attr t25, 1 i32
    t27 = load t26
    t28 = access t24, t27
    t29 = ref value
    declare copy Array<String>
    t30 = ref copy
    call operator=(t30, t29)
    t31 = load copy
    t28 = t31
    t32 = load self
    t33 = attr t32, 1 i32
    t34 = load t33
    t35 = add t34, 1 i32
    t33 = t35
    t36 = ref value
    call operator.clean(t36)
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
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy Array<String>
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Strings>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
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
fn Array<i8[]>.grow(self &Array<i8[]>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof i8[]
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown i8[][]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to i8[][]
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
        t27 = sizeof i8[]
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
fn Array<i8[]>.reserve(self &Array<i8[]>, capacity i32) void:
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
        call Array<i8[]>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown i8[][]
    declare match.35153 i8[][]
    t19 = load capacity
    t20 = call Raw<i8[]>.alloc(t19)
    declare alloc.value Mem<i8[]>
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
        t26 = cast t25 to &Mem<i8[]>.ok
        declare ptr &i8[][]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.35153 = t29
    end
    t30 = load match.35153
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
        t42 = call Raw<i8[]>.copy(t35, t38, t41)
        declare copy.value Mem<i8[]>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<i8[]>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<i8[]>.ok
            declare p &i8[][]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<i8[]>.release(t53)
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
fn Array<i8[]>.push(self &Array<i8[]>, value i8[]) void:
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
        call Array<i8[]>.reserve(t8, t13)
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
fn Array<i8[]>.clear(self &Array<i8[]>) void:
    while:
        t0 = load self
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
fn operator=(left &Array<i8[]>, right &Array<i8[]>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<i8[]>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = load t23
        call Array<i8[]>.push(t16, t24)
        if:
            t25 = load left
            t26 = attr t25, 1 i32
            t27 = load t26
            t28 = load was
            t29 = eq t27, t28
        then t29:
            return
        end
    end
    return
end
fn operator[](list &Array<i8[]>, index i32) &i8[]:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<i8[]>) void:
    t0 = load list
    t1 = ref t0
    call Array<i8[]>.clear(t1)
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
fn Array<Sqlite>.grow(self &Array<Sqlite>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof Sqlite
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown Sqlite[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to Sqlite[]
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
        t27 = sizeof Sqlite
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
fn Array<Sqlite>.reserve(self &Array<Sqlite>, capacity i32) void:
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
        call Array<Sqlite>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown Sqlite[]
    declare match.35957 Sqlite[]
    t19 = load capacity
    t20 = call Raw<Sqlite>.alloc(t19)
    declare alloc.value Mem<Sqlite>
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
        t26 = cast t25 to &Mem<Sqlite>.ok
        declare ptr &Sqlite[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.35957 = t29
    end
    t30 = load match.35957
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
        t42 = call Raw<Sqlite>.copy(t35, t38, t41)
        declare copy.value Mem<Sqlite>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Sqlite>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Sqlite>.ok
            declare p &Sqlite[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Sqlite>.release(t53)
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
fn Array<Sqlite>.push(self &Array<Sqlite>, value Sqlite) void:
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
        call Array<Sqlite>.reserve(t8, t13)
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
        call operator.clean(t21)
        t22 = attr value, 7 i32
        t23 = ref t22
        t24 = cast t23 to &Array<char>
        call operator.clean(t24)
        t25 = attr value, 6 i32
        t26 = ref t25
        call operator.clean(t26)
        t27 = attr value, 4 i32
        t28 = ref t27
        call operator.clean(t28)
        t29 = attr value, 3 i32
        t30 = ref t29
        call operator.clean(t30)
        t31 = attr value, 2 i32
        t32 = ref t31
        call operator.clean(t32)
        t33 = attr value, 1 i32
        t34 = ref t33
        call operator.clean(t34)
        return
    end
    t35 = load self
    t36 = attr t35, 0 i32
    t37 = load t36
    t38 = load self
    t39 = attr t38, 1 i32
    t40 = load t39
    t41 = access t37, t40
    t42 = ref value
    declare copy Sqlite
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    t41 = t44
    t45 = load self
    t46 = attr t45, 1 i32
    t47 = load t46
    t48 = add t47, 1 i32
    t46 = t48
    t49 = ref value
    call operator.clean(t49)
    t50 = attr value, 7 i32
    t51 = ref t50
    t52 = cast t51 to &Array<char>
    call operator.clean(t52)
    t53 = attr value, 6 i32
    t54 = ref t53
    call operator.clean(t54)
    t55 = attr value, 4 i32
    t56 = ref t55
    call operator.clean(t56)
    t57 = attr value, 3 i32
    t58 = ref t57
    call operator.clean(t58)
    t59 = attr value, 2 i32
    t60 = ref t59
    call operator.clean(t60)
    t61 = attr value, 1 i32
    t62 = ref t61
    call operator.clean(t62)
    return
end
fn Array<Sqlite>.clear(self &Array<Sqlite>) void:
    while:
        t0 = load self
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
        t16 = attr t14, 7 i32
        t17 = ref t16
        t18 = cast t17 to &Array<char>
        call operator.clean(t18)
        t19 = attr t14, 6 i32
        t20 = ref t19
        call operator.clean(t20)
        t21 = attr t14, 4 i32
        t22 = ref t21
        call operator.clean(t22)
        t23 = attr t14, 3 i32
        t24 = ref t23
        call operator.clean(t24)
        t25 = attr t14, 2 i32
        t26 = ref t25
        call operator.clean(t26)
        t27 = attr t14, 1 i32
        t28 = ref t27
        call operator.clean(t28)
        t14 = 0 Sqlite
    end
    return
end
fn operator=(left &Array<Sqlite>, right &Array<Sqlite>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Sqlite>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy Sqlite
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Sqlite>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
    end
    return
end
fn operator[](list &Array<Sqlite>, index i32) &Sqlite:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Sqlite>) void:
    t0 = load list
    t1 = ref t0
    call Array<Sqlite>.clear(t1)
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
fn Array<Db::QueryJoin>.grow(self &Array<Db::QueryJoin>, h &Heap, capacity i32) void:
    declare bytes i32
    t0 = load capacity
    t1 = cast t0 to u64
    t2 = sizeof QueryJoin
    t3 = mul t1, t2
    t4 = cast t3 to i32
    bytes = t4
    declare grown QueryJoin[]
    t5 = load h
    t6 = ref t5
    t7 = load bytes
    t8 = call Heap.alloc(t6, t7)
    t9 = cast t8 to QueryJoin[]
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
        t27 = sizeof QueryJoin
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
fn Array<Db::QueryJoin>.reserve(self &Array<Db::QueryJoin>, capacity i32) void:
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
        call Array<Db::QueryJoin>.grow(t14, t16, t17)
        return
    elif:
        t18 = eq t8, 0 i32
    then t18:
    end
    declare grown QueryJoin[]
    declare match.37392 QueryJoin[]
    t19 = load capacity
    t20 = call Raw<Db::QueryJoin>.alloc(t19)
    declare alloc.value Mem<Db::QueryJoin>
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
        t26 = cast t25 to &Mem<Db::QueryJoin>.ok
        declare ptr &QueryJoin[]
        t27 = attr t26, 0 i32
        ptr = t27
        t28 = load ptr
        t29 = load t28
        match.37392 = t29
    end
    t30 = load match.37392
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
        t42 = call Raw<Db::QueryJoin>.copy(t35, t38, t41)
        declare copy.value Mem<Db::QueryJoin>
        copy.value = t42
        t43 = attr copy.value, 0 i32
        t44 = load t43
        if:
            t45 = eq t44, 1 i32
        then t45:
            t46 = load grown
            call Raw<Db::QueryJoin>.release(t46)
            return
        elif:
            t47 = eq t44, 0 i32
        then t47:
            t48 = attr copy.value, 1 i32
            t49 = cast t48 to &Mem<Db::QueryJoin>.ok
            declare p &QueryJoin[]
            t50 = attr t49, 0 i32
            p = t50
        end
    end
    t51 = load self
    t52 = attr t51, 0 i32
    t53 = load t52
    call Raw<Db::QueryJoin>.release(t53)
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
fn Array<Db::QueryJoin>.push(self &Array<Db::QueryJoin>, value QueryJoin) void:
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
        call Array<Db::QueryJoin>.reserve(t8, t13)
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
        t21 = attr value, 2 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t24 = attr value, 1 i32
        t25 = ref t24
        t26 = cast t25 to &Array<char>
        call operator.clean(t26)
        t27 = attr value, 0 i32
        t28 = ref t27
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return
    end
    t30 = load self
    t31 = attr t30, 0 i32
    t32 = load t31
    t33 = load self
    t34 = attr t33, 1 i32
    t35 = load t34
    t36 = access t32, t35
    t37 = ref value
    declare copy QueryJoin
    t38 = ref copy
    call operator=(t38, t37)
    t39 = load copy
    t36 = t39
    t40 = load self
    t41 = attr t40, 1 i32
    t42 = load t41
    t43 = add t42, 1 i32
    t41 = t43
    t44 = attr value, 2 i32
    t45 = ref t44
    t46 = cast t45 to &Array<char>
    call operator.clean(t46)
    t47 = attr value, 1 i32
    t48 = ref t47
    t49 = cast t48 to &Array<char>
    call operator.clean(t49)
    t50 = attr value, 0 i32
    t51 = ref t50
    t52 = cast t51 to &Array<char>
    call operator.clean(t52)
    return
end
fn Array<Db::QueryJoin>.clear(self &Array<Db::QueryJoin>) void:
    while:
        t0 = load self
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
        t15 = attr t14, 2 i32
        t16 = ref t15
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        t18 = attr t14, 1 i32
        t19 = ref t18
        t20 = cast t19 to &Array<char>
        call operator.clean(t20)
        t21 = attr t14, 0 i32
        t22 = ref t21
        t23 = cast t22 to &Array<char>
        call operator.clean(t23)
        t14 = 0 QueryJoin
    end
    return
end
fn operator=(left &Array<Db::QueryJoin>, right &Array<Db::QueryJoin>) void:
    t0 = load left
    t1 = ref t0
    t2 = load right
    t3 = attr t2, 1 i32
    t4 = load t3
    call Array<Db::QueryJoin>.reserve(t1, t4)
    while:
        t5 = load left
        t6 = attr t5, 1 i32
        t7 = load t6
        t8 = load right
        t9 = attr t8, 1 i32
        t10 = load t9
        t11 = lt t7, t10
    then t11:
        declare was i32
        t12 = load left
        t13 = attr t12, 1 i32
        t14 = load t13
        was = t14
        t15 = load left
        t16 = ref t15
        t17 = load right
        t18 = attr t17, 0 i32
        t19 = load t18
        t20 = load left
        t21 = attr t20, 1 i32
        t22 = load t21
        t23 = access t19, t22
        t24 = ref t23
        declare copy QueryJoin
        t25 = ref copy
        call operator=(t25, t24)
        t26 = load copy
        call Array<Db::QueryJoin>.push(t16, t26)
        if:
            t27 = load left
            t28 = attr t27, 1 i32
            t29 = load t28
            t30 = load was
            t31 = eq t29, t30
        then t31:
            return
        end
    end
    return
end
fn operator[](list &Array<Db::QueryJoin>, index i32) &QueryJoin:
    t0 = load list
    t1 = attr t0, 0 i32
    t2 = load t1
    t3 = load index
    t4 = access t2, t3
    t5 = ref t4
    return t5
end
fn operator.clean(list &Array<Db::QueryJoin>) void:
    t0 = load list
    t1 = ref t0
    call Array<Db::QueryJoin>.clear(t1)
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
fn Map<String,i32>.new() Map<String,i32>:
    declare empty Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.none
    t3 = load attr
    empty = t3
    declare noHeap Maybe<&Heap>
    declare attr Maybe<&Heap>
    t4 = attr attr, 0 i32
    t4 = 0 i32
    t5 = attr attr, 1 i32
    t6 = cast t5 to &Maybe<&Heap>.none
    t7 = load attr
    noHeap = t7
    declare attr Map<String,i32>
    t8 = load empty
    t9 = attr attr, 2 i32
    t9 = t8
    t10 = load empty
    t11 = attr attr, 3 i32
    t11 = t10
    t12 = load empty
    t13 = attr attr, 4 i32
    t13 = t12
    t14 = attr attr, 5 i32
    t14 = 0 u1
    t15 = load empty
    t16 = attr attr, 6 i32
    t16 = t15
    t17 = attr attr, 7 i32
    t17 = 0 i32
    t18 = load noHeap
    t19 = attr attr, 9 i32
    t19 = t18
    t20 = load attr
    return t20
end
fn Map<String,i32>.find(self &Map<String,i32>, key String) Maybe<&Map<String,i32>>:
    declare edge Maybe<&Map<String,i32>>
    t0 = load self
    t1 = attr t0, 6 i32
    t2 = load t1
    edge = t2
    declare walking u1
    walking = 1 u1
    while:
        t3 = load walking
    then t3:
        t4 = attr edge, 0 i32
        t5 = load t4
        if:
            t6 = eq t5, 0 i32
        then t6:
            walking = 0 u1
        elif:
            t7 = eq t5, 1 i32
        then t7:
            t8 = attr edge, 1 i32
            t9 = cast t8 to &Maybe<&Map<String,i32>>.some
            declare node &&Map<String,i32>
            t10 = attr t9, 0 i32
            node = t10
            if:
                t11 = ref key
                t12 = load node
                t13 = load t12
                t14 = attr t13, 0 i32
                t15 = ref t14
                t16 = call operator==(t11, t15)
            then t16:
                t17 = load edge
                t18 = ref key
                t19 = cast t18 to &Array<char>
                call operator.clean(t19)
                return t17
            end
            if:
                t20 = ref key
                t21 = load node
                t22 = load t21
                t23 = attr t22, 0 i32
                t24 = ref t23
                t25 = call operator<(t20, t24)
            then t25:
                t26 = load node
                t27 = load t26
                t28 = attr t27, 2 i32
                t29 = load t28
                edge = t29
            else:
                t30 = load node
                t31 = load t30
                t32 = attr t31, 3 i32
                t33 = load t32
                edge = t33
            end
        end
    end
    declare attr Maybe<&Map<String,i32>>
    t34 = attr attr, 0 i32
    t34 = 0 i32
    t35 = attr attr, 1 i32
    t36 = cast t35 to &Maybe<&Map<String,i32>>.none
    t37 = load attr
    t38 = ref key
    t39 = cast t38 to &Array<char>
    call operator.clean(t39)
    return t37
end
fn Map<String,i32>.alloc(self &Map<String,i32>, key String, value i32) Maybe<&Map<String,i32>>:
    declare held Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.none
    t3 = load attr
    held = t3
    t4 = load self
    t5 = attr t4, 9 i32
    t6 = attr t5, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr t5, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        declare h &&Heap
        t11 = attr t10, 0 i32
        h = t11
        declare bytes u64
        t12 = sizeof Map<String,i32>
        bytes = t12
        declare raw i8[]
        t13 = load h
        t14 = load t13
        t15 = load bytes
        t16 = cast t15 to i32
        t17 = call Heap.alloc(t14, t16)
        raw = t17
        if:
            t18 = load raw
            t19 = array []
            t20 = eq t18, t19
        then t20:
            declare attr Maybe<&Map<String,i32>>
            t21 = attr attr, 0 i32
            t21 = 0 i32
            t22 = attr attr, 1 i32
            t23 = cast t22 to &Maybe<&Map<String,i32>>.none
            t24 = load attr
            t25 = ref key
            t26 = cast t25 to &Array<char>
            call operator.clean(t26)
            return t24
        end
        declare heapItem &Map<String,i32>
        t27 = load raw
        t28 = cast t27 to &Map<String,i32>
        heapItem = t28
        declare attr Maybe<&Map<String,i32>>
        t29 = attr attr, 0 i32
        t29 = 1 i32
        t30 = attr attr, 1 i32
        t31 = cast t30 to &Maybe<&Map<String,i32>>.some
        t32 = load heapItem
        t33 = attr t31, 0 i32
        t33 = t32
        t34 = load attr
        held = t34
    elif:
        t35 = eq t7, 0 i32
    then t35:
        t36 = call Raw<Map<String,i32>>.one()
        held = t36
    end
    declare node &Map<String,i32>
    declare match.38698 &Map<String,i32>
    t37 = attr held, 0 i32
    t38 = load t37
    if:
        t39 = eq t38, 0 i32
    then t39:
        declare attr Maybe<&Map<String,i32>>
        t40 = attr attr, 0 i32
        t40 = 0 i32
        t41 = attr attr, 1 i32
        t42 = cast t41 to &Maybe<&Map<String,i32>>.none
        t43 = load attr
        t44 = ref key
        t45 = cast t44 to &Array<char>
        call operator.clean(t45)
        return t43
    elif:
        t46 = eq t38, 1 i32
    then t46:
        t47 = attr held, 1 i32
        t48 = cast t47 to &Maybe<&Map<String,i32>>.some
        declare got &&Map<String,i32>
        t49 = attr t48, 0 i32
        got = t49
        t50 = load got
        t51 = load t50
        match.38698 = t51
    end
    t52 = load match.38698
    node = t52
    declare empty Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t53 = attr attr, 0 i32
    t53 = 0 i32
    t54 = attr attr, 1 i32
    t55 = cast t54 to &Maybe<&Map<String,i32>>.none
    t56 = load attr
    empty = t56
    declare filled Map<String,i32>
    declare attr Map<String,i32>
    t57 = ref key
    declare copy String
    t58 = ref copy
    call operator=(t58, t57)
    t59 = load copy
    t60 = attr attr, 0 i32
    t60 = t59
    t61 = load value
    t62 = attr attr, 1 i32
    t62 = t61
    t63 = load empty
    t64 = attr attr, 2 i32
    t64 = t63
    t65 = load empty
    t66 = attr attr, 3 i32
    t66 = t65
    t67 = load empty
    t68 = attr attr, 4 i32
    t68 = t67
    t69 = attr attr, 5 i32
    t69 = 1 u1
    t70 = load empty
    t71 = attr attr, 6 i32
    t71 = t70
    t72 = attr attr, 7 i32
    t72 = 0 i32
    t73 = load self
    t74 = attr t73, 9 i32
    t75 = load t74
    t76 = attr attr, 9 i32
    t76 = t75
    t77 = load attr
    filled = t77
    t78 = load node
    t79 = attr t78, 0 i32
    t80 = attr filled, 0 i32
    t81 = ref t80
    declare copy String
    t82 = ref copy
    call operator=(t82, t81)
    t83 = load copy
    t84 = load node
    t85 = attr t84, 0 i32
    t86 = ref t85
    t87 = cast t86 to &Array<char>
    call operator.clean(t87)
    t79 = t83
    t88 = load node
    t89 = attr t88, 1 i32
    t90 = attr filled, 1 i32
    t91 = load t90
    t89 = t91
    t92 = load node
    t93 = attr t92, 2 i32
    t94 = attr filled, 2 i32
    t95 = load t94
    t93 = t95
    t96 = load node
    t97 = attr t96, 3 i32
    t98 = attr filled, 3 i32
    t99 = load t98
    t97 = t99
    t100 = load node
    t101 = attr t100, 4 i32
    t102 = attr filled, 4 i32
    t103 = load t102
    t101 = t103
    t104 = load node
    t105 = attr t104, 5 i32
    t106 = attr filled, 5 i32
    t107 = load t106
    t105 = t107
    t108 = load node
    t109 = attr t108, 6 i32
    t110 = attr filled, 6 i32
    t111 = load t110
    t109 = t111
    t112 = load node
    t113 = attr t112, 7 i32
    t114 = attr filled, 7 i32
    t115 = load t114
    t113 = t115
    t116 = load node
    t117 = attr t116, 9 i32
    t118 = attr filled, 9 i32
    t119 = load t118
    t117 = t119
    declare got Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t120 = attr attr, 0 i32
    t120 = 1 i32
    t121 = attr attr, 1 i32
    t122 = cast t121 to &Maybe<&Map<String,i32>>.some
    t123 = load node
    t124 = attr t122, 0 i32
    t124 = t123
    t125 = load attr
    got = t125
    t126 = load got
    t127 = ref filled
    call operator.clean(t127)
    t128 = attr filled, 8 i32
    t129 = ref t128
    call operator.clean(t129)
    t130 = attr filled, 0 i32
    t131 = ref t130
    t132 = cast t131 to &Array<char>
    call operator.clean(t132)
    t133 = ref key
    t134 = cast t133 to &Array<char>
    call operator.clean(t134)
    return t126
end
fn Map<String,i32>.recycle(self &Map<String,i32>, node &Map<String,i32>) void:
    t0 = load node
    t1 = attr t0, 0 i32
    t2 = ref t1
    t3 = cast t2 to &Array<char>
    call operator.clean(t3)
    t1 = 0 String
    t4 = load self
    t5 = attr t4, 9 i32
    t6 = attr t5, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr t5, 1 i32
        t10 = cast t9 to &Maybe<&Heap>.some
        declare h &&Heap
        t11 = attr t10, 0 i32
        h = t11
        t12 = load h
        t13 = load t12
        t14 = load node
        t15 = ref t14
        t16 = cast t15 to i8[]
        call Heap.free(t13, t16)
    elif:
        t17 = eq t7, 0 i32
    then t17:
        t18 = load node
        t19 = ref t18
        t20 = cast t19 to Map<String,i32>[]
        call Raw<Map<String,i32>>.release(t20)
    end
    return
end
fn Map<String,i32>.drop(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        return
    elif:
        t3 = eq t1, 1 i32
    then t3:
        t4 = attr edge, 1 i32
        t5 = cast t4 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t6 = attr t5, 0 i32
        node = t6
        t7 = load self
        t8 = ref t7
        t9 = load node
        t10 = load t9
        t11 = attr t10, 2 i32
        t12 = load t11
        call Map<String,i32>.drop(t8, t12)
        t13 = load self
        t14 = ref t13
        t15 = load node
        t16 = load t15
        t17 = attr t16, 3 i32
        t18 = load t17
        call Map<String,i32>.drop(t14, t18)
        t19 = load self
        t20 = ref t19
        t21 = load node
        t22 = load t21
        call Map<String,i32>.recycle(t20, t22)
    end
    return
end
fn Map<String,i32>.put(self &Map<String,i32>, key String, value i32) void:
    t0 = load self
    t1 = ref t0
    t2 = ref key
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Map<String,i32>.find(t1, t4)
    declare find.value Maybe<&Map<String,i32>>
    find.value = t5
    t6 = attr find.value, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr find.value, 1 i32
        t10 = cast t9 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t11 = attr t10, 0 i32
        node = t11
        t12 = load node
        t13 = load t12
        t14 = attr t13, 1 i32
        t15 = load value
        t14 = t15
        t16 = ref key
        t17 = cast t16 to &Array<char>
        call operator.clean(t17)
        return
    elif:
        t18 = eq t7, 0 i32
    then t18:
    end
    t19 = load self
    t20 = ref t19
    t21 = ref key
    declare copy String
    t22 = ref copy
    call operator=(t22, t21)
    t23 = load copy
    t24 = load value
    t25 = call Map<String,i32>.alloc(t20, t23, t24)
    declare alloc.value Maybe<&Map<String,i32>>
    alloc.value = t25
    t26 = attr alloc.value, 0 i32
    t27 = load t26
    if:
        t28 = eq t27, 0 i32
    then t28:
        t29 = ref key
        t30 = cast t29 to &Array<char>
        call operator.clean(t30)
        return
    elif:
        t31 = eq t27, 1 i32
    then t31:
        t32 = attr alloc.value, 1 i32
        t33 = cast t32 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t34 = attr t33, 0 i32
        node = t34
        t35 = load self
        t36 = ref t35
        t37 = load node
        t38 = load t37
        call Map<String,i32>.bstLink(t36, t38)
        t39 = load self
        t40 = ref t39
        t41 = load node
        t42 = load t41
        call Map<String,i32>.insertFix(t40, t42)
        t43 = load self
        t44 = attr t43, 7 i32
        t45 = load t44
        t46 = add t45, 1 i32
        t44 = t46
        t47 = load self
        t48 = attr t47, 8 i32
        t49 = ref t48
        t50 = ref key
        declare copy String
        t51 = ref copy
        call operator=(t51, t50)
        t52 = load copy
        call Array<String>.push(t49, t52)
    end
    t53 = ref key
    t54 = cast t53 to &Array<char>
    call operator.clean(t54)
    return
end
fn Map<String,i32>.clear(self &Map<String,i32>) void:
    t0 = load self
    t1 = ref t0
    t2 = load self
    t3 = attr t2, 6 i32
    t4 = load t3
    call Map<String,i32>.drop(t1, t4)
    t5 = load self
    t6 = attr t5, 6 i32
    declare attr Maybe<&Map<String,i32>>
    t7 = attr attr, 0 i32
    t7 = 0 i32
    t8 = attr attr, 1 i32
    t9 = cast t8 to &Maybe<&Map<String,i32>>.none
    t10 = load attr
    t6 = t10
    t11 = load self
    t12 = attr t11, 7 i32
    t12 = 0 i32
    t13 = load self
    t14 = attr t13, 8 i32
    t15 = ref t14
    call Array<String>.clear(t15)
    return
end
fn Map<String,i32>.get(self &Map<String,i32>, key String) Maybe<i32>:
    t0 = load self
    t1 = ref t0
    t2 = ref key
    declare copy String
    t3 = ref copy
    call operator=(t3, t2)
    t4 = load copy
    t5 = call Map<String,i32>.find(t1, t4)
    declare find.value Maybe<&Map<String,i32>>
    find.value = t5
    t6 = attr find.value, 0 i32
    t7 = load t6
    if:
        t8 = eq t7, 1 i32
    then t8:
        t9 = attr find.value, 1 i32
        t10 = cast t9 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t11 = attr t10, 0 i32
        node = t11
        declare attr Maybe<i32>
        t12 = attr attr, 0 i32
        t12 = 1 i32
        t13 = attr attr, 1 i32
        t14 = cast t13 to &Maybe<i32>.some
        t15 = load node
        t16 = load t15
        t17 = attr t16, 1 i32
        t18 = load t17
        t19 = attr t14, 0 i32
        t19 = t18
        t20 = load attr
        t21 = ref key
        t22 = cast t21 to &Array<char>
        call operator.clean(t22)
        return t20
    elif:
        t23 = eq t7, 0 i32
    then t23:
        declare attr Maybe<i32>
        t24 = attr attr, 0 i32
        t24 = 0 i32
        t25 = attr attr, 1 i32
        t26 = cast t25 to &Maybe<i32>.none
        t27 = load attr
        t28 = ref key
        t29 = cast t28 to &Array<char>
        call operator.clean(t29)
        return t27
    end
    t30 = ref key
    t31 = cast t30 to &Array<char>
    call operator.clean(t31)
    return 0 Maybe<i32>
end
fn Map<String,i32>.isRed(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) u1:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load node
        t7 = load t6
        t8 = attr t7, 5 i32
        t9 = load t8
        return t9
    elif:
        t10 = eq t1, 0 i32
    then t10:
        return 0 u1
    end
    return 0 u1
end
fn Map<String,i32>.missing(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) u1:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 0 i32
    then t2:
        return 1 u1
    elif:
        t3 = eq t1, 1 i32
    then t3:
        t4 = attr edge, 1 i32
        t5 = cast t4 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t6 = attr t5, 0 i32
        node = t6
        return 0 u1
    end
    return 0 u1
end
fn Map<String,i32>.isNode(self &Map<String,i32>, edge Maybe<&Map<String,i32>>, node &Map<String,i32>) u1:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare item &&Map<String,i32>
        t5 = attr t4, 0 i32
        item = t5
        t6 = load item
        t7 = load t6
        t8 = load node
        t9 = ref t8
        t10 = eq t7, t9
        return t10
    elif:
        t11 = eq t1, 0 i32
    then t11:
        return 0 u1
    end
    return 0 u1
end
fn Map<String,i32>.same(self &Map<String,i32>, a Maybe<&Map<String,i32>>, b Maybe<&Map<String,i32>>) u1:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load a
        t3 = call Map<String,i32>.missing(t1, t2)
    then t3:
        t4 = load self
        t5 = ref t4
        t6 = load b
        t7 = call Map<String,i32>.missing(t5, t6)
        return t7
    end
    t8 = attr a, 0 i32
    t9 = load t8
    if:
        t10 = eq t9, 1 i32
    then t10:
        t11 = attr a, 1 i32
        t12 = cast t11 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t13 = attr t12, 0 i32
        node = t13
        t14 = load self
        t15 = ref t14
        t16 = load b
        t17 = load node
        t18 = load t17
        t19 = call Map<String,i32>.isNode(t15, t16, t18)
        return t19
    elif:
        t20 = eq t9, 0 i32
    then t20:
        return 0 u1
    end
    return 0 u1
end
fn Map<String,i32>.parentOf(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) Maybe<&Map<String,i32>>:
    declare found Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.none
    t3 = load attr
    found = t3
    t4 = attr edge, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr edge, 1 i32
        t8 = cast t7 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t9 = attr t8, 0 i32
        node = t9
        t10 = load node
        t11 = load t10
        t12 = attr t11, 4 i32
        t13 = load t12
        found = t13
    elif:
        t14 = eq t5, 0 i32
    then t14:
    end
    t15 = load found
    return t15
end
fn Map<String,i32>.leftOf(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) Maybe<&Map<String,i32>>:
    declare found Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.none
    t3 = load attr
    found = t3
    t4 = attr edge, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr edge, 1 i32
        t8 = cast t7 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t9 = attr t8, 0 i32
        node = t9
        t10 = load node
        t11 = load t10
        t12 = attr t11, 2 i32
        t13 = load t12
        found = t13
    elif:
        t14 = eq t5, 0 i32
    then t14:
    end
    t15 = load found
    return t15
end
fn Map<String,i32>.rightOf(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) Maybe<&Map<String,i32>>:
    declare found Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.none
    t3 = load attr
    found = t3
    t4 = attr edge, 0 i32
    t5 = load t4
    if:
        t6 = eq t5, 1 i32
    then t6:
        t7 = attr edge, 1 i32
        t8 = cast t7 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t9 = attr t8, 0 i32
        node = t9
        t10 = load node
        t11 = load t10
        t12 = attr t11, 3 i32
        t13 = load t12
        found = t13
    elif:
        t14 = eq t5, 0 i32
    then t14:
    end
    t15 = load found
    return t15
end
fn Map<String,i32>.paint(self &Map<String,i32>, edge Maybe<&Map<String,i32>>, red u1) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load node
        t7 = load t6
        t8 = attr t7, 5 i32
        t9 = load red
        t8 = t9
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,i32>.setParent(self &Map<String,i32>, edge Maybe<&Map<String,i32>>, parent Maybe<&Map<String,i32>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load node
        t7 = load t6
        t8 = attr t7, 4 i32
        t9 = load parent
        t8 = t9
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,i32>.setChild(self &Map<String,i32>, parent Maybe<&Map<String,i32>>, old &Map<String,i32>, fresh Maybe<&Map<String,i32>>) void:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load parent
        t3 = call Map<String,i32>.missing(t1, t2)
    then t3:
        t4 = load self
        t5 = attr t4, 6 i32
        t6 = load fresh
        t5 = t6
        return
    end
    t7 = attr parent, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr parent, 1 i32
        t11 = cast t10 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t12 = attr t11, 0 i32
        node = t12
        if:
            t13 = load self
            t14 = ref t13
            t15 = load node
            t16 = load t15
            t17 = attr t16, 2 i32
            t18 = load t17
            t19 = load old
            t20 = call Map<String,i32>.isNode(t14, t18, t19)
        then t20:
            t21 = load node
            t22 = load t21
            t23 = attr t22, 2 i32
            t24 = load fresh
            t23 = t24
            return
        end
        t25 = load node
        t26 = load t25
        t27 = attr t26, 3 i32
        t28 = load fresh
        t27 = t28
    elif:
        t29 = eq t8, 0 i32
    then t29:
    end
    return
end
fn Map<String,i32>.hang(self &Map<String,i32>, parent Maybe<&Map<String,i32>>, z &Map<String,i32>) void:
    t0 = attr parent, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr parent, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t5 = attr t4, 0 i32
        node = t5
        if:
            t6 = load z
            t7 = attr t6, 0 i32
            t8 = ref t7
            t9 = load node
            t10 = load t9
            t11 = attr t10, 0 i32
            t12 = ref t11
            t13 = call operator<(t8, t12)
        then t13:
            t14 = load node
            t15 = load t14
            t16 = attr t15, 2 i32
            declare attr Maybe<&Map<String,i32>>
            t17 = attr attr, 0 i32
            t17 = 1 i32
            t18 = attr attr, 1 i32
            t19 = cast t18 to &Maybe<&Map<String,i32>>.some
            t20 = load z
            t21 = attr t19, 0 i32
            t21 = t20
            t22 = load attr
            t16 = t22
            return
        end
        t23 = load node
        t24 = load t23
        t25 = attr t24, 3 i32
        declare attr Maybe<&Map<String,i32>>
        t26 = attr attr, 0 i32
        t26 = 1 i32
        t27 = attr attr, 1 i32
        t28 = cast t27 to &Maybe<&Map<String,i32>>.some
        t29 = load z
        t30 = attr t28, 0 i32
        t30 = t29
        t31 = load attr
        t25 = t31
    elif:
        t32 = eq t1, 0 i32
    then t32:
    end
    return
end
fn Map<String,i32>.rotateLeftAt(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load self
        t7 = ref t6
        t8 = load node
        t9 = load t8
        call Map<String,i32>.rotLeft(t7, t9)
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,i32>.rotateRightAt(self &Map<String,i32>, edge Maybe<&Map<String,i32>>) void:
    t0 = attr edge, 0 i32
    t1 = load t0
    if:
        t2 = eq t1, 1 i32
    then t2:
        t3 = attr edge, 1 i32
        t4 = cast t3 to &Maybe<&Map<String,i32>>.some
        declare node &&Map<String,i32>
        t5 = attr t4, 0 i32
        node = t5
        t6 = load self
        t7 = ref t6
        t8 = load node
        t9 = load t8
        call Map<String,i32>.rotRight(t7, t9)
    elif:
        t10 = eq t1, 0 i32
    then t10:
    end
    return
end
fn Map<String,i32>.rotLeft(self &Map<String,i32>, x &Map<String,i32>) void:
    declare yAt Maybe<&Map<String,i32>>
    t0 = load x
    t1 = attr t0, 3 i32
    t2 = load t1
    yAt = t2
    if:
        t3 = load self
        t4 = ref t3
        t5 = load yAt
        t6 = call Map<String,i32>.missing(t4, t5)
    then t6:
        return
    end
    t7 = attr yAt, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr yAt, 1 i32
        t11 = cast t10 to &Maybe<&Map<String,i32>>.some
        declare y &&Map<String,i32>
        t12 = attr t11, 0 i32
        y = t12
        t13 = load x
        t14 = attr t13, 3 i32
        t15 = load y
        t16 = load t15
        t17 = attr t16, 2 i32
        t18 = load t17
        t14 = t18
        t19 = load self
        t20 = ref t19
        t21 = load y
        t22 = load t21
        t23 = attr t22, 2 i32
        t24 = load t23
        declare attr Maybe<&Map<String,i32>>
        t25 = attr attr, 0 i32
        t25 = 1 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Maybe<&Map<String,i32>>.some
        t28 = load x
        t29 = attr t27, 0 i32
        t29 = t28
        t30 = load attr
        call Map<String,i32>.setParent(t20, t24, t30)
        t31 = load y
        t32 = load t31
        t33 = attr t32, 4 i32
        t34 = load x
        t35 = attr t34, 4 i32
        t36 = load t35
        t33 = t36
        t37 = load self
        t38 = ref t37
        t39 = load x
        t40 = attr t39, 4 i32
        t41 = load t40
        t42 = load x
        t43 = load yAt
        call Map<String,i32>.setChild(t38, t41, t42, t43)
        t44 = load y
        t45 = load t44
        t46 = attr t45, 2 i32
        declare attr Maybe<&Map<String,i32>>
        t47 = attr attr, 0 i32
        t47 = 1 i32
        t48 = attr attr, 1 i32
        t49 = cast t48 to &Maybe<&Map<String,i32>>.some
        t50 = load x
        t51 = attr t49, 0 i32
        t51 = t50
        t52 = load attr
        t46 = t52
        t53 = load x
        t54 = attr t53, 4 i32
        t55 = load yAt
        t54 = t55
    elif:
        t56 = eq t8, 0 i32
    then t56:
    end
    return
end
fn Map<String,i32>.rotRight(self &Map<String,i32>, y &Map<String,i32>) void:
    declare xAt Maybe<&Map<String,i32>>
    t0 = load y
    t1 = attr t0, 2 i32
    t2 = load t1
    xAt = t2
    if:
        t3 = load self
        t4 = ref t3
        t5 = load xAt
        t6 = call Map<String,i32>.missing(t4, t5)
    then t6:
        return
    end
    t7 = attr xAt, 0 i32
    t8 = load t7
    if:
        t9 = eq t8, 1 i32
    then t9:
        t10 = attr xAt, 1 i32
        t11 = cast t10 to &Maybe<&Map<String,i32>>.some
        declare x &&Map<String,i32>
        t12 = attr t11, 0 i32
        x = t12
        t13 = load y
        t14 = attr t13, 2 i32
        t15 = load x
        t16 = load t15
        t17 = attr t16, 3 i32
        t18 = load t17
        t14 = t18
        t19 = load self
        t20 = ref t19
        t21 = load x
        t22 = load t21
        t23 = attr t22, 3 i32
        t24 = load t23
        declare attr Maybe<&Map<String,i32>>
        t25 = attr attr, 0 i32
        t25 = 1 i32
        t26 = attr attr, 1 i32
        t27 = cast t26 to &Maybe<&Map<String,i32>>.some
        t28 = load y
        t29 = attr t27, 0 i32
        t29 = t28
        t30 = load attr
        call Map<String,i32>.setParent(t20, t24, t30)
        t31 = load x
        t32 = load t31
        t33 = attr t32, 4 i32
        t34 = load y
        t35 = attr t34, 4 i32
        t36 = load t35
        t33 = t36
        t37 = load self
        t38 = ref t37
        t39 = load y
        t40 = attr t39, 4 i32
        t41 = load t40
        t42 = load y
        t43 = load xAt
        call Map<String,i32>.setChild(t38, t41, t42, t43)
        t44 = load x
        t45 = load t44
        t46 = attr t45, 3 i32
        declare attr Maybe<&Map<String,i32>>
        t47 = attr attr, 0 i32
        t47 = 1 i32
        t48 = attr attr, 1 i32
        t49 = cast t48 to &Maybe<&Map<String,i32>>.some
        t50 = load y
        t51 = attr t49, 0 i32
        t51 = t50
        t52 = load attr
        t46 = t52
        t53 = load y
        t54 = attr t53, 4 i32
        t55 = load xAt
        t54 = t55
    elif:
        t56 = eq t8, 0 i32
    then t56:
    end
    return
end
fn Map<String,i32>.bstLink(self &Map<String,i32>, z &Map<String,i32>) void:
    declare parent Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 0 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.none
    t3 = load attr
    parent = t3
    declare edge Maybe<&Map<String,i32>>
    t4 = load self
    t5 = attr t4, 6 i32
    t6 = load t5
    edge = t6
    declare walking u1
    walking = 1 u1
    while:
        t7 = load walking
    then t7:
        if:
            t8 = load self
            t9 = ref t8
            t10 = load edge
            t11 = call Map<String,i32>.missing(t9, t10)
        then t11:
            walking = 0 u1
            continue
        end
        t12 = load edge
        parent = t12
        t13 = attr edge, 0 i32
        t14 = load t13
        if:
            t15 = eq t14, 1 i32
        then t15:
            t16 = attr edge, 1 i32
            t17 = cast t16 to &Maybe<&Map<String,i32>>.some
            declare node &&Map<String,i32>
            t18 = attr t17, 0 i32
            node = t18
            if:
                t19 = load z
                t20 = attr t19, 0 i32
                t21 = ref t20
                t22 = load node
                t23 = load t22
                t24 = attr t23, 0 i32
                t25 = ref t24
                t26 = call operator<(t21, t25)
            then t26:
                t27 = load node
                t28 = load t27
                t29 = attr t28, 2 i32
                t30 = load t29
                edge = t30
            else:
                t31 = load node
                t32 = load t31
                t33 = attr t32, 3 i32
                t34 = load t33
                edge = t34
            end
        elif:
            t35 = eq t14, 0 i32
        then t35:
        end
    end
    t36 = load z
    t37 = attr t36, 4 i32
    t38 = load parent
    t37 = t38
    if:
        t39 = load self
        t40 = ref t39
        t41 = load parent
        t42 = call Map<String,i32>.missing(t40, t41)
    then t42:
        t43 = load self
        t44 = attr t43, 6 i32
        declare attr Maybe<&Map<String,i32>>
        t45 = attr attr, 0 i32
        t45 = 1 i32
        t46 = attr attr, 1 i32
        t47 = cast t46 to &Maybe<&Map<String,i32>>.some
        t48 = load z
        t49 = attr t47, 0 i32
        t49 = t48
        t50 = load attr
        t44 = t50
        return
    end
    t51 = load self
    t52 = ref t51
    t53 = load parent
    t54 = load z
    call Map<String,i32>.hang(t52, t53, t54)
    return
end
fn Map<String,i32>.insertLeft(self &Map<String,i32>, zAt Maybe<&Map<String,i32>>, pAt Maybe<&Map<String,i32>>, gAt Maybe<&Map<String,i32>>) Maybe<&Map<String,i32>>:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load self
        t3 = ref t2
        t4 = load gAt
        t5 = call Map<String,i32>.rightOf(t3, t4)
        t6 = call Map<String,i32>.isRed(t1, t5)
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load pAt
        call Map<String,i32>.paint(t8, t9, 0 u1)
        t10 = load self
        t11 = ref t10
        t12 = load self
        t13 = ref t12
        t14 = load gAt
        t15 = call Map<String,i32>.rightOf(t13, t14)
        call Map<String,i32>.paint(t11, t15, 0 u1)
        t16 = load self
        t17 = ref t16
        t18 = load gAt
        call Map<String,i32>.paint(t17, t18, 1 u1)
        t19 = load gAt
        return t19
    end
    if:
        t20 = load self
        t21 = ref t20
        t22 = load self
        t23 = ref t22
        t24 = load pAt
        t25 = call Map<String,i32>.rightOf(t23, t24)
        t26 = load zAt
        t27 = call Map<String,i32>.same(t21, t25, t26)
    then t27:
        t28 = load self
        t29 = ref t28
        t30 = load pAt
        call Map<String,i32>.rotateLeftAt(t29, t30)
        t31 = load pAt
        zAt = t31
    end
    t32 = load self
    t33 = ref t32
    t34 = load zAt
    t35 = call Map<String,i32>.parentOf(t33, t34)
    pAt = t35
    t36 = load self
    t37 = ref t36
    t38 = load pAt
    t39 = call Map<String,i32>.parentOf(t37, t38)
    gAt = t39
    t40 = load self
    t41 = ref t40
    t42 = load pAt
    call Map<String,i32>.paint(t41, t42, 0 u1)
    t43 = load self
    t44 = ref t43
    t45 = load gAt
    call Map<String,i32>.paint(t44, t45, 1 u1)
    t46 = load self
    t47 = ref t46
    t48 = load gAt
    call Map<String,i32>.rotateRightAt(t47, t48)
    declare attr Maybe<&Map<String,i32>>
    t49 = attr attr, 0 i32
    t49 = 0 i32
    t50 = attr attr, 1 i32
    t51 = cast t50 to &Maybe<&Map<String,i32>>.none
    t52 = load attr
    return t52
end
fn Map<String,i32>.insertRight(self &Map<String,i32>, zAt Maybe<&Map<String,i32>>, pAt Maybe<&Map<String,i32>>, gAt Maybe<&Map<String,i32>>) Maybe<&Map<String,i32>>:
    if:
        t0 = load self
        t1 = ref t0
        t2 = load self
        t3 = ref t2
        t4 = load gAt
        t5 = call Map<String,i32>.leftOf(t3, t4)
        t6 = call Map<String,i32>.isRed(t1, t5)
    then t6:
        t7 = load self
        t8 = ref t7
        t9 = load pAt
        call Map<String,i32>.paint(t8, t9, 0 u1)
        t10 = load self
        t11 = ref t10
        t12 = load self
        t13 = ref t12
        t14 = load gAt
        t15 = call Map<String,i32>.leftOf(t13, t14)
        call Map<String,i32>.paint(t11, t15, 0 u1)
        t16 = load self
        t17 = ref t16
        t18 = load gAt
        call Map<String,i32>.paint(t17, t18, 1 u1)
        t19 = load gAt
        return t19
    end
    if:
        t20 = load self
        t21 = ref t20
        t22 = load self
        t23 = ref t22
        t24 = load pAt
        t25 = call Map<String,i32>.leftOf(t23, t24)
        t26 = load zAt
        t27 = call Map<String,i32>.same(t21, t25, t26)
    then t27:
        t28 = load self
        t29 = ref t28
        t30 = load pAt
        call Map<String,i32>.rotateRightAt(t29, t30)
        t31 = load pAt
        zAt = t31
    end
    t32 = load self
    t33 = ref t32
    t34 = load zAt
    t35 = call Map<String,i32>.parentOf(t33, t34)
    pAt = t35
    t36 = load self
    t37 = ref t36
    t38 = load pAt
    t39 = call Map<String,i32>.parentOf(t37, t38)
    gAt = t39
    t40 = load self
    t41 = ref t40
    t42 = load pAt
    call Map<String,i32>.paint(t41, t42, 0 u1)
    t43 = load self
    t44 = ref t43
    t45 = load gAt
    call Map<String,i32>.paint(t44, t45, 1 u1)
    t46 = load self
    t47 = ref t46
    t48 = load gAt
    call Map<String,i32>.rotateLeftAt(t47, t48)
    declare attr Maybe<&Map<String,i32>>
    t49 = attr attr, 0 i32
    t49 = 0 i32
    t50 = attr attr, 1 i32
    t51 = cast t50 to &Maybe<&Map<String,i32>>.none
    t52 = load attr
    return t52
end
fn Map<String,i32>.insertFix(self &Map<String,i32>, node &Map<String,i32>) void:
    declare zAt Maybe<&Map<String,i32>>
    declare attr Maybe<&Map<String,i32>>
    t0 = attr attr, 0 i32
    t0 = 1 i32
    t1 = attr attr, 1 i32
    t2 = cast t1 to &Maybe<&Map<String,i32>>.some
    t3 = load node
    t4 = attr t2, 0 i32
    t4 = t3
    t5 = load attr
    zAt = t5
    declare fixing u1
    fixing = 1 u1
    while:
        t6 = load fixing
    then t6:
        declare pAt Maybe<&Map<String,i32>>
        t7 = load self
        t8 = ref t7
        t9 = load zAt
        t10 = call Map<String,i32>.parentOf(t8, t9)
        pAt = t10
        if:
            t11 = load self
            t12 = ref t11
            t13 = load pAt
            t14 = call Map<String,i32>.missing(t12, t13)
            t15 = load self
            t16 = ref t15
            t17 = load pAt
            t18 = call Map<String,i32>.isRed(t16, t17)
            t19 = eq t18, 0 u1
            t20 = or t14, t19
        then t20:
            fixing = 0 u1
            continue
        end
        declare gAt Maybe<&Map<String,i32>>
        t21 = load self
        t22 = ref t21
        t23 = load pAt
        t24 = call Map<String,i32>.parentOf(t22, t23)
        gAt = t24
        if:
            t25 = load self
            t26 = ref t25
            t27 = load gAt
            t28 = call Map<String,i32>.missing(t26, t27)
        then t28:
            fixing = 0 u1
            continue
        end
        if:
            t29 = load self
            t30 = ref t29
            t31 = load self
            t32 = ref t31
            t33 = load gAt
            t34 = call Map<String,i32>.leftOf(t32, t33)
            t35 = load pAt
            t36 = call Map<String,i32>.same(t30, t34, t35)
        then t36:
            t37 = load self
            t38 = ref t37
            t39 = load zAt
            t40 = load pAt
            t41 = load gAt
            t42 = call Map<String,i32>.insertLeft(t38, t39, t40, t41)
            zAt = t42
        else:
            t43 = load self
            t44 = ref t43
            t45 = load zAt
            t46 = load pAt
            t47 = load gAt
            t48 = call Map<String,i32>.insertRight(t44, t45, t46, t47)
            zAt = t48
        end
        if:
            t49 = load self
            t50 = ref t49
            t51 = load zAt
            t52 = call Map<String,i32>.missing(t50, t51)
        then t52:
            fixing = 0 u1
        end
    end
    t53 = load self
    t54 = ref t53
    t55 = load self
    t56 = attr t55, 6 i32
    t57 = load t56
    call Map<String,i32>.paint(t54, t57, 0 u1)
    return
end
fn operator.clean(m &Map<String,i32>) void:
    t0 = load m
    t1 = ref t0
    call Map<String,i32>.clear(t1)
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
fn Raw<Json>.alloc(count i32) Mem<Json>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Json>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Json>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Json
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Json>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Json>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Json>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Json>.ok
    t20 = load raw
    t21 = cast t20 to Json[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Json>.copy(dst Json[], src Json[], count i32) Mem<Json>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Json>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Json>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Json
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Json>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Json>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Json>.release(data Json[]) void:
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
fn Raw<i8[]>.alloc(count i32) Mem<i8[]>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<i8[]>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<i8[]>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof i8[]
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<i8[]>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<i8[]>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<i8[]>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<i8[]>.ok
    t20 = load raw
    t21 = cast t20 to i8[][]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<i8[]>.copy(dst i8[][], src i8[][], count i32) Mem<i8[]>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<i8[]>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<i8[]>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof i8[]
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<i8[]>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<i8[]>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<i8[]>.release(data i8[][]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Sqlite>.alloc(count i32) Mem<Sqlite>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Sqlite>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Sqlite>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Sqlite
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Sqlite>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Sqlite>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Sqlite>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Sqlite>.ok
    t20 = load raw
    t21 = cast t20 to Sqlite[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Sqlite>.copy(dst Sqlite[], src Sqlite[], count i32) Mem<Sqlite>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Sqlite>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Sqlite>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof Sqlite
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Sqlite>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Sqlite>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Sqlite>.release(data Sqlite[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Db::QueryJoin>.alloc(count i32) Mem<Db::QueryJoin>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Db::QueryJoin>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Db::QueryJoin>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof QueryJoin
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Db::QueryJoin>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Db::QueryJoin>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Db::QueryJoin>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Db::QueryJoin>.ok
    t20 = load raw
    t21 = cast t20 to QueryJoin[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Db::QueryJoin>.copy(dst QueryJoin[], src QueryJoin[], count i32) Mem<Db::QueryJoin>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
        t2 = load dst
        t3 = array []
        t4 = eq t2, t3
        t5 = or t1, t4
        t6 = load src
        t7 = array []
        t8 = eq t6, t7
        t9 = or t5, t8
    then t9:
        declare attr Mem<Db::QueryJoin>
        t10 = attr attr, 0 i32
        t10 = 1 i32
        t11 = attr attr, 1 i32
        t12 = cast t11 to &Mem<Db::QueryJoin>.err
        t13 = load attr
        return t13
    end
    t14 = load dst
    t15 = cast t14 to i8[]
    t16 = load src
    t17 = cast t16 to i8[]
    t18 = load count
    t19 = cast t18 to u64
    t20 = sizeof QueryJoin
    t21 = mul t19, t20
    t22 = call memcpy(t15, t17, t21)
    declare attr Mem<Db::QueryJoin>
    t23 = attr attr, 0 i32
    t23 = 0 i32
    t24 = attr attr, 1 i32
    t25 = cast t24 to &Mem<Db::QueryJoin>.ok
    t26 = load dst
    t27 = attr t25, 0 i32
    t27 = t26
    t28 = load attr
    return t28
end
fn Raw<Db::QueryJoin>.release(data QueryJoin[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
fn Raw<Map<String,i32>>.alloc(count i32) Mem<Map<String,i32>>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<Map<String,i32>>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<Map<String,i32>>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof Map<String,i32>
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<Map<String,i32>>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<Map<String,i32>>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<Map<String,i32>>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<Map<String,i32>>.ok
    t20 = load raw
    t21 = cast t20 to Map<String,i32>[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<Map<String,i32>>.one() Maybe<&Map<String,i32>>:
    declare slots Map<String,i32>[]
    declare match.42975 Map<String,i32>[]
    t0 = call Raw<Map<String,i32>>.alloc(1 i32)
    declare alloc.value Mem<Map<String,i32>>
    alloc.value = t0
    t1 = attr alloc.value, 0 i32
    t2 = load t1
    if:
        t3 = eq t2, 1 i32
    then t3:
        declare empty Maybe<&Map<String,i32>>
        declare attr Maybe<&Map<String,i32>>
        t4 = attr attr, 0 i32
        t4 = 0 i32
        t5 = attr attr, 1 i32
        t6 = cast t5 to &Maybe<&Map<String,i32>>.none
        t7 = load attr
        empty = t7
        t8 = load empty
        return t8
    elif:
        t9 = eq t2, 0 i32
    then t9:
        t10 = attr alloc.value, 1 i32
        t11 = cast t10 to &Mem<Map<String,i32>>.ok
        declare got &Map<String,i32>[]
        t12 = attr t11, 0 i32
        got = t12
        t13 = load got
        t14 = load t13
        match.42975 = t14
    end
    t15 = load match.42975
    slots = t15
    declare item &Map<String,i32>
    t16 = load slots
    t17 = access t16, 0 i32
    t18 = ref t17
    item = t18
    declare attr Maybe<&Map<String,i32>>
    t19 = attr attr, 0 i32
    t19 = 1 i32
    t20 = attr attr, 1 i32
    t21 = cast t20 to &Maybe<&Map<String,i32>>.some
    t22 = load item
    t23 = attr t21, 0 i32
    t23 = t22
    t24 = load attr
    return t24
end
fn Raw<Map<String,i32>>.release(data Map<String,i32>[]) void:
    t0 = load data
    t1 = cast t0 to i8[]
    call free(t1)
    return
end
```

