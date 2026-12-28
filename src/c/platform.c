#include "./header.h"

// PLATFORM
//     everything that differs between linux, macOS and Windows,
//     and between LLVM versions

#if WINDOWS_MACHINE
#    include <direct.h>
#    include <io.h>

//     windows.h clashes with INT, FLOAT and TOKEN_TYPE
typedef unsigned long DWORD;
typedef void *HANDLE;

typedef struct {
    DWORD cb;
    char rest[sizeof(void *) == 8 ? 96 : 64];
} STARTUPINFOA;

typedef struct {
    HANDLE hProcess;
    HANDLE hThread;
    DWORD dwProcessId;
    DWORD dwThreadId;
} PROCESS_INFORMATION;

#    define MAX_PATH 260
#    define INFINITE 0xFFFFFFFF
#    define WAIT_TIMEOUT 258
#    define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#    define FILE_ATTRIBUTE_REPARSE_POINT 0x400

__declspec(dllimport) DWORD __stdcall GetFileAttributesA(const char *);
__declspec(dllimport) DWORD __stdcall GetModuleFileNameA(HANDLE, char *, DWORD);
__declspec(dllimport) DWORD __stdcall GetTempPathA(DWORD, char *);
__declspec(dllimport) unsigned __stdcall GetTempFileNameA(const char *, const char *, unsigned, char *);
__declspec(dllimport) int __stdcall RemoveDirectoryA(const char *);
__declspec(dllimport) void __stdcall Sleep(DWORD);

__declspec(dllimport) int __stdcall CreateProcessA(const char *, char *, void *, void *, int, DWORD, void *, const char *, STARTUPINFOA *, PROCESS_INFORMATION *);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE, DWORD);
__declspec(dllimport) int __stdcall GetExitCodeProcess(HANDLE, DWORD *);
__declspec(dllimport) int __stdcall TerminateProcess(HANDLE, unsigned);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE);

/* ============================================================ */
/*  POSIX CALLS MINGW LEAVES OUT                                */
/* ============================================================ */

int lstat2(char *path, struct stat *info) {
    DWORD attributes = GetFileAttributesA(path);
    bool is_link = attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_REPARSE_POINT);
    if (is_link) {
        memset(info, 0, sizeof(*info));
        info->st_mode = S_IFLNK;
        return 0;
    }

    return stat(path, info);
}

ssize_t getline2(char **line, size_t *size, ioFile in) {
    if (*line == NULL || *size < 128) {
        *size = 128;
        *line = realloc(*line, *size);
    }

    size_t length = 0;
    int letter;
    while ((letter = fgetc(in)) != EOF) {
        if (length + 2 > *size) {
            *size *= 2;
            *line = realloc(*line, *size);
        }

        (*line)[length++] = letter;
        if (letter == '\n')
            break;
    }

    (*line)[length] = 0;
    return length ? (ssize_t)length : -1;
}

void sleep2(int seconds) {
    Sleep(seconds * 1000);
}

//     a reused temp file, copied out on fclose
//     fmt runs while ucg_text is open, so a few slots
ioFile open_memstream2(char **text, size_t *size) {
    for (int i = 0; i < 4; i++) {
        if (ucg.stream_texts[i])
            continue;

        if (ucg.stream_files[i] == NULL) {
            char folder[MAX_PATH];
            char path[MAX_PATH];
            GetTempPathA(MAX_PATH, folder);
            GetTempFileNameA(folder, "ura", 0, path);
            ucg.stream_files[i] = fopen(path, "w+bD");
        }

        rewind(ucg.stream_files[i]);
        ucg.stream_texts[i] = text;
        ucg.stream_sizes[i] = size;
        return ucg.stream_files[i];
    }

    return NULL;
}

