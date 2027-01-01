/*
 * ┌─────────────────────────────────────────────────────────────────┐
 * │                                                                 │
 * │    _    _   _____                                               │
 * │   | |  | | |  __ \      /\           header.h                   │
 * │   | |  | | | |__) |    /  \          types, tables, prototypes  │
 * │   | |  | | |  _  /    / /\ \                                    │
 * │   | |__| | | | \ \   / ____ \        Mohammed Hrima             │
 * │    \____/  |_|  \_\ /_/    \_\       mohammedxhrima@gmail.com   │
 * │                                                                 │
 * │   prototypes written by build. humans need not apply.           │
 * │                                                                 │
 * └─────────────────────────────────────────────────────────────────┘
 */

#pragma once

/* ============================================================ */
/*  INCLUDES                                                    */
/* ============================================================ */

#include <assert.h>
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <float.h>
#include <libgen.h>
#include <limits.h>
#include <math.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#ifndef _WIN32
#    include <sys/wait.h>
#endif
#include <unistd.h>

// LLVM
#include <llvm/Config/llvm-config.h>
#include <llvm-c/Analysis.h>
#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <llvm-c/DebugInfo.h>
#include <llvm-c/Target.h>
#include <llvm-c/TargetMachine.h>

// LLVM JIT
#include <llvm-c/LLJIT.h>
#include <llvm-c/Orc.h>

/* ============================================================ */
/*  PLATFORM                                                    */
/* ============================================================ */

#if defined(_WIN32)
#    define APPLE_MACHINE   0
#    define LINUX_MACHINE   0
#    define WINDOWS_MACHINE 1

#    define OS_NAME        "windows"
#    define EXE_EXTENSION  ".exe"
#    define PATH_SEPARATOR ';'

typedef FILE *ioFile;

//     POSIX calls MinGW leaves out, written in platform.c
#    define S_IFLNK    0xA000
#    define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)

#    define lstat          lstat2
#    define getline        getline2
#    define sleep          sleep2
#    define open_memstream open_memstream2
#    define fclose(file)   fclose2(file)

#elif defined(__APPLE__)
#    define APPLE_MACHINE   1
#    define LINUX_MACHINE   0
#    define WINDOWS_MACHINE 0

#    define OS_NAME        "macos"
#    define EXE_EXTENSION  ""
#    define PATH_SEPARATOR ':'

typedef FILE *ioFile;

#else
#    define APPLE_MACHINE   0
#    define LINUX_MACHINE   1
#    define WINDOWS_MACHINE 0

#    define OS_NAME        "linux"
#    define EXE_EXTENSION  ""
#    define PATH_SEPARATOR ':'

typedef struct _IO_FILE *ioFile;
#endif

#if defined(__aarch64__) || defined(__arm64__) || defined(_M_ARM64)
#    define ARCH_NAME "arm64"
#elif defined(__riscv) && defined(__riscv_xlen) && __riscv_xlen == 64
#    define ARCH_NAME "riscv64"
#elif defined(__i386__) || defined(_M_IX86)
#    define ARCH_NAME "i686"
#elif defined(__arm__)
#    define ARCH_NAME "arm"
#elif defined(__powerpc64__) || defined(__ppc64__)
#    define ARCH_NAME "ppc64le"
#elif defined(__s390x__)
#    define ARCH_NAME "s390x"
#else
#    define ARCH_NAME "x86_64"
#endif

#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
#    define X86_MACHINE 1
#else
#    define X86_MACHINE 0
#endif

// LLVM TYPEDEFS
typedef LLVMTypeRef TypeRef;
typedef LLVMContextRef Context;
typedef LLVMModuleRef Module;
typedef LLVMBuilderRef Builder;
typedef LLVMBasicBlockRef Bloc;
typedef LLVMValueRef Value;
typedef LLVMTargetDataRef TargetData;
typedef LLVMTargetRef Target;
typedef LLVMTargetMachineRef TargetMachine;
typedef LLVMCodeGenOptLevel CodeGenOptLevel;
typedef LLVMCodeGenFileType CodeGenFileType;
typedef LLVMIntPredicate IntPredicate;
typedef LLVMRealPredicate RealPredicate;
typedef LLVMTypeKind TypeKind;
typedef LLVMAttributeRef AttributeRef;
typedef LLVMMetadataRef MetadataRef;
typedef LLVMDIBuilderRef DIBuilder;
typedef LLVMOpcode OpCode;

/* ============================================================ */
/*  BASIC MACROS                                                */
/* ============================================================ */

#ifndef bool
#    define bool  int
#    define true  1
#    define false 0
#endif

#define HERE        __FILE__
#define LINE        __LINE__
#define FUNC        __func__
#define TAB         4

#define URA_VERSION "0.5.0"
#define UCG_MAX_INT_BITS 256

#ifndef DEBUG
#    define DEBUG 1
#endif

#if defined(__GNUC__) || defined(__clang__)
#    define PRINTF_ATTR(f, a) __attribute__((__format__(__printf__, f, a)))
#else
#    define PRINTF_ATTR(f, a)
#endif

