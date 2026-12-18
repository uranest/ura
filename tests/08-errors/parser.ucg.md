# parser ucg

## 021 — array: 1D i32 array: literal, index read, indexed write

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a i32[]
    t12 = array [10 i32, 20 i32, 30 i32]
    a = t12
    t13 = array "a[0]="
    t14 = load a
    t15 = access t14, 0 i32
    t16 = load t15
    t17 = array " a[1]="
    t18 = load a
    t19 = access t18, 1 i32
    t20 = load t19
    t21 = array " a[2]="
    t22 = load a
    t23 = access t22, 2 i32
    t24 = load t23
    t25 = array "\n"
    t26 = format "%s%d%s%d%s%d%s", t13, t16, t17, t20, t21, t24, t25
    call io.out(t26)
    free t26
    t27 = load a
    t28 = access t27, 1 i32
    t28 = 99 i32
    t29 = array "after a[1]=99: "
    t30 = load a
    t31 = access t30, 1 i32
    t32 = load t31
    t33 = array "\n"
    t34 = format "%s%d%s", t29, t32, t33
    call io.out(t34)
    free t34
    t35 = ref os.argv
    call operator.clean(t35)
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

## 022 — array: variable index and element arithmetic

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a i32[]
    t12 = array [5 i32, 10 i32, 15 i32, 20 i32]
    a = t12
    declare i i32
    i = 3 i32
    t13 = array "a[i]="
    t14 = load a
    t15 = load i
    t16 = access t14, t15
    t17 = load t16
    t18 = array " a[i-1]="
    t19 = load a
    t20 = load i
    t21 = sub t20, 1 i32
    t22 = access t19, t21
    t23 = load t22
    t24 = array "\n"
    t25 = format "%s%d%s%d%s", t13, t17, t18, t23, t24
    call io.out(t25)
    free t25
    t26 = array "a[0]+a[3]="
    t27 = load a
    t28 = access t27, 0 i32
    t29 = load t28
    t30 = load a
    t31 = access t30, 3 i32
    t32 = load t31
    t33 = add t29, t32
    t34 = array "\n"
    t35 = format "%s%d%s", t26, t33, t34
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

## 023 — array: arrays of bool, char, f32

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare b u1[]
    t12 = array [1 u1, 0 u1, 1 u1]
    b = t12
    declare c i8[]
    t13 = array [97 i8, 98 i8, 99 i8]
    c = t13
    declare f f32[]
    t14 = array [1.5 f32, 2.5 f32, 3.0 f32]
    f = t14
    t15 = array "b[0]="
    t16 = load b
    t17 = access t16, 0 i32
    t18 = load t17
    t19 = array " c[1]="
    t20 = load c
    t21 = access t20, 1 i32
    t22 = load t21
    t23 = cast t22 to i32
    t24 = array " f[2]="
    t25 = load f
    t26 = access t25, 2 i32
    t27 = load t26
    t28 = cast t27 to f64
    t29 = array "\n"
    t30 = format "%s%s%s%c%s%f%s", t15, t18, t19, t23, t24, t28, t29
    call io.out(t30)
    free t30
    t31 = ref os.argv
    call operator.clean(t31)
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

## 024 — function: single ref param: buff hero hp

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
fn buff(hp &i32) void:
    t0 = load hp
    t1 = load hp
    t2 = load t1
    t3 = add t2, 20 i32
    t0 = t3
    return
end
fn main() i32:
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare hero_hp i32
    hero_hp = 80 i32
    t12 = ref hero_hp
    call buff(t12)
    t13 = array "<"
    t14 = load hero_hp
    t15 = array ">\n"
    t16 = format "%s%d%s", t13, t14, t15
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

## 025 — function: swap two weapon damage values via refs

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare sword i32
    sword = 30 i32
    declare dagger i32
    dagger = 15 i32
    t12 = ref sword
    t13 = ref dagger
    call swap_weapons(t12, t13)
    t14 = array "<"
    t15 = load sword
    t16 = array " "
    t17 = load dagger
    t18 = array ">\n"
    t19 = format "%s%d%s%d%s", t14, t15, t16, t17, t18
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

## 026 — function: refs used in expression, return result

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare kill_xp i32
    kill_xp = 30 i32
    declare bonus_xp i32
    bonus_xp = 20 i32
    declare z i32
    t12 = ref kill_xp
    t13 = ref bonus_xp
    t14 = call add_xp(t12, t13)
    z = t14
    t15 = array "<"
    t16 = load z
    t17 = array ">\n"
    t18 = format "%s%d%s", t15, t16, t17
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

## 027 — function: compound ref assign through in a loop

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
fn tick(kills &i32) void:
    t0 = load kills
    t1 = load t0
    t2 = add t1, 1 i32
    t0 = t2
    return