int fclose2(ioFile file) {
    for (int i = 0; i < 4; i++) {
        if (ucg.stream_files[i] != file || ucg.stream_texts[i] == NULL)
            continue;

        long length = ftell(file);
        rewind(file);

        char *text = malloc(length + 1);
        size_t size = fread(text, 1, length, file);
        text[size] = 0;

        *ucg.stream_texts[i] = text;
        *ucg.stream_sizes[i] = size;
        ucg.stream_texts[i] = NULL;
        return 0;
    }

    return (fclose)(file);
}

#elif APPLE_MACHINE
#    include <mach-o/dyld.h>
#endif

/* ============================================================ */
/*  PATHS                                                       */
/* ============================================================ */

//     C:\a\b     C:/a/b on Windows
char *set_path_separator(char *path, char separator) {
    char other = separator == '/' ? '\\' : '/';

    for (int i = 0; WINDOWS_MACHINE && path[i]; i++) {
        if (path[i] == other)
            path[i] = separator;
    }

    return path;
}

char *getcwd2(void) {
    char *path = getcwd(NULL, 0);
    if (path == NULL) {
        eprint("%s:%d getcwd failed\n", HERE, LINE);
        exit(1);
    }

    char *copy = fmt("%s", path);
    free(path);
    return set_path_separator(copy, '/');
}

char *home2(void) {
    char *home = getenv("HOME");
    // clang-format off
    if (home == NULL) home = getenv("USERPROFILE");
    if (home == NULL) home = ".";
    // clang-format on

    if (WINDOWS_MACHINE)
        home = set_path_separator(fmt("%s", home), '/');
    return home;
}

char *dirname2(char *path) {
#if WINDOWS_MACHINE
    char *copy = set_path_separator(fmt("%s", path), '/');
    int end = strlen(copy);

    while (end > 1 && copy[end - 1] == '/')
        end--;
    while (end > 0 && copy[end - 1] != '/')
        end--;

    if (end == 0)
        return ".";
    if (end > 1 && copy[end - 2] != ':')
        end--;

    copy[end] = 0;
    return copy;
#else
    return dirname(fmt("%s", path));
#endif
}

char *realpath2(char *path) {
#if WINDOWS_MACHINE
    char *real = NULL;
    if (_access(path, 0) == 0)
        real = _fullpath(NULL, path, PATH_MAX);
#else
    char *real = realpath(path, NULL);
#endif

    if (real == NULL)
        return path;

    char *copy = fmt("%s", real);
    free(real);
    return set_path_separator(copy, '/');
}

//     /proc/self/exe           Linux
//     _NSGetExecutablePath     macOS
//     GetModuleFileNameA       Windows
char *ura_self_path(void) {
    char buffer[PATH_MAX];

#if WINDOWS_MACHINE
    DWORD length = GetModuleFileNameA(NULL, buffer, PATH_MAX);
    if (length == 0 || length >= PATH_MAX)
        return NULL;

    return set_path_separator(fmt("%s", buffer), '/');

#elif APPLE_MACHINE
    uint32_t size = PATH_MAX;
    if (_NSGetExecutablePath(buffer, &size) != 0)
        return NULL;

    return realpath2(fmt("%s", buffer));

#else
    ssize_t length = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (length < 0)
        return NULL;

    buffer[length] = 0;
    return fmt("%s", buffer);
#endif
}

/* ============================================================ */
/*  FILES                                                       */
/* ============================================================ */

void mkdir2(char *path) {
#if WINDOWS_MACHINE
    bool failed = _mkdir(path) != 0;
#else
    bool failed = mkdir(path, 0755) != 0;
#endif

    if (failed && errno != EEXIST) {
        eprint("%s:%d mkdir failed\n", HERE, LINE);
        exit(1);
    }
}

void symlink2(char *src, char *dest) {
#if WINDOWS_MACHINE
    //     a junction needs no admin rights
    RemoveDirectoryA(dest);

    bool is_absolute = src[0] == '/' || (src[0] && src[1] == ':');
    char *target = realpath2(is_absolute ? src : fmt("%s/%s", dirname2(dest), src));
    char *paths = set_path_separator(fmt("'%s' '%s'", dest, target), '\\');

    bool is_linked = system(shell_cmd(fmt("mklink /J %s >/dev/null", paths))) == 0;
#else
    unlink(dest);
    bool is_linked = symlink(src, dest) == 0;
#endif

    if (!is_linked) {
        eprint("%s:%d can't link %s to %s\n", HERE, LINE, dest, src);
        exit(1);
    }
}