#define print(...)       (DEBUG ? fputs(fmt(__VA_ARGS__), stdout) : 0)
#define fprint(out, ...) fputs(fmt(__VA_ARGS__), out)
#define eprint(...)      fputs(fmt(__VA_ARGS__), stderr)
#define help(...)        fputs(fmt(__VA_ARGS__), stdout)

#define ucg_add(...)          append(ucg.errors, ((UcgError){ __VA_ARGS__ }))
#define ucg_error(_s, _e, ...) ucg_add(ura.file, _s, _e, fmt(__VA_ARGS__))
#define ucg_token(t, ...)    ucg_add(t->file, t->s, t->e, fmt(__VA_ARGS__))
#define ucg_fail(...)         ucg_add(NULL, 0, 0, fmt(__VA_ARGS__))
#define ucg_help(...)         ucg.errors[ucg.errors_count - 1].help = fmt(__VA_ARGS__)
/* ============================================================ */
/*  FEATURE FLAGS                                               */
/* ============================================================ */

#ifndef TOKENIZE
#    define TOKENIZE 1
#endif

#if TOKENIZE
#    define AST 1
#endif

#if AST
#    define ANALYZE 1
#endif

#if ANALYZE
#    define ASM 1
#endif

/* ============================================================ */
/*  DYNAMIC ARRAY                                               */
/* ============================================================ */

#define expand(T, e) \
    T *e;            \
    long e##_count;  \
    long e##_size;

#define zero_init(e) \
    e = NULL;        \
    e##_count = 0;   \
    e##_size = 0;

