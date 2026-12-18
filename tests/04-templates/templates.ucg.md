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
struct Box<i32>(value i32)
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare b Box<i32>
    t12 = ref os.argv
    call operator.clean(t12)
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

## 016 — template: Maybe<T> is some(value) or none()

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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Maybe<i32>.none()
struct Maybe<i32>.some(value i32)
spec Maybe<i32>(Maybe<i32>.none, Maybe<i32>.some)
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
            t8 = eq t7, 0 i32
        then t8:
            t9 = load c
            t10 = add t9, 1 i32
            c = t10
        elif:
            t11 = eq t7, 1 i32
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
    declare a Maybe<i32>[]
    declare attr Maybe<i32>
    t12 = attr attr, 0 i32
    t12 = 0 i32
    t13 = attr attr, 1 i32
    t14 = cast t13 to &Maybe<i32>.none
    t15 = load attr
    declare attr Maybe<i32>
    t16 = attr attr, 0 i32
    t16 = 1 i32
    t17 = attr attr, 1 i32
    t18 = cast t17 to &Maybe<i32>.some
    t19 = attr t18, 0 i32
    t19 = 5 i32
    t20 = load attr
    declare attr Maybe<i32>
    t21 = attr attr, 0 i32
    t21 = 0 i32
    t22 = attr attr, 1 i32
    t23 = cast t22 to &Maybe<i32>.none
    t24 = load attr
    declare attr Maybe<i32>
    t25 = attr attr, 0 i32
    t25 = 0 i32
    t26 = attr attr, 1 i32
    t27 = cast t26 to &Maybe<i32>.none
    t28 = load attr
    declare attr Maybe<i32>
    t29 = attr attr, 0 i32
    t29 = 1 i32
    t30 = attr attr, 1 i32
    t31 = cast t30 to &Maybe<i32>.some
    t32 = attr t31, 0 i32
    t32 = 7 i32
    t33 = load attr
    t34 = array [t15, t20, t24, t28, t33]
    a = t34
    struct Maybe<i8>.none()
    struct Maybe<i8>.some(value i8)
    spec Maybe<i8>(Maybe<i8>.none, Maybe<i8>.some)
    declare s Maybe<i8>[]
    declare attr Maybe<i8>
    t35 = attr attr, 0 i32
    t35 = 1 i32
    t36 = attr attr, 1 i32
    t37 = cast t36 to &Maybe<i8>.some
    t38 = attr t37, 0 i32
    t38 = 97 i8
    t39 = load attr
    declare attr Maybe<i8>
    t40 = attr attr, 0 i32
    t40 = 1 i32
    t41 = attr attr, 1 i32
    t42 = cast t41 to &Maybe<i8>.some
    t43 = attr t42, 0 i32
    t43 = 98 i8
    t44 = load attr
    declare attr Maybe<i8>
    t45 = attr attr, 0 i32
    t45 = 0 i32
    t46 = attr attr, 1 i32
    t47 = cast t46 to &Maybe<i8>.none
    t48 = load attr
    t49 = array [t39, t44, t48]
    s = t49
    declare r i32
    t50 = load a
    t51 = call count_none(t50, 5 i32)
    t52 = mul t51, 10 i32
    r = t52
    t53 = load s
    t54 = access t53, 2 i32
    t55 = attr t54, 0 i32
    t56 = load t55
    if:
        t57 = eq t56, 0 i32
    then t57:
        t58 = load r
        t59 = add t58, 1 i32
        r = t59
    elif:
        t60 = eq t56, 1 i32
    then t60:
        t61 = attr t54, 1 i32
        t62 = cast t61 to &Maybe<i8>.some
        declare c &i8
        t63 = attr t62, 0 i32
        c = t63
    end
    t64 = load s
    t65 = access t64, 0 i32
    t66 = attr t65, 0 i32
    t67 = load t66
    if:
        t68 = eq t67, 1 i32
    then t68:
        t69 = attr t65, 1 i32
        t70 = cast t69 to &Maybe<i8>.some
        declare c &i8
        t71 = attr t70, 0 i32
        c = t71
        t72 = load r
        t73 = add t72, 2 i32
        r = t73
    elif:
        t74 = eq t67, 0 i32
    then t74:
    end
    t75 = load r
    t76 = ref os.argv
    call operator.clean(t76)
    return t75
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