void ura_unlink_symlink(char *path) {
    struct stat info;
    if (lstat(path, &info) != 0 || !S_ISLNK(info.st_mode))
        return;

#if WINDOWS_MACHINE
    RemoveDirectoryA(path);
#else
    unlink(path);
#endif
}

void remove2(char *path) {
#if WINDOWS_MACHINE
    char *cmd[] = { "cmd", "/c", "rmdir", "/s", "/q", path, NULL };
#else
    char *cmd[] = { "rm", "-rf", path, NULL };
#endif

    run_cmd(cmd, NULL);
}

/* ============================================================ */
/*  PROCESSES                                                   */
/* ============================================================ */

//     git -C 'dir' 2>/dev/null     Windows     git -C "dir" 2>NUL
char *shell_cmd(char *cmd) {
#if WINDOWS_MACHINE
    char *out = fmt("%s", cmd);
    for (int i = 0; out[i]; i++) {
        if (out[i] == '\'')
            out[i] = '"';
    }

    char *null = strstr(out, "/dev/null");
    if (null)
        out = fmt("%.*sNUL%s", (int)(null - out), out, null + 9);

    return fmt("\"%s\"", out);
#else
    return cmd;
#endif
}

//     start argv in the background
pid_t spawn_cmd(char **argv) {
#if WINDOWS_MACHINE
    char *line = "";
    for (int i = 0; argv[i]; i++)
        line = fmt("%s\"%s\" ", line, argv[i]);

    STARTUPINFOA startup = { .cb = sizeof(startup) };
    PROCESS_INFORMATION process;
    if (!CreateProcessA(NULL, line, NULL, NULL, 1, 0, NULL, NULL, &startup, &process))
        return -1;

    CloseHandle(process.hThread);
    return (pid_t)process.hProcess;
#else
    pid_t pid = fork();
    if (pid == 0) {
        execvp(argv[0], argv);
        _exit(127);
    }

    return pid;
#endif
}

//     exit code, or -1 while a polled process still runs
int wait_cmd(pid_t pid, bool poll) {
    if (pid <= 0)
        return 127;

#if WINDOWS_MACHINE
    HANDLE process = (HANDLE)pid;
    DWORD timeout = poll ? 0 : INFINITE;
    if (WaitForSingleObject(process, timeout) == WAIT_TIMEOUT)
        return -1;

    DWORD code = 1;
    GetExitCodeProcess(process, &code);
    CloseHandle(process);
    return code;
#else
    int status = 0;
    if (waitpid(pid, &status, poll ? WNOHANG : 0) == 0)
        return -1;

    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
#endif
}

void kill_cmd(pid_t pid) {
#if WINDOWS_MACHINE
    TerminateProcess((HANDLE)pid, 1);
#else
    kill(pid, SIGTERM);
#endif

    wait_cmd(pid, false);
}

//     become argv, returns only on failure
void exec_cmd(char **argv) {
#if WINDOWS_MACHINE
    exit(run_cmd(argv, "-"));
#else
    execv(argv[0], argv);
#endif
}

//     out_path "-"     keep stdout and stderr
//     NULL             quiet
//     a path           stdout goes there
int run_cmd(char **argv, char *out_path) {
    if (out_path && strcmp2(out_path, "-"))
        return wait_cmd(spawn_cmd(argv), false);

    char *quiet_path = WINDOWS_MACHINE ? "NUL" : "/dev/null";
    int quiet = open(quiet_path, O_WRONLY);
    int out = quiet;
    if (out_path != NULL)
        out = open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    fflush(stdout);
    int saved_out = dup(1);
    int saved_err = dup(2);
    dup2(out, 1);
    dup2(quiet, 2);

    pid_t pid = spawn_cmd(argv);

    dup2(saved_out, 1);
    dup2(saved_err, 2);
    close(saved_out);
    close(saved_err);

    if (out != quiet)
        close(out);
    close(quiet);

    return wait_cmd(pid, false);
}

