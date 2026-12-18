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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare q Query
    declare attr Query
    t12 = array "select"
    declare copy String
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = attr attr, 0 i32
    t15 = t14
    t16 = array "slots"
    declare copy String
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    t19 = attr attr, 1 i32
    t19 = t18
    t20 = array "id, label"
    declare copy String
    t21 = ref copy
    call operator=(t21, t20)
    t22 = load copy
    t23 = attr attr, 2 i32
    t23 = t22
    t24 = array "taken = 0"
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    t27 = attr attr, 3 i32
    t27 = t26
    t28 = array "id"
    declare copy String
    t29 = ref copy
    call operator=(t29, t28)
    t30 = load copy
    t31 = attr attr, 6 i32
    t31 = t30
    t32 = load attr
    q = t32
    t33 = array ""
    t34 = ref q
    t35 = call Query.sql(t34)
    declare sql.value String
    sql.value = t35
    t36 = ref sql.value
    t37 = call operator$(t36)
    t38 = array "\n"
    t39 = format "%s%s%s", t33, t37, t38
    call io.out(t39)
    free t39
    t40 = ref sql.value
    t41 = cast t40 to &Array<char>
    call operator.clean(t41)
    t42 = attr q, 7 i32
    t43 = ref t42
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = attr q, 6 i32
    t46 = ref t45
    t47 = cast t46 to &Array<char>
    call operator.clean(t47)
    t48 = attr q, 5 i32
    t49 = ref t48
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = attr q, 4 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = attr q, 3 i32
    t55 = ref t54
    t56 = cast t55 to &Array<char>
    call operator.clean(t56)
    t57 = attr q, 2 i32
    t58 = ref t57
    t59 = cast t58 to &Array<char>
    call operator.clean(t59)
    t60 = attr q, 1 i32
    t61 = ref t60
    t62 = cast t61 to &Array<char>
    call operator.clean(t62)
    t63 = attr q, 0 i32
    t64 = ref t63
    t65 = cast t64 to &Array<char>
    call operator.clean(t65)
    t66 = ref os.argv
    call operator.clean(t66)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare a Query
    declare attr Query
    t12 = array "insert"
    declare copy String
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = attr attr, 0 i32
    t15 = t14
    t16 = array "t"
    declare copy String
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    t19 = attr attr, 1 i32
    t19 = t18
    t20 = array "a, b"
    declare copy String
    t21 = ref copy
    call operator=(t21, t20)
    t22 = load copy
    t23 = attr attr, 2 i32
    t23 = t22
    t24 = array "(1, 2)"
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    t27 = attr attr, 4 i32
    t27 = t26
    t28 = load attr
    a = t28
    t29 = array ""
    t30 = ref a
    t31 = call Query.sql(t30)
    declare sql.value String
    sql.value = t31
    t32 = ref sql.value
    t33 = call operator$(t32)
    t34 = array "\n"
    t35 = format "%s%s%s", t29, t33, t34
    call io.out(t35)
    free t35
    t36 = ref sql.value
    t37 = cast t36 to &Array<char>
    call operator.clean(t37)
    declare b Query
    declare attr Query
    t38 = array "update"
    declare copy String
    t39 = ref copy
    call operator=(t39, t38)
    t40 = load copy
    t41 = attr attr, 0 i32
    t41 = t40
    t42 = array "t"
    declare copy String
    t43 = ref copy
    call operator=(t43, t42)
    t44 = load copy
    t45 = attr attr, 1 i32
    t45 = t44
    t46 = array "b = 9"
    declare copy String
    t47 = ref copy
    call operator=(t47, t46)
    t48 = load copy
    t49 = attr attr, 5 i32
    t49 = t48
    t50 = array "a = 1"
    declare copy String
    t51 = ref copy
    call operator=(t51, t50)
    t52 = load copy
    t53 = attr attr, 3 i32
    t53 = t52
    t54 = load attr
    b = t54
    t55 = array ""
    t56 = ref b
    t57 = call Query.sql(t56)
    declare sql.value String
    sql.value = t57
    t58 = ref sql.value
    t59 = call operator$(t58)
    t60 = array "\n"
    t61 = format "%s%s%s", t55, t59, t60
    call io.out(t61)
    free t61
    t62 = ref sql.value
    t63 = cast t62 to &Array<char>
    call operator.clean(t63)
    declare c Query
    declare attr Query
    t64 = array "delete"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 0 i32
    t67 = t66
    t68 = array "t"
    declare copy String
    t69 = ref copy
    call operator=(t69, t68)
    t70 = load copy
    t71 = attr attr, 1 i32
    t71 = t70
    t72 = array "a = 1"
    declare copy String
    t73 = ref copy
    call operator=(t73, t72)
    t74 = load copy
    t75 = attr attr, 3 i32
    t75 = t74
    t76 = load attr
    c = t76
    t77 = array ""
    t78 = ref c
    t79 = call Query.sql(t78)
    declare sql.value String
    sql.value = t79
    t80 = ref sql.value
    t81 = call operator$(t80)
    t82 = array "\n"
    t83 = format "%s%s%s", t77, t81, t82
    call io.out(t83)
    free t83
    t84 = ref sql.value
    t85 = cast t84 to &Array<char>
    call operator.clean(t85)
    declare d Query
    declare attr Query
    t86 = array "create"
    declare copy String
    t87 = ref copy
    call operator=(t87, t86)
    t88 = load copy
    t89 = attr attr, 0 i32
    t89 = t88
    t90 = array "t"
    declare copy String
    t91 = ref copy
    call operator=(t91, t90)
    t92 = load copy
    t93 = attr attr, 1 i32
    t93 = t92
    t94 = array "a integer, b integer"
    declare copy String
    t95 = ref copy
    call operator=(t95, t94)
    t96 = load copy
    t97 = attr attr, 7 i32
    t97 = t96
    t98 = load attr
    d = t98
    t99 = array ""
    t100 = ref d
    t101 = call Query.sql(t100)
    declare sql.value String
    sql.value = t101
    t102 = ref sql.value
    t103 = call operator$(t102)
    t104 = array "\n"
    t105 = format "%s%s%s", t99, t103, t104
    call io.out(t105)
    free t105
    t106 = ref sql.value
    t107 = cast t106 to &Array<char>
    call operator.clean(t107)
    t108 = attr d, 7 i32
    t109 = ref t108
    t110 = cast t109 to &Array<char>
    call operator.clean(t110)
    t111 = attr d, 6 i32
    t112 = ref t111
    t113 = cast t112 to &Array<char>
    call operator.clean(t113)
    t114 = attr d, 5 i32
    t115 = ref t114
    t116 = cast t115 to &Array<char>
    call operator.clean(t116)
    t117 = attr d, 4 i32
    t118 = ref t117
    t119 = cast t118 to &Array<char>
    call operator.clean(t119)
    t120 = attr d, 3 i32
    t121 = ref t120
    t122 = cast t121 to &Array<char>
    call operator.clean(t122)
    t123 = attr d, 2 i32
    t124 = ref t123
    t125 = cast t124 to &Array<char>
    call operator.clean(t125)
    t126 = attr d, 1 i32
    t127 = ref t126
    t128 = cast t127 to &Array<char>
    call operator.clean(t128)
    t129 = attr d, 0 i32
    t130 = ref t129
    t131 = cast t130 to &Array<char>
    call operator.clean(t131)
    t132 = attr c, 7 i32
    t133 = ref t132
    t134 = cast t133 to &Array<char>
    call operator.clean(t134)
    t135 = attr c, 6 i32
    t136 = ref t135
    t137 = cast t136 to &Array<char>
    call operator.clean(t137)
    t138 = attr c, 5 i32
    t139 = ref t138
    t140 = cast t139 to &Array<char>
    call operator.clean(t140)
    t141 = attr c, 4 i32
    t142 = ref t141
    t143 = cast t142 to &Array<char>
    call operator.clean(t143)
    t144 = attr c, 3 i32
    t145 = ref t144
    t146 = cast t145 to &Array<char>
    call operator.clean(t146)
    t147 = attr c, 2 i32
    t148 = ref t147
    t149 = cast t148 to &Array<char>
    call operator.clean(t149)
    t150 = attr c, 1 i32
    t151 = ref t150
    t152 = cast t151 to &Array<char>
    call operator.clean(t152)
    t153 = attr c, 0 i32
    t154 = ref t153
    t155 = cast t154 to &Array<char>
    call operator.clean(t155)
    t156 = attr b, 7 i32
    t157 = ref t156
    t158 = cast t157 to &Array<char>
    call operator.clean(t158)
    t159 = attr b, 6 i32
    t160 = ref t159
    t161 = cast t160 to &Array<char>
    call operator.clean(t161)
    t162 = attr b, 5 i32
    t163 = ref t162
    t164 = cast t163 to &Array<char>
    call operator.clean(t164)
    t165 = attr b, 4 i32
    t166 = ref t165
    t167 = cast t166 to &Array<char>
    call operator.clean(t167)
    t168 = attr b, 3 i32
    t169 = ref t168
    t170 = cast t169 to &Array<char>
    call operator.clean(t170)
    t171 = attr b, 2 i32
    t172 = ref t171
    t173 = cast t172 to &Array<char>
    call operator.clean(t173)
    t174 = attr b, 1 i32
    t175 = ref t174
    t176 = cast t175 to &Array<char>
    call operator.clean(t176)
    t177 = attr b, 0 i32
    t178 = ref t177
    t179 = cast t178 to &Array<char>
    call operator.clean(t179)
    t180 = attr a, 7 i32
    t181 = ref t180
    t182 = cast t181 to &Array<char>
    call operator.clean(t182)
    t183 = attr a, 6 i32
    t184 = ref t183
    t185 = cast t184 to &Array<char>
    call operator.clean(t185)
    t186 = attr a, 5 i32
    t187 = ref t186
    t188 = cast t187 to &Array<char>
    call operator.clean(t188)
    t189 = attr a, 4 i32
    t190 = ref t189
    t191 = cast t190 to &Array<char>
    call operator.clean(t191)
    t192 = attr a, 3 i32
    t193 = ref t192
    t194 = cast t193 to &Array<char>
    call operator.clean(t194)
    t195 = attr a, 2 i32
    t196 = ref t195
    t197 = cast t196 to &Array<char>
    call operator.clean(t197)
    t198 = attr a, 1 i32
    t199 = ref t198
    t200 = cast t199 to &Array<char>
    call operator.clean(t200)
    t201 = attr a, 0 i32
    t202 = ref t201
    t203 = cast t202 to &Array<char>
    call operator.clean(t203)
    t204 = ref os.argv
    call operator.clean(t204)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare q Query
    declare attr Query
    t12 = array "select"
    declare copy String
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = attr attr, 0 i32
    t15 = t14
    t16 = array "slots"
    declare copy String
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    t19 = attr attr, 1 i32
    t19 = t18
    t20 = load attr
    q = t20
    t21 = array ""
    t22 = ref q
    t23 = call Query.sql(t22)
    declare sql.value String
    sql.value = t23
    t24 = ref sql.value
    t25 = call operator$(t24)
    t26 = array "\n"
    t27 = format "%s%s%s", t21, t25, t26
    call io.out(t27)
    free t27
    t28 = ref sql.value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = attr q, 7 i32
    t31 = ref t30
    t32 = cast t31 to &Array<char>
    call operator.clean(t32)
    t33 = attr q, 6 i32
    t34 = ref t33
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    t36 = attr q, 5 i32
    t37 = ref t36
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    t39 = attr q, 4 i32
    t40 = ref t39
    t41 = cast t40 to &Array<char>
    call operator.clean(t41)
    t42 = attr q, 3 i32
    t43 = ref t42
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = attr q, 2 i32
    t46 = ref t45
    t47 = cast t46 to &Array<char>
    call operator.clean(t47)
    t48 = attr q, 1 i32
    t49 = ref t48
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = attr q, 0 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref os.argv
    call operator.clean(t54)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare q Query
    declare attr Query
    t12 = array "upsert"
    declare copy String
    t13 = ref copy
    call operator=(t13, t12)
    t14 = load copy
    t15 = attr attr, 0 i32
    t15 = t14
    t16 = array "t"
    declare copy String
    t17 = ref copy
    call operator=(t17, t16)
    t18 = load copy
    t19 = attr attr, 1 i32
    t19 = t18
    t20 = load attr
    q = t20
    t21 = array ""
    t22 = ref q
    t23 = call Query.sql(t22)
    declare sql.value String
    sql.value = t23
    t24 = attr sql.value, 1 i32
    t25 = load t24
    t26 = array "\n"
    t27 = format "%s%d%s", t21, t25, t26
    call io.out(t27)
    free t27
    t28 = ref sql.value
    t29 = cast t28 to &Array<char>
    call operator.clean(t29)
    t30 = attr q, 7 i32
    t31 = ref t30
    t32 = cast t31 to &Array<char>
    call operator.clean(t32)
    t33 = attr q, 6 i32
    t34 = ref t33
    t35 = cast t34 to &Array<char>
    call operator.clean(t35)
    t36 = attr q, 5 i32
    t37 = ref t36
    t38 = cast t37 to &Array<char>
    call operator.clean(t38)
    t39 = attr q, 4 i32
    t40 = ref t39
    t41 = cast t40 to &Array<char>
    call operator.clean(t41)
    t42 = attr q, 3 i32
    t43 = ref t42
    t44 = cast t43 to &Array<char>
    call operator.clean(t44)
    t45 = attr q, 2 i32
    t46 = ref t45
    t47 = cast t46 to &Array<char>
    call operator.clean(t47)
    t48 = attr q, 1 i32
    t49 = ref t48
    t50 = cast t49 to &Array<char>
    call operator.clean(t50)
    t51 = attr q, 0 i32
    t52 = ref t51
    t53 = cast t52 to &Array<char>
    call operator.clean(t53)
    t54 = ref os.argv
    call operator.clean(t54)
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
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare db Db
    t12 = call Db.create(0 i32)
    db = t12
    t13 = ref db
    t14 = array "agg-005.db"
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call Db.connect(t13, t16)
    declare connect.value Promise<i32>
    connect.value = t17
    t18 = attr connect.value, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 2 i32
    then t20:
        t21 = attr connect.value, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        declare _ &String
        t23 = attr t22, 0 i32
        _ = t23
        t24 = attr connect.value, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 2 i32
        then t26:
            t27 = attr connect.value, 1 i32
            t28 = cast t27 to &Promise<i32>.fail
            t29 = attr t28, 0 i32
            t30 = ref t29
            t31 = cast t30 to &Array<char>
            call operator.clean(t31)
        end
        t32 = ref os.argv
        call operator.clean(t32)
        return 1 i32
    elif:
        t33 = eq t19, 0 i32
    then t33:
        t34 = attr connect.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr connect.value, 1 i32
            t38 = cast t37 to &Promise<i32>.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        t42 = ref os.argv
        call operator.clean(t42)
        return 2 i32
    elif:
        t43 = eq t19, 1 i32
    then t43:
        t44 = attr connect.value, 1 i32
        t45 = cast t44 to &Promise<i32>.ok
        declare _ &i32
        t46 = attr t45, 0 i32
        _ = t46
    end
    t47 = attr connect.value, 0 i32
    t48 = load t47
    if:
        t49 = eq t48, 2 i32
    then t49:
        t50 = attr connect.value, 1 i32
        t51 = cast t50 to &Promise<i32>.fail
        t52 = attr t51, 0 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
    end
    t55 = ref db
    declare attr Query
    t56 = array "create"
    declare copy String
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = attr attr, 0 i32
    t59 = t58
    t60 = array "t"
    declare copy String
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = attr attr, 1 i32
    t63 = t62
    t64 = array "id integer primary key, n integer"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 7 i32
    t67 = t66
    t68 = load attr
    t69 = call Db.execute(t55, t68)
    declare execute.value Promise<Rows>
    execute.value = t69
    t70 = attr execute.value, 0 i32
    t71 = load t70
    if:
        t72 = eq t71, 2 i32
    then t72:
        t73 = attr execute.value, 1 i32
        t74 = cast t73 to &Promise<Rows>.fail
        declare _ &String
        t75 = attr t74, 0 i32
        _ = t75
        t76 = attr execute.value, 0 i32
        t77 = load t76
        if:
            t78 = eq t77, 1 i32
        then t78:
            t79 = attr execute.value, 1 i32
            t80 = cast t79 to &Promise<Rows>.ok
            t81 = attr t80, 0 i32
            t82 = ref t81
            call operator.clean(t82)
        elif:
            t83 = eq t77, 2 i32
        then t83:
            t84 = attr execute.value, 1 i32
            t85 = cast t84 to &Promise<Rows>.fail
            t86 = attr t85, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = ref os.argv
        call operator.clean(t89)
        return 3 i32
    elif:
        t90 = eq t71, 0 i32
    then t90:
        t91 = attr execute.value, 0 i32
        t92 = load t91
        if:
            t93 = eq t92, 1 i32
        then t93:
            t94 = attr execute.value, 1 i32
            t95 = cast t94 to &Promise<Rows>.ok
            t96 = attr t95, 0 i32
            t97 = ref t96
            call operator.clean(t97)
        elif:
            t98 = eq t92, 2 i32
        then t98:
            t99 = attr execute.value, 1 i32
            t100 = cast t99 to &Promise<Rows>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref os.argv
        call operator.clean(t104)
        return 4 i32
    elif:
        t105 = eq t71, 1 i32
    then t105:
        t106 = attr execute.value, 1 i32
        t107 = cast t106 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t108 = attr t107, 0 i32
        _ = t108
    end
    t109 = attr execute.value, 0 i32
    t110 = load t109
    if:
        t111 = eq t110, 1 i32
    then t111:
        t112 = attr execute.value, 1 i32
        t113 = cast t112 to &Promise<Rows>.ok
        t114 = attr t113, 0 i32
        t115 = ref t114
        call operator.clean(t115)
    elif:
        t116 = eq t110, 2 i32
    then t116:
        t117 = attr execute.value, 1 i32
        t118 = cast t117 to &Promise<Rows>.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    t122 = ref db
    declare attr Query
    t123 = array "insert"
    declare copy String
    t124 = ref copy
    call operator=(t124, t123)
    t125 = load copy
    t126 = attr attr, 0 i32
    t126 = t125
    t127 = array "t"
    declare copy String
    t128 = ref copy
    call operator=(t128, t127)
    t129 = load copy
    t130 = attr attr, 1 i32
    t130 = t129
    t131 = array "n"
    declare copy String
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = attr attr, 2 i32
    t134 = t133
    t135 = array "(10), (20)"
    declare copy String
    t136 = ref copy
    call operator=(t136, t135)
    t137 = load copy
    t138 = attr attr, 4 i32
    t138 = t137
    t139 = load attr
    t140 = call Db.execute(t122, t139)
    declare execute.value Promise<Rows>
    execute.value = t140
    t141 = attr execute.value, 0 i32
    t142 = load t141
    if:
        t143 = eq t142, 2 i32
    then t143:
        t144 = attr execute.value, 1 i32
        t145 = cast t144 to &Promise<Rows>.fail
        declare _ &String
        t146 = attr t145, 0 i32
        _ = t146
        t147 = attr execute.value, 0 i32
        t148 = load t147
        if:
            t149 = eq t148, 1 i32
        then t149:
            t150 = attr execute.value, 1 i32
            t151 = cast t150 to &Promise<Rows>.ok
            t152 = attr t151, 0 i32
            t153 = ref t152
            call operator.clean(t153)
        elif:
            t154 = eq t148, 2 i32
        then t154:
            t155 = attr execute.value, 1 i32
            t156 = cast t155 to &Promise<Rows>.fail
            t157 = attr t156, 0 i32
            t158 = ref t157
            t159 = cast t158 to &Array<char>
            call operator.clean(t159)
        end
        t160 = ref os.argv
        call operator.clean(t160)
        return 5 i32
    elif:
        t161 = eq t142, 0 i32
    then t161:
        t162 = attr execute.value, 0 i32
        t163 = load t162
        if:
            t164 = eq t163, 1 i32
        then t164:
            t165 = attr execute.value, 1 i32
            t166 = cast t165 to &Promise<Rows>.ok
            t167 = attr t166, 0 i32
            t168 = ref t167
            call operator.clean(t168)
        elif:
            t169 = eq t163, 2 i32
        then t169:
            t170 = attr execute.value, 1 i32
            t171 = cast t170 to &Promise<Rows>.fail
            t172 = attr t171, 0 i32
            t173 = ref t172
            t174 = cast t173 to &Array<char>
            call operator.clean(t174)
        end
        t175 = ref os.argv
        call operator.clean(t175)
        return 6 i32
    elif:
        t176 = eq t142, 1 i32
    then t176:
        t177 = attr execute.value, 1 i32
        t178 = cast t177 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t179 = attr t178, 0 i32
        _ = t179
    end
    t180 = attr execute.value, 0 i32
    t181 = load t180
    if:
        t182 = eq t181, 1 i32
    then t182:
        t183 = attr execute.value, 1 i32
        t184 = cast t183 to &Promise<Rows>.ok
        t185 = attr t184, 0 i32
        t186 = ref t185
        call operator.clean(t186)
    elif:
        t187 = eq t181, 2 i32
    then t187:
        t188 = attr execute.value, 1 i32
        t189 = cast t188 to &Promise<Rows>.fail
        t190 = attr t189, 0 i32
        t191 = ref t190
        t192 = cast t191 to &Array<char>
        call operator.clean(t192)
    end
    t193 = ref db
    declare attr Query
    t194 = array "select"
    declare copy String
    t195 = ref copy
    call operator=(t195, t194)
    t196 = load copy
    t197 = attr attr, 0 i32
    t197 = t196
    t198 = array "t"
    declare copy String
    t199 = ref copy
    call operator=(t199, t198)
    t200 = load copy
    t201 = attr attr, 1 i32
    t201 = t200
    t202 = array "n"
    declare copy String
    t203 = ref copy
    call operator=(t203, t202)
    t204 = load copy
    t205 = attr attr, 2 i32
    t205 = t204
    t206 = array "n"
    declare copy String
    t207 = ref copy
    call operator=(t207, t206)
    t208 = load copy
    t209 = attr attr, 6 i32
    t209 = t208
    t210 = load attr
    t211 = call Db.execute(t193, t210)
    declare execute.value Promise<Rows>
    execute.value = t211
    t212 = attr execute.value, 0 i32
    t213 = load t212
    if:
        t214 = eq t213, 2 i32
    then t214:
        t215 = attr execute.value, 1 i32
        t216 = cast t215 to &Promise<Rows>.fail
        declare _ &String
        t217 = attr t216, 0 i32
        _ = t217
        t218 = attr execute.value, 0 i32
        t219 = load t218
        if:
            t220 = eq t219, 1 i32
        then t220:
            t221 = attr execute.value, 1 i32
            t222 = cast t221 to &Promise<Rows>.ok
            t223 = attr t222, 0 i32
            t224 = ref t223
            call operator.clean(t224)
        elif:
            t225 = eq t219, 2 i32
        then t225:
            t226 = attr execute.value, 1 i32
            t227 = cast t226 to &Promise<Rows>.fail
            t228 = attr t227, 0 i32
            t229 = ref t228
            t230 = cast t229 to &Array<char>
            call operator.clean(t230)
        end
        t231 = ref os.argv
        call operator.clean(t231)
        return 7 i32
    elif:
        t232 = eq t213, 0 i32
    then t232:
        t233 = attr execute.value, 0 i32
        t234 = load t233
        if:
            t235 = eq t234, 1 i32
        then t235:
            t236 = attr execute.value, 1 i32
            t237 = cast t236 to &Promise<Rows>.ok
            t238 = attr t237, 0 i32
            t239 = ref t238
            call operator.clean(t239)
        elif:
            t240 = eq t234, 2 i32
        then t240:
            t241 = attr execute.value, 1 i32
            t242 = cast t241 to &Promise<Rows>.fail
            t243 = attr t242, 0 i32
            t244 = ref t243
            t245 = cast t244 to &Array<char>
            call operator.clean(t245)
        end
        t246 = ref os.argv
        call operator.clean(t246)
        return 8 i32
    elif:
        t247 = eq t213, 1 i32
    then t247:
        t248 = attr execute.value, 1 i32
        t249 = cast t248 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t250 = attr t249, 0 i32
        rows = t250
        t251 = array ""
        t252 = load rows
        t253 = ref t252
        t254 = call Array<Strings>.size(t253)
        t255 = array "\n"
        t256 = format "%s%d%s", t251, t254, t255
        call io.out(t256)
        free t256
        t257 = array ""
        t258 = load rows
        t259 = ref t258
        t260 = call operator[](t259, 0 i32)
        t261 = load t260
        t262 = ref t260
        t263 = call operator[](t262, 0 i32)
        t264 = load t263
        t265 = ref t263
        t266 = call operator$(t265)
        t267 = array "\n"
        t268 = format "%s%s%s", t257, t266, t267
        call io.out(t268)
        free t268
        t269 = array ""
        t270 = load rows
        t271 = ref t270
        t272 = call operator[](t271, 1 i32)
        t273 = load t272
        t274 = ref t272
        t275 = call operator[](t274, 0 i32)
        t276 = load t275
        t277 = ref t275
        t278 = call operator$(t277)
        t279 = array "\n"
        t280 = format "%s%s%s", t269, t278, t279
        call io.out(t280)
        free t280
    end
    t281 = attr execute.value, 0 i32
    t282 = load t281
    if:
        t283 = eq t282, 1 i32
    then t283:
        t284 = attr execute.value, 1 i32
        t285 = cast t284 to &Promise<Rows>.ok
        t286 = attr t285, 0 i32
        t287 = ref t286
        call operator.clean(t287)
    elif:
        t288 = eq t282, 2 i32
    then t288:
        t289 = attr execute.value, 1 i32
        t290 = cast t289 to &Promise<Rows>.fail
        t291 = attr t290, 0 i32
        t292 = ref t291
        t293 = cast t292 to &Array<char>
        call operator.clean(t293)
    end
    t294 = ref db
    t295 = call Db.shutdown(t294)
    declare shutdown.value Promise<i32>
    shutdown.value = t295
    t296 = attr shutdown.value, 0 i32
    t297 = load t296
    if:
        t298 = eq t297, 2 i32
    then t298:
        t299 = attr shutdown.value, 1 i32
        t300 = cast t299 to &Promise<i32>.fail
        t301 = attr t300, 0 i32
        t302 = ref t301
        t303 = cast t302 to &Array<char>
        call operator.clean(t303)
    end
    t304 = ref os.argv
    call operator.clean(t304)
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
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare db Db
    t12 = call Db.create(0 i32)
    db = t12
    t13 = ref db
    t14 = array "agg-006.db"
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call Db.connect(t13, t16)
    declare connect.value Promise<i32>
    connect.value = t17
    t18 = attr connect.value, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 2 i32
    then t20:
        t21 = attr connect.value, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        declare _ &String
        t23 = attr t22, 0 i32
        _ = t23
        t24 = attr connect.value, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 2 i32
        then t26:
            t27 = attr connect.value, 1 i32
            t28 = cast t27 to &Promise<i32>.fail
            t29 = attr t28, 0 i32
            t30 = ref t29
            t31 = cast t30 to &Array<char>
            call operator.clean(t31)
        end
        t32 = ref os.argv
        call operator.clean(t32)
        return 1 i32
    elif:
        t33 = eq t19, 0 i32
    then t33:
        t34 = attr connect.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr connect.value, 1 i32
            t38 = cast t37 to &Promise<i32>.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        t42 = ref os.argv
        call operator.clean(t42)
        return 2 i32
    elif:
        t43 = eq t19, 1 i32
    then t43:
        t44 = attr connect.value, 1 i32
        t45 = cast t44 to &Promise<i32>.ok
        declare _ &i32
        t46 = attr t45, 0 i32
        _ = t46
    end
    t47 = attr connect.value, 0 i32
    t48 = load t47
    if:
        t49 = eq t48, 2 i32
    then t49:
        t50 = attr connect.value, 1 i32
        t51 = cast t50 to &Promise<i32>.fail
        t52 = attr t51, 0 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
    end
    t55 = ref db
    declare attr Query
    t56 = array "create"
    declare copy String
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = attr attr, 0 i32
    t59 = t58
    t60 = array "t"
    declare copy String
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = attr attr, 1 i32
    t63 = t62
    t64 = array "id integer primary key, n integer"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 7 i32
    t67 = t66
    t68 = load attr
    t69 = call Db.execute(t55, t68)
    declare execute.value Promise<Rows>
    execute.value = t69
    t70 = attr execute.value, 0 i32
    t71 = load t70
    if:
        t72 = eq t71, 2 i32
    then t72:
        t73 = attr execute.value, 1 i32
        t74 = cast t73 to &Promise<Rows>.fail
        declare _ &String
        t75 = attr t74, 0 i32
        _ = t75
        t76 = attr execute.value, 0 i32
        t77 = load t76
        if:
            t78 = eq t77, 1 i32
        then t78:
            t79 = attr execute.value, 1 i32
            t80 = cast t79 to &Promise<Rows>.ok
            t81 = attr t80, 0 i32
            t82 = ref t81
            call operator.clean(t82)
        elif:
            t83 = eq t77, 2 i32
        then t83:
            t84 = attr execute.value, 1 i32
            t85 = cast t84 to &Promise<Rows>.fail
            t86 = attr t85, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = ref os.argv
        call operator.clean(t89)
        return 3 i32
    elif:
        t90 = eq t71, 0 i32
    then t90:
        t91 = attr execute.value, 0 i32
        t92 = load t91
        if:
            t93 = eq t92, 1 i32
        then t93:
            t94 = attr execute.value, 1 i32
            t95 = cast t94 to &Promise<Rows>.ok
            t96 = attr t95, 0 i32
            t97 = ref t96
            call operator.clean(t97)
        elif:
            t98 = eq t92, 2 i32
        then t98:
            t99 = attr execute.value, 1 i32
            t100 = cast t99 to &Promise<Rows>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref os.argv
        call operator.clean(t104)
        return 4 i32
    elif:
        t105 = eq t71, 1 i32
    then t105:
        t106 = attr execute.value, 1 i32
        t107 = cast t106 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t108 = attr t107, 0 i32
        _ = t108
    end
    t109 = attr execute.value, 0 i32
    t110 = load t109
    if:
        t111 = eq t110, 1 i32
    then t111:
        t112 = attr execute.value, 1 i32
        t113 = cast t112 to &Promise<Rows>.ok
        t114 = attr t113, 0 i32
        t115 = ref t114
        call operator.clean(t115)
    elif:
        t116 = eq t110, 2 i32
    then t116:
        t117 = attr execute.value, 1 i32
        t118 = cast t117 to &Promise<Rows>.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    t122 = ref db
    declare attr Query
    t123 = array "insert"
    declare copy String
    t124 = ref copy
    call operator=(t124, t123)
    t125 = load copy
    t126 = attr attr, 0 i32
    t126 = t125
    t127 = array "t"
    declare copy String
    t128 = ref copy
    call operator=(t128, t127)
    t129 = load copy
    t130 = attr attr, 1 i32
    t130 = t129
    t131 = array "id, n"
    declare copy String
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = attr attr, 2 i32
    t134 = t133
    t135 = array "(1, 5)"
    declare copy String
    t136 = ref copy
    call operator=(t136, t135)
    t137 = load copy
    t138 = attr attr, 4 i32
    t138 = t137
    t139 = load attr
    t140 = call Db.execute(t122, t139)
    declare execute.value Promise<Rows>
    execute.value = t140
    t141 = attr execute.value, 0 i32
    t142 = load t141
    if:
        t143 = eq t142, 2 i32
    then t143:
        t144 = attr execute.value, 1 i32
        t145 = cast t144 to &Promise<Rows>.fail
        declare _ &String
        t146 = attr t145, 0 i32
        _ = t146
        t147 = attr execute.value, 0 i32
        t148 = load t147
        if:
            t149 = eq t148, 1 i32
        then t149:
            t150 = attr execute.value, 1 i32
            t151 = cast t150 to &Promise<Rows>.ok
            t152 = attr t151, 0 i32
            t153 = ref t152
            call operator.clean(t153)
        elif:
            t154 = eq t148, 2 i32
        then t154:
            t155 = attr execute.value, 1 i32
            t156 = cast t155 to &Promise<Rows>.fail
            t157 = attr t156, 0 i32
            t158 = ref t157
            t159 = cast t158 to &Array<char>
            call operator.clean(t159)
        end
        t160 = ref os.argv
        call operator.clean(t160)
        return 5 i32
    elif:
        t161 = eq t142, 0 i32
    then t161:
        t162 = attr execute.value, 0 i32
        t163 = load t162
        if:
            t164 = eq t163, 1 i32
        then t164:
            t165 = attr execute.value, 1 i32
            t166 = cast t165 to &Promise<Rows>.ok
            t167 = attr t166, 0 i32
            t168 = ref t167
            call operator.clean(t168)
        elif:
            t169 = eq t163, 2 i32
        then t169:
            t170 = attr execute.value, 1 i32
            t171 = cast t170 to &Promise<Rows>.fail
            t172 = attr t171, 0 i32
            t173 = ref t172
            t174 = cast t173 to &Array<char>
            call operator.clean(t174)
        end
        t175 = ref os.argv
        call operator.clean(t175)
        return 6 i32
    elif:
        t176 = eq t142, 1 i32
    then t176:
        t177 = attr execute.value, 1 i32
        t178 = cast t177 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t179 = attr t178, 0 i32
        _ = t179
    end
    t180 = attr execute.value, 0 i32
    t181 = load t180
    if:
        t182 = eq t181, 1 i32
    then t182:
        t183 = attr execute.value, 1 i32
        t184 = cast t183 to &Promise<Rows>.ok
        t185 = attr t184, 0 i32
        t186 = ref t185
        call operator.clean(t186)
    elif:
        t187 = eq t181, 2 i32
    then t187:
        t188 = attr execute.value, 1 i32
        t189 = cast t188 to &Promise<Rows>.fail
        t190 = attr t189, 0 i32
        t191 = ref t190
        t192 = cast t191 to &Array<char>
        call operator.clean(t192)
    end
    t193 = ref db
    declare attr Query
    t194 = array "update"
    declare copy String
    t195 = ref copy
    call operator=(t195, t194)
    t196 = load copy
    t197 = attr attr, 0 i32
    t197 = t196
    t198 = array "t"
    declare copy String
    t199 = ref copy
    call operator=(t199, t198)
    t200 = load copy
    t201 = attr attr, 1 i32
    t201 = t200
    t202 = array "n = 99"
    declare copy String
    t203 = ref copy
    call operator=(t203, t202)
    t204 = load copy
    t205 = attr attr, 5 i32
    t205 = t204
    t206 = array "id = 1"
    declare copy String
    t207 = ref copy
    call operator=(t207, t206)
    t208 = load copy
    t209 = attr attr, 3 i32
    t209 = t208
    t210 = load attr
    t211 = call Db.execute(t193, t210)
    declare execute.value Promise<Rows>
    execute.value = t211
    t212 = attr execute.value, 0 i32
    t213 = load t212
    if:
        t214 = eq t213, 2 i32
    then t214:
        t215 = attr execute.value, 1 i32
        t216 = cast t215 to &Promise<Rows>.fail
        declare _ &String
        t217 = attr t216, 0 i32
        _ = t217
        t218 = attr execute.value, 0 i32
        t219 = load t218
        if:
            t220 = eq t219, 1 i32
        then t220:
            t221 = attr execute.value, 1 i32
            t222 = cast t221 to &Promise<Rows>.ok
            t223 = attr t222, 0 i32
            t224 = ref t223
            call operator.clean(t224)
        elif:
            t225 = eq t219, 2 i32
        then t225:
            t226 = attr execute.value, 1 i32
            t227 = cast t226 to &Promise<Rows>.fail
            t228 = attr t227, 0 i32
            t229 = ref t228
            t230 = cast t229 to &Array<char>
            call operator.clean(t230)
        end
        t231 = ref os.argv
        call operator.clean(t231)
        return 7 i32
    elif:
        t232 = eq t213, 0 i32
    then t232:
        t233 = attr execute.value, 0 i32
        t234 = load t233
        if:
            t235 = eq t234, 1 i32
        then t235:
            t236 = attr execute.value, 1 i32
            t237 = cast t236 to &Promise<Rows>.ok
            t238 = attr t237, 0 i32
            t239 = ref t238
            call operator.clean(t239)
        elif:
            t240 = eq t234, 2 i32
        then t240:
            t241 = attr execute.value, 1 i32
            t242 = cast t241 to &Promise<Rows>.fail
            t243 = attr t242, 0 i32
            t244 = ref t243
            t245 = cast t244 to &Array<char>
            call operator.clean(t245)
        end
        t246 = ref os.argv
        call operator.clean(t246)
        return 8 i32
    elif:
        t247 = eq t213, 1 i32
    then t247:
        t248 = attr execute.value, 1 i32
        t249 = cast t248 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t250 = attr t249, 0 i32
        _ = t250
    end
    t251 = attr execute.value, 0 i32
    t252 = load t251
    if:
        t253 = eq t252, 1 i32
    then t253:
        t254 = attr execute.value, 1 i32
        t255 = cast t254 to &Promise<Rows>.ok
        t256 = attr t255, 0 i32
        t257 = ref t256
        call operator.clean(t257)
    elif:
        t258 = eq t252, 2 i32
    then t258:
        t259 = attr execute.value, 1 i32
        t260 = cast t259 to &Promise<Rows>.fail
        t261 = attr t260, 0 i32
        t262 = ref t261
        t263 = cast t262 to &Array<char>
        call operator.clean(t263)
    end
    t264 = ref db
    declare attr Query
    t265 = array "select"
    declare copy String
    t266 = ref copy
    call operator=(t266, t265)
    t267 = load copy
    t268 = attr attr, 0 i32
    t268 = t267
    t269 = array "t"
    declare copy String
    t270 = ref copy
    call operator=(t270, t269)
    t271 = load copy
    t272 = attr attr, 1 i32
    t272 = t271
    t273 = array "n"
    declare copy String
    t274 = ref copy
    call operator=(t274, t273)
    t275 = load copy
    t276 = attr attr, 2 i32
    t276 = t275
    t277 = array "id = 1"
    declare copy String
    t278 = ref copy
    call operator=(t278, t277)
    t279 = load copy
    t280 = attr attr, 3 i32
    t280 = t279
    t281 = load attr
    t282 = call Db.execute(t264, t281)
    declare execute.value Promise<Rows>
    execute.value = t282
    t283 = attr execute.value, 0 i32
    t284 = load t283
    if:
        t285 = eq t284, 2 i32
    then t285:
        t286 = attr execute.value, 1 i32
        t287 = cast t286 to &Promise<Rows>.fail
        declare _ &String
        t288 = attr t287, 0 i32
        _ = t288
        t289 = attr execute.value, 0 i32
        t290 = load t289
        if:
            t291 = eq t290, 1 i32
        then t291:
            t292 = attr execute.value, 1 i32
            t293 = cast t292 to &Promise<Rows>.ok
            t294 = attr t293, 0 i32
            t295 = ref t294
            call operator.clean(t295)
        elif:
            t296 = eq t290, 2 i32
        then t296:
            t297 = attr execute.value, 1 i32
            t298 = cast t297 to &Promise<Rows>.fail
            t299 = attr t298, 0 i32
            t300 = ref t299
            t301 = cast t300 to &Array<char>
            call operator.clean(t301)
        end
        t302 = ref os.argv
        call operator.clean(t302)
        return 9 i32
    elif:
        t303 = eq t284, 0 i32
    then t303:
        t304 = attr execute.value, 0 i32
        t305 = load t304
        if:
            t306 = eq t305, 1 i32
        then t306:
            t307 = attr execute.value, 1 i32
            t308 = cast t307 to &Promise<Rows>.ok
            t309 = attr t308, 0 i32
            t310 = ref t309
            call operator.clean(t310)
        elif:
            t311 = eq t305, 2 i32
        then t311:
            t312 = attr execute.value, 1 i32
            t313 = cast t312 to &Promise<Rows>.fail
            t314 = attr t313, 0 i32
            t315 = ref t314
            t316 = cast t315 to &Array<char>
            call operator.clean(t316)
        end
        t317 = ref os.argv
        call operator.clean(t317)
        return 10 i32
    elif:
        t318 = eq t284, 1 i32
    then t318:
        t319 = attr execute.value, 1 i32
        t320 = cast t319 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t321 = attr t320, 0 i32
        rows = t321
        t322 = array ""
        t323 = load rows
        t324 = ref t323
        t325 = call operator[](t324, 0 i32)
        t326 = load t325
        t327 = ref t325
        t328 = call operator[](t327, 0 i32)
        t329 = load t328
        t330 = ref t328
        t331 = call operator$(t330)
        t332 = array "\n"
        t333 = format "%s%s%s", t322, t331, t332
        call io.out(t333)
        free t333
    end
    t334 = attr execute.value, 0 i32
    t335 = load t334
    if:
        t336 = eq t335, 1 i32
    then t336:
        t337 = attr execute.value, 1 i32
        t338 = cast t337 to &Promise<Rows>.ok
        t339 = attr t338, 0 i32
        t340 = ref t339
        call operator.clean(t340)
    elif:
        t341 = eq t335, 2 i32
    then t341:
        t342 = attr execute.value, 1 i32
        t343 = cast t342 to &Promise<Rows>.fail
        t344 = attr t343, 0 i32
        t345 = ref t344
        t346 = cast t345 to &Array<char>
        call operator.clean(t346)
    end
    t347 = ref db
    t348 = call Db.shutdown(t347)
    declare shutdown.value Promise<i32>
    shutdown.value = t348
    t349 = attr shutdown.value, 0 i32
    t350 = load t349
    if:
        t351 = eq t350, 2 i32
    then t351:
        t352 = attr shutdown.value, 1 i32
        t353 = cast t352 to &Promise<i32>.fail
        t354 = attr t353, 0 i32
        t355 = ref t354
        t356 = cast t355 to &Array<char>
        call operator.clean(t356)
    end
    t357 = ref os.argv
    call operator.clean(t357)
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
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare db Db
    t12 = call Db.create(0 i32)
    db = t12
    t13 = ref db
    t14 = array "agg-007.db"
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call Db.connect(t13, t16)
    declare connect.value Promise<i32>
    connect.value = t17
    t18 = attr connect.value, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 2 i32
    then t20:
        t21 = attr connect.value, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        declare _ &String
        t23 = attr t22, 0 i32
        _ = t23
        t24 = attr connect.value, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 2 i32
        then t26:
            t27 = attr connect.value, 1 i32
            t28 = cast t27 to &Promise<i32>.fail
            t29 = attr t28, 0 i32
            t30 = ref t29
            t31 = cast t30 to &Array<char>
            call operator.clean(t31)
        end
        t32 = ref os.argv
        call operator.clean(t32)
        return 1 i32
    elif:
        t33 = eq t19, 0 i32
    then t33:
        t34 = attr connect.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr connect.value, 1 i32
            t38 = cast t37 to &Promise<i32>.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        t42 = ref os.argv
        call operator.clean(t42)
        return 2 i32
    elif:
        t43 = eq t19, 1 i32
    then t43:
        t44 = attr connect.value, 1 i32
        t45 = cast t44 to &Promise<i32>.ok
        declare _ &i32
        t46 = attr t45, 0 i32
        _ = t46
    end
    t47 = attr connect.value, 0 i32
    t48 = load t47
    if:
        t49 = eq t48, 2 i32
    then t49:
        t50 = attr connect.value, 1 i32
        t51 = cast t50 to &Promise<i32>.fail
        t52 = attr t51, 0 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
    end
    t55 = ref db
    declare attr Query
    t56 = array "create"
    declare copy String
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = attr attr, 0 i32
    t59 = t58
    t60 = array "t"
    declare copy String
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = attr attr, 1 i32
    t63 = t62
    t64 = array "id integer primary key"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 7 i32
    t67 = t66
    t68 = load attr
    t69 = call Db.execute(t55, t68)
    declare execute.value Promise<Rows>
    execute.value = t69
    t70 = attr execute.value, 0 i32
    t71 = load t70
    if:
        t72 = eq t71, 2 i32
    then t72:
        t73 = attr execute.value, 1 i32
        t74 = cast t73 to &Promise<Rows>.fail
        declare _ &String
        t75 = attr t74, 0 i32
        _ = t75
        t76 = attr execute.value, 0 i32
        t77 = load t76
        if:
            t78 = eq t77, 1 i32
        then t78:
            t79 = attr execute.value, 1 i32
            t80 = cast t79 to &Promise<Rows>.ok
            t81 = attr t80, 0 i32
            t82 = ref t81
            call operator.clean(t82)
        elif:
            t83 = eq t77, 2 i32
        then t83:
            t84 = attr execute.value, 1 i32
            t85 = cast t84 to &Promise<Rows>.fail
            t86 = attr t85, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = ref os.argv
        call operator.clean(t89)
        return 3 i32
    elif:
        t90 = eq t71, 0 i32
    then t90:
        t91 = attr execute.value, 0 i32
        t92 = load t91
        if:
            t93 = eq t92, 1 i32
        then t93:
            t94 = attr execute.value, 1 i32
            t95 = cast t94 to &Promise<Rows>.ok
            t96 = attr t95, 0 i32
            t97 = ref t96
            call operator.clean(t97)
        elif:
            t98 = eq t92, 2 i32
        then t98:
            t99 = attr execute.value, 1 i32
            t100 = cast t99 to &Promise<Rows>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref os.argv
        call operator.clean(t104)
        return 4 i32
    elif:
        t105 = eq t71, 1 i32
    then t105:
        t106 = attr execute.value, 1 i32
        t107 = cast t106 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t108 = attr t107, 0 i32
        _ = t108
    end
    t109 = attr execute.value, 0 i32
    t110 = load t109
    if:
        t111 = eq t110, 1 i32
    then t111:
        t112 = attr execute.value, 1 i32
        t113 = cast t112 to &Promise<Rows>.ok
        t114 = attr t113, 0 i32
        t115 = ref t114
        call operator.clean(t115)
    elif:
        t116 = eq t110, 2 i32
    then t116:
        t117 = attr execute.value, 1 i32
        t118 = cast t117 to &Promise<Rows>.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    t122 = ref db
    declare attr Query
    t123 = array "insert"
    declare copy String
    t124 = ref copy
    call operator=(t124, t123)
    t125 = load copy
    t126 = attr attr, 0 i32
    t126 = t125
    t127 = array "t"
    declare copy String
    t128 = ref copy
    call operator=(t128, t127)
    t129 = load copy
    t130 = attr attr, 1 i32
    t130 = t129
    t131 = array "id"
    declare copy String
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = attr attr, 2 i32
    t134 = t133
    t135 = array "(1), (2)"
    declare copy String
    t136 = ref copy
    call operator=(t136, t135)
    t137 = load copy
    t138 = attr attr, 4 i32
    t138 = t137
    t139 = load attr
    t140 = call Db.execute(t122, t139)
    declare execute.value Promise<Rows>
    execute.value = t140
    t141 = attr execute.value, 0 i32
    t142 = load t141
    if:
        t143 = eq t142, 2 i32
    then t143:
        t144 = attr execute.value, 1 i32
        t145 = cast t144 to &Promise<Rows>.fail
        declare _ &String
        t146 = attr t145, 0 i32
        _ = t146
        t147 = attr execute.value, 0 i32
        t148 = load t147
        if:
            t149 = eq t148, 1 i32
        then t149:
            t150 = attr execute.value, 1 i32
            t151 = cast t150 to &Promise<Rows>.ok
            t152 = attr t151, 0 i32
            t153 = ref t152
            call operator.clean(t153)
        elif:
            t154 = eq t148, 2 i32
        then t154:
            t155 = attr execute.value, 1 i32
            t156 = cast t155 to &Promise<Rows>.fail
            t157 = attr t156, 0 i32
            t158 = ref t157
            t159 = cast t158 to &Array<char>
            call operator.clean(t159)
        end
        t160 = ref os.argv
        call operator.clean(t160)
        return 5 i32
    elif:
        t161 = eq t142, 0 i32
    then t161:
        t162 = attr execute.value, 0 i32
        t163 = load t162
        if:
            t164 = eq t163, 1 i32
        then t164:
            t165 = attr execute.value, 1 i32
            t166 = cast t165 to &Promise<Rows>.ok
            t167 = attr t166, 0 i32
            t168 = ref t167
            call operator.clean(t168)
        elif:
            t169 = eq t163, 2 i32
        then t169:
            t170 = attr execute.value, 1 i32
            t171 = cast t170 to &Promise<Rows>.fail
            t172 = attr t171, 0 i32
            t173 = ref t172
            t174 = cast t173 to &Array<char>
            call operator.clean(t174)
        end
        t175 = ref os.argv
        call operator.clean(t175)
        return 6 i32
    elif:
        t176 = eq t142, 1 i32
    then t176:
        t177 = attr execute.value, 1 i32
        t178 = cast t177 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t179 = attr t178, 0 i32
        _ = t179
    end
    t180 = attr execute.value, 0 i32
    t181 = load t180
    if:
        t182 = eq t181, 1 i32
    then t182:
        t183 = attr execute.value, 1 i32
        t184 = cast t183 to &Promise<Rows>.ok
        t185 = attr t184, 0 i32
        t186 = ref t185
        call operator.clean(t186)
    elif:
        t187 = eq t181, 2 i32
    then t187:
        t188 = attr execute.value, 1 i32
        t189 = cast t188 to &Promise<Rows>.fail
        t190 = attr t189, 0 i32
        t191 = ref t190
        t192 = cast t191 to &Array<char>
        call operator.clean(t192)
    end
    t193 = ref db
    declare attr Query
    t194 = array "delete"
    declare copy String
    t195 = ref copy
    call operator=(t195, t194)
    t196 = load copy
    t197 = attr attr, 0 i32
    t197 = t196
    t198 = array "t"
    declare copy String
    t199 = ref copy
    call operator=(t199, t198)
    t200 = load copy
    t201 = attr attr, 1 i32
    t201 = t200
    t202 = array "id > 0"
    declare copy String
    t203 = ref copy
    call operator=(t203, t202)
    t204 = load copy
    t205 = attr attr, 3 i32
    t205 = t204
    t206 = load attr
    t207 = call Db.execute(t193, t206)
    declare execute.value Promise<Rows>
    execute.value = t207
    t208 = attr execute.value, 0 i32
    t209 = load t208
    if:
        t210 = eq t209, 2 i32
    then t210:
        t211 = attr execute.value, 1 i32
        t212 = cast t211 to &Promise<Rows>.fail
        declare _ &String
        t213 = attr t212, 0 i32
        _ = t213
        t214 = attr execute.value, 0 i32
        t215 = load t214
        if:
            t216 = eq t215, 1 i32
        then t216:
            t217 = attr execute.value, 1 i32
            t218 = cast t217 to &Promise<Rows>.ok
            t219 = attr t218, 0 i32
            t220 = ref t219
            call operator.clean(t220)
        elif:
            t221 = eq t215, 2 i32
        then t221:
            t222 = attr execute.value, 1 i32
            t223 = cast t222 to &Promise<Rows>.fail
            t224 = attr t223, 0 i32
            t225 = ref t224
            t226 = cast t225 to &Array<char>
            call operator.clean(t226)
        end
        t227 = ref os.argv
        call operator.clean(t227)
        return 7 i32
    elif:
        t228 = eq t209, 0 i32
    then t228:
        t229 = attr execute.value, 0 i32
        t230 = load t229
        if:
            t231 = eq t230, 1 i32
        then t231:
            t232 = attr execute.value, 1 i32
            t233 = cast t232 to &Promise<Rows>.ok
            t234 = attr t233, 0 i32
            t235 = ref t234
            call operator.clean(t235)
        elif:
            t236 = eq t230, 2 i32
        then t236:
            t237 = attr execute.value, 1 i32
            t238 = cast t237 to &Promise<Rows>.fail
            t239 = attr t238, 0 i32
            t240 = ref t239
            t241 = cast t240 to &Array<char>
            call operator.clean(t241)
        end
        t242 = ref os.argv
        call operator.clean(t242)
        return 8 i32
    elif:
        t243 = eq t209, 1 i32
    then t243:
        t244 = attr execute.value, 1 i32
        t245 = cast t244 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t246 = attr t245, 0 i32
        _ = t246
    end
    t247 = attr execute.value, 0 i32
    t248 = load t247
    if:
        t249 = eq t248, 1 i32
    then t249:
        t250 = attr execute.value, 1 i32
        t251 = cast t250 to &Promise<Rows>.ok
        t252 = attr t251, 0 i32
        t253 = ref t252
        call operator.clean(t253)
    elif:
        t254 = eq t248, 2 i32
    then t254:
        t255 = attr execute.value, 1 i32
        t256 = cast t255 to &Promise<Rows>.fail
        t257 = attr t256, 0 i32
        t258 = ref t257
        t259 = cast t258 to &Array<char>
        call operator.clean(t259)
    end
    t260 = ref db
    declare attr Query
    t261 = array "select"
    declare copy String
    t262 = ref copy
    call operator=(t262, t261)
    t263 = load copy
    t264 = attr attr, 0 i32
    t264 = t263
    t265 = array "t"
    declare copy String
    t266 = ref copy
    call operator=(t266, t265)
    t267 = load copy
    t268 = attr attr, 1 i32
    t268 = t267
    t269 = array "id"
    declare copy String
    t270 = ref copy
    call operator=(t270, t269)
    t271 = load copy
    t272 = attr attr, 2 i32
    t272 = t271
    t273 = load attr
    t274 = call Db.execute(t260, t273)
    declare execute.value Promise<Rows>
    execute.value = t274
    t275 = attr execute.value, 0 i32
    t276 = load t275
    if:
        t277 = eq t276, 2 i32
    then t277:
        t278 = attr execute.value, 1 i32
        t279 = cast t278 to &Promise<Rows>.fail
        declare _ &String
        t280 = attr t279, 0 i32
        _ = t280
        t281 = attr execute.value, 0 i32
        t282 = load t281
        if:
            t283 = eq t282, 1 i32
        then t283:
            t284 = attr execute.value, 1 i32
            t285 = cast t284 to &Promise<Rows>.ok
            t286 = attr t285, 0 i32
            t287 = ref t286
            call operator.clean(t287)
        elif:
            t288 = eq t282, 2 i32
        then t288:
            t289 = attr execute.value, 1 i32
            t290 = cast t289 to &Promise<Rows>.fail
            t291 = attr t290, 0 i32
            t292 = ref t291
            t293 = cast t292 to &Array<char>
            call operator.clean(t293)
        end
        t294 = ref os.argv
        call operator.clean(t294)
        return 9 i32
    elif:
        t295 = eq t276, 0 i32
    then t295:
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
    elif:
        t310 = eq t276, 1 i32
    then t310:
        t311 = attr execute.value, 1 i32
        t312 = cast t311 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t313 = attr t312, 0 i32
        rows = t313
        t314 = array ""
        t315 = load rows
        t316 = ref t315
        t317 = call Array<Strings>.size(t316)
        t318 = array "\n"
        t319 = format "%s%d%s", t314, t317, t318
        call io.out(t319)
        free t319
    end
    t320 = attr execute.value, 0 i32
    t321 = load t320
    if:
        t322 = eq t321, 1 i32
    then t322:
        t323 = attr execute.value, 1 i32
        t324 = cast t323 to &Promise<Rows>.ok
        t325 = attr t324, 0 i32
        t326 = ref t325
        call operator.clean(t326)
    elif:
        t327 = eq t321, 2 i32
    then t327:
        t328 = attr execute.value, 1 i32
        t329 = cast t328 to &Promise<Rows>.fail
        t330 = attr t329, 0 i32
        t331 = ref t330
        t332 = cast t331 to &Array<char>
        call operator.clean(t332)
    end
    t333 = ref db
    t334 = call Db.shutdown(t333)
    declare shutdown.value Promise<i32>
    shutdown.value = t334
    t335 = attr shutdown.value, 0 i32
    t336 = load t335
    if:
        t337 = eq t336, 2 i32
    then t337:
        t338 = attr shutdown.value, 1 i32
        t339 = cast t338 to &Promise<i32>.fail
        t340 = attr t339, 0 i32
        t341 = ref t340
        t342 = cast t341 to &Array<char>
        call operator.clean(t342)
    end
    t343 = ref os.argv
    call operator.clean(t343)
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
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare db Db
    t12 = call Db.create(0 i32)
    db = t12
    t13 = ref db
    t14 = array "agg-008.db"
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call Db.connect(t13, t16)
    declare connect.value Promise<i32>
    connect.value = t17
    t18 = attr connect.value, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 2 i32
    then t20:
        t21 = attr connect.value, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        declare _ &String
        t23 = attr t22, 0 i32
        _ = t23
        t24 = attr connect.value, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 2 i32
        then t26:
            t27 = attr connect.value, 1 i32
            t28 = cast t27 to &Promise<i32>.fail
            t29 = attr t28, 0 i32
            t30 = ref t29
            t31 = cast t30 to &Array<char>
            call operator.clean(t31)
        end
        t32 = ref os.argv
        call operator.clean(t32)
        return 1 i32
    elif:
        t33 = eq t19, 0 i32
    then t33:
        t34 = attr connect.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr connect.value, 1 i32
            t38 = cast t37 to &Promise<i32>.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        t42 = ref os.argv
        call operator.clean(t42)
        return 2 i32
    elif:
        t43 = eq t19, 1 i32
    then t43:
        t44 = attr connect.value, 1 i32
        t45 = cast t44 to &Promise<i32>.ok
        declare _ &i32
        t46 = attr t45, 0 i32
        _ = t46
    end
    t47 = attr connect.value, 0 i32
    t48 = load t47
    if:
        t49 = eq t48, 2 i32
    then t49:
        t50 = attr connect.value, 1 i32
        t51 = cast t50 to &Promise<i32>.fail
        t52 = attr t51, 0 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
    end
    t55 = ref db
    declare attr Query
    t56 = array "create"
    declare copy String
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = attr attr, 0 i32
    t59 = t58
    t60 = array "t"
    declare copy String
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = attr attr, 1 i32
    t63 = t62
    t64 = array "n integer"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 7 i32
    t67 = t66
    t68 = load attr
    t69 = call Db.execute(t55, t68)
    declare execute.value Promise<Rows>
    execute.value = t69
    t70 = attr execute.value, 0 i32
    t71 = load t70
    if:
        t72 = eq t71, 2 i32
    then t72:
        t73 = attr execute.value, 1 i32
        t74 = cast t73 to &Promise<Rows>.fail
        declare _ &String
        t75 = attr t74, 0 i32
        _ = t75
        t76 = attr execute.value, 0 i32
        t77 = load t76
        if:
            t78 = eq t77, 1 i32
        then t78:
            t79 = attr execute.value, 1 i32
            t80 = cast t79 to &Promise<Rows>.ok
            t81 = attr t80, 0 i32
            t82 = ref t81
            call operator.clean(t82)
        elif:
            t83 = eq t77, 2 i32
        then t83:
            t84 = attr execute.value, 1 i32
            t85 = cast t84 to &Promise<Rows>.fail
            t86 = attr t85, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = ref os.argv
        call operator.clean(t89)
        return 3 i32
    elif:
        t90 = eq t71, 0 i32
    then t90:
        t91 = attr execute.value, 0 i32
        t92 = load t91
        if:
            t93 = eq t92, 1 i32
        then t93:
            t94 = attr execute.value, 1 i32
            t95 = cast t94 to &Promise<Rows>.ok
            t96 = attr t95, 0 i32
            t97 = ref t96
            call operator.clean(t97)
        elif:
            t98 = eq t92, 2 i32
        then t98:
            t99 = attr execute.value, 1 i32
            t100 = cast t99 to &Promise<Rows>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref os.argv
        call operator.clean(t104)
        return 4 i32
    elif:
        t105 = eq t71, 1 i32
    then t105:
        t106 = attr execute.value, 1 i32
        t107 = cast t106 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t108 = attr t107, 0 i32
        _ = t108
    end
    t109 = attr execute.value, 0 i32
    t110 = load t109
    if:
        t111 = eq t110, 1 i32
    then t111:
        t112 = attr execute.value, 1 i32
        t113 = cast t112 to &Promise<Rows>.ok
        t114 = attr t113, 0 i32
        t115 = ref t114
        call operator.clean(t115)
    elif:
        t116 = eq t110, 2 i32
    then t116:
        t117 = attr execute.value, 1 i32
        t118 = cast t117 to &Promise<Rows>.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    declare i i32
    i = 50 i32
    while:
        t122 = load i
        t123 = gt t122, 0 i32
    then t123:
        declare q Query
        declare attr Query
        t124 = array "insert"
        declare copy String
        t125 = ref copy
        call operator=(t125, t124)
        t126 = load copy
        t127 = attr attr, 0 i32
        t127 = t126
        t128 = array "t"
        declare copy String
        t129 = ref copy
        call operator=(t129, t128)
        t130 = load copy
        t131 = attr attr, 1 i32
        t131 = t130
        t132 = array "n"
        declare copy String
        t133 = ref copy
        call operator=(t133, t132)
        t134 = load copy
        t135 = attr attr, 2 i32
        t135 = t134
        t136 = array "("
        t137 = load i
        t138 = array ")"
        t139 = format "%s%d%s", t136, t137, t138
        declare copy String
        t140 = ref copy
        call operator=(t140, t139)
        t141 = load copy
        t142 = attr attr, 4 i32
        t142 = t141
        t143 = load attr
        q = t143
        free t139
        t144 = ref db
        t145 = ref q
        declare copy Query
        t146 = ref copy
        call operator=(t146, t145)
        t147 = load copy
        t148 = call Db.execute(t144, t147)
        declare execute.value Promise<Rows>
        execute.value = t148
        t149 = attr execute.value, 0 i32
        t150 = load t149
        if:
            t151 = eq t150, 2 i32
        then t151:
            t152 = attr execute.value, 1 i32
            t153 = cast t152 to &Promise<Rows>.fail
            declare _ &String
            t154 = attr t153, 0 i32
            _ = t154
            t155 = attr execute.value, 0 i32
            t156 = load t155
            if:
                t157 = eq t156, 1 i32
            then t157:
                t158 = attr execute.value, 1 i32
                t159 = cast t158 to &Promise<Rows>.ok
                t160 = attr t159, 0 i32
                t161 = ref t160
                call operator.clean(t161)
            elif:
                t162 = eq t156, 2 i32
            then t162:
                t163 = attr execute.value, 1 i32
                t164 = cast t163 to &Promise<Rows>.fail
                t165 = attr t164, 0 i32
                t166 = ref t165
                t167 = cast t166 to &Array<char>
                call operator.clean(t167)
            end
            t168 = attr q, 7 i32
            t169 = ref t168
            t170 = cast t169 to &Array<char>
            call operator.clean(t170)
            t171 = attr q, 6 i32
            t172 = ref t171
            t173 = cast t172 to &Array<char>
            call operator.clean(t173)
            t174 = attr q, 5 i32
            t175 = ref t174
            t176 = cast t175 to &Array<char>
            call operator.clean(t176)
            t177 = attr q, 4 i32
            t178 = ref t177
            t179 = cast t178 to &Array<char>
            call operator.clean(t179)
            t180 = attr q, 3 i32
            t181 = ref t180
            t182 = cast t181 to &Array<char>
            call operator.clean(t182)
            t183 = attr q, 2 i32
            t184 = ref t183
            t185 = cast t184 to &Array<char>
            call operator.clean(t185)
            t186 = attr q, 1 i32
            t187 = ref t186
            t188 = cast t187 to &Array<char>
            call operator.clean(t188)
            t189 = attr q, 0 i32
            t190 = ref t189
            t191 = cast t190 to &Array<char>
            call operator.clean(t191)
            t192 = ref os.argv
            call operator.clean(t192)
            return 5 i32
        elif:
            t193 = eq t150, 0 i32
        then t193:
            t194 = attr execute.value, 0 i32
            t195 = load t194
            if:
                t196 = eq t195, 1 i32
            then t196:
                t197 = attr execute.value, 1 i32
                t198 = cast t197 to &Promise<Rows>.ok
                t199 = attr t198, 0 i32
                t200 = ref t199
                call operator.clean(t200)
            elif:
                t201 = eq t195, 2 i32
            then t201:
                t202 = attr execute.value, 1 i32
                t203 = cast t202 to &Promise<Rows>.fail
                t204 = attr t203, 0 i32
                t205 = ref t204
                t206 = cast t205 to &Array<char>
                call operator.clean(t206)
            end
            t207 = attr q, 7 i32
            t208 = ref t207
            t209 = cast t208 to &Array<char>
            call operator.clean(t209)
            t210 = attr q, 6 i32
            t211 = ref t210
            t212 = cast t211 to &Array<char>
            call operator.clean(t212)
            t213 = attr q, 5 i32
            t214 = ref t213
            t215 = cast t214 to &Array<char>
            call operator.clean(t215)
            t216 = attr q, 4 i32
            t217 = ref t216
            t218 = cast t217 to &Array<char>
            call operator.clean(t218)
            t219 = attr q, 3 i32
            t220 = ref t219
            t221 = cast t220 to &Array<char>
            call operator.clean(t221)
            t222 = attr q, 2 i32
            t223 = ref t222
            t224 = cast t223 to &Array<char>
            call operator.clean(t224)
            t225 = attr q, 1 i32
            t226 = ref t225
            t227 = cast t226 to &Array<char>
            call operator.clean(t227)
            t228 = attr q, 0 i32
            t229 = ref t228
            t230 = cast t229 to &Array<char>
            call operator.clean(t230)
            t231 = ref os.argv
            call operator.clean(t231)
            return 6 i32
        elif:
            t232 = eq t150, 1 i32
        then t232:
            t233 = attr execute.value, 1 i32
            t234 = cast t233 to &Promise<Rows>.ok
            declare _ &Array<Strings>
            t235 = attr t234, 0 i32
            _ = t235
        end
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
        t249 = load i
        t250 = sub t249, 1 i32
        i = t250
        t251 = attr q, 7 i32
        t252 = ref t251
        t253 = cast t252 to &Array<char>
        call operator.clean(t253)
        t254 = attr q, 6 i32
        t255 = ref t254
        t256 = cast t255 to &Array<char>
        call operator.clean(t256)
        t257 = attr q, 5 i32
        t258 = ref t257
        t259 = cast t258 to &Array<char>
        call operator.clean(t259)
        t260 = attr q, 4 i32
        t261 = ref t260
        t262 = cast t261 to &Array<char>
        call operator.clean(t262)
        t263 = attr q, 3 i32
        t264 = ref t263
        t265 = cast t264 to &Array<char>
        call operator.clean(t265)
        t266 = attr q, 2 i32
        t267 = ref t266
        t268 = cast t267 to &Array<char>
        call operator.clean(t268)
        t269 = attr q, 1 i32
        t270 = ref t269
        t271 = cast t270 to &Array<char>
        call operator.clean(t271)
        t272 = attr q, 0 i32
        t273 = ref t272
        t274 = cast t273 to &Array<char>
        call operator.clean(t274)
    end
    t275 = ref db
    declare attr Query
    t276 = array "select"
    declare copy String
    t277 = ref copy
    call operator=(t277, t276)
    t278 = load copy
    t279 = attr attr, 0 i32
    t279 = t278
    t280 = array "t"
    declare copy String
    t281 = ref copy
    call operator=(t281, t280)
    t282 = load copy
    t283 = attr attr, 1 i32
    t283 = t282
    t284 = array "n"
    declare copy String
    t285 = ref copy
    call operator=(t285, t284)
    t286 = load copy
    t287 = attr attr, 2 i32
    t287 = t286
    t288 = array "n"
    declare copy String
    t289 = ref copy
    call operator=(t289, t288)
    t290 = load copy
    t291 = attr attr, 6 i32
    t291 = t290
    t292 = load attr
    t293 = call Db.execute(t275, t292)
    declare execute.value Promise<Rows>
    execute.value = t293
    t294 = attr execute.value, 0 i32
    t295 = load t294
    if:
        t296 = eq t295, 2 i32
    then t296:
        t297 = attr execute.value, 1 i32
        t298 = cast t297 to &Promise<Rows>.fail
        declare _ &String
        t299 = attr t298, 0 i32
        _ = t299
        t300 = attr execute.value, 0 i32
        t301 = load t300
        if:
            t302 = eq t301, 1 i32
        then t302:
            t303 = attr execute.value, 1 i32
            t304 = cast t303 to &Promise<Rows>.ok
            t305 = attr t304, 0 i32
            t306 = ref t305
            call operator.clean(t306)
        elif:
            t307 = eq t301, 2 i32
        then t307:
            t308 = attr execute.value, 1 i32
            t309 = cast t308 to &Promise<Rows>.fail
            t310 = attr t309, 0 i32
            t311 = ref t310
            t312 = cast t311 to &Array<char>
            call operator.clean(t312)
        end
        t313 = ref os.argv
        call operator.clean(t313)
        return 7 i32
    elif:
        t314 = eq t295, 0 i32
    then t314:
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
        t328 = ref os.argv
        call operator.clean(t328)
        return 8 i32
    elif:
        t329 = eq t295, 1 i32
    then t329:
        t330 = attr execute.value, 1 i32
        t331 = cast t330 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t332 = attr t331, 0 i32
        rows = t332
        if:
            t333 = load rows
            t334 = ref t333
            t335 = call Array<Strings>.size(t334)
            t336 = nq t335, 50 i32
        then t336:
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
            t350 = ref os.argv
            call operator.clean(t350)
            return 9 i32
        end
        i = 0 i32
        while:
            t351 = load i
            t352 = lt t351, 50 i32
        then t352:
            declare want String
            t353 = array ""
            t354 = load i
            t355 = add t354, 1 i32
            t356 = array ""
            t357 = format "%s%d%s", t353, t355, t356
            declare copy String
            t358 = ref copy
            call operator=(t358, t357)
            t359 = load copy
            want = t359
            free t357
            if:
                t360 = load rows
                t361 = ref t360
                t362 = load i
                t363 = call operator[](t361, t362)
                t364 = load t363
                t365 = ref t363
                t366 = call operator[](t365, 0 i32)
                t367 = load t366
                t368 = ref t366
                t369 = ref want
                t370 = call operator!=(t368, t369)
            then t370:
                t371 = attr execute.value, 0 i32
                t372 = load t371
                if:
                    t373 = eq t372, 1 i32
                then t373:
                    t374 = attr execute.value, 1 i32
                    t375 = cast t374 to &Promise<Rows>.ok
                    t376 = attr t375, 0 i32
                    t377 = ref t376
                    call operator.clean(t377)
                elif:
                    t378 = eq t372, 2 i32
                then t378:
                    t379 = attr execute.value, 1 i32
                    t380 = cast t379 to &Promise<Rows>.fail
                    t381 = attr t380, 0 i32
                    t382 = ref t381
                    t383 = cast t382 to &Array<char>
                    call operator.clean(t383)
                end
                t384 = ref want
                t385 = cast t384 to &Array<char>
                call operator.clean(t385)
                t386 = ref os.argv
                call operator.clean(t386)
                return 10 i32
            end
            t387 = load i
            t388 = add t387, 1 i32
            i = t388
            t389 = ref want
            t390 = cast t389 to &Array<char>
            call operator.clean(t390)
        end
    end
    t391 = attr execute.value, 0 i32
    t392 = load t391
    if:
        t393 = eq t392, 1 i32
    then t393:
        t394 = attr execute.value, 1 i32
        t395 = cast t394 to &Promise<Rows>.ok
        t396 = attr t395, 0 i32
        t397 = ref t396
        call operator.clean(t397)
    elif:
        t398 = eq t392, 2 i32
    then t398:
        t399 = attr execute.value, 1 i32
        t400 = cast t399 to &Promise<Rows>.fail
        t401 = attr t400, 0 i32
        t402 = ref t401
        t403 = cast t402 to &Array<char>
        call operator.clean(t403)
    end
    t404 = ref db
    t405 = call Db.shutdown(t404)
    declare shutdown.value Promise<i32>
    shutdown.value = t405
    t406 = attr shutdown.value, 0 i32
    t407 = load t406
    if:
        t408 = eq t407, 2 i32
    then t408:
        t409 = attr shutdown.value, 1 i32
        t410 = cast t409 to &Promise<i32>.fail
        t411 = attr t410, 0 i32
        t412 = ref t411
        t413 = cast t412 to &Array<char>
        call operator.clean(t413)
    end
    t414 = array "ok\n"
    call io.out(t414)
    t415 = ref os.argv
    call operator.clean(t415)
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
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare db Db
    t12 = call Db.create(0 i32)
    db = t12
    t13 = ref db
    t14 = array "agg-009.db"
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call Db.connect(t13, t16)
    declare connect.value Promise<i32>
    connect.value = t17
    t18 = attr connect.value, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 2 i32
    then t20:
        t21 = attr connect.value, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        declare _ &String
        t23 = attr t22, 0 i32
        _ = t23
        t24 = attr connect.value, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 2 i32
        then t26:
            t27 = attr connect.value, 1 i32
            t28 = cast t27 to &Promise<i32>.fail
            t29 = attr t28, 0 i32
            t30 = ref t29
            t31 = cast t30 to &Array<char>
            call operator.clean(t31)
        end
        t32 = ref os.argv
        call operator.clean(t32)
        return 1 i32
    elif:
        t33 = eq t19, 0 i32
    then t33:
        t34 = attr connect.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr connect.value, 1 i32
            t38 = cast t37 to &Promise<i32>.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        t42 = ref os.argv
        call operator.clean(t42)
        return 2 i32
    elif:
        t43 = eq t19, 1 i32
    then t43:
        t44 = attr connect.value, 1 i32
        t45 = cast t44 to &Promise<i32>.ok
        declare _ &i32
        t46 = attr t45, 0 i32
        _ = t46
    end
    t47 = attr connect.value, 0 i32
    t48 = load t47
    if:
        t49 = eq t48, 2 i32
    then t49:
        t50 = attr connect.value, 1 i32
        t51 = cast t50 to &Promise<i32>.fail
        t52 = attr t51, 0 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
    end
    t55 = ref db
    declare attr Query
    t56 = array "create"
    declare copy String
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = attr attr, 0 i32
    t59 = t58
    t60 = array "slots"
    declare copy String
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = attr attr, 1 i32
    t63 = t62
    t64 = array "id integer, taken integer"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 7 i32
    t67 = t66
    t68 = load attr
    t69 = call Db.execute(t55, t68)
    declare execute.value Promise<Rows>
    execute.value = t69
    t70 = attr execute.value, 0 i32
    t71 = load t70
    if:
        t72 = eq t71, 2 i32
    then t72:
        t73 = attr execute.value, 1 i32
        t74 = cast t73 to &Promise<Rows>.fail
        declare _ &String
        t75 = attr t74, 0 i32
        _ = t75
        t76 = attr execute.value, 0 i32
        t77 = load t76
        if:
            t78 = eq t77, 1 i32
        then t78:
            t79 = attr execute.value, 1 i32
            t80 = cast t79 to &Promise<Rows>.ok
            t81 = attr t80, 0 i32
            t82 = ref t81
            call operator.clean(t82)
        elif:
            t83 = eq t77, 2 i32
        then t83:
            t84 = attr execute.value, 1 i32
            t85 = cast t84 to &Promise<Rows>.fail
            t86 = attr t85, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = ref os.argv
        call operator.clean(t89)
        return 3 i32
    elif:
        t90 = eq t71, 0 i32
    then t90:
        t91 = attr execute.value, 0 i32
        t92 = load t91
        if:
            t93 = eq t92, 1 i32
        then t93:
            t94 = attr execute.value, 1 i32
            t95 = cast t94 to &Promise<Rows>.ok
            t96 = attr t95, 0 i32
            t97 = ref t96
            call operator.clean(t97)
        elif:
            t98 = eq t92, 2 i32
        then t98:
            t99 = attr execute.value, 1 i32
            t100 = cast t99 to &Promise<Rows>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref os.argv
        call operator.clean(t104)
        return 4 i32
    elif:
        t105 = eq t71, 1 i32
    then t105:
        t106 = attr execute.value, 1 i32
        t107 = cast t106 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t108 = attr t107, 0 i32
        _ = t108
    end
    t109 = attr execute.value, 0 i32
    t110 = load t109
    if:
        t111 = eq t110, 1 i32
    then t111:
        t112 = attr execute.value, 1 i32
        t113 = cast t112 to &Promise<Rows>.ok
        t114 = attr t113, 0 i32
        t115 = ref t114
        call operator.clean(t115)
    elif:
        t116 = eq t110, 2 i32
    then t116:
        t117 = attr execute.value, 1 i32
        t118 = cast t117 to &Promise<Rows>.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    t122 = ref db
    declare attr Query
    t123 = array "insert"
    declare copy String
    t124 = ref copy
    call operator=(t124, t123)
    t125 = load copy
    t126 = attr attr, 0 i32
    t126 = t125
    t127 = array "slots"
    declare copy String
    t128 = ref copy
    call operator=(t128, t127)
    t129 = load copy
    t130 = attr attr, 1 i32
    t130 = t129
    t131 = array "id, taken"
    declare copy String
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = attr attr, 2 i32
    t134 = t133
    t135 = array "(1, 0), (2, 1), (3, 0), (4, 1)"
    declare copy String
    t136 = ref copy
    call operator=(t136, t135)
    t137 = load copy
    t138 = attr attr, 4 i32
    t138 = t137
    t139 = load attr
    t140 = call Db.execute(t122, t139)
    declare execute.value Promise<Rows>
    execute.value = t140
    t141 = attr execute.value, 0 i32
    t142 = load t141
    if:
        t143 = eq t142, 2 i32
    then t143:
        t144 = attr execute.value, 1 i32
        t145 = cast t144 to &Promise<Rows>.fail
        declare _ &String
        t146 = attr t145, 0 i32
        _ = t146
        t147 = attr execute.value, 0 i32
        t148 = load t147
        if:
            t149 = eq t148, 1 i32
        then t149:
            t150 = attr execute.value, 1 i32
            t151 = cast t150 to &Promise<Rows>.ok
            t152 = attr t151, 0 i32
            t153 = ref t152
            call operator.clean(t153)
        elif:
            t154 = eq t148, 2 i32
        then t154:
            t155 = attr execute.value, 1 i32
            t156 = cast t155 to &Promise<Rows>.fail
            t157 = attr t156, 0 i32
            t158 = ref t157
            t159 = cast t158 to &Array<char>
            call operator.clean(t159)
        end
        t160 = ref os.argv
        call operator.clean(t160)
        return 5 i32
    elif:
        t161 = eq t142, 0 i32
    then t161:
        t162 = attr execute.value, 0 i32
        t163 = load t162
        if:
            t164 = eq t163, 1 i32
        then t164:
            t165 = attr execute.value, 1 i32
            t166 = cast t165 to &Promise<Rows>.ok
            t167 = attr t166, 0 i32
            t168 = ref t167
            call operator.clean(t168)
        elif:
            t169 = eq t163, 2 i32
        then t169:
            t170 = attr execute.value, 1 i32
            t171 = cast t170 to &Promise<Rows>.fail
            t172 = attr t171, 0 i32
            t173 = ref t172
            t174 = cast t173 to &Array<char>
            call operator.clean(t174)
        end
        t175 = ref os.argv
        call operator.clean(t175)
        return 6 i32
    elif:
        t176 = eq t142, 1 i32
    then t176:
        t177 = attr execute.value, 1 i32
        t178 = cast t177 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t179 = attr t178, 0 i32
        _ = t179
    end
    t180 = attr execute.value, 0 i32
    t181 = load t180
    if:
        t182 = eq t181, 1 i32
    then t182:
        t183 = attr execute.value, 1 i32
        t184 = cast t183 to &Promise<Rows>.ok
        t185 = attr t184, 0 i32
        t186 = ref t185
        call operator.clean(t186)
    elif:
        t187 = eq t181, 2 i32
    then t187:
        t188 = attr execute.value, 1 i32
        t189 = cast t188 to &Promise<Rows>.fail
        t190 = attr t189, 0 i32
        t191 = ref t190
        t192 = cast t191 to &Array<char>
        call operator.clean(t192)
    end
    t193 = ref db
    declare attr Query
    t194 = array "select"
    declare copy String
    t195 = ref copy
    call operator=(t195, t194)
    t196 = load copy
    t197 = attr attr, 0 i32
    t197 = t196
    t198 = array "slots"
    declare copy String
    t199 = ref copy
    call operator=(t199, t198)
    t200 = load copy
    t201 = attr attr, 1 i32
    t201 = t200
    t202 = array "id"
    declare copy String
    t203 = ref copy
    call operator=(t203, t202)
    t204 = load copy
    t205 = attr attr, 2 i32
    t205 = t204
    t206 = array "taken = 0"
    declare copy String
    t207 = ref copy
    call operator=(t207, t206)
    t208 = load copy
    t209 = attr attr, 3 i32
    t209 = t208
    t210 = array "id"
    declare copy String
    t211 = ref copy
    call operator=(t211, t210)
    t212 = load copy
    t213 = attr attr, 6 i32
    t213 = t212
    t214 = load attr
    t215 = call Db.execute(t193, t214)
    declare execute.value Promise<Rows>
    execute.value = t215
    t216 = attr execute.value, 0 i32
    t217 = load t216
    if:
        t218 = eq t217, 2 i32
    then t218:
        t219 = attr execute.value, 1 i32
        t220 = cast t219 to &Promise<Rows>.fail
        declare _ &String
        t221 = attr t220, 0 i32
        _ = t221
        t222 = attr execute.value, 0 i32
        t223 = load t222
        if:
            t224 = eq t223, 1 i32
        then t224:
            t225 = attr execute.value, 1 i32
            t226 = cast t225 to &Promise<Rows>.ok
            t227 = attr t226, 0 i32
            t228 = ref t227
            call operator.clean(t228)
        elif:
            t229 = eq t223, 2 i32
        then t229:
            t230 = attr execute.value, 1 i32
            t231 = cast t230 to &Promise<Rows>.fail
            t232 = attr t231, 0 i32
            t233 = ref t232
            t234 = cast t233 to &Array<char>
            call operator.clean(t234)
        end
        t235 = ref os.argv
        call operator.clean(t235)
        return 7 i32
    elif:
        t236 = eq t217, 0 i32
    then t236:
        t237 = attr execute.value, 0 i32
        t238 = load t237
        if:
            t239 = eq t238, 1 i32
        then t239:
            t240 = attr execute.value, 1 i32
            t241 = cast t240 to &Promise<Rows>.ok
            t242 = attr t241, 0 i32
            t243 = ref t242
            call operator.clean(t243)
        elif:
            t244 = eq t238, 2 i32
        then t244:
            t245 = attr execute.value, 1 i32
            t246 = cast t245 to &Promise<Rows>.fail
            t247 = attr t246, 0 i32
            t248 = ref t247
            t249 = cast t248 to &Array<char>
            call operator.clean(t249)
        end
        t250 = ref os.argv
        call operator.clean(t250)
        return 8 i32
    elif:
        t251 = eq t217, 1 i32
    then t251:
        t252 = attr execute.value, 1 i32
        t253 = cast t252 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t254 = attr t253, 0 i32
        rows = t254
        t255 = array ""
        t256 = load rows
        t257 = ref t256
        t258 = call Array<Strings>.size(t257)
        t259 = array "\n"
        t260 = format "%s%d%s", t255, t258, t259
        call io.out(t260)
        free t260
        if:
            t261 = load rows
            t262 = ref t261
            t263 = call Array<Strings>.size(t262)
            t264 = nq t263, 2 i32
        then t264:
            t265 = attr execute.value, 0 i32
            t266 = load t265
            if:
                t267 = eq t266, 1 i32
            then t267:
                t268 = attr execute.value, 1 i32
                t269 = cast t268 to &Promise<Rows>.ok
                t270 = attr t269, 0 i32
                t271 = ref t270
                call operator.clean(t271)
            elif:
                t272 = eq t266, 2 i32
            then t272:
                t273 = attr execute.value, 1 i32
                t274 = cast t273 to &Promise<Rows>.fail
                t275 = attr t274, 0 i32
                t276 = ref t275
                t277 = cast t276 to &Array<char>
                call operator.clean(t277)
            end
            t278 = ref os.argv
            call operator.clean(t278)
            return 9 i32
        end
        if:
            t279 = load rows
            t280 = ref t279
            t281 = call operator[](t280, 0 i32)
            t282 = load t281
            t283 = ref t281
            t284 = call operator[](t283, 0 i32)
            t285 = load t284
            t286 = ref t284
            t287 = array "1"
            t288 = call String.create(t287)
            declare create.value String
            create.value = t288
            t289 = ref create.value
            t290 = call operator!=(t286, t289)
        then t290:
            t291 = ref create.value
            t292 = cast t291 to &Array<char>
            call operator.clean(t292)
            t293 = attr execute.value, 0 i32
            t294 = load t293
            if:
                t295 = eq t294, 1 i32
            then t295:
                t296 = attr execute.value, 1 i32
                t297 = cast t296 to &Promise<Rows>.ok
                t298 = attr t297, 0 i32
                t299 = ref t298
                call operator.clean(t299)
            elif:
                t300 = eq t294, 2 i32
            then t300:
                t301 = attr execute.value, 1 i32
                t302 = cast t301 to &Promise<Rows>.fail
                t303 = attr t302, 0 i32
                t304 = ref t303
                t305 = cast t304 to &Array<char>
                call operator.clean(t305)
            end
            t306 = ref os.argv
            call operator.clean(t306)
            return 10 i32
        end
        t307 = ref create.value
        t308 = cast t307 to &Array<char>
        call operator.clean(t308)
        if:
            t309 = load rows
            t310 = ref t309
            t311 = call operator[](t310, 1 i32)
            t312 = load t311
            t313 = ref t311
            t314 = call operator[](t313, 0 i32)
            t315 = load t314
            t316 = ref t314
            t317 = array "3"
            t318 = call String.create(t317)
            declare create.value String
            create.value = t318
            t319 = ref create.value
            t320 = call operator!=(t316, t319)
        then t320:
            t321 = ref create.value
            t322 = cast t321 to &Array<char>
            call operator.clean(t322)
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
            t336 = ref os.argv
            call operator.clean(t336)
            return 11 i32
        end
        t337 = ref create.value
        t338 = cast t337 to &Array<char>
        call operator.clean(t338)
    end
    t339 = attr execute.value, 0 i32
    t340 = load t339
    if:
        t341 = eq t340, 1 i32
    then t341:
        t342 = attr execute.value, 1 i32
        t343 = cast t342 to &Promise<Rows>.ok
        t344 = attr t343, 0 i32
        t345 = ref t344
        call operator.clean(t345)
    elif:
        t346 = eq t340, 2 i32
    then t346:
        t347 = attr execute.value, 1 i32
        t348 = cast t347 to &Promise<Rows>.fail
        t349 = attr t348, 0 i32
        t350 = ref t349
        t351 = cast t350 to &Array<char>
        call operator.clean(t351)
    end
    t352 = ref db
    t353 = call Db.shutdown(t352)
    declare shutdown.value Promise<i32>
    shutdown.value = t353
    t354 = attr shutdown.value, 0 i32
    t355 = load t354
    if:
        t356 = eq t355, 2 i32
    then t356:
        t357 = attr shutdown.value, 1 i32
        t358 = cast t357 to &Promise<i32>.fail
        t359 = attr t358, 0 i32
        t360 = ref t359
        t361 = cast t360 to &Array<char>
        call operator.clean(t361)
    end
    t362 = ref os.argv
    call operator.clean(t362)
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
struct Promise<Sqlite>.pending()
struct Promise<Sqlite>.ok(value Sqlite)
struct Promise<Sqlite>.fail(text String)
spec Promise<Sqlite>(Promise<Sqlite>.pending, Promise<Sqlite>.ok, Promise<Sqlite>.fail)
struct Promise<i32>.pending()
struct Promise<i32>.ok(value i32)
struct Promise<i32>.fail(text String)
spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    sqlite.OK = 0 i32
    sqlite.ROW = 100 i32
    sqlite.DONE = 101 i32
    declare db Db
    t12 = call Db.create(0 i32)
    db = t12
    t13 = ref db
    t14 = array "agg-010.db"
    declare copy String
    t15 = ref copy
    call operator=(t15, t14)
    t16 = load copy
    t17 = call Db.connect(t13, t16)
    declare connect.value Promise<i32>
    connect.value = t17
    t18 = attr connect.value, 0 i32
    t19 = load t18
    if:
        t20 = eq t19, 2 i32
    then t20:
        t21 = attr connect.value, 1 i32
        t22 = cast t21 to &Promise<i32>.fail
        declare _ &String
        t23 = attr t22, 0 i32
        _ = t23
        t24 = attr connect.value, 0 i32
        t25 = load t24
        if:
            t26 = eq t25, 2 i32
        then t26:
            t27 = attr connect.value, 1 i32
            t28 = cast t27 to &Promise<i32>.fail
            t29 = attr t28, 0 i32
            t30 = ref t29
            t31 = cast t30 to &Array<char>
            call operator.clean(t31)
        end
        t32 = ref os.argv
        call operator.clean(t32)
        return 1 i32
    elif:
        t33 = eq t19, 0 i32
    then t33:
        t34 = attr connect.value, 0 i32
        t35 = load t34
        if:
            t36 = eq t35, 2 i32
        then t36:
            t37 = attr connect.value, 1 i32
            t38 = cast t37 to &Promise<i32>.fail
            t39 = attr t38, 0 i32
            t40 = ref t39
            t41 = cast t40 to &Array<char>
            call operator.clean(t41)
        end
        t42 = ref os.argv
        call operator.clean(t42)
        return 2 i32
    elif:
        t43 = eq t19, 1 i32
    then t43:
        t44 = attr connect.value, 1 i32
        t45 = cast t44 to &Promise<i32>.ok
        declare _ &i32
        t46 = attr t45, 0 i32
        _ = t46
    end
    t47 = attr connect.value, 0 i32
    t48 = load t47
    if:
        t49 = eq t48, 2 i32
    then t49:
        t50 = attr connect.value, 1 i32
        t51 = cast t50 to &Promise<i32>.fail
        t52 = attr t51, 0 i32
        t53 = ref t52
        t54 = cast t53 to &Array<char>
        call operator.clean(t54)
    end
    t55 = ref db
    declare attr Query
    t56 = array "create"
    declare copy String
    t57 = ref copy
    call operator=(t57, t56)
    t58 = load copy
    t59 = attr attr, 0 i32
    t59 = t58
    t60 = array "t"
    declare copy String
    t61 = ref copy
    call operator=(t61, t60)
    t62 = load copy
    t63 = attr attr, 1 i32
    t63 = t62
    t64 = array "n integer"
    declare copy String
    t65 = ref copy
    call operator=(t65, t64)
    t66 = load copy
    t67 = attr attr, 7 i32
    t67 = t66
    t68 = load attr
    t69 = call Db.execute(t55, t68)
    declare execute.value Promise<Rows>
    execute.value = t69
    t70 = attr execute.value, 0 i32
    t71 = load t70
    if:
        t72 = eq t71, 2 i32
    then t72:
        t73 = attr execute.value, 1 i32
        t74 = cast t73 to &Promise<Rows>.fail
        declare _ &String
        t75 = attr t74, 0 i32
        _ = t75
        t76 = attr execute.value, 0 i32
        t77 = load t76
        if:
            t78 = eq t77, 1 i32
        then t78:
            t79 = attr execute.value, 1 i32
            t80 = cast t79 to &Promise<Rows>.ok
            t81 = attr t80, 0 i32
            t82 = ref t81
            call operator.clean(t82)
        elif:
            t83 = eq t77, 2 i32
        then t83:
            t84 = attr execute.value, 1 i32
            t85 = cast t84 to &Promise<Rows>.fail
            t86 = attr t85, 0 i32
            t87 = ref t86
            t88 = cast t87 to &Array<char>
            call operator.clean(t88)
        end
        t89 = ref os.argv
        call operator.clean(t89)
        return 3 i32
    elif:
        t90 = eq t71, 0 i32
    then t90:
        t91 = attr execute.value, 0 i32
        t92 = load t91
        if:
            t93 = eq t92, 1 i32
        then t93:
            t94 = attr execute.value, 1 i32
            t95 = cast t94 to &Promise<Rows>.ok
            t96 = attr t95, 0 i32
            t97 = ref t96
            call operator.clean(t97)
        elif:
            t98 = eq t92, 2 i32
        then t98:
            t99 = attr execute.value, 1 i32
            t100 = cast t99 to &Promise<Rows>.fail
            t101 = attr t100, 0 i32
            t102 = ref t101
            t103 = cast t102 to &Array<char>
            call operator.clean(t103)
        end
        t104 = ref os.argv
        call operator.clean(t104)
        return 4 i32
    elif:
        t105 = eq t71, 1 i32
    then t105:
        t106 = attr execute.value, 1 i32
        t107 = cast t106 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t108 = attr t107, 0 i32
        _ = t108
    end
    t109 = attr execute.value, 0 i32
    t110 = load t109
    if:
        t111 = eq t110, 1 i32
    then t111:
        t112 = attr execute.value, 1 i32
        t113 = cast t112 to &Promise<Rows>.ok
        t114 = attr t113, 0 i32
        t115 = ref t114
        call operator.clean(t115)
    elif:
        t116 = eq t110, 2 i32
    then t116:
        t117 = attr execute.value, 1 i32
        t118 = cast t117 to &Promise<Rows>.fail
        t119 = attr t118, 0 i32
        t120 = ref t119
        t121 = cast t120 to &Array<char>
        call operator.clean(t121)
    end
    t122 = ref db
    declare attr Query
    t123 = array "insert"
    declare copy String
    t124 = ref copy
    call operator=(t124, t123)
    t125 = load copy
    t126 = attr attr, 0 i32
    t126 = t125
    t127 = array "t"
    declare copy String
    t128 = ref copy
    call operator=(t128, t127)
    t129 = load copy
    t130 = attr attr, 1 i32
    t130 = t129
    t131 = array "n"
    declare copy String
    t132 = ref copy
    call operator=(t132, t131)
    t133 = load copy
    t134 = attr attr, 2 i32
    t134 = t133
    t135 = array "(42)"
    declare copy String
    t136 = ref copy
    call operator=(t136, t135)
    t137 = load copy
    t138 = attr attr, 4 i32
    t138 = t137
    t139 = load attr
    t140 = call Db.execute(t122, t139)
    declare execute.value Promise<Rows>
    execute.value = t140
    t141 = attr execute.value, 0 i32
    t142 = load t141
    if:
        t143 = eq t142, 2 i32
    then t143:
        t144 = attr execute.value, 1 i32
        t145 = cast t144 to &Promise<Rows>.fail
        declare _ &String
        t146 = attr t145, 0 i32
        _ = t146
        t147 = attr execute.value, 0 i32
        t148 = load t147
        if:
            t149 = eq t148, 1 i32
        then t149:
            t150 = attr execute.value, 1 i32
            t151 = cast t150 to &Promise<Rows>.ok
            t152 = attr t151, 0 i32
            t153 = ref t152
            call operator.clean(t153)
        elif:
            t154 = eq t148, 2 i32
        then t154:
            t155 = attr execute.value, 1 i32
            t156 = cast t155 to &Promise<Rows>.fail
            t157 = attr t156, 0 i32
            t158 = ref t157
            t159 = cast t158 to &Array<char>
            call operator.clean(t159)
        end
        t160 = ref os.argv
        call operator.clean(t160)
        return 5 i32
    elif:
        t161 = eq t142, 0 i32
    then t161:
        t162 = attr execute.value, 0 i32
        t163 = load t162
        if:
            t164 = eq t163, 1 i32
        then t164:
            t165 = attr execute.value, 1 i32
            t166 = cast t165 to &Promise<Rows>.ok
            t167 = attr t166, 0 i32
            t168 = ref t167
            call operator.clean(t168)
        elif:
            t169 = eq t163, 2 i32
        then t169:
            t170 = attr execute.value, 1 i32
            t171 = cast t170 to &Promise<Rows>.fail
            t172 = attr t171, 0 i32
            t173 = ref t172
            t174 = cast t173 to &Array<char>
            call operator.clean(t174)
        end
        t175 = ref os.argv
        call operator.clean(t175)
        return 6 i32
    elif:
        t176 = eq t142, 1 i32
    then t176:
        t177 = attr execute.value, 1 i32
        t178 = cast t177 to &Promise<Rows>.ok
        declare _ &Array<Strings>
        t179 = attr t178, 0 i32
        _ = t179
    end
    t180 = attr execute.value, 0 i32
    t181 = load t180
    if:
        t182 = eq t181, 1 i32
    then t182:
        t183 = attr execute.value, 1 i32
        t184 = cast t183 to &Promise<Rows>.ok
        t185 = attr t184, 0 i32
        t186 = ref t185
        call operator.clean(t186)
    elif:
        t187 = eq t181, 2 i32
    then t187:
        t188 = attr execute.value, 1 i32
        t189 = cast t188 to &Promise<Rows>.fail
        t190 = attr t189, 0 i32
        t191 = ref t190
        t192 = cast t191 to &Array<char>
        call operator.clean(t192)
    end
    t193 = ref db
    t194 = call Db.shutdown(t193)
    declare shutdown.value Promise<i32>
    shutdown.value = t194
    t195 = attr shutdown.value, 0 i32
    t196 = load t195
    if:
        t197 = eq t196, 2 i32
    then t197:
        t198 = attr shutdown.value, 1 i32
        t199 = cast t198 to &Promise<i32>.fail
        t200 = attr t199, 0 i32
        t201 = ref t200
        t202 = cast t201 to &Array<char>
        call operator.clean(t202)
    end
    declare db2 Db
    t203 = call Db.create(0 i32)
    db2 = t203
    t204 = ref db2
    t205 = array "agg-010.db"
    declare copy String
    t206 = ref copy
    call operator=(t206, t205)
    t207 = load copy
    t208 = call Db.connect(t204, t207)
    declare connect.value Promise<i32>
    connect.value = t208
    t209 = attr connect.value, 0 i32
    t210 = load t209
    if:
        t211 = eq t210, 2 i32
    then t211:
        t212 = attr connect.value, 1 i32
        t213 = cast t212 to &Promise<i32>.fail
        declare _ &String
        t214 = attr t213, 0 i32
        _ = t214
        t215 = attr connect.value, 0 i32
        t216 = load t215
        if:
            t217 = eq t216, 2 i32
        then t217:
            t218 = attr connect.value, 1 i32
            t219 = cast t218 to &Promise<i32>.fail
            t220 = attr t219, 0 i32
            t221 = ref t220
            t222 = cast t221 to &Array<char>
            call operator.clean(t222)
        end
        t223 = ref os.argv
        call operator.clean(t223)
        return 7 i32
    elif:
        t224 = eq t210, 0 i32
    then t224:
        t225 = attr connect.value, 0 i32
        t226 = load t225
        if:
            t227 = eq t226, 2 i32
        then t227:
            t228 = attr connect.value, 1 i32
            t229 = cast t228 to &Promise<i32>.fail
            t230 = attr t229, 0 i32
            t231 = ref t230
            t232 = cast t231 to &Array<char>
            call operator.clean(t232)
        end
        t233 = ref os.argv
        call operator.clean(t233)
        return 8 i32
    elif:
        t234 = eq t210, 1 i32
    then t234:
        t235 = attr connect.value, 1 i32
        t236 = cast t235 to &Promise<i32>.ok
        declare _ &i32
        t237 = attr t236, 0 i32
        _ = t237
    end
    t238 = attr connect.value, 0 i32
    t239 = load t238
    if:
        t240 = eq t239, 2 i32
    then t240:
        t241 = attr connect.value, 1 i32
        t242 = cast t241 to &Promise<i32>.fail
        t243 = attr t242, 0 i32
        t244 = ref t243
        t245 = cast t244 to &Array<char>
        call operator.clean(t245)
    end
    t246 = ref db2
    declare attr Query
    t247 = array "select"
    declare copy String
    t248 = ref copy
    call operator=(t248, t247)
    t249 = load copy
    t250 = attr attr, 0 i32
    t250 = t249
    t251 = array "t"
    declare copy String
    t252 = ref copy
    call operator=(t252, t251)
    t253 = load copy
    t254 = attr attr, 1 i32
    t254 = t253
    t255 = array "n"
    declare copy String
    t256 = ref copy
    call operator=(t256, t255)
    t257 = load copy
    t258 = attr attr, 2 i32
    t258 = t257
    t259 = load attr
    t260 = call Db.execute(t246, t259)
    declare execute.value Promise<Rows>
    execute.value = t260
    t261 = attr execute.value, 0 i32
    t262 = load t261
    if:
        t263 = eq t262, 2 i32
    then t263:
        t264 = attr execute.value, 1 i32
        t265 = cast t264 to &Promise<Rows>.fail
        declare _ &String
        t266 = attr t265, 0 i32
        _ = t266
        t267 = attr execute.value, 0 i32
        t268 = load t267
        if:
            t269 = eq t268, 1 i32
        then t269:
            t270 = attr execute.value, 1 i32
            t271 = cast t270 to &Promise<Rows>.ok
            t272 = attr t271, 0 i32
            t273 = ref t272
            call operator.clean(t273)
        elif:
            t274 = eq t268, 2 i32
        then t274:
            t275 = attr execute.value, 1 i32
            t276 = cast t275 to &Promise<Rows>.fail
            t277 = attr t276, 0 i32
            t278 = ref t277
            t279 = cast t278 to &Array<char>
            call operator.clean(t279)
        end
        t280 = ref os.argv
        call operator.clean(t280)
        return 9 i32
    elif:
        t281 = eq t262, 0 i32
    then t281:
        t282 = attr execute.value, 0 i32
        t283 = load t282
        if:
            t284 = eq t283, 1 i32
        then t284:
            t285 = attr execute.value, 1 i32
            t286 = cast t285 to &Promise<Rows>.ok
            t287 = attr t286, 0 i32
            t288 = ref t287
            call operator.clean(t288)
        elif:
            t289 = eq t283, 2 i32
        then t289:
            t290 = attr execute.value, 1 i32
            t291 = cast t290 to &Promise<Rows>.fail
            t292 = attr t291, 0 i32
            t293 = ref t292
            t294 = cast t293 to &Array<char>
            call operator.clean(t294)
        end
        t295 = ref os.argv
        call operator.clean(t295)
        return 10 i32
    elif:
        t296 = eq t262, 1 i32
    then t296:
        t297 = attr execute.value, 1 i32
        t298 = cast t297 to &Promise<Rows>.ok
        declare rows &Array<Strings>
        t299 = attr t298, 0 i32
        rows = t299
        t300 = array ""
        t301 = load rows
        t302 = ref t301
        t303 = call operator[](t302, 0 i32)
        t304 = load t303
        t305 = ref t303
        t306 = call operator[](t305, 0 i32)
        t307 = load t306
        t308 = ref t306
        t309 = call operator$(t308)
        t310 = array "\n"
        t311 = format "%s%s%s", t300, t309, t310
        call io.out(t311)
        free t311
    end
    t312 = attr execute.value, 0 i32
    t313 = load t312
    if:
        t314 = eq t313, 1 i32
    then t314:
        t315 = attr execute.value, 1 i32
        t316 = cast t315 to &Promise<Rows>.ok
        t317 = attr t316, 0 i32
        t318 = ref t317
        call operator.clean(t318)
    elif:
        t319 = eq t313, 2 i32
    then t319:
        t320 = attr execute.value, 1 i32
        t321 = cast t320 to &Promise<Rows>.fail
        t322 = attr t321, 0 i32
        t323 = ref t322
        t324 = cast t323 to &Array<char>
        call operator.clean(t324)
    end
    t325 = ref db2
    t326 = call Db.shutdown(t325)
    declare shutdown.value Promise<i32>
    shutdown.value = t326
    t327 = attr shutdown.value, 0 i32
    t328 = load t327
    if:
        t329 = eq t328, 2 i32
    then t329:
        t330 = attr shutdown.value, 1 i32
        t331 = cast t330 to &Promise<i32>.fail
        t332 = attr t331, 0 i32
        t333 = ref t332
        t334 = cast t333 to &Array<char>
        call operator.clean(t334)
    end
    t335 = ref os.argv
    call operator.clean(t335)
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