## 017 — template: Promise<T> is pending, ok(value) or fail(String)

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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare r i32
    r = 0 i32
    struct Promise<i32>.pending()
    struct Promise<i32>.ok(value i32)
    struct Promise<i32>.fail(text String)
    spec Promise<i32>(Promise<i32>.pending, Promise<i32>.ok, Promise<i32>.fail)
    declare pending Promise<i32>
    declare attr Promise<i32>
    t12 = attr attr, 0 i32
    t12 = 0 i32
    t13 = attr attr, 1 i32
    t14 = cast t13 to &Promise<i32>.pending
    t15 = load attr
    pending = t15
    declare ready Promise<i32>
    declare attr Promise<i32>
    t16 = attr attr, 0 i32
    t16 = 1 i32
    t17 = attr attr, 1 i32
    t18 = cast t17 to &Promise<i32>.ok
    t19 = attr t18, 0 i32
    t19 = 40 i32
    t20 = load attr
    ready = t20
    declare down Promise<i32>
    declare attr Promise<i32>
    t21 = attr attr, 0 i32
    t21 = 2 i32
    t22 = attr attr, 1 i32
    t23 = cast t22 to &Promise<i32>.fail
    t24 = array "down"
    declare copy String
    t25 = ref copy
    call operator=(t25, t24)
    t26 = load copy
    t27 = attr t23, 0 i32
    t27 = t26
    t28 = load attr
    down = t28
    t29 = attr pending, 0 i32
    t30 = load t29
    if:
        t31 = eq t30, 0 i32
    then t31:
        t32 = load r
        t33 = add t32, 1 i32
        r = t33
    elif:
        t34 = eq t30, 1 i32
    then t34:
        t35 = attr pending, 1 i32
        t36 = cast t35 to &Promise<i32>.ok
        declare value &i32
        t37 = attr t36, 0 i32
        value = t37
    elif:
        t38 = eq t30, 2 i32
    then t38:
        t39 = attr pending, 1 i32
        t40 = cast t39 to &Promise<i32>.fail
        declare text &String
        t41 = attr t40, 0 i32
        text = t41
    end
    t42 = attr ready, 0 i32
    t43 = load t42
    if:
        t44 = eq t43, 1 i32
    then t44:
        t45 = attr ready, 1 i32
        t46 = cast t45 to &Promise<i32>.ok
        declare value &i32
        t47 = attr t46, 0 i32
        value = t47
        t48 = load value
        t49 = load t48
        t50 = load r
        t51 = add t50, t49
        r = t51
    elif:
        t52 = eq t43, 0 i32
    then t52:
    elif:
        t53 = eq t43, 2 i32
    then t53:
        t54 = attr ready, 1 i32
        t55 = cast t54 to &Promise<i32>.fail
        declare text &String
        t56 = attr t55, 0 i32
        text = t56
    end
    t57 = attr down, 0 i32
    t58 = load t57
    if:
        t59 = eq t58, 2 i32
    then t59:
        t60 = attr down, 1 i32
        t61 = cast t60 to &Promise<i32>.fail
        declare text &String
        t62 = attr t61, 0 i32
        text = t62
        t63 = load r
        t64 = add t63, 1 i32
        r = t64
    elif:
        t65 = eq t58, 0 i32
    then t65:
    elif:
        t66 = eq t58, 1 i32
    then t66:
        t67 = attr down, 1 i32
        t68 = cast t67 to &Promise<i32>.ok
        declare value &i32
        t69 = attr t68, 0 i32
        value = t69
    end
    t70 = load r
    t71 = attr down, 0 i32
    t72 = load t71
    if:
        t73 = eq t72, 2 i32
    then t73:
        t74 = attr down, 1 i32
        t75 = cast t74 to &Promise<i32>.fail
        t76 = attr t75, 0 i32
        t77 = ref t76
        t78 = cast t77 to &Array<char>
        call operator.clean(t78)
    end
    t79 = attr ready, 0 i32
    t80 = load t79
    if:
        t81 = eq t80, 2 i32
    then t81:
        t82 = attr ready, 1 i32
        t83 = cast t82 to &Promise<i32>.fail
        t84 = attr t83, 0 i32
        t85 = ref t84
        t86 = cast t85 to &Array<char>
        call operator.clean(t86)
    end
    t87 = attr pending, 0 i32
    t88 = load t87
    if:
        t89 = eq t88, 2 i32
    then t89:
        t90 = attr pending, 1 i32
        t91 = cast t90 to &Promise<i32>.fail
        t92 = attr t91, 0 i32
        t93 = ref t92
        t94 = cast t93 to &Array<char>
        call operator.clean(t94)
    end
    t95 = ref os.argv
    call operator.clean(t95)
    return t70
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