end
fn main() i32:
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare kills i32
    kills = 0 i32
    declare i i32
    i = 0 i32
    while:
        t12 = load i
        t13 = lt t12, 5 i32
    then t13:
        t14 = ref kills
        call tick(t14)
        t15 = load i
        t16 = add t15, 1 i32
        i = t16
    end
    t17 = array "<"
    t18 = load kills
    t19 = array ">\n"
    t20 = format "%s%d%s", t17, t18, t19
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

## 028 — function: ref-to-value: ref passing a where value is expected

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare hero_hp i32
    hero_hp = 75 i32
    declare r &i32
    t12 = ref hero_hp
    r = t12
    t13 = load r
    t14 = load t13
    call show_hp(t14)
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

## 029 — ref: basic ref: bind to hp, ref write through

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare hp i32
    hp = 100 i32
    declare r &i32
    t12 = ref hp
    r = t12
    t13 = load r
    t13 = 0 i32
    t14 = array "<"
    t15 = load hp
    t16 = array ">\n"
    t17 = format "%s%d%s", t14, t15, t16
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

## 030 — ref: aliasing: two refs to same hp, both see mutations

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare hp i32
    hp = 100 i32
    declare a &i32
    t12 = ref hp
    a = t12
    declare b &i32
    t13 = ref hp
    b = t13
    t14 = load a
    t14 = 80 i32
    t15 = load b
    t16 = load b
    t17 = load t16
    t18 = sub t17, 10 i32
    t15 = t18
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

## 031 — ref: compound ref assignment through in a loop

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare xp i32
    xp = 0 i32
    declare xp_gain i32
    xp_gain = 50 i32
    declare r &i32
    t12 = ref xp
    r = t12
    declare i i32
    i = 0 i32
    while:
        t13 = load i
        t14 = lt t13, 4 i32
    then t14:
        t15 = load r
        t16 = load xp_gain
        t17 = load t15
        t18 = add t17, t16
        t15 = t18
        t19 = load i
        t20 = add t19, 1 i32
        i = t20
    end
    t21 = array "<"
    t22 = load xp
    t23 = array ">\n"
    t24 = format "%s%d%s", t21, t22, t23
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

## 032 — ref: separate refs to different vars: hp ref ref and mp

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare hp i32
    hp = 100 i32
    declare mp i32
    mp = 50 i32
    declare shield &i32
    t12 = ref hp
    shield = t12
    t13 = load shield
    t14 = load shield
    t15 = load t14
    t16 = sub t15, 30 i32
    t13 = t16
    t17 = array "HP after hit:   "
    t18 = load hp
    t19 = array "\n"
    t20 = format "%s%d%s", t17, t18, t19
    call io.out(t20)
    free t20
    declare mana &i32
    t21 = ref mp
    mana = t21
    t22 = load mana
    t23 = load mana
    t24 = load t23
    t25 = sub t24, 20 i32
    t22 = t25
    t26 = array "MP after spell: "
    t27 = load mp
    t28 = array "\n"
    t29 = format "%s%d%s", t26, t27, t28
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

## 033 — ref: multiply and subtract through refs: f64 shield, pay mana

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare shield i32
    shield = 10 i32
    declare mp i32
    mp = 80 i32
    declare s &i32
    t12 = ref shield
    s = t12
    declare m &i32
    t13 = ref mp
    m = t13
    t14 = load s
    t15 = load t14
    t16 = mul t15, 2 i32
    t14 = t16
    t17 = load m
    t18 = load t17
    t19 = sub t18, 25 i32
    t17 = t19
    t20 = array "<"
    t21 = load shield
    t22 = array " "
    t23 = load mp
    t24 = array ">\n"
    t25 = format "%s%d%s%d%s", t20, t21, t22, t23, t24
    call io.out(t25)
    free t25
    t26 = ref os.argv
    call operator.clean(t26)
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

## 034 — ref: chain of compound mutations ref through a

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare score i32
    score = 0 i32
    declare r &i32
    t12 = ref score
    r = t12
    t13 = load r
    t14 = load t13
    t15 = add t14, 100 i32
    t13 = t15
    t16 = load r
    t17 = load t16
    t18 = add t17, 50 i32
    t16 = t18
    t19 = load r
    t20 = load t19
    t21 = mul t20, 2 i32
    t19 = t21
    t22 = load r
    t23 = load t22
    t24 = sub t23, 30 i32
    t22 = t24
    t25 = array "<"
    t26 = load score
    t27 = array ">\n"
    t28 = format "%s%d%s", t25, t26, t27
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

