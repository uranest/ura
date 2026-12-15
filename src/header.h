/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        header.h                        */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\                                    */
/*                                                             */
/* *********************************************************** */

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
#include <sys/wait.h>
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

#if defined(__APPLE__)
#    define APPLE_MACHINE 1
#else
#    define APPLE_MACHINE 0
#endif

#if defined(__linux__)
#    define LINUX_MACHINE 1
#else
#    define LINUX_MACHINE 0
#endif

#if defined(_WIN32)
#    define WINDOWS_MACHINE 1
#    include <windows.h>
#else
#    define WINDOWS_MACHINE 0
#endif

#if APPLE_MACHINE
#    include <mach-o/dyld.h>
#elif LINUX_MACHINE
typedef struct _IO_FILE *ioFile;
#endif

/* ============================================================ */
/*  LLVM COMPATIBILITY                                          */
/* ============================================================ */

#if LLVM_VERSION_MAJOR >= 13
#    undef LLVM_C_STRICT_PROTOTYPES_BEGIN
#    undef LLVM_C_STRICT_PROTOTYPES_END
#    define LLVM_C_STRICT_PROTOTYPES_BEGIN
#    define LLVM_C_STRICT_PROTOTYPES_END
#    include <llvm-c/Transforms/PassBuilder.h>
typedef LLVMErrorRef ErrorRef;
typedef LLVMPassBuilderOptionsRef PassBuilderOptions;
#else
#    include <llvm-c/Transforms/PassManagerBuilder.h>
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
typedef LLVMRelocMode RelocMode;
typedef LLVMIntPredicate IntPredicate;
typedef LLVMRealPredicate RealPredicate;
typedef LLVMCodeModel CodeModel;
typedef LLVMTypeKind TypeKind;
typedef LLVMAttributeRef AttributeRef;
typedef LLVMMetadataRef MetadataRef;
typedef LLVMOpcode OpCode;

/* ============================================================ */
/*  BASIC MACROS                                                */
/* ============================================================ */

#ifndef bool
#    define bool  int
#    define true  1
#    define false 0
#endif

#define FILE        __FILE__
#define LINE        __LINE__
#define FUNC        __func__
#define TAB         4

#define URA_VERSION "0.0.1"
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
typedef enum UcgOutputMode UcgOutputMode;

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

enum UcgOutputMode {
    OUTPUT_EXE = 1,
    OUTPUT_SHARED,
    OUTPUT_STATIC
};

enum Flag {
    PRINT_TOKENS = 1 << 0,
    PRINT_AST = 1 << 1,
    PRINT_UCG = 1 << 2,
    PRINT_LL = 1 << 3,
    SAVE_AST = 1 << 4,
    SAVE_UCG = 1 << 5,
    SAVE_LL = 1 << 6
};

enum Type {
    // clang-format off

    // --- special ---
    NONE, ERR, SCOPE, URA,

    // --- variables (ID becomes VAR after getting declared) ---
    ID, VAR, PARAM, GLOBAL,
    DECLARE, INIT_VAR, DREF, ARG,
    VAL_CREATE,

    // --- types ---
    TEMPLATE, TYPES, TEMPLATE_TYPE,
    ANY, VOID, FN_TYPE,
    INT, FLOAT,
    STRING_VALUE,
    REF, ADDR, POINT_TO, ZERO,

    // --- structs and enums ---
    STRUCT, STRUCT_CALL, STRUCT_VALUE, DOT, ATTR, ENUM, OWN,

    // --- punctuation ---
    LPARENT, RPARENT, DOTS, DOUBLE_DOTS, COMA,
    OPERATOR, PUB,

    // --- brackets and arrays ---
    LBRACK, RBRACK,
    LCBRACK, RCBRACK,
    ARRAY, ARRAY_VALUE, ACCESS,

    // --- assignment ---
    ASSIGN,
    ADD_ASSIGN, SUB_ASSIGN, MUL_ASSIGN, DIV_ASSIGN, MOD_ASSIGN,
    BAND_ASSIGN, BOR_ASSIGN, BXOR_ASSIGN, LSHIFT_ASSIGN, RSHIFT_ASSIGN,