/* ============================================================ */
/*  UPGRADE                                                     */
/* ============================================================ */

char *ura_release_asset(void) {
    char *os = APPLE_MACHINE ? "darwin" : OS_NAME;
    char *arch = strcmp2(ARCH_NAME, "arm64") ? "aarch64" : ARCH_NAME;

    return fmt("ura-%s-%s%s", os, arch, EXE_EXTENSION);
}

char *installer_command(char *prefix) {
#if WINDOWS_MACHINE
    return fmt(
        "powershell -NoProfile -Command \"$env:URA_PREFIX='%s'; irm https://uranest.github.io/website/install.ps1 | iex\"",
        prefix
    );
#else
    return fmt("URA_PREFIX='%s' sh -c \"curl -fsSL https://uranest.github.io/website/install.sh | sh\"", prefix);
#endif
}

//     Windows can't overwrite a running binary, so it moves aside first
bool replace_file(char *from, char *to) {
#if WINDOWS_MACHINE
    char *old = fmt("%s.old", to);
    remove(old);

    bool replaced = rename(to, old) == 0 && rename(from, to) == 0;
    if (replaced)
        remove(old);
    else
        rename(old, to);
#else
    bool replaced = rename(from, to) == 0;
#endif

    if (!replaced)
        remove(from);
    return replaced;
}

/* ============================================================ */
/*  LIBRARIES                                                   */
/* ============================================================ */

char **library_folders(void) {
    static char *folders[] = {
        NULL,

#if WINDOWS_MACHINE
        "C:/Windows/System32",
        "C:/Program Files/LLVM/bin",
        "C:/Program Files/OpenSSL-Win64/bin",
        "C:/msys64/mingw64/bin",
        "C:/msys64/ucrt64/bin",
        "C:/msys64/clang64/bin",
        "/mingw64/bin",
        "/mingw64/lib",

#elif APPLE_MACHINE
        "/opt/homebrew/lib",
        "/usr/local/lib",
        "/opt/local/lib",
        "/usr/lib",

#else
        "/usr/local/lib",
        "/usr/lib/x86_64-linux-gnu",
        "/usr/lib/aarch64-linux-gnu",
        "/usr/lib/arm-linux-gnueabihf",
        "/usr/lib/i386-linux-gnu",
        "/usr/lib/riscv64-linux-gnu",
        "/usr/lib/powerpc64le-linux-gnu",
        "/usr/lib/s390x-linux-gnu",
        "/usr/lib64",
        "/usr/lib",
        "/usr/local/cuda/lib64",
        "/usr/local/cuda/lib",
        "/opt/cuda/lib64",
#endif

        NULL,
    };

    folders[0] = fmt("%s/.local/lib", home2());
    return folders;
}

char *find_system_library(char *name) {
#if WINDOWS_MACHINE
    if (strcmp2(name, "cuda"))
        name = "nvcuda";
#endif
    char **folders = library_folders();
    for (int i = 0; folders[i]; i++) {
        char *path = ucg_find_lib_in(folders[i], name);
        if (path)
            return path;
    }

#if WINDOWS_MACHINE
    char *search = getenv("PATH");
    char *folder = search ? fmt("%s", search) : "";

    while (folder[0]) {
        char *end = strchr(folder, PATH_SEPARATOR);
        if (end)
            *end = 0;

        char *path = ucg_find_lib_in(folder, name);
        if (path || end == NULL)
            return path;

        folder = end + 1;
    }

#elif APPLE_MACHINE
    char *framework = fmt("/System/Library/Frameworks/%s.framework", name);
    if (is_dir(framework))
        return framework;

    //     macOS keeps its own libraries in the dyld cache
    char *system[] = { "c", "m", "dl", "pthread", "z", "curl", "sqlite3", "iconv", "ncurses" };
    for (size_t i = 0; i < sizeof(system) / sizeof(*system); i++) {
        if (strcmp2(name, system[i]))
            return fmt("-l%s", name);
    }
#endif

    return NULL;
}