## 035 — ref: reference in conditional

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare hp i32
    hp = 75 i32
    declare r &i32
    t12 = ref hp
    r = t12
    if:
        t13 = load r
        t14 = load t13
        t15 = gt t14, 50 i32
    then t15:
        t16 = array "healthy\n"
        call io.out(t16)
    else:
        t17 = array "critical\n"
        call io.out(t17)
    end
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

## 036 — ref: a ref reads correctly through every operator + as a by-value arg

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
fn twice(n i32) i32:
    t0 = load n
    t1 = mul t0, 2 i32
    return t1
end
fn main() i32:
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare x i32
    x = 12 i32
    declare r &i32
    t12 = ref x
    r = t12
    t13 = array ""
    t14 = load r
    t15 = load t14
    t16 = add t15, 3 i32
    t17 = array "\n"
    t18 = format "%s%d%s", t13, t16, t17
    call io.out(t18)
    free t18
    t19 = array ""
    t20 = load r
    t21 = load t20
    t22 = sub t21, 5 i32
    t23 = array "\n"
    t24 = format "%s%d%s", t19, t22, t23
    call io.out(t24)
    free t24
    t25 = array ""
    t26 = load r
    t27 = load t26
    t28 = mul t27, 2 i32
    t29 = array "\n"
    t30 = format "%s%d%s", t25, t28, t29
    call io.out(t30)
    free t30
    t31 = array ""
    t32 = load r
    t33 = load t32
    t34 = gt t33, 10 i32
    t35 = array "\n"
    t36 = format "%s%s%s", t31, t34, t35
    call io.out(t36)
    free t36
    t37 = array ""
    t38 = load r
    t39 = load t38
    t40 = eq t39, 12 i32
    t41 = array "\n"
    t42 = format "%s%s%s", t37, t40, t41
    call io.out(t42)
    free t42
    t43 = array ""
    t44 = load r
    t45 = load t44
    t46 = and t45, 10 i32
    t47 = array "\n"
    t48 = format "%s%d%s", t43, t46, t47
    call io.out(t48)
    free t48
    t49 = array ""
    t50 = load r
    t51 = load t50
    t52 = shl t51, 1 i32
    t53 = array "\n"
    t54 = format "%s%d%s", t49, t52, t53
    call io.out(t54)
    free t54
    t55 = array ""
    t56 = load r
    t57 = load t56
    t58 = neg t57
    t59 = array "\n"
    t60 = format "%s%d%s", t55, t58, t59
    call io.out(t60)
    free t60
    t61 = array ""
    t62 = load r
    t63 = load t62
    t64 = not t63
    t65 = array "\n"
    t66 = format "%s%d%s", t61, t64, t65
    call io.out(t66)
    free t66
    t67 = array ""
    t68 = load r
    t69 = load t68
    t70 = call twice(t69)
    t71 = array "\n"
    t72 = format "%s%d%s", t67, t70, t71
    call io.out(t72)
    free t72
    t73 = ref os.argv
    call operator.clean(t73)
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

## 037 — ref: ref? nullable: bound at declaration, guarded reads pass, write-through works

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare x i32
    x = 42 i32
    declare m &i32
    t12 = ref x
    m = t12
    t13 = array ""
    t14 = load m
    t15 = load t14
    t16 = array "\n"
    t17 = format "%s%d%s", t13, t15, t16
    call io.out(t17)
    free t17
    t18 = load m
    t18 = 7 i32
    t19 = array ""
    t20 = load x
    t21 = array "\n"
    t22 = format "%s%d%s", t19, t20, t21
    call io.out(t22)
    free t22
    t23 = ref os.argv
    call operator.clean(t23)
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