## 018 — template: Vec of T filled with Array push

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
struct Array<i32>(data i32[], size i32, capacity i32, heap Maybe<&Heap>)
struct Vec<i32>(arr Array<i32>)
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
proto strlen(text i8[]) u64
proto memcpy(dst i8[], src i8[], n u64) i8[]
proto calloc(count u64, size u64) i8[]
proto free(ptr i8[]) void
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare x Vec<i32>
    t12 = ref x
    call Vec<i32>.init(t12)
    t13 = attr x, 0 i32
    t14 = ref t13
    t15 = call operator[](t14, 3 i32)
    t16 = load t15
    t15 = 7 i32
    t17 = attr x, 0 i32
    t18 = ref t17
    t19 = call operator[](t18, 3 i32)
    t20 = load t19
    t21 = load t19
    t22 = attr x, 0 i32
    t23 = ref t22
    call operator.clean(t23)
    t24 = ref os.argv
    call operator.clean(t24)
    return t21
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
    elif:
        t18 = eq t8, 0 i32
    then t18:
        t19 = load capacity
        t20 = call Raw<i32>.alloc(t19)
        declare alloc.value Mem<i32>
        alloc.value = t20
        t21 = attr alloc.value, 0 i32
        t22 = load t21
        if:
            t23 = eq t22, 0 i32
        then t23:
            t24 = attr alloc.value, 1 i32
            t25 = cast t24 to &Mem<i32>.ok
            declare grown &i32[]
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
                t39 = call Raw<i32>.copy(t32, t35, t38)
                declare copy.value Mem<i32>
                copy.value = t39
                t40 = attr copy.value, 0 i32
                t41 = load t40
                if:
                    t42 = eq t41, 0 i32
                then t42:
                    t43 = attr copy.value, 1 i32
                    t44 = cast t43 to &Mem<i32>.ok
                    declare p &i32[]
                    t45 = attr t44, 0 i32
                    p = t45
                elif:
                    t46 = eq t41, 1 i32
                then t46:
                    t47 = load grown
                    t48 = load t47
                    call Raw<i32>.release(t48)
                    return
                end
            end
            t49 = load self
            t50 = attr t49, 0 i32
            t51 = load t50
            call Raw<i32>.release(t51)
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
```

## 019 — heap: Raw alloc copy release returns Mem ok or err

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
struct P(x i32, y i32)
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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<i32>.ok(ptr i32[])
struct Mem<i32>.err()
spec Mem<i32>(Mem<i32>.ok, Mem<i32>.err)
struct Mem<P>.ok(ptr P[])
struct Mem<P>.err()
spec Mem<P>(Mem<P>.ok, Mem<P>.err)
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    declare a Mem<i32>
    t12 = call Raw<i32>.alloc(3 i32)
    a = t12
    t13 = attr a, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 0 i32
    then t15:
        t16 = attr a, 1 i32
        t17 = cast t16 to &Mem<i32>.ok
        declare ptr &i32[]
        t18 = attr t17, 0 i32
        ptr = t18
        t19 = load ptr
        t20 = load t19
        t21 = access t20, 0 i32
        t21 = 10 i32
        t22 = load ptr
        t23 = load t22
        t24 = access t23, 1 i32
        t24 = 20 i32
        t25 = load ptr
        t26 = load t25
        t27 = access t26, 2 i32
        t27 = 30 i32
        declare b Mem<i32>
        t28 = call Raw<i32>.alloc(3 i32)
        b = t28
        t29 = attr b, 0 i32
        t30 = load t29
        if:
            t31 = eq t30, 0 i32
        then t31:
            t32 = attr b, 1 i32
            t33 = cast t32 to &Mem<i32>.ok
            declare dst &i32[]
            t34 = attr t33, 0 i32
            dst = t34
            declare c Mem<i32>
            t35 = load dst
            t36 = load t35
            t37 = load ptr
            t38 = load t37
            t39 = call Raw<i32>.copy(t36, t38, 3 i32)
            c = t39
            t40 = attr c, 0 i32
            t41 = load t40
            if:
                t42 = eq t41, 0 i32
            then t42:
                t43 = attr c, 1 i32
                t44 = cast t43 to &Mem<i32>.ok
                declare out &i32[]
                t45 = attr t44, 0 i32
                out = t45
                t46 = array ""
                t47 = load out
                t48 = load t47
                t49 = access t48, 0 i32
                t50 = load t49
                t51 = array " "
                t52 = load out
                t53 = load t52
                t54 = access t53, 1 i32
                t55 = load t54
                t56 = array " "
                t57 = load out
                t58 = load t57
                t59 = access t58, 2 i32
                t60 = load t59
                t61 = array "\n"
                t62 = format "%s%d%s%d%s%d%s", t46, t50, t51, t55, t56, t60, t61
                call io.out(t62)
                free t62
            elif:
                t63 = eq t41, 1 i32
            then t63:
                t64 = array "copy err\n"
                call io.out(t64)
            end
            t65 = load dst
            t66 = load t65
            call Raw<i32>.release(t66)
        elif:
            t67 = eq t30, 1 i32
        then t67:
            t68 = array "b err\n"
            call io.out(t68)
        end
        t69 = load ptr
        t70 = load t69
        call Raw<i32>.release(t70)
    elif:
        t71 = eq t14, 1 i32
    then t71:
        t72 = array "a err\n"
        call io.out(t72)
    end
    declare ps Mem<P>
    t73 = call Raw<P>.alloc(2 i32)
    ps = t73
    t74 = attr ps, 0 i32
    t75 = load t74
    if:
        t76 = eq t75, 0 i32
    then t76:
        t77 = attr ps, 1 i32
        t78 = cast t77 to &Mem<P>.ok
        declare rows &P[]
        t79 = attr t78, 0 i32
        rows = t79
        t80 = load rows
        t81 = load t80
        t82 = access t81, 1 i32
        t83 = attr t82, 1 i32
        t83 = 7 i32
        t84 = array ""
        t85 = load rows
        t86 = load t85
        t87 = access t86, 0 i32
        t88 = attr t87, 0 i32
        t89 = load t88
        t90 = array " "
        t91 = load rows
        t92 = load t91
        t93 = access t92, 1 i32
        t94 = attr t93, 1 i32
        t95 = load t94
        t96 = array "\n"
        t97 = format "%s%d%s%d%s", t84, t89, t90, t95, t96
        call io.out(t97)
        free t97
        t98 = load rows
        t99 = load t98
        call Raw<P>.release(t99)
    elif:
        t100 = eq t75, 1 i32
    then t100:
        t101 = array "p err\n"
        call io.out(t101)
    end
    t102 = ref os.argv
    call operator.clean(t102)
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
fn Raw<P>.alloc(count i32) Mem<P>:
    if:
        t0 = load count
        t1 = lt t0, 0 i32
    then t1:
        declare attr Mem<P>
        t2 = attr attr, 0 i32
        t2 = 1 i32
        t3 = attr attr, 1 i32
        t4 = cast t3 to &Mem<P>.err
        t5 = load attr
        return t5
    end
    declare raw i8[]
    t6 = load count
    t7 = cast t6 to u64
    t8 = sizeof P
    t9 = call calloc(t7, t8)
    raw = t9
    if:
        t10 = load raw
        t11 = array []
        t12 = eq t10, t11
    then t12:
        declare attr Mem<P>
        t13 = attr attr, 0 i32
        t13 = 1 i32
        t14 = attr attr, 1 i32
        t15 = cast t14 to &Mem<P>.err
        t16 = load attr
        return t16
    end
    declare attr Mem<P>
    t17 = attr attr, 0 i32
    t17 = 0 i32
    t18 = attr attr, 1 i32
    t19 = cast t18 to &Mem<P>.ok
    t20 = load raw
    t21 = cast t20 to P[]
    t22 = attr t19, 0 i32
    t22 = t21
    t23 = load attr
    return t23
end
fn Raw<P>.release(data P[]) void:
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

## 020 — template: Raw of i8[] rows, sizeof through T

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
global THREAD_SIZE i32
global LOCK_SIZE i32
global WAKE_SIZE i32
global os.argc i32
global os.argv Array<String>
struct Mem<i8>.ok(ptr i8[])
struct Mem<i8>.err()
spec Mem<i8>(Mem<i8>.ok, Mem<i8>.err)
struct Mem<i8[]>.ok(ptr i8[][])
struct Mem<i8[]>.err()
spec Mem<i8[]>(Mem<i8[]>.ok, Mem<i8[]>.err)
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
    THREAD_SIZE = 8 i32
    LOCK_SIZE = 40 i32
    WAKE_SIZE = 48 i32
    t10 = load ura.argc
    os.argc = t10
    t11 = call os.args()
    os.argv = t11
    t12 = call Raw<i8[]>.alloc(2 i32)
    declare alloc.value Mem<i8[]>
    alloc.value = t12
    t13 = attr alloc.value, 0 i32
    t14 = load t13
    if:
        t15 = eq t14, 0 i32
    then t15:
        t16 = attr alloc.value, 1 i32
        t17 = cast t16 to &Mem<i8[]>.ok
        declare rows &i8[][]
        t18 = attr t17, 0 i32
        rows = t18
        t19 = load rows
        t20 = load t19
        t21 = access t20, 0 i32
        t22 = array "a"
        t21 = t22
        t23 = load rows
        t24 = load t23
        t25 = access t24, 1 i32
        t26 = array "b"
        t25 = t26
        t27 = array ""
        t28 = load rows
        t29 = load t28
        t30 = access t29, 0 i32
        t31 = load t30
        t32 = array " "
        t33 = load rows
        t34 = load t33
        t35 = access t34, 1 i32
        t36 = load t35
        t37 = array "\n"
        t38 = format "%s%s%s%s%s", t27, t31, t32, t36, t37
        call io.out(t38)
        free t38
        t39 = load rows
        t40 = load t39
        call Raw<i8[]>.release(t40)
    elif:
        t41 = eq t14, 1 i32
    then t41:
        t42 = array "err\n"
        call io.out(t42)
    end
    t43 = ref os.argv
    call operator.clean(t43)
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
fn Raw<i8[]>.release(data i8[][]) void:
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