//     clang     /usr/bin/clang     C:/msys64/ucrt64/bin/clang.exe
char *find_binary(char *name) {
#if WINDOWS_MACHINE
    char *extensions[] = { ".exe", ".cmd", ".bat", strchr(name, '.') ? "" : ".com" };
#else
    char *extensions[] = { "" };
#endif

    char *search = getenv("PATH");
    char *folder = search ? fmt("%s", search) : "";

    while (folder[0]) {
        char *end = strchr(folder, PATH_SEPARATOR);
        if (end)
            *end = 0;

        for (size_t i = 0; folder[0] && i < sizeof(extensions) / sizeof(*extensions); i++) {
            char *path = fmt("%s/%s%s", folder, name, extensions[i]);
            if (access(path, X_OK) == 0 && !is_dir(path))
                return path;
        }

        if (end == NULL)
            break;
        folder = end + 1;
    }

    return NULL;
}

//     the program finds this library when it runs
//     Windows copies native DLLs beside it, elsewhere an rpath
char *library_runtime_path(char *folder, char *program) {
#if WINDOWS_MACHINE
    if (strcmp2(folder_name(folder), "native")) {
        char *copy = fmt("copy \"%s/*.dll\" \"%s\" > NUL", folder, dirname2(program));
        system(shell_cmd(set_path_separator(copy, '\\')));
    }
    return NULL;
#else
    bool is_system = strcmp2(folder, "/usr/lib") || strcmp2(folder, "/usr/lib64") || strstr(folder, "-linux-gnu");
    if (is_system)
        return NULL;

    return fmt("-Wl,-rpath,%s", folder);
#endif
}

/* ============================================================ */
/*  LLVM                                                        */
/* ============================================================ */

#if LLVM_VERSION_MAJOR >= 13
#    undef LLVM_C_STRICT_PROTOTYPES_BEGIN
#    undef LLVM_C_STRICT_PROTOTYPES_END
#    define LLVM_C_STRICT_PROTOTYPES_BEGIN
#    define LLVM_C_STRICT_PROTOTYPES_END
#    include <llvm-c/Transforms/PassBuilder.h>
#else
#    include <llvm-c/Transforms/PassManagerBuilder.h>
#endif

//     -O2     LLVM 13+  default<O2>
//             LLVM 12   PassManagerBuilder O2
void llvm_optimize(void) {
    if (!ura.opt || ura.opt == '0')
        return;

    char opt = strchr2("13sz", ura.opt) ? ura.opt : '2';

#if LLVM_VERSION_MAJOR >= 13
    char pipeline[] = "default<O2>";
    pipeline[9] = opt;

    LLVMPassBuilderOptionsRef options = LLVMCreatePassBuilderOptions();
    LLVMErrorRef error = LLVMRunPasses(ucg.module, pipeline, ucg.machine, options);
    LLVMDisposePassBuilderOptions(options);

    if (error) {
        char *message = LLVMGetErrorMessage(error);
        assert_error_at(NULL, 0, 0, fmt("LLVM passes failed: %s", message), NULL);
        LLVMDisposeErrorMessage(message);
    }
#else
    unsigned level = opt == '1' ? 1 : opt == '3' ? 3 : 2;
    unsigned size = opt == 's' ? 1 : opt == 'z' ? 2 : 0;

    LLVMPassManagerRef function_passes = LLVMCreateFunctionPassManagerForModule(ucg.module);
    LLVMPassManagerRef module_passes = LLVMCreatePassManager();

    LLVMPassManagerBuilderRef builder = LLVMPassManagerBuilderCreate();
    LLVMPassManagerBuilderSetOptLevel(builder, level);
    LLVMPassManagerBuilderSetSizeLevel(builder, size);
    LLVMPassManagerBuilderPopulateFunctionPassManager(builder, function_passes);
    LLVMPassManagerBuilderPopulateModulePassManager(builder, module_passes);
    LLVMPassManagerBuilderDispose(builder);

    LLVMInitializeFunctionPassManager(function_passes);
    for (Value fn = LLVMGetFirstFunction(ucg.module); fn; fn = LLVMGetNextFunction(fn))
        LLVMRunFunctionPassManager(function_passes, fn);
    LLVMFinalizeFunctionPassManager(function_passes);

    LLVMRunPassManager(module_passes, ucg.module);

    LLVMDisposePassManager(function_passes);
    LLVMDisposePassManager(module_passes);
#endif
}