## 038 — ref: nested fn shares an enclosing var through a ref parameter (the sanctioned path)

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare x i32
    x = 5 i32
    t12 = ref x
    call main.bump(t12)
    t13 = array ""
    t14 = load x
    t15 = array "\n"
    t16 = format "%s%d%s", t13, t14, t15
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
struct Maybe<&Heap>.none()
struct HeapChunk(data i8[], capacity i32, used i32)
struct Array<HeapChunk>(data HeapChunk[], size i32, capacity i32, heap Maybe<&Heap>)
struct Heap(chunks Array<HeapChunk>, chunk_bytes i32, is_arena u1)
struct Maybe<&Heap>.some(value &Heap)
spec Maybe<&Heap>(Maybe<&Heap>.none, Maybe<&Heap>.some)
struct String(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a i32
    a = 20 i32
    declare r &i32
    t12 = ref a
    r = t12
    t13 = array ""
    t14 = load r
    t15 = load t14
    t16 = div t15, 6 i32
    t17 = array "\n"
    t18 = format "%s%d%s", t13, t16, t17
    call io.out(t18)
    free t18
    t19 = array ""
    t20 = load r
    t21 = load t20
    t22 = mod t21, 6 i32
    t23 = array "\n"
    t24 = format "%s%d%s", t19, t22, t23
    call io.out(t24)
    free t24
    t25 = array ""
    t26 = load r
    t27 = load t26
    t28 = nq t27, 20 i32
    t29 = array "\n"
    t30 = format "%s%s%s", t25, t28, t29
    call io.out(t30)
    free t30
    t31 = array ""
    t32 = load r
    t33 = load t32
    t34 = lt t33, 25 i32
    t35 = array "\n"
    t36 = format "%s%s%s", t31, t34, t35
    call io.out(t36)
    free t36
    t37 = array ""
    t38 = load r
    t39 = load t38
    t40 = le t39, 20 i32
    t41 = array "\n"
    t42 = format "%s%s%s", t37, t40, t41
    call io.out(t42)
    free t42
    t43 = array ""
    t44 = load r
    t45 = load t44
    t46 = ge t45, 21 i32
    t47 = array "\n"
    t48 = format "%s%s%s", t43, t46, t47
    call io.out(t48)
    free t48
    t49 = array ""
    t50 = load r
    t51 = load t50
    t52 = or t51, 3 i32
    t53 = array "\n"
    t54 = format "%s%d%s", t49, t52, t53
    call io.out(t54)
    free t54
    t55 = array ""
    t56 = load r
    t57 = load t56
    t58 = xor t57, 4 i32
    t59 = array "\n"
    t60 = format "%s%d%s", t55, t58, t59
    call io.out(t60)
    free t60
    t61 = array ""
    t62 = load r
    t63 = load t62
    t64 = shr t63, 2 i32
    t65 = array "\n"
    t66 = format "%s%d%s", t61, t64, t65
    call io.out(t66)
    free t66
    t67 = array ""
    t68 = load r
    t69 = load t68
    t70 = cast t69 to i64
    t71 = array "\n"
    t72 = format "%s%lld%s", t67, t70, t71
    call io.out(t72)
    free t72
    declare flag u1
    flag = 1 u1
    declare b &u1
    t73 = ref flag
    b = t73
    t74 = array ""
    t75 = load b
    t76 = load t75
    t77 = and t76, 0 u1
    t78 = array "\n"
    t79 = format "%s%s%s", t74, t77, t78
    call io.out(t79)
    free t79
    t80 = array ""
    t81 = load b
    t82 = load t81
    t83 = or t82, 0 u1
    t84 = array "\n"
    t85 = format "%s%s%s", t80, t83, t84
    call io.out(t85)
    free t85
    t86 = array ""
    t87 = load b
    t88 = load t87
    t89 = not t88
    t90 = array "\n"
    t91 = format "%s%s%s", t86, t89, t90
    call io.out(t91)
    free t91
    t92 = ref os.argv
    call operator.clean(t92)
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

## 040 — ref: = ref rebinds the pointer, = value writes through the referent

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
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare x i32
    x = 10 i32
    declare y i32
    y = 20 i32
    declare cur &i32
    t12 = ref x
    cur = t12
    t13 = load cur
    t13 = 99 i32
    t14 = array ""
    t15 = load x
    t16 = array " "
    t17 = format "%s%d%s", t14, t15, t16
    call io.out(t17)
    free t17
    t18 = ref y
    cur = t18
    t19 = load cur
    t19 = 88 i32
    t20 = array ""
    t21 = load x
    t22 = array " "
    t23 = load y
    t24 = array "\n"
    t25 = format "%s%d%s%d%s", t20, t21, t22, t23, t24
    call io.out(t25)
    free t25
    t26 = ref os.argv
    call operator.clean(t26)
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

## 041 — ref: ref a == ref a is identity true, ref a == ref b is false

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
struct N(v i32)
struct Array<char>(data i8[], size i32, capacity i32, heap Maybe<&Heap>)
struct Array<String>(data String[], size i32, capacity i32, heap Maybe<&Heap>)
global cstd.CHAR_BIT i32
global cstd.SCHAR_MIN i32
global cstd.SCHAR_MAX i32
global cstd.UCHAR_MAX i32
global cstd.CHAR_MIN i32
global cstd.CHAR_MAX i32
global cstd.SHRT_MIN i32
global cstd.SHRT_MAX i32
global cstd.USHRT_MAX i32
global cstd.INT_MIN i32
global cstd.INT_MAX i32
global cstd.UINT_MAX u32
global cstd.LONG_MIN i64
global cstd.LONG_MAX i64
global cstd.ULONG_MAX u64
global cstd.LLONG_MIN i64
global cstd.LLONG_MAX i64
global cstd.ULLONG_MAX u64
global cstd.PATH_MAX i32
global cstd.FLT_RADIX i32
global cstd.FLT_MANT_DIG i32
global cstd.DBL_MANT_DIG i32
global cstd.FLT_DIG i32
global cstd.DBL_DIG i32
global cstd.FLT_MIN_EXP i32
global cstd.DBL_MIN_EXP i32
global cstd.FLT_MAX_EXP i32
global cstd.DBL_MAX_EXP i32
global cstd.FLT_EPSILON f32
global cstd.DBL_EPSILON f64
global cstd.FLT_MIN f32
global cstd.DBL_MIN f64
global cstd.FLT_MAX f32
global cstd.DBL_MAX f64
global cstd.EPERM i32
global cstd.ENOENT i32
global cstd.ESRCH i32
global cstd.EINTR i32
global cstd.EIO i32
global cstd.ENXIO i32
global cstd.E2BIG i32
global cstd.ENOEXEC i32
global cstd.EBADF i32
global cstd.ECHILD i32
global cstd.ENOMEM i32
global cstd.EACCES i32
global cstd.EFAULT i32
global cstd.EBUSY i32
global cstd.EEXIST i32
global cstd.EXDEV i32
global cstd.ENODEV i32
global cstd.ENOTDIR i32
global cstd.EISDIR i32
global cstd.EINVAL i32
global cstd.ENFILE i32
global cstd.EMFILE i32
global cstd.ENOTTY i32
global cstd.EFBIG i32
global cstd.ENOSPC i32
global cstd.ESPIPE i32
global cstd.EROFS i32
global cstd.EMLINK i32
global cstd.EPIPE i32
global cstd.EDOM i32
global cstd.ERANGE i32
global cstd.EAGAIN i32
global cstd.EDEADLK i32
global cstd.ENAMETOOLONG i32
global cstd.ENOSYS i32
global cstd.ENOTEMPTY i32
global cstd.ELOOP i32
global cstd.EADDRINUSE i32
global cstd.EADDRNOTAVAIL i32
global cstd.ENETUNREACH i32
global cstd.ECONNRESET i32
global cstd.ETIMEDOUT i32
global cstd.ECONNREFUSED i32
global cstd.EHOSTUNREACH i32
global cstd.EXIT_SUCCESS i32
global cstd.EXIT_FAILURE i32
global cstd.RAND_MAX i32
global cstd.SEEK_SET i32
global cstd.SEEK_CUR i32
global cstd.SEEK_END i32
global cstd.EOF i32
global cstd.BUFSIZ i32
global cstd.PI f64
global cstd.E f64
global cstd.CLOCK_REALTIME i32
global cstd.CLOCK_MONOTONIC i32
global cstd.LC_ALL i32
global cstd.LC_COLLATE i32
global cstd.LC_CTYPE i32
global cstd.LC_MONETARY i32
global cstd.LC_NUMERIC i32
global cstd.LC_TIME i32
global cstd.SIGINT i32
global cstd.SIGILL i32
global cstd.SIGABRT i32
global cstd.SIGFPE i32
global cstd.SIGSEGV i32
global cstd.SIGTERM i32
global cstd.SIGHUP i32
global cstd.SIGQUIT i32
global cstd.SIGTRAP i32
global cstd.SIGKILL i32
global cstd.SIGPIPE i32
global cstd.SIGALRM i32
global cstd.SIGBUS i32
global cstd.SIGUSR1 i32
global cstd.SIGUSR2 i32
global cstd.SIGCHLD i32
global cstd.SIGCONT i32
global cstd.SIGSTOP i32
global cstd.SIGTSTP i32
global cstd.SIGWINCH i32
global cstd.WEOF i32
global cstd.F_OK i32
global cstd.X_OK i32
global cstd.W_OK i32
global cstd.R_OK i32
global cstd.STDIN_FILENO i32
global cstd.STDOUT_FILENO i32
global cstd.STDERR_FILENO i32
global cstd.O_RDONLY i32
global cstd.O_WRONLY i32
global cstd.O_RDWR i32
global cstd.O_CREAT i32
global cstd.O_EXCL i32
global cstd.O_TRUNC i32
global cstd.O_APPEND i32
global cstd.O_NONBLOCK i32
global cstd.O_DIRECTORY i32
global cstd.O_CLOEXEC i32
global cstd.AT_FDCWD i32
global cstd.F_DUPFD i32
global cstd.F_GETFD i32
global cstd.F_SETFD i32
global cstd.F_GETFL i32
global cstd.F_SETFL i32
global cstd.FD_CLOEXEC i32
global cstd.S_IFMT i32
global cstd.S_IFSOCK i32
global cstd.S_IFLNK i32
global cstd.S_IFREG i32
global cstd.S_IFBLK i32
global cstd.S_IFDIR i32
global cstd.S_IFCHR i32
global cstd.S_IFIFO i32
global cstd.S_IRWXU i32
global cstd.S_IRUSR i32
global cstd.S_IWUSR i32
global cstd.S_IXUSR i32
global cstd.S_IRWXG i32
global cstd.S_IRWXO i32
global cstd.DT_UNKNOWN u8
global cstd.DT_FIFO u8
global cstd.DT_CHR u8
global cstd.DT_DIR u8
global cstd.DT_BLK u8
global cstd.DT_REG u8
global cstd.DT_LNK u8
global cstd.DT_SOCK u8
global cstd.AF_UNSPEC i32
global cstd.AF_UNIX i32
global cstd.AF_INET i32
global cstd.AF_INET6 i32
global cstd.SOCK_STREAM i32
global cstd.SOCK_DGRAM i32
global cstd.SOCK_RAW i32
global cstd.SOL_SOCKET i32
global cstd.SO_REUSEADDR i32
global cstd.SO_KEEPALIVE i32
global cstd.SO_RCVTIMEO i32
global cstd.SO_SNDTIMEO i32
global cstd.IPPROTO_TCP i32
global cstd.IPPROTO_UDP i32
global cstd.SHUT_RD i32
global cstd.SHUT_WR i32
global cstd.SHUT_RDWR i32
global cstd.POLLIN i16
global cstd.POLLOUT i16
global cstd.POLLERR i16
global cstd.POLLHUP i16
global cstd.POLLNVAL i16
global cstd.INADDR_ANY u32
global cstd.INADDR_LOOPBACK u32
global cstd.AI_PASSIVE i32
global cstd.AI_CANONNAME i32
global cstd.AI_NUMERICHOST i32
global cstd.AI_NUMERICSERV i32
global cstd.NI_NUMERICHOST i32
global cstd.NI_NUMERICSERV i32
global cstd.PTHREAD_CREATE_JOINABLE i32
global cstd.PTHREAD_CREATE_DETACHED i32
global cstd.PTHREAD_MUTEX_NORMAL i32
global cstd.PTHREAD_MUTEX_RECURSIVE i32
global cstd.RTLD_LAZY i32
global cstd.RTLD_NOW i32
global cstd.RTLD_GLOBAL i32
global cstd.RTLD_LOCAL i32
global cstd.PROT_NONE i32
global cstd.PROT_READ i32
global cstd.PROT_WRITE i32
global cstd.PROT_EXEC i32
global cstd.MAP_SHARED i32
global cstd.MAP_PRIVATE i32
global cstd.MAP_FIXED i32
global cstd.MAP_ANON i32
global cstd.MAP_ANONYMOUS i32
global cstd.WNOHANG i32
global cstd.WUNTRACED i32
global cstd.WCONTINUED i32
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
global PTHREAD_T_BYTES i32
global PTHREAD_MUTEX_BYTES i32
global PTHREAD_COND_BYTES i32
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
    cstd.CHAR_BIT = 8 i32
    cstd.SCHAR_MIN = -128 i32
    cstd.SCHAR_MAX = 127 i32
    cstd.UCHAR_MAX = 255 i32
    cstd.CHAR_MIN = -128 i32
    cstd.CHAR_MAX = 127 i32
    cstd.SHRT_MIN = -32768 i32
    cstd.SHRT_MAX = 32767 i32
    cstd.USHRT_MAX = 65535 i32
    cstd.INT_MIN = -2147483648 i32
    cstd.INT_MAX = 2147483647 i32
    cstd.UINT_MAX = 4294967295 u32
    cstd.LONG_MIN = -9223372036854775807 i64
    cstd.LONG_MAX = 9223372036854775807 i64
    cstd.ULONG_MAX = 18446744073709551615 u64
    cstd.LLONG_MIN = -9223372036854775807 i64
    cstd.LLONG_MAX = 9223372036854775807 i64
    cstd.ULLONG_MAX = 18446744073709551615 u64
    cstd.PATH_MAX = 4096 i32
    cstd.FLT_RADIX = 2 i32
    cstd.FLT_MANT_DIG = 24 i32
    cstd.DBL_MANT_DIG = 53 i32
    cstd.FLT_DIG = 6 i32
    cstd.DBL_DIG = 15 i32
    cstd.FLT_MIN_EXP = -125 i32
    cstd.DBL_MIN_EXP = -1021 i32
    cstd.FLT_MAX_EXP = 128 i32
    cstd.DBL_MAX_EXP = 1024 i32
    cstd.FLT_EPSILON = 1.1920928955078125e-07 f32
    cstd.DBL_EPSILON = 2.2204460492503131e-16 f64
    cstd.FLT_MIN = 1.1754943508222875e-38 f32
    cstd.DBL_MIN = 2.2250738585072014e-308 f64
    cstd.FLT_MAX = 3.4028234663852886e+38 f32
    cstd.DBL_MAX = 1.7976931348623157e+308 f64
    cstd.EPERM = 1 i32
    cstd.ENOENT = 2 i32
    cstd.ESRCH = 3 i32
    cstd.EINTR = 4 i32
    cstd.EIO = 5 i32
    cstd.ENXIO = 6 i32
    cstd.E2BIG = 7 i32
    cstd.ENOEXEC = 8 i32
    cstd.EBADF = 9 i32
    cstd.ECHILD = 10 i32
    cstd.ENOMEM = 12 i32
    cstd.EACCES = 13 i32
    cstd.EFAULT = 14 i32
    cstd.EBUSY = 16 i32
    cstd.EEXIST = 17 i32
    cstd.EXDEV = 18 i32
    cstd.ENODEV = 19 i32
    cstd.ENOTDIR = 20 i32
    cstd.EISDIR = 21 i32
    cstd.EINVAL = 22 i32
    cstd.ENFILE = 23 i32
    cstd.EMFILE = 24 i32
    cstd.ENOTTY = 25 i32
    cstd.EFBIG = 27 i32
    cstd.ENOSPC = 28 i32
    cstd.ESPIPE = 29 i32
    cstd.EROFS = 30 i32
    cstd.EMLINK = 31 i32
    cstd.EPIPE = 32 i32
    cstd.EDOM = 33 i32
    cstd.ERANGE = 34 i32
    cstd.EAGAIN = 11 i32
    cstd.EDEADLK = 35 i32
    cstd.ENAMETOOLONG = 36 i32
    cstd.ENOSYS = 38 i32
    cstd.ENOTEMPTY = 39 i32
    cstd.ELOOP = 40 i32
    cstd.EADDRINUSE = 98 i32
    cstd.EADDRNOTAVAIL = 99 i32
    cstd.ENETUNREACH = 101 i32
    cstd.ECONNRESET = 104 i32
    cstd.ETIMEDOUT = 110 i32
    cstd.ECONNREFUSED = 111 i32
    cstd.EHOSTUNREACH = 113 i32
    cstd.EXIT_SUCCESS = 0 i32
    cstd.EXIT_FAILURE = 1 i32
    cstd.RAND_MAX = 2147483647 i32
    cstd.SEEK_SET = 0 i32
    cstd.SEEK_CUR = 1 i32
    cstd.SEEK_END = 2 i32
    cstd.EOF = -1 i32
    cstd.BUFSIZ = 8192 i32
    cstd.PI = 3.14159265358979323846 f64
    cstd.E = 2.71828182845904523536 f64
    cstd.CLOCK_REALTIME = 0 i32
    cstd.CLOCK_MONOTONIC = 1 i32
    cstd.LC_ALL = 0 i32
    cstd.LC_COLLATE = 1 i32
    cstd.LC_CTYPE = 2 i32
    cstd.LC_MONETARY = 3 i32
    cstd.LC_NUMERIC = 4 i32
    cstd.LC_TIME = 5 i32
    cstd.SIGINT = 2 i32
    cstd.SIGILL = 4 i32
    cstd.SIGABRT = 6 i32
    cstd.SIGFPE = 8 i32
    cstd.SIGSEGV = 11 i32
    cstd.SIGTERM = 15 i32
    cstd.SIGHUP = 1 i32
    cstd.SIGQUIT = 3 i32
    cstd.SIGTRAP = 5 i32
    cstd.SIGKILL = 9 i32
    cstd.SIGPIPE = 13 i32
    cstd.SIGALRM = 14 i32
    cstd.SIGBUS = 7 i32
    cstd.SIGUSR1 = 10 i32
    cstd.SIGUSR2 = 12 i32
    cstd.SIGCHLD = 17 i32
    cstd.SIGCONT = 18 i32
    cstd.SIGSTOP = 19 i32
    cstd.SIGTSTP = 20 i32
    cstd.SIGWINCH = 28 i32
    cstd.WEOF = -1 i32
    cstd.F_OK = 0 i32
    cstd.X_OK = 1 i32
    cstd.W_OK = 2 i32
    cstd.R_OK = 4 i32
    cstd.STDIN_FILENO = 0 i32
    cstd.STDOUT_FILENO = 1 i32
    cstd.STDERR_FILENO = 2 i32
    cstd.O_RDONLY = 0 i32
    cstd.O_WRONLY = 1 i32
    cstd.O_RDWR = 2 i32
    cstd.O_CREAT = 64 i32
    cstd.O_EXCL = 128 i32
    cstd.O_TRUNC = 512 i32
    cstd.O_APPEND = 1024 i32
    cstd.O_NONBLOCK = 2048 i32
    cstd.O_DIRECTORY = 65536 i32
    cstd.O_CLOEXEC = 524288 i32
    cstd.AT_FDCWD = -100 i32
    cstd.F_DUPFD = 0 i32
    cstd.F_GETFD = 1 i32
    cstd.F_SETFD = 2 i32
    cstd.F_GETFL = 3 i32
    cstd.F_SETFL = 4 i32
    cstd.FD_CLOEXEC = 1 i32
    cstd.S_IFMT = 61440 i32
    cstd.S_IFSOCK = 49152 i32
    cstd.S_IFLNK = 40960 i32
    cstd.S_IFREG = 32768 i32
    cstd.S_IFBLK = 24576 i32
    cstd.S_IFDIR = 16384 i32
    cstd.S_IFCHR = 8192 i32
    cstd.S_IFIFO = 4096 i32
    cstd.S_IRWXU = 448 i32
    cstd.S_IRUSR = 256 i32
    cstd.S_IWUSR = 128 i32
    cstd.S_IXUSR = 64 i32
    cstd.S_IRWXG = 56 i32
    cstd.S_IRWXO = 7 i32
    cstd.DT_UNKNOWN = 0 u8
    cstd.DT_FIFO = 1 u8
    cstd.DT_CHR = 2 u8
    cstd.DT_DIR = 4 u8
    cstd.DT_BLK = 6 u8
    cstd.DT_REG = 8 u8
    cstd.DT_LNK = 10 u8
    cstd.DT_SOCK = 12 u8
    cstd.AF_UNSPEC = 0 i32
    cstd.AF_UNIX = 1 i32
    cstd.AF_INET = 2 i32
    cstd.AF_INET6 = 10 i32
    cstd.SOCK_STREAM = 1 i32
    cstd.SOCK_DGRAM = 2 i32
    cstd.SOCK_RAW = 3 i32
    cstd.SOL_SOCKET = 1 i32
    cstd.SO_REUSEADDR = 2 i32
    cstd.SO_KEEPALIVE = 9 i32
    cstd.SO_RCVTIMEO = 20 i32
    cstd.SO_SNDTIMEO = 21 i32
    cstd.IPPROTO_TCP = 6 i32
    cstd.IPPROTO_UDP = 17 i32
    cstd.SHUT_RD = 0 i32
    cstd.SHUT_WR = 1 i32
    cstd.SHUT_RDWR = 2 i32
    cstd.POLLIN = 1 i16
    cstd.POLLOUT = 4 i16
    cstd.POLLERR = 8 i16
    cstd.POLLHUP = 16 i16
    cstd.POLLNVAL = 32 i16
    cstd.INADDR_ANY = 0 u32
    cstd.INADDR_LOOPBACK = 2130706433 u32
    cstd.AI_PASSIVE = 1 i32
    cstd.AI_CANONNAME = 2 i32
    cstd.AI_NUMERICHOST = 4 i32
    cstd.AI_NUMERICSERV = 1024 i32
    cstd.NI_NUMERICHOST = 1 i32
    cstd.NI_NUMERICSERV = 2 i32
    cstd.PTHREAD_CREATE_JOINABLE = 0 i32
    cstd.PTHREAD_CREATE_DETACHED = 1 i32
    cstd.PTHREAD_MUTEX_NORMAL = 0 i32
    cstd.PTHREAD_MUTEX_RECURSIVE = 1 i32
    cstd.RTLD_LAZY = 1 i32
    cstd.RTLD_NOW = 2 i32
    cstd.RTLD_GLOBAL = 256 i32
    cstd.RTLD_LOCAL = 0 i32
    cstd.PROT_NONE = 0 i32
    cstd.PROT_READ = 1 i32
    cstd.PROT_WRITE = 2 i32
    cstd.PROT_EXEC = 4 i32
    cstd.MAP_SHARED = 1 i32
    cstd.MAP_PRIVATE = 2 i32
    cstd.MAP_FIXED = 16 i32
    cstd.MAP_ANON = 32 i32
    cstd.MAP_ANONYMOUS = 32 i32
    cstd.WNOHANG = 1 i32
    cstd.WUNTRACED = 2 i32
    cstd.WCONTINUED = 8 i32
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
    PTHREAD_T_BYTES = 8 i32
    PTHREAD_MUTEX_BYTES = 40 i32
    PTHREAD_COND_BYTES = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a N
    declare b N
    t12 = array ""
    t13 = ref a
    t14 = ref a
    t15 = eq t13, t14
    t16 = array " "
    t17 = ref a
    t18 = ref b
    t19 = eq t17, t18
    t20 = array "\n"
    t21 = format "%s%s%s%s%s", t12, t15, t16, t19, t20
    call io.out(t21)
    free t21
    t22 = ref os.argv
    call operator.clean(t22)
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