    // --- arithmetic and bitwise ---
    ADD, SUB, MUL, DIV, MOD,
    BAND, BOR, BXOR, LSHIFT, RSHIFT,

    // --- comparison ---
    GT, LT, GE, LE, EQ, NQ,

    // --- logic ---
    AND, OR, NOT, NEG, BNOT,

    // --- functions ---
    PROTO,
    FN_DEC, ARGS, PARAMS, VARIADIC, FN_CALL, RETURN, FORMAT,
    FN_ENTRY,

    // --- directives (link, use, #macros) ---
    LINK, USE,
    MACRO_IF, MACRO_ELIF, MACRO_ELSE, MACRO_ERROR,
    MACRO_NAME, MACRO_VERSION, MACRO_ENTRY, MACRO_SCRIPT, MACRO_DEPENDENCY,
    MACRO_URL, MACRO_PATH, MACRO_CMD,

    // --- built-ins ---
    SIZEOF, TYPEOF, DROP, COPY, IS_ZERO, STACK_ALLOC, HEAP_ALLOC, MEMCPY, FREE,

    // --- keywords and program info ---
    CAST, FROM, AND_LIT, OR_LIT, SELF, FOR, IN, MODULE,
    ARGC, ARGV,
    LINE_NUMBER, FILE_NAME, FN_NAME,

    // --- control flow ---
    BLOC,
    IF, ELIF, ELSE, THEN, ENDIF,
    LOOP, ENDLOOP, BRK, CNT,
    MATCH, CASE, DEFAULT, CLEAN,

    // --- error handling ---
    TRY, CATCH, THROW, CHECK,

    // --- markers ---
    END,
    LAST,

    // clang-format on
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

    bool is_type;
    bool is_uint;
    bool is_char;
    bool is_varg;
    bool is_value;
    bool is_rebind;
    bool is_method;
    bool is_pub;
    bool is_inherited;
    char *parent;
    Type op;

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
    bool is_set;
    bool is_uint;

    // llvm stuff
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
                Ucg *to_enter; // entry
                Ucg *to_ret;
                Ucg *to_dref;
                Ucg *to_ref;
                Ucg *to_end; // used in ENDIF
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
            bool is_varg;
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
    bool parsed;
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
    Node *value_type;
    // expand(Node *, locals);

    union {
        Node *left;
        Node *declared;
        Node *var;
        Node *base;
        Node *data_type;
        Node *ret_type;
        Node *to_ret;
        Node *cond;
        Node *operand;
    };
    union {
        Node *right;
        Node *attr;
        Node *value;
        Node *next;
        Node *from_parent;
        Node *to_type;
        Node *index;
    };

    expand(Node *, children);
    expand(Node *, params);
    expand(Node *, drops);
};

struct GlobalUra {
    ucgFile *file;
    int line;
    int space;

    expand(Token *, tokens);

    Node *tree;

    expand(Node *, scopes);
    Node *scope;
    expand(Node *, templates);
    expand(char *, instances);

    int exe_pos;

    expand(char *, paths);
    int flags;  

    int line_width; 
    bool colors;    
};

struct GlobalUcg {
    Context ctx;
    Module module;
    Builder builder;
    TargetMachine machine;

    expand(ucgFile *, files);

    Ucg *ints[UCG_MAX_INT_BITS + 1];
    Ucg *uints[UCG_MAX_INT_BITS + 1];
    Ucg *floats[UCG_MAX_INT_BITS + 1];

    expand(Ucg *, insts);
    expand(Node *, pending);
    expand(Node *, drops);
    int fn_depth;
    expand(UcgError, errors);
};

/* ============================================================ */
/*  PROTOTYPES                                                  */
/* ============================================================ */

// defined in main.c, used by assert.c
extern GlobalUra ura;
extern GlobalUcg ucg;
extern Type base_op[];