#define append(p, c)                                              \
    {                                                             \
        __typeof__(*p) appended = (c);                            \
        if (p##_size == 0)                                        \
            p = arena_alloc((p##_size = 10), sizeof(*p));         \
        else if (p##_count + 2 == p##_size) {                     \
            void *tmp = arena_alloc((p##_size *= 2), sizeof(*p)); \
            memcpy(tmp, p, (p##_count * sizeof(*p)));             \
            p = tmp;                                              \
        }                                                         \
        p[p##_count++] = appended;                                \
    }

/* ============================================================ */
/*  TEXT COLORS                                                 */
/* ============================================================ */

#define RESET            "\033[0m"
#define BOLD             "\033[1m"
#define GREEN(pattern)       BOLD "\033[0;32m" pattern RESET
#define MAGENTA(pattern)     BOLD "\033[0;35m" pattern RESET
#define YELLOW(pattern)      BOLD "\033[0;33m" pattern RESET
#define RED(pattern)         BOLD "\033[0;31m" pattern RESET
#define CYAN(pattern)        BOLD "\033[0;36m" pattern RESET
#define DIM(pattern)         "\033[2m" pattern RESET

/* ============================================================ */
/*  PRINTING	                                                */
/* ============================================================ */

#define print(...)       (DEBUG ? fputs(fmt(__VA_ARGS__), stdout) : 0)
#define fprint(out, ...) fputs(fmt(__VA_ARGS__), out)
#define eprint(...)      fputs(fmt(__VA_ARGS__), stderr)
#define help(...)        fputs(fmt(__VA_ARGS__), stdout)

/* ============================================================ */
/*  FORWARD DECLARATIONS                                        */
/* ============================================================ */

// ENUMS
typedef enum Type Type;

// STRUCTS
typedef struct Arena Arena;
typedef struct Keyword Keyword;
typedef struct Node Node;
typedef struct Token Token;
typedef struct Ucg Ucg;
typedef struct UcgError UcgError;
typedef struct ucgFile ucgFile;
typedef struct GlobalUra GlobalUra;
typedef struct GlobalUcg GlobalUcg;

/* ============================================================ */
/*  ENUMS                                                       */
/* ============================================================ */

#define FLAG_HAS(bits, flag) (((bits) & (flag)) != 0)
#define FLAG_ON(bits, flag)  ((bits) |= (flag))
#define FLAG_OFF(bits, flag) ((bits) &= ~(flag))
#define FLAG_PUT(bits, flag, on) ((on) ? FLAG_ON(bits, flag) : FLAG_OFF(bits, flag))

//     tokens ast ucg ll     4 stages
//     -ast     PRINT_AST  1<<1
//     -oast    SAVE_AST   1<<5     print << 4
enum Flag {
    PRINT_TOKENS = 1 << 0,
    PRINT_AST = 1 << 1,
    PRINT_UCG = 1 << 2,
    PRINT_LL = 1 << 3,
    SAVE_AST = 1 << 5,
    SAVE_UCG = 1 << 6,
    SAVE_LL = 1 << 7,
    OUTPUT_EXE = 1 << 8,
    OUTPUT_SHARED = 1 << 9,
    OUTPUT_STATIC = 1 << 10,
    URA_SAN = 1 << 16,
    URA_RUN = 1 << 17,
    URA_LIVE = 1 << 18,
    URA_COLORS = 1 << 19,
    URA_MAIN = 1 << 20,
    URA_ARGS = 1 << 21,

    INIT_DEP = 1 << 0,
    INIT_AGENT = 1 << 1,
    INIT_BACKEND = 1 << 2,

    DEP_INSTALL = 1 << 0,
    DEP_UPDATE = 1 << 1,
    DEP_LIST = 1 << 2,
    DEP_REMOVE = 1 << 3,

    TOKEN_TYPE = 1 << 0,
    TOKEN_UINT = 1 << 1,
    TOKEN_CHAR = 1 << 2,
    TOKEN_VARG = 1 << 3,
    TOKEN_PACK = 1 << 4,
    TOKEN_VALUE = 1 << 5,
    TOKEN_REBIND = 1 << 6,
    TOKEN_METHOD = 1 << 7,
    TOKEN_PUB = 1 << 8,
    TOKEN_INHERITED = 1 << 9,
    TOKEN_MOD = 1 << 10,
    TOKEN_UNPACK = 1 << 11,

    UCG_SET = 1 << 0,
    UCG_UINT = 1 << 1,
    UCG_VARG = 1 << 2,
    UCG_TLS = 1 << 3,
    UCG_C_WIDTH = 1 << 4,
    UCG_PACK = 1 << 5,

    FILE_PARSED = 1 << 0
};

// clang-format off
#define TYPE_LIST(NAME) \
    /*  special  */ \
    NAME(NONE) NAME(ERR) NAME(SCOPE) NAME(URA) \
    /*  variables (ID becomes VAR after getting declared)  */ \
    NAME(ID) NAME(VAR) NAME(PARAM) NAME(GLOBAL) \
    NAME(DECLARE) NAME(INIT_VAR) NAME(DREF) NAME(ARG) \
    NAME(VAL_CREATE) \
    /*  types  */ \
    NAME(TEMPLATE) NAME(TYPES) NAME(TEMPLATE_TYPE) \
    NAME(ANY) NAME(VOID) NAME(FN_TYPE) \
    NAME(INT) NAME(FLOAT) \
    NAME(STRING_VALUE) \
    NAME(REF) NAME(ADDR) NAME(POINT_TO) \
    /*  structs and enums  */ \
    NAME(STRUCT) NAME(STRUCT_CALL) NAME(STRUCT_VALUE) NAME(SPEC) NAME(SPEC_VALUE) NAME(DOT) NAME(ATTR) \
    NAME(ENUM) NAME(OWN) NAME(TYPE_ALIAS) \
    /*  punctuation  */ \
    NAME(LPARENT) NAME(RPARENT) NAME(DOTS) NAME(DOUBLE_DOTS) NAME(COMA) \
    NAME(OPERATOR) NAME(PUB) \
    /*  brackets and arrays  */ \
    NAME(LBRACK) NAME(RBRACK) \
    NAME(LCBRACK) NAME(RCBRACK) \
    NAME(ARRAY) NAME(ARRAY_VALUE) NAME(ACCESS) \
    /*  assignment  */ \
    NAME(ASSIGN) \
    NAME(ADD_ASSIGN) NAME(SUB_ASSIGN) NAME(MUL_ASSIGN) NAME(DIV_ASSIGN) \
    NAME(MOD_ASSIGN) \
    NAME(BAND_ASSIGN) NAME(BOR_ASSIGN) NAME(BXOR_ASSIGN) NAME(LSHIFT_ASSIGN) \
    NAME(RSHIFT_ASSIGN) \
    /*  arithmetic and bitwise  */ \
    NAME(ADD) NAME(SUB) NAME(MUL) NAME(DIV) NAME(MOD) \
    NAME(BAND) NAME(BOR) NAME(BXOR) NAME(LSHIFT) NAME(RSHIFT) \
    /*  comparison  */ \
    NAME(GT) NAME(LT) NAME(GE) NAME(LE) NAME(EQ) NAME(NQ) \
    /*  logic  */ \
    NAME(AND) NAME(OR) NAME(NOT) NAME(NEG) NAME(BNOT) \
    /*  functions  */ \
    NAME(PROTO) \
    NAME(FN_DEC) NAME(ARGS) NAME(PARAMS) NAME(VARIADIC) NAME(FN_CALL) \
    NAME(RETURN) NAME(FORMAT) \
    NAME(FN_ENTRY) \
    /*  directives (link, use, #macros)  */ \
    NAME(LINK) NAME(USE) \
    NAME(MACRO_IF) NAME(MACRO_ELIF) NAME(MACRO_ELSE) NAME(MACRO_END) NAME(MACRO_ERROR) \
    NAME(ALLOCATOR) NAME(RUN) \
    NAME(MACRO_NAME) NAME(MACRO_VERSION) NAME(MACRO_ENTRY) NAME(MACRO_SCRIPT) \
    NAME(MACRO_DEPENDENCY) \
    NAME(MACRO_URL) NAME(MACRO_PATH) NAME(MACRO_CMD) \
    /*  built-ins  */ \
    NAME(SIZEOF) NAME(TYPEOF) NAME(CLEAN) NAME(ASSERT) NAME(HOLD) NAME(CAPTURE) \
    NAME(COPY) \
    NAME(IS_ZERO) \
    NAME(STACK_ALLOC) NAME(HEAP_ALLOC) NAME(MEMCPY) NAME(FREE) \
    /*  keywords and program info  */ \
	NAME(CAST) NAME(FROM) NAME(SELF) NAME(FOR) \
    NAME(IN) NAME(MODULE) \
    NAME(ARGC) NAME(ARGV) \
    NAME(LINE_NUMBER) NAME(FILE_NAME) NAME(FN_NAME) \
    /*  control flow  */ \
    NAME(BLOC) \
    NAME(IF) NAME(ELIF) NAME(ELSE) NAME(THEN) NAME(ENDIF) \
    NAME(LOOP) NAME(ENDLOOP) NAME(BRK) NAME(CNT) \
    NAME(MATCH) NAME(CASE) NAME(DEFAULT) \
    NAME(COALESCE) \
    /*  markers  */ \
    NAME(END) \
    NAME(LAST)
// clang-format on

enum Type {
#define NAME(type) type,
    TYPE_LIST(NAME)
#undef NAME
};

/* ============================================================ */
/*  STRUCTS                                                     */
/* ============================================================ */

struct Arena {
    unsigned char *buff;
    size_t size;
    size_t used;
    Arena *next;
};

struct Token {
    Type type;
    char *name;

    ucgFile *file;
    int line;
    int space;
    int s;
    int e;

    int flags;
    char *parent;

    Ucg *ucg;

#if DEBUG
    int tk_index;
#endif

    union { // clang-format off
        struct { int bits; char *num; }; 
        int index; 
        char *string; 
    }; // clang-format on
};

struct Keyword {
    char *value;
    Token token;
};

struct Ucg {
    unsigned long inst_index;

    char *name;

    Type type;
    int bits;
    int flags;
    int used;
    ucgFile *file;
    int line;

    //     llvm_type     lltype
    //     llvm_compile  elem, bloc
    struct {
        TypeRef lltype;
        Value elem;
        Bloc bloc;
        Bloc caller_bloc;
    };

    /*
    holds:
        + string value
        + i32, i64, i128...
    */
    char *value;

    //     f(1)     args live in the union
    //              fn_val is the loaded pointer, outside the union
    Ucg *fn_val;

    union {
        struct { 
            Ucg *cond;
            Ucg *base;
            Ucg *next; 
        };
        struct {
            union {
                Ucg *left;
                Ucg *data_type;
                Ucg *to_enter; //     loop entry
                Ucg *to_ret;
                Ucg *to_dref;
                Ucg *to_ref;
                Ucg *to_end; //     ENDIF
                Ucg *stmt;
            };
            union {
                Ucg *right;
                Ucg *to_type;
                Ucg *index;
            };
        };
        struct { // FN_CALL
            Ucg *to_call;
            expand(Ucg *, args);
        };
        struct { // FN_DEC, PROTO
            Ucg *ret;
            expand(Ucg *, params);
        };
        struct { // ARRAY
            Ucg *item_type;
            expand(Ucg *, items);
        };
        struct { // STRUCT
            expand(Ucg *, attrs);
            int attr_index;
        };
    };
};

struct ucgFile {
    char *path;
    char *buff;
    int len;
    expand(Token *, tokens);
    int flags;
    MetadataRef debug;
    time_t mtime;
};

struct UcgError {
    ucgFile *file;
    int s;
    int e;
    char *msg;
    char *help;
};

struct Node {
    Token *token;
    Token *host;
    Node *value_type;
    // expand(Node *, locals);

    //     left / data_type / ret_type / cond     slot 1
    //     right / next / declared                slot 2
    //     if:     cond + children
    //     fn:     next chain
    union {
        Node *left;
        Node *data_type;
        Node *ret_type;
        Node *cond;
    };
    union {
        Node *right;
        Node *next;
        Node *declared;
    };

    expand(Node *, children);
    expand(Node *, params);
    expand(Node *, cleans);
};

struct GlobalUra {
    ucgFile *file;
    int line;
    int space;

    expand(Token *, tokens);

    Node *tree;

    expand(Node *, scopes);
    expand(Node *, holds);
    expand(Node *, captures);
    expand(char *, locks);
    Node *scope;
    expand(Node *, templates);
    expand(char *, template_names);
    expand(Node *, template_nodes);
    expand(char *, instances);

    //     use "@/orm"     file test.ura     pkg orm
    expand(ucgFile *, use_files);
    expand(char *, use_pkgs);
    expand(char *, use_paths);
    char *last_use_path;

    int exe_pos;

    expand(char *, paths);
    int flags;

    //     -O2     opt '2'     unset is 0
    char opt;
    char *exe; // -o / --o, else the first file stem

    //     ura run main.ura -- a b     run_args a b
    expand(char *, run_args);

    int line_width;
    Node *alloc_type;
    Node *thread_type;
    Node *pack_type;
};

struct GlobalUcg {
    Context ctx;
    Module module;
    Builder builder;
    TargetMachine machine;
    DIBuilder debug;
    MetadataRef unit;
    MetadataRef scope;
    ucgFile *file;
    int line;

    expand(ucgFile *, files);

    Ucg *ints[UCG_MAX_INT_BITS + 1];
    Ucg *uints[UCG_MAX_INT_BITS + 1];
    Ucg *floats[UCG_MAX_INT_BITS + 1];

    expand(Ucg *, insts);
    expand(Node *, pending);
    int fn_depth;
    int numbers;
    expand(UcgError, errors);
    Ucg *argc_gb;
    Ucg *argv_gb;
    Ucg *alloc_gb;
    Ucg *thread_gb;
    Ucg *pack_len;
    expand(char *, libs);
    //     libLLVM-18.so     or llvm-12/bin/llvm-config when LLVM is static
    expand(char *, llvms);
    expand(int, llvm_majors);
    bool llvms_read;

#if WINDOWS_MACHINE
    //     open_memstream2     temp files and where their text goes
    FILE *stream_files[4];
    char **stream_texts[4];
    size_t *stream_sizes[4];
#endif
};

/* ============================================================ */
/*  PROTOTYPES                                                  */
/* ============================================================ */

//     ura_parse       parse.c      lexer, tokenizer, AST
//     ura_analyze     analyze.c    analyze and normalize
//     ura_assert      assert.c     reads ura
//     ura_codegen     ucg.c        UCG, LLVM, error report
//     spawn_cmd       platform.c   per OS
extern GlobalUra ura;
extern GlobalUcg ucg;
extern Type base_op[];
extern Keyword keywords[];
extern Keyword specials[];
extern Keyword sources[];
extern int precedence[];
extern char *escaped[];
extern char *stages[4][3];
extern char *ucg_words[];
extern char *code_words[];

// prototype start
Node *add_receiver(Node *node);
Node *analyze_copy(Node *value, Node *type, bool is_return);
Node *analyze_operator_text(Token *token, Node *first);
Node *any_type(void);
Node *bool_type(void);
Node *branch_value(Node *branch);
Node *capture(int at, Node *found);
Node *cast_vararg(Node *value);
Node *coalesce_case(Token *from, Node *one, bool named);
Node *coalesce_id(Token *from, char *name);
Node *coalesce_keep(Token *from, char *spec_name, Node *one);
Node *find_alias(Token *at, char *name);
Node *find_child(Node *scope, Type type, char *name);
Node *find_clean(Node *owner);
Node *find_declare(char *name);
Node *find_fn(Node *scope, Type symbol, char *name, Node **args, int count);
Node *find_module(Node *path);
Node *find_named(Type type, char *name);
Node *find_owner(Node *call);
Node *find_parent(Node *owner);
Node *find_scope(Type type);
Node *find_slot_set(Node *type, Node **index, Node **value);
Node *find_template(char *name);
Node *fn_type_of(Node *fn);
Node *intern_unnamed(Node *decl);
Node *list_item(Node *type);
Node *list_set(Node *type);
Node *new_addr(Node *arg);
Node *new_any(Node *value);
Node *new_call(Token *token, Node *fn);
Node *new_cast(Node *value, Node *type);
Node *new_clean(Node *target);
Node *new_hold(Node *value);
Node *new_node(Token *token);
Node *new_text(Token *token, char *text);
Node *new_type(Type type, int bits, bool is_uint);
Node *parse_branch(Node *node);
Node *parse_call(Node *node);
Node *parse_decl_type(void);
Node *parse_enum(Node *node);
Node *parse_expr(int min_op);
Node *parse_fn(Node *node);
Node *parse_fn_type(Token *token);
Node *parse_for(Node *node);
Node *parse_items(Node *node, Type close, char *msg, char *fix);
Node *parse_operator(Node *node);
Node *parse_prime(void);
Node *parse_scope(Node *node, char *kind);
Node *parse_spec(Node *node);
Node *parse_struct(Node *node);
Node *parse_struct_value(Node *node);
Node *parse_type(void);
Node *parse_type_alias(Node *node);
Node *parse_type_first(void);
Node *parse_unnamed_type(void);
Node *push_item(Node *push);
Node *slot_index(Node *index, Node *want);
Node *spec_case_at(Node *spec, int want);
Node *spec_decl(Node *type);
Node *type_of_decl(Node *decl);
Node *type_owner(Node *type);
Node *widen(Node *value, Node *type);
Token *copy_token(Token *from, Type type);
Token *instance_host(char *name);
Token *new_token(Type type, int s, int e);
Token *next(void);
Token *owner_fn(int at);
Token *peek(int pos);
Token *template_host(int at);
TypeRef llvm_fn_type(Ucg *ir);
TypeRef llvm_pointed_type(Ucg *at);
TypeRef llvm_size_type(void);
TypeRef llvm_type(Ucg *type);
Ucg *codegen_decl(Node *node);
Ucg *codegen_dest(Node *left);
Ucg *codegen_spec(Node *node);
Ucg *codegen_struct(Node *node);
Ucg *codegen_type_of(Node *type);
Ucg *codegen_unic(Ucg *code);
Ucg *codegen_value(Node *type, char *text);
Ucg *find_assign(Ucg *right);
Ucg *find_struct_ucg(char *name);
Ucg *pack_ucg(void);
Ucg *ucg_bloc(Type type, Ucg *base);
Ucg *ucg_deref_type(Ucg *type);
Ucg *ucg_fn(char *name, Ucg *ret);
Ucg *ucg_inst(Type type, char *name, Ucg *left, Ucg *right);
Ucg *ucg_loaded_type(Ucg *at);
Ucg *ucg_new(Type type);
Ucg *ucg_op(Type type, Ucg *left, Ucg *right, bool is_uint);
Ucg *ucg_param(Ucg *fn, char *name, Ucg *type);
Ucg *ucg_pointed(Ucg *at);
Value llvm_alloc(TypeRef type, char *name);
Value llvm_extern(char *name, TypeRef type);
Value llvm_malloc(Value size);
Value llvm_slot(Value value);
Value llvm_slot_at(Ucg *at);
Value llvm_stderr(void);
Value llvm_string_text(Value str_ptr);
Value llvm_value(Ucg *value);
bool alias_visible(Node *alias, ucgFile *file);
bool analyze_operands(Node *node);
bool assign_on(Node *at, Node *to, Node *from);
bool can_widen(Node *from, Node *to);
bool copy_raw_file(char *src, char *dest);
bool ends_with(char *str, char *suffix);
bool expect(Type type, char *msg, char *fix);
bool file_uses(ucgFile *file, char *pkg);
bool fill_template_decl(Node *decl, Node *got);
bool fits_array_value(Node *value, Node *type);
bool fits_child(Node *type, Node *found, bool takes_value);
bool fits_field(Node *value, Node *type);
bool fits_literal(Node *value, Node *type);
bool fits_named_value(Node *value, Node *type);
bool fits_struct_value(Node *value, Node *type);
bool fits_types(Node *fn, Node **args, int count, bool is_op, bool text);
bool flag_is(char *arg, char *name);
bool has_assign(Node *to, Node *from);
bool has_ref_type(Node *id);
bool hosted_instance(Node *template, char *name);
bool includes(Type to_find, ...);
bool includes2(char *to_find, ...);
bool inside(int space);
bool is_any(Node *type);
bool is_byte_array(Node *type);
bool is_dir(char *path);
bool is_open_instance(Node *expr);
bool is_open_template(Node *type);
bool is_operator(Token *token);
bool is_overridden(Node *scope, int at);
bool is_parent(Node *type, Node *found);
bool is_unpack(Node *node);
bool leaves(Node *node);
bool llvm_is_float(Value value);
bool macro_cond(Node *cond);
bool needs_clean(Node *type);
bool plain_git_url(char *url);
bool returns_ref(Node *call);
bool same_params(Node *left, Node *right);
bool same_type(Node *left, Node *right);
bool same_ucg(Ucg *left, Ucg *right);
bool slot_owner(Node *fn, Node *type);
bool strchr2(char *str, int to_find);
bool strcmp2(char *left, char *right);
bool strncmp2(char *left, char *right, size_t count);
bool takes_operator(Node *type);
bool type_has_heap(Node *type);
bool type_is_array(Node *type);
bool ucg_lib_file(char *file, char *name);
bool ucg_llvm_name_ok(char *name);
bool ura_dep_is_self(char *pkg_dir, char *dep);
bool ura_pkg_uses_at(char *pkg_root, char *dir, char *dep);
bool ura_text_uses_at(char *text, char *dep);
bool ura_use_file(char *path);
bool ura_use_path(char *name);
bool version_newer(char *got, char *best);
bool version_tag(char *tag);
char *agent_pkg_dir(char *root);
char *alias_target(Node *alias);
char *ast_text(void);
char *decl_name(int at);
char *file_stem(char *path);
char *find_lock(char *name);
char *flag_name(char *arg);
char *fmt(char *pattern, ...);
char *folder_name(char *path);
char *format_of(Node *type);
char *latest_remote_tag(char *url);
char *llvm_text(void);
char *newest_tag(char *dir, char *version);
char *op_name(Type type);
char *pkg_of_path(char *path);
char *plain_number(char *buff, int s, int e2);
char *read_raw_file(char *path);
char *relative_path(ucgFile *file);
char *remote_branch(char *url);
char *shell_line(char *cmd);
char *to_string(Type type);
char *type_sig(Node *type);
char *ucg_find_lib(char *name, ucgFile *file);
char *ucg_find_lib_in(char *dir, char *name);
char *ucg_text(void);
char *unnamed_sig(Node *decl);
char *ura_cache_dep_version(char *dep);
char *ura_compile_path(char *path);
char *ura_dep_version(char *pkg_dir, char *dep);
char *ura_exe_name(void);
char *ura_find_at(char *from, char *folder);
char *ura_lock_root(char *from);
char *ura_pkg_lock_version(char *pkg_dir, char *dep);
char **readdir2(char *path);
char type_char(Token *token);
int capture_from(Node **list, Node *fn);
int count_fits(Node *scope, Type symbol, char *name, Node **args, int count);
int find_dots(int at);
int find_struct(char *name);
int find_type_at(void);
int find_type_from(int start);
int host_end(int at);
int host_index(Token *host);
int instance_end(int start);
int line_width(int last_line);
int llvm_major(char *text, int start);
int pline(char *line, int width, int number);
int region_body_end(int s);
int scan_digits(char *buff, int e1, int e);
int spec_case_count(Node *spec);
int tokenize_format(char *buff, int s, int e);
int tokenize_id(char *buff, int s, int e);
int tokenize_number(char *buff, int s, int e);
int tokenize_path(char *buff, Token *keyword, int e);
int tokenize_quoted(char *buff, int s, int e);
int tokenize_special(char *buff, int s, int e);
int ura_run_program(char *name);
size_t arena_size();
ucgFile *open_file(char *path);
void *arena_alloc(size_t asked_count, size_t asked_size);
void add_self(Node *node);
void analyze_call(Node *node, Node *scope);
void analyze_coalesce(Node *node);
void analyze_fn(Node *fn);
void analyze_format(Node *node);
void analyze_format_value(Node *node, Node *value);
void analyze_match_spec(Node *branch, Node *spec);
void analyze_operator(Node *node);
void analyze_scope(Node *node);
void analyze_spec_value(Node *node, Node *spec);
void analyze_type(Node *type);
void analyze_unpack(Node *node);
void arena_free();
void arena_reserve(size_t size);
void codegen_body(Node *node, int start);
void codegen_clean(Ucg *target, Node *type);
void codegen_clean_spec(Ucg *target, Node *spec);
void codegen_current_pop(Ucg *gb, Node *node);
void codegen_current_push(Ucg *gb, Node *node, Ucg *addr, char *save_name);
void codegen_current_unwind(Node *exit_node);
void convert_args(Node *node);
void drop_overridden(Node *node);
void enter_scope(Node *node);
void exit_scope(void);
void fill_pack_list(Ucg *list, Node *node);
Ucg *fill_list_from_pack(Ucg *arr, Node *list_type);
void fill_place(Node *value, Node *want);
bool has_pack(Node *fn);
bool is_pack_fn(Node *fn);
bool pack_fits_list(Node *arg, Node *type);
bool pack_iter(Node *iter);
Ucg *pack_len_value(void);
Ucg *codegen_any_copy(Ucg *got);
void find_instances(void);
void find_tokens(Type type, void (* parse)(int));
void find_types(void);
void fnode(ioFile out, Node *node, char *indent, char *branch, int parent_line);
void fnum(ioFile out, int width, int line);
void fstring(ioFile out, char *text);
void ftoken(ioFile out, Token *token, int pad);
void ftype(ioFile out, Node *type);
void fucg(ioFile out, Ucg *ucg);
void infer_struct_value(Node *literal);
void inject_any(void);
void inject_any_struct(void);
void inject_instance(Node *expr, Node *want);
void inject_text(char *path, char *buff);
void keep_type(Ucg *type);
void llvm_any(Ucg *inst);
void llvm_any_cast(Ucg *inst);
void llvm_any_copy(Ucg *inst);
void llvm_assert(Ucg *inst);
void llvm_cast(Ucg *inst);
void llvm_compile(void);
void llvm_copy_string(Value dest, Value src);
void llvm_copy_struct(Value dest, Value src, Ucg *type);
void llvm_debug(void);
void llvm_fail(char *form, Value a, Value b);
void llvm_finish(void);
void llvm_format(Ucg *inst);
void llvm_free(Ucg *inst);
void llvm_leave(Bloc to);
void llvm_link(char *name);
void llvm_loc(Ucg *inst);
void llvm_memcpy(Value dest, Value src, Value size);
void llvm_op(Ucg *inst);
void llvm_set_string(Value str_ptr, Value text);
void llvm_start(void);
void llvm_verify(void);
void lock_words(char *line, char *words[4]);
void mkdir_tree(char *path);
void move_inits(Node *module, Node *init);
void move_static_inits(Node *owner, Node *init);
void new_arena(size_t size);
void new_instance(Node *template, Node *args, char *suffix);
void pack_args(Node *node, int fixed);
void parse_from(int at);
void parse_instance(int at);
void parse_macro(int at);
void parse_params(Node *node);
void parse_template(int at);
void pcode(char *text);
void phelp(char *text);
void plant_instances(void);
void prepare_agent(char *root);
void ptitle(char *title);
void pword(char *word, int size);
void read_lock(char *path);
void replace_tokens(int at, int end, Token **items, int count);
void save(char *ext, char *text);
void set_literal_type(Node *literal, Node *type);
void stamp_array(Node *decl);
void stamp_heap_slot(Ucg *base, Node *type);
void stamp_value(Ucg *base, Node *type, int depth);
void sync_agent_guide(char *root);
void sync_agent_guide_here(void);
void tokenize_range(int s, int e);
void ucg_end(Ucg *fn);
void ucg_link(char *path);
void ucg_optimize(void);
void ucg_report_errors(void);
void ucg_scan_llvm(char *dir);
void ura_analyze(Node *node);
void ura_codegen(Node *node);
void ura_complete(char **words, int count);
void ura_deps(char *cmd, char **args, int count);
void ura_init(char *name, int flags);
void ura_init_backend(char *name, int flags);
void ura_install(char *name, char *url, char *version);
void ura_install_deps(char *dir);
void ura_install_ex(char *name, char *url, char *version, bool pin);
void ura_link_one_dep(char *pkg_dir, char *dep);
void ura_link_pkg_deps(char *pkg_dir);
void ura_link_pkg_scan(char *pkg_root, char *dir);
void ura_link_project_deps(char *root);
void ura_link_uses_in(char *pkg_dir, char *text);
void ura_live_scan(char *dir);
void ura_live_watch(char **av);
void ura_normalize(Node *node);
void ura_output(int flag, char *title, char *(* make)(void), bool is_code);
void ura_parse(void);
void ura_paste(void);
void ura_pkg_drop_stale(char *pkg_dir);
void ura_upgrade(void);
void write_file(char *path, char *text);
void write_lock(char *name, char *line);
void write_tree(char *path, char *text);
Node *assert_struct_type(Node *expr);
bool assert_access(Node *node);
bool assert_address(Node *node);
bool assert_allocator(Node *expr);
bool assert_attr(Node *decl, Token *name, Node *attr);
bool assert_call(Node *node, Node *scope);
bool assert_case(Node *node, Node *spec, bool is_match);
bool assert_error(Token *token, char *msg, char *fix);
bool assert_error_at(ucgFile *file, int s, int e, char *msg, char *fix);
bool assert_found(Token *token, void *found, char *kind, char *fix);
bool assert_loop(Node *node, Node *in);
bool assert_match(Node *node);
bool assert_member(Node *node);
bool assert_name(Node *node);
bool assert_operator(Node *node, Node *fn);
bool assert_parent(Token *parent, Token *child, int head);
bool assert_pool(Node *expr);
bool assert_pub(Token *token, char *owner);
bool assert_receiver(Node *node);
bool assert_struct(Node *node);
bool assert_target(Node *node);
bool assert_targs(Node *template, Node *args);
bool assert_true(bool ok, Token *token, char *msg, char *fix);
bool assert_unary(Node *node);
bool assert_value(Node *value, Token *after);
bool assert_value_if(Node *node);
bool assert_value_match(Node *node);
bool holds_struct(Node *seen, Node *outer, Node *inner);
bool pub_in_struct(Node *scope, Node *decl);
void assert_attrs(Node *node);
void assert_cast(Node *node);
void assert_copy(Node *value, Node *type);
void assert_fit(Node *literal, Node *type);
void assert_operation(Node *node);
void assert_size(Node *node);
void assert_type(Node *value, Node *expected);
void assert_unexpected(Token *token);
void assert_unique(Node *node);
void ura_assert(Node *node);
TargetMachine create_target_machine(Target target, char *triple, CodeGenOptLevel level);
TypeRef c_width_type(Ucg *type);
bool replace_file(char *from, char *to);
char *c_symbol(char *name);
char *dirname2(char *path);
char *find_binary(char *name);
char *find_file(char *folder, char *name, int depth);
char *find_system_library(char *name);
char *getcwd2(void);
char *home2(void);
char *installer_command(char *prefix);
char *library_runtime_path(char *folder, char *program);
char *realpath2(char *path);
char *set_path_separator(char *path, char separator);
char *shell_cmd(char *cmd);
char *target_triple(void);
char *ura_release_asset(void);
char *ura_self_path(void);
char **library_folders(void);
char **link_command(char *object, char *program);
int fclose2(ioFile file);
int lstat2(char *path, struct stat *info);
int run_cmd(char **argv, char *out_path);
int wait_cmd(pid_t pid, bool poll);
ioFile open_memstream2(char **text, size_t *size);
pid_t spawn_cmd(char **argv);
ssize_t getline2(char **line, size_t *size, ioFile in);
void exec_cmd(char **argv);
void kill_cmd(pid_t pid);
void llvm_optimize(void);
void mkdir2(char *path);
void remove2(char *path);
void set_c_convention(Ucg *fn);
void set_c_widths(Ucg *fn);
void sleep2(int seconds);
void symlink2(char *src, char *dest);
void ura_unlink_symlink(char *path);
// prototype end