//     arm-linux-gnueabihf     armv7-unknown-linux-gnueabihf
char *target_triple(void) {
    char *host = LLVMGetDefaultTargetTriple();
    char *triple = LLVMNormalizeTargetTriple(host);
    LLVMDisposeMessage(host);

#if defined(__arm__) && defined(__ARM_PCS_VFP)
    //     hard-float arm needs the VFP registers of armv7
    if (strncmp2(triple, "arm-", 4)) {
        char *armv7 = LLVMCreateMessage(fmt("armv7%s", triple + 3));
        LLVMDisposeMessage(triple);
        triple = armv7;
    }
#endif

    return triple;
}

TargetMachine create_target_machine(Target target, char *triple, CodeGenOptLevel level) {
    char *features = "";

#if defined(__riscv)
    //     Linux riscv64 links only double-float objects
    features = "+m,+a,+f,+d,+c";
    LLVMMetadataRef abi = LLVMMDStringInContext2(ucg.ctx, "lp64d", 5);
    LLVMAddModuleFlag(ucg.module, LLVMModuleFlagBehaviorError, "target-abi", 10, abi);
#endif

    return LLVMCreateTargetMachine(target, triple, "", features, level, LLVMRelocPIC, LLVMCodeModelDefault);
}

/* ============================================================ */
/*  C ABI                                                       */
/* ============================================================ */

//     ura code writes u64 and i64, and C may want another width
//     each signature starts with the return value, then one letter per parameter
//     s size_t     l long     t time_t     i int     k SOCKET
void set_c_widths(Ucg *fn) {
    char *signatures[][2] = {
        { "---s", " _strnicmp clGetDeviceInfo memchr memcmp memcpy memmove memset "
            "strncasecmp strncat strncmp strncpy wcsncat wcsncmp wcsncpy " },
        { "---ss", " bsearch " },
        { "--l", " crypt_gensalt_rn fseek " },
        { "--s", " _snprintf bson_new_from_json bzero realloc snprintf strndup " },
        { "--ss", " qsort " },
        { "-s", " malloc " },
        { "-ss", " aligned_alloc calloc " },
        { "-tt", " difftime " },
        { "l", " atol clock ftell strtol strtoul " },
        { "l--l", " SSL_ctrl " },
        { "ll", " labs " },
        { "s", " strcspn strlen strspn wcrtomb wcslen " },
        { "s--s", " mbrtowc mbsrtowcs wcsrtombs " },
        { "s-s", " strftime strnlen " },
        { "s-ss", " fread fwrite " },
        { "t", " mktime time " },
#if WINDOWS_MACHINE
        { "----s", " inet_ntop " },
        { "---s", " _fullpath " },
        { "--s", " CreateThread " },
        { "-k", " bind closesocket connect getpeername getsockname getsockopt "
            "ioctlsocket listen setsockopt shutdown " },
        { "ik-i", " recv recvfrom send sendto " },
        { "k", " socket " },
        { "kk", " accept " },
        { "s", " _spawnvp " },
        { "s-s", " _cwait " },
#else
        { "----i", " inet_ntop " },
        { "--l", " ftruncate seekdir " },
        { "--s", " getcwd gethostname madvise mprotect msync munmap " },
        { "--s---l", " mmap " },
        { "-s", " pthread_detach pthread_join " },
        { "-ss", " pthread_equal " },
        { "l", " sysconf telldir " },
        { "l-l", " lseek " },
        { "s", " pthread_self " },
        { "s--s", " read readlink recv recvfrom send sendto write " },
#endif
    };

    char *key = fmt(" %s ", fn->name);
    char *signature = NULL;
    for (size_t i = 0; signature == NULL && i < sizeof(signatures) / sizeof(*signatures); i++) {
        if (strstr(signatures[i][1], key))
            signature = signatures[i][0];
    }
    if (signature == NULL)
        return;

    bool is_32_bit = sizeof(void *) == 4;
    for (int i = 0; signature[i] && i <= fn->params_count; i++) {
        Ucg *slot = i == 0 ? fn : fn->params[i - 1];
        Ucg *type = i == 0 ? fn->ret : slot->data_type;
        if (type == NULL || type->type != INT)
            continue;

        char kind = signature[i];
        bool narrow = (kind == 's' && is_32_bit) || (kind == 'l' && sizeof(long) == 4)
            || (kind == 't' && is_32_bit && !WINDOWS_MACHINE) || kind == 'i';
        bool widen = kind == 'k' && !is_32_bit;

        if ((narrow && type->bits == 64) || (widen && type->bits == 32))
            slot->flags |= UCG_C_WIDTH;
    }
}