// prototype start
Node *analyze_operator_text(Token *token, Node *first);
Node *bool_type(void);
Node *branch_value(Node *branch);
Node *cast_vararg(Node *value);
Node *copy_value(Node *value, Node *type, bool is_return);
Node *find_child(Node *scope, Type type, char *name);
Node *find_declare(char *name);
Node *find_drop(Node *type);
Node *find_module(Node *path);
Node *find_named(Type type, char *name);
Node *find_operator(Type symbol, Node **args, int count);
Node *find_overload(Node *scope, char *name, Node **args, int count);
Node *find_owner(Node *call);
Node *find_scope(Type type);
Node *find_template(char *name);
Node *new_addr(Node *arg);
Node *new_call(Token *token, Node *fn);
Node *new_cast(Node *value, Node *type);
Node *new_node(Token *token);
Node *new_text(Token *token, char *text);
Node *new_type(Type type, int bits, bool is_uint);
Node *parse_branch(Node *node);
Node *parse_call(Node *node);
Node *parse_enum(Node *node);
Node *parse_expr(int min_op);
Node *parse_fn(Node *node);
Node *parse_for(Node *node);
Node *parse_macro_error(Node *node);
Node *parse_operator(Node *node);
Node *parse_prime(void);
Node *parse_scope(Node *node, char *kind);
Node *parse_struct(Node *node);
Node *parse_type(void);
Node *widen(Node *value, Node *type);
Token *copy_token(Token *from, Type type);
Token *new_token(Type type, int s, int e);
Token *next(void);
Token *peek(int pos);
TypeRef llvm_type(Ucg *type);
Ucg *ucg_bloc(Type type, Ucg *base);
Ucg *ucg_decl(Node *node);
Ucg *ucg_dest(Node *left);
Ucg *ucg_fn(char *name, Ucg *ret);
Ucg *ucg_hold(Node *value);
Ucg *ucg_inst(Type type, char *name, Ucg *left, Ucg *right);
Ucg *ucg_new(Type type);
Ucg *ucg_op(Type type, Ucg *left, Ucg *right, bool is_uint);
Ucg *ucg_param(Ucg *fn, char *name, Ucg *type);
Ucg *ucg_struct(Node *node);
Ucg *ucg_type_of(Node *type);
Ucg *ucg_value(Node *type, char *text);
Value llvm_extern(char *name, TypeRef type);
Value llvm_value(Ucg *value);
bool analyze_operands(Node *node);
bool can_widen(Node *from, Node *to);
bool ends_with(char *str, char *suffix);
bool expect(Type type, char *msg, char *fix);
bool fits_args(Node *fn, Node **args, int count);
bool fits_child(Node *type, Node *found, bool takes_value);
bool fits_literal(Node *value, Node *type);
bool fits_types(Node *fn, Node **args, int count, bool is_op);
bool includes(Type to_find, ...);
bool inside(int space);
bool is_overridden(Node *scope, int at);
bool is_parent(Node *type, Node *found);
bool is_ref_var(Node *id);
bool llvm_is_float(Value value);
bool macro_cond(Node *cond);
bool needs_drop(Node *type);
bool same_params(Node *left, Node *right);
bool same_type(Node *left, Node *right);
bool strchr2(char *str, int to_find);
bool strcmp2(char *left, char *right);
bool strncmp2(char *left, char *right, size_t count);
bool ura_use_file(char *path);
bool ura_use_path(char *name);
char *dirname2(char *path);
char *file_stem(char *path);
char *fmt(char *pattern, ...);
char *format_of(Node *type);
char *getcwd2(void);
char *home2(void);
char *macro_text(Node *node);
char *realpath2(char *path);
char *relative_path(ucgFile *file);
char *to_string(Type type);
char *ucg_text(void);
char **readdir2(char *path);
char type_char(Token *token);
int find_dots(int at);
int find_struct(char *name);
int find_type_at(void);
int line_width(int last_line);
int pline(char *line, int width, int number);
int run_cmd(char **argv, char *out_path);
int tokenize_format(char *buff, int s, int e);
int tokenize_id(char *buff, int s, int e);
int tokenize_number(char *buff, int s, int e);
int tokenize_path(char *buff, Token *keyword, int e);
int tokenize_quoted(char *buff, int s, int e);
int tokenize_special(char *buff, int s, int e);
size_t arena_size();
ucgFile *open_file(char *path);
void *arena_alloc(size_t asked_count, size_t asked_size);
void analyze_call(Node *node, Node *scope);
void analyze_fn(Node *fn);
void analyze_format(Node *node);
void analyze_format_value(Node *node, Node *value);
void analyze_operator(Node *node);
void analyze_scope(Node *node);
void analyze_type(Node *type);
void arena_free();
void arena_reserve(size_t size);
void enter_scope(Node *node);
void exit_scope(void);
void find_instances(void);
void find_tokens(Type type, void (* parse)(int));
void find_types(void);
void fit_literal(Node *literal, Node *type);
void fix_args(Node *node);
void fnode(ioFile out, Node *node, char *indent, char *branch, int parent_line);
void fnum(ioFile out, int width, int line);
void fstring(ioFile out, char *text);
void ftoken(ioFile out, Token *token, int pad);
void ftype(ioFile out, Node *type);
void fucg(ioFile out, Ucg *ucg);
void llvm_cast(Ucg *inst);
void llvm_compile(void);
void llvm_finish(void);
void llvm_format(Ucg *inst);
void llvm_free(Ucg *inst);
void llvm_leave(Bloc to);
void llvm_link(char *name);
void llvm_op(Ucg *inst);
void llvm_start(void);
void mkdir2(char *path);
void move_inits(Node *module, Node *init);
void new_arena(size_t size);
void new_instance(Node *template, Node *args, char *suffix);
void parse_from(int at);
void parse_instance(int at);
void parse_macro(int at);
void parse_params(Node *node);
void parse_template(int at);
void pcode(char *text);
void ptitle(char *title);
void pword(char *word, int size);
void remove2(char *path);
void replace_tokens(int at, int end, Token **items, int count);
void save(char *ext, char *text);
void symlink2(char *src, char *dest);
void tokenize_range(int s, int e);
void ucg_add_drop(Ucg *var, Node *type);
void ucg_body(Node *node, int start);
void ucg_drop(Ucg *target, Node *type);
void ucg_drop_from(int first);
void ucg_drop_until(Node *until, Ucg *moved);
void ucg_end(Ucg *fn);
void ucg_module(Node *node, char *prefix);
void ucg_report_errors(void);
void ura_analyze(Node *node);
void ura_codegen(Node *node);
void ura_parse(void);
void write_file(char *path, char *text);
bool assert_access(Node *node);
bool assert_address(Node *node);
bool assert_attr(Node *node, Node *attr);
bool assert_call(Node *node, Node *scope);
bool assert_error(Token *token, char *msg, char *fix);
bool assert_error_at(ucgFile *file, int s, int e, char *msg, char *fix);
bool assert_found(Token *token, void *found, char *kind, char *fix);
bool assert_loop(Node *node, Node *in);
bool assert_match(Node *node);
bool assert_member(Node *node);
bool assert_name(Node *node);
bool assert_operator(Node *node, Node *fn);
bool assert_parent(Token *parent, Token *child, int head);
bool assert_receiver(Node *node);
bool assert_struct(Node *node);
bool assert_target(Node *node);
bool assert_targs(Node *template, Node *args);
bool assert_true(bool ok, Token *token, char *msg, char *fix);
bool assert_unary(Node *node);
bool assert_value(Node *value, Token *after);
bool assert_value_if(Node *node);
bool holds_struct(Node *seen, Node *outer, Node *inner);
void assert_attrs(Node *node);
void assert_copy(Node *value, Node *type);
void assert_drop(Node *node);
void assert_enum(Node *node);
void assert_fit(Node *literal, Node *type);
void assert_jump(Node *node);
void assert_operation(Node *node);
void assert_pub(Node *node);
void assert_return(Node *node, Node *fn);
void assert_size(Node *node);
void assert_type(Node *value, Node *expected);
void assert_unexpected(Token *token);
void assert_unique(Node *node);
// prototype end