TypeRef c_width_type(Ucg *type) {
    int bits = type->bits > 32 ? 32 : 64;
    return LLVMIntTypeInContext(ucg.ctx, bits);
}

//     C headers rename some symbols before linking
char *c_symbol(char *name) {
#if WINDOWS_MACHINE
    char *renamed[][2] = {
        { "time", "_time64" },
        { "mktime", "_mktime64" },
        { "difftime", "_difftime64" },
        { "gmtime_s", "_gmtime64_s" },
        { "localtime_s", "_localtime64_s" },
        { "fdopen", "_fdopen" },
        { "fileno", "_fileno" },
        { "strdup", "_strdup" },
    };

    for (size_t i = 0; i < sizeof(renamed) / sizeof(*renamed); i++) {
        if (strcmp2(name, renamed[i][0]))
            return renamed[i][1];
    }

#elif APPLE_MACHINE && X86_MACHINE
    char *inode64[] = { "stat", "fstat", "lstat", "opendir", "readdir" };

    for (size_t i = 0; i < sizeof(inode64) / sizeof(*inode64); i++) {
        if (strcmp2(name, inode64[i]))
            return fmt("%s$INODE64", name);
    }
#endif

    return name;
}

void set_c_convention(Ucg *fn) {
    //     C callers expect small integers widened
    for (int i = -1; !X86_MACHINE && i < fn->params_count; i++) {
        Ucg *type = i < 0 ? fn->ret : fn->params[i]->data_type;
        if (type == NULL || type->type != INT || type->bits >= 32)
            continue;

        char *kind = (type->flags & UCG_UINT) || type->bits == 1 ? "zeroext" : "signext";
        unsigned id = LLVMGetEnumAttributeKindForName(kind, strlen(kind));
        LLVMAddAttributeAtIndex(fn->elem, i + 1, LLVMCreateEnumAttribute(ucg.ctx, id, 0));
    }

#if WINDOWS_MACHINE && defined(__i386__)
    //     Win32 calls on i686 are stdcall, the CRT ones in crt.ura are cdecl
    char *path = fn->file ? fn->file->path : "";
    bool is_win32 = strstr(path, "/windows/") && !ends_with(path, "crt.ura");
    if (is_win32)
        LLVMSetFunctionCallConv(fn->elem, LLVMX86StdcallCallConv);
#endif
}
