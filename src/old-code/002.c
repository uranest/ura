
#pragma once
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdarg.h>
#include <ctype.h>
#include <math.h>
#include <float.h>
#include <signal.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>
#include <libgen.h>
#include <fcntl.h>
#include <llvm/Config/llvm-config.h>
#include <llvm-c/Analysis.h>
#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <llvm-c/DebugInfo.h>
#include <llvm-c/Target.h>
#include <llvm-c/TargetMachine.h>
#include <llvm/Config/llvm-config.h>
// LLVM JIT STUFF
#include <llvm-c/Core.h>
#include <llvm-c/LLJIT.h>
#include <llvm-c/Orc.h>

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
typedef LLVMRelocMode RelocMode;
typedef LLVMCodeModel CodeModel;
typedef LLVMTypeKind TypeKind;
typedef LLVMAttributeRef AttributeRef;
typedef LLVMMetadataRef MetadataRef;
typedef LLVMOpcode OpCode;

#pragma once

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
#	 include <windows.h>
#else
#    define WINDOWS_MACHINE 0
#endif

#ifndef bool
#    define bool  int
#    define true  1
#    define false 0
#endif

#define FILE __FILE__
#define LINE __LINE__
#define FUNC __func__
#define TAB  4

#ifndef DEBUG
#    define DEBUG 1
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define PRINTF_ATTR(f, a) __attribute__((__format__(__printf__, f, a)))
#else
#  define PRINTF_ATTR(f, a)
#endif

#define print(...)  (DEBUG ? fputs(format(__VA_ARGS__), stdout) : 0)
#define fprint(out, ...) fputs(format(__VA_ARGS__), out)
#define eprint(...) fputs(format(__VA_ARGS__), stderr)
#define help(...) fputs(format(__VA_ARGS__), stdout)
// DYNAMIC ARRAY
#define expand(T, e)  \
    T *e;             \
    long e##_count; \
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

// TEXT COLORS
#define RESET      "\033[0m"
#define BOLD       "\033[1m"
#define GREEN(fmt) BOLD "\033[0;32m" fmt RESET
#define RED(fmt)   BOLD "\033[0;31m" fmt RESET
#define CYAN(fmt)  BOLD "\033[0;36m" fmt RESET
#define DIM(fmt)   "\033[2m" fmt RESET
// #define GREEN(fmt)  fmt 
// #define RED(fmt)  fmt 
// #define CYAN(fmt)  fmt
// #define DIM(fmt)  fmt 

#if APPLE_MACHINE
#    include <mach-o/dyld.h>
#elif LINUX_MACHINE
typedef struct _IO_FILE *ioFile;
#endif
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        structs.h                       */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 01:31:05    */
/*                                                             */
/*   updated: 2026/11/30 09:02:04                              */
/*                                                             */
/* *********************************************************** */

#pragma once

typedef enum Type Type;
typedef struct Ucg Ucg;
typedef struct UcgError UcgError;
typedef struct Arena Arena;
typedef struct ucgFile ucgFile;
typedef struct Token Token;
typedef enum UcgOutputMode UcgOutputMode;

enum UcgOutputMode {
    OUTPUT_EXE,
    OUTPUT_SHARED,
    OUTPUT_STATIC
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
    ANY, VOID,
    INT, FLOAT,
    STRING_VALUE,
    REF, POINT_TO, ZERO,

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
    AS, FROM, AND_LIT, OR_LIT, SELF, FOR, IN, MODULE,
    ARGC, ARGV,
    LINE_NUMBER, FILE_NAME, FN_NAME,

    // --- control flow ---
    BLOC,
    IF, ELIF, ELSE, THEN,
    LOOP, BRK, CNT,
    MATCH, CASE, DEFAULT, CLEAN,

    // --- error handling ---
    TRY, CATCH, THROW, CHECK,

    // --- markers ---
    END,
    LAST,

    // clang-format on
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
    Ucg *value_type;

    struct {
        bool is_varg;
        Ucg *ret;
        expand(Ucg *, params);
    } fn;

    struct {
        Ucg *elem;
        expand(Ucg *, items);
    } arr;

    struct {
        expand(Ucg *, attrs);
        int index;
    } obj;

    union {
        Ucg *left;

        Ucg *data_type;

        Ucg *to_enter; // entry
        Ucg *to_ret;
        Ucg *to_dref;
        Ucg *to_ref;
        Ucg *to_end; // used in ENDIF
        Ucg *to_call;
        Ucg *stmt;
    };
    struct {
		Ucg *cond;
        Ucg *next;
        Ucg *end;
        Ucg *base;
    };
    union {
        Ucg *right;
        Ucg *to_type;
        Ucg *index;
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

/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        ura.h                           */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/27 02:32:25    */
/*                                                             */
/*   updated: 2026/11/29 04:10:11                              */
/*                                                             */
/* *********************************************************** */

#pragma once

#define URA_VERSION "0.0.1"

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

typedef struct Token Token;
typedef struct Node Node;
typedef struct Keyword Keyword;

struct Token {
    Type type;
    char *name;
	
    char *filename;
    int line;
    int space;
    int s;
    int e;

    bool is_type;
    bool is_uint;

#if DEBUG
	int tk_index;
#endif
	
    union { // clang-format off
        struct { int bits; char *num; }; // INT, FLOAT
		int index; // attribute index
		char *string; // string litteral
    }; // clang-format on
};

struct Node {
	Token *token;
    Ucg *ucg;
    Node *value_type;
    Node *declared;
    // expand(Node *, locals);

	union {
        Node *left;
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
        Node *params;
        Node *attr;
        Node *value;
        Node *next;
        Node *from_parent;
        Node *to_type;
        Node *index;
    };

    expand(Node *, children);
};

struct Keyword {
    char *value;
    Token token;
};
// generated by build in main.lua - do not edit
#pragma once
Arena *new_arena(size_t size);
size_t arena_size();
void *arena_alloc(size_t asked_count, size_t asked_size);
void arena_free();
void arena_reserve(size_t size);
char *format(const char *fmt, ...);
const char *to_string(Type type);
void format_node(ioFile out, Node *node, char *indent, char *branch, int parent_line);
void format_token(ioFile out, Token *token, int pad);
void format_type(ioFile out, Node *type);
void format_ucg(ioFile out, Ucg *ucg);
void vfprint2(ioFile out, const char *fmt, va_list ap);
char *dirname2(char *path);
char *getcwd2(void);
char *home2(void);
char *realpath2(char *path);
char *relative_path(char *path);
char **readdir2(char *path);
void mkdir2(char *path);
void remove2(char *path);
void symlink2(char *target, char *path);
void write_file(char *path, char *text);
int run_command(char **argv, char *out_path);
bool ends_with(const char *str, const char *end);
bool strchr2(char *str, int to_find);
bool strcmp2(const char *left, const char *right);
bool strncmp2(const char *left, const char *right, size_t count);
char *parse_escaped(char **escaped, ucgFile *file, int s, int e);
char *strdup2(const char *str);
char *strndup2(const char *str, size_t count);
Ucg *llvm_compile(Ucg *ucg);
Ucg *ucg_array_from(Ucg *elem, Ucg **items, int count);
Ucg *ucg_array_type(Ucg *elem, int count);
Ucg *ucg_array_value(Ucg *elem, int count);
Ucg *ucg_assign(Ucg *var, Ucg *value);
Ucg *ucg_branch(Type type, Ucg *prev);
Ucg *ucg_call(Ucg *fn, Ucg **args, int args_count);
Ucg *ucg_cast(Ucg *value, Ucg *to_type);
Ucg *ucg_end(Ucg *stmt);
Ucg *ucg_entry(Ucg *fn);
Ucg *ucg_get_attr(Ucg *base, char *name);
Ucg *ucg_get_attr_by_index(Ucg *base, int index);
Ucg *ucg_get_item(Ucg *base, Ucg *index);
Ucg *ucg_jump(Type type, Ucg *loop);
Ucg *ucg_load(Ucg *to_load);
Ucg *ucg_new(Type type);
Ucg *ucg_number_type(Type type, int bits, bool is_uint);
Ucg *ucg_numeric_value(Ucg *data_type, char *value);
Ucg *ucg_op(Type type, Ucg *left, Ucg *right);
Ucg *ucg_param(char *name, Ucg *data_type);
Ucg *ucg_point_to(Ucg *ref);
Ucg *ucg_proto(char *name, Ucg *ret, Ucg **params, int params_count);
Ucg *ucg_ref(Ucg *to_ref);
Ucg *ucg_ref_type(Ucg *to_ref);
Ucg *ucg_ret(Ucg *ucg);
Ucg *ucg_stack_alloc(Ucg *elem, Ucg *count);
Ucg *ucg_stack_array(Ucg *elem, Ucg **sizes, int count);
Ucg *ucg_string_value(char *text);
Ucg *ucg_struct_type(char *name);
Ucg *ucg_then(Ucg *stmt, Ucg *cond);
Ucg *ucg_var(char *name, Ucg *data_type);
Ucg *ucg_widen(Ucg *value, Ucg *type);
bool compile_test(int p);
bool includes(Type to_find, ...);
bool is_bloc_terminated();
bool ucg_has_errors(void);
ucgFile *ucg_find_file(char *path);
ucgFile *ucg_open_file(char *path);
void ucg_bin(char *name);
void ucg_check_errors(void);
void ucg_compile(void);
void ucg_error(ucgFile *file, int s, int e, char *msg, char *help);
void ucg_finish(void);
void ucg_print_fn(ioFile out, int start);
void ucg_print_inst(ioFile out, Ucg *ucg, int depth);
void ucg_print_insts(char *path);
void ucg_print_ll(char *path);
void ucg_start(char *name, UcgOutputMode mode);
#if !UCG
Node *analyze_capture(Node *fn, Node *decl);
Node *analyze_number(Node *node, Node *type);
Node *find_local(Token *name);
Node *find_node(Type type, char *name);
Node *find_scope(Type type);
Node *new_node(Token *token);
Node *new_type(Type type, int bits, bool is_uint);
Node *parse_expr(int level);
Node *parse_fn(Token *token);
Node *parse_list(Token *open, Type close);
Node *parse_prime(void);
Node *parse_type(Token *token);
Node *sizes_of(Node *sizes, Node *node);
Token *expect(Type type, char *msg, char *help);
Token *new_token(Type type, int s, int e);
Token *next(void);
Token *peek(int pos);
Ucg *codegen(Node *node);
Ucg *codegen_array(Node *node);
Ucg *codegen_block(Node *node);
Ucg *codegen_if(Node *node);
Ucg *codegen_proto(Node *node);
Ucg *codegen_stack_array(Node *node);
Ucg *codegen_struct(Node *node);
Ucg *codegen_var(Node *node);
Ucg *type_of(Node *node);
bool fits_int(char *num, bool negative, bool is_uint, int bits);
bool is_number_value(Node *node);
bool same_type(Node *type0, Node *type1);
bool widens(Node *from, Node *to);
int align_space(int space);
int parse_comment(int s);
int parse_id(int s);
int parse_number(int s);
int parse_quoted(int s);
int parse_special(int s);
ucgFile *open_file(char *path);
void add_error(Token *token, char *msg, char *help);
void analyze(Node *node, Node *type);
void analyze_block(Node *node, Node *type);
void analyze_closure(Node *children, Node *fn, Node *node);
void enter_scope(Node *node);
void exit_scope();
void parse_block(Node *node);
void print_help(void);
void read_args(int ac, char **av);
void tokenize(void);
void tokenize_range(int start, int end);
void use_file(ucgFile *file, int space);
#endif
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        arena.h                         */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 02:22:07    */
/*                                                             */
/*   updated: 2026/11/26 03:51:43                              */
/*                                                             */
/* *********************************************************** */

#pragma once

typedef struct Arena Arena;
struct Arena {
    unsigned char *buff;
    size_t size;
    size_t used;
    Arena *next;
};

Arena *arena_head;
Arena *arena_curr;
size_t heap_size;

Arena *new_arena(size_t size) {
    Arena *new = calloc(1, sizeof(Arena));
    if (new == NULL) {
        eprint("%s:%d calloc failed\n", FILE, LINE);
        exit(1);
    }
    new->buff = calloc(size, 1);
    if (new->buff == NULL) {
        eprint("%s:%d calloc failed\n", FILE, LINE);
        exit(1);
    }
    new->size = size;
    heap_size += (sizeof(Arena) + size);
    return new;
}

void arena_reserve(size_t size) {
    Arena *curr = arena_curr;
    Arena *head = arena_head;
    if (curr != NULL && curr->size - curr->used >= size)
        return;

    Arena *new = new_arena((size + 16 - 1) / 16 * 16);
    if (head == NULL)
        curr = head = new;
    else
        curr = curr->next = new;

    arena_curr = curr;
    arena_head = head;
}

void *arena_alloc(size_t asked_count, size_t asked_size) {
    size_t asked = asked_count * asked_size;
    asked = (asked + 16 - 1) / 16 * 16;

    Arena *head = arena_head;
    Arena *curr = arena_curr;
    if (head == NULL || curr->used + asked >= curr->size) {
        size_t size = curr != NULL ? (curr->size << 1) : (1 << 8);
        while (size < asked)
            size <<= 1;
        Arena *new = new_arena(size);

        if (head == NULL)
            curr = head = new;
        else
            curr = curr->next = new;
    }
    void *memory = curr->buff + curr->used;
    curr->used += asked;

    arena_head = head;
    arena_curr = curr;

    return memory;
}

void arena_free() {
    Arena *arena = arena_head;
    while (arena != NULL) {
        Arena *next = arena->next;
        free(arena->buff);
        free(arena);
        arena = next;
    }
    arena_head = NULL;
    arena_curr = NULL;
}

size_t arena_size() {
    return heap_size;
}
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        string.h                        */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 02:37:56    */
/*                                                             */
/*   updated: 2026/11/26 03:54:22                              */
/*                                                             */
/* *********************************************************** */

#pragma once

char *strdup2(const char *str) {
    char *copy = arena_alloc(strlen(str) + 1, sizeof(char));
    strcpy(copy, str);
    return copy;
}

char *strndup2(const char *str, size_t count) {
    char *copy = arena_alloc(count + 1, sizeof(char));
    strncpy(copy, str, count);
    return copy;
}

bool strcmp2(const char *left, const char *right) {
    return strcmp(left, right) == 0;
}

bool strncmp2(const char *left, const char *right, size_t count) {
    return strncmp(left, right, count) == 0;
}

bool ends_with(const char *str, const char *end) {
    size_t str_size = strlen(str);
    size_t end_size = strlen(end);
    bool fits = str_size >= end_size;
    return fits && strcmp(str + str_size - end_size, end) == 0;
}

bool strchr2(char *str, int to_find) {
    char *found = strchr(str, to_find);
    return to_find != '\0' && found != NULL && found[0] != '\0';
}

char *parse_escaped(char **escaped, ucgFile *file, int s, int e) {
    char *text = file->buff;
    char *out = arena_alloc(e - s + 1, sizeof(char));
    int count = 0;

    while (s < e) {
        if (text[s] == '"' && s + 1 < e) {
            s = strchr(text + s + 1, '"') - text + 1;
            continue;
        }
        if (text[s] != '\\' || s + 1 == e) {
            out[count++] = text[s++];
            continue;
        }
        char *escape = escaped[(unsigned char)text[s + 1]];
        if (escape == NULL) {
            ucg_error(
                file,
                s,
                s + 2,
                format("unknown escape '\\%c'", text[s + 1]),
                NULL
            );
        } else {
            out[count++] = escape[0];
        }
        s += 2;
    }
    return out;
}
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        fmt.h                           */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 03:22:12    */
/*                                                             */
/*   updated: 2026/11/30 02:20:22                              */
/*                                                             */
/* *********************************************************** */

#pragma once

void format_ucg(ioFile out, Ucg *ucg) {
    if (ucg == NULL) {
        fputs("(null)", out);
        return;
    }
    switch (ucg->type) {
    case VOID:
        fputs("void", out);
        break;
    case INT:
        fprintf(out, "%c%d", ucg->is_uint ? 'u' : 'i', ucg->bits);
        break;
    case FLOAT:
        fprintf(out, "f%d", ucg->bits);
        break;
    case STRUCT:
        fputs(ucg->name, out);
        break;
    case REF: {
        fputc('&', out);
        format_ucg(out, ucg->to_ref);
        break;
    }
    case ARRAY: {
        format_ucg(out, ucg->arr.elem);
        if (ucg->arr.items_count)
            fprintf(out, "[%zu]", ucg->arr.items_count);
        else
            fputs("[]", out);
        break;
    }
    case VAL_CREATE: {
        if (ucg->data_type->type != ARRAY) {
            fprintf(out, "%s ", ucg->value);
            format_ucg(out, ucg->data_type);
            break;
        }
        fputs("\"", out);
        for (int i = 0; i + 1 < ucg->arr.items_count; i++) {
            char c = atoi(ucg->arr.items[i]->value);
            if (c == '\n')
                fputs("\\n", out);
            else
                fprintf(out, "%c", c);
        }
        fputs("\"", out);
        break;
    }
        // clang-format off
    case VAR: case PARAM: case FN_DEC: { // clang-format on
        if (ucg->name)
            fprintf(out, "%s", ucg->name);
        else
            fprintf(out, "t%lu", ucg->inst_index);
        break;
    }
    default:
        fprintf(out, "t%lu", ucg->inst_index);
        break;
    }
}

void format_token(ioFile out, Token *token, int pad) {
    if (token == NULL) {
        fputs("(null token)", out);
        return;
    }
    Type type = token->type;
    fprintf(out, "%-*s", pad, to_string(type));
    bool is_number = includes(type, INT, FLOAT, NULL);
    char kind = type == FLOAT ? 'f' : token->is_uint ? 'u' : 'i';
    if (token->name)
        fprintf(out, " %s", token->name);
    else if (is_number && token->is_type)
        fprintf(out, " %c%d", kind, token->bits);
    else if (is_number)
        fprintf(out, " %s", token->num);
    else if (type == STRING_VALUE)
        fprintf(out, " \"%s\"", token->string);
}

void format_type(ioFile out, Node *type) {
    Token *token = type->token;
    if (token->type == ARRAY) {
        format_type(out, type->data_type);
        fputs("[]", out);
        return;
    }
    if (token->name) {
        fputs(token->name, out);
        return;
    }
    fprintf(
        out,
        "%c%d",
        token->type == FLOAT ? 'f'
        : token->is_uint     ? 'u'
                             : 'i',
        token->bits
    );
}

void format_node(ioFile out, Node *node, char *indent, char *branch, int parent_line) {
    Token *token = node->token;
    bool has_line = parent_line != -1 && token->line != parent_line;

    if (has_line)
        fprintf(out, "%*d│ ", 8, token->line);
    else
        fprintf(out, "%*s│ ", 8, "");

    fprintf(out, "%s%s", indent, branch);

    format_token(out, token, 0);

    if (node->value_type) {
        fputc(' ', out);
        format_type(out, node->value_type);
    }
    fputc('\n', out);

    expand(Node *, kids);
    zero_init(kids);
    if (node->left)
        append(kids, node->left);
    for (int i = 0; i < node->children_count; i++)
        append(kids, node->children[i]);
    bool is_fn = includes(token->type, FN_DEC, PROTO, NULL);
    if (node->right && !is_fn)
        append(kids, node->right);

    char *kids_indent = indent;
    if (strcmp2(branch, "├── "))
        kids_indent = format("%s│   ", indent);
    if (strcmp2(branch, "└── "))
        kids_indent = format("%s    ", indent);
    for (int i = 0; i < kids_count; i++) {
        char *kid_branch = i == kids_count - 1 ? "└── " : "├── ";
        format_node(out, kids[i], kids_indent, kid_branch, token->line);
    }
}

void vfprint2(ioFile out, const char *fmt, va_list ap) {
    for (int i = 0; fmt[i]; i++) {
        if (fmt[i] != '%') {
            fputc(fmt[i], out);
            continue;
        }
        i++;
        if (fmt[i] == '%') {
            fputc('%', out);
            continue;
        }

        char spec[32] = "%"; // TODO: check this might crash
        size_t spec_size = 1;
        size_t spec_max = sizeof(spec) - 2;

        while (fmt[i] && strchr("-+ #0", fmt[i]) && spec_size < spec_max)
            spec[spec_size++] = fmt[i++];

        if (fmt[i] == '*') {
            i++;
            int width = va_arg(ap, int);
            spec_size += snprintf(spec + spec_size, spec_max - spec_size, "%d", width);
        } else {
            while (isdigit(fmt[i]) && spec_size < spec_max)
                spec[spec_size++] = fmt[i++];
        }

        if (fmt[i] == '.') {
            spec[spec_size++] = fmt[i++];
            if (fmt[i] == '*') {
                i++;
                int prec = va_arg(ap, int);
                spec_size +=
                    snprintf(spec + spec_size, spec_max - spec_size, "%d", prec);
            } else {
                while (isdigit(fmt[i]) && spec_size < spec_max)
                    spec[spec_size++] = fmt[i++];
            }
        }

        while (fmt[i] && strchr("hlz", fmt[i]) && spec_size < spec_max)
            spec[spec_size++] = fmt[i++];

        if (fmt[i] == '\0')
            break;

        char conv = fmt[i];
        spec[spec_size++] = conv;
        spec[spec_size] = '\0';

        bool is_ll = strstr(spec, "ll") != NULL;
        bool is_l = !is_ll && strchr(spec, 'l') != NULL;
        bool is_z = strchr(spec, 'z') != NULL;

        switch (conv) { // clang-format off
        case 't': fputs(to_string(va_arg(ap, Type)), out); break;
        case 'U': format_ucg(out, va_arg(ap, Ucg *)); break;
        case 'T': format_type(out, va_arg(ap, Node *)); break;
        case 'k': format_token(out, va_arg(ap, Token *), 9); break;
        case 'n': format_node(out, va_arg(ap, Node *), "", "", -1); break;
        case 's': {
            char *text = va_arg(ap, char *);
            fprintf(out, spec, text ? text : "(null)");
            break;
        }
        case 'c': fprintf(out, spec, va_arg(ap, int)); break;
        case 'p': fprintf(out, spec, va_arg(ap, void *)); break;
        case 'd': case 'i': {
			if (is_ll)     fprintf(out, spec, va_arg(ap, long long));
            else if (is_l) fprintf(out, spec, va_arg(ap, long));
            else if (is_z) fprintf(out, spec, va_arg(ap, ssize_t));
            else           fprintf(out, spec, va_arg(ap, int));
            break;
		}
        case 'u': case 'x': case 'X': case 'o': {	
			if (is_ll)     fprintf(out, spec, va_arg(ap, unsigned long long));
            else if (is_l) fprintf(out, spec, va_arg(ap, unsigned long));
            else if (is_z) fprintf(out, spec, va_arg(ap, size_t));
            else           fprintf(out, spec, va_arg(ap, unsigned));
            break;
		}
		case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A':  {
			fprintf(out, spec, va_arg(ap, double));
			break;
		}
        default: fputs(spec, out); break;
        } // clang-format on
    }
}

char *format(const char *fmt, ...) {
    char *text = NULL;
    size_t size = 0;
    ioFile out = open_memstream(&text, &size);
    if (out == NULL) {
        fputs("format failed\n", stderr);
        exit(1);
    }

    va_list ap;
    va_start(ap, fmt);
    vfprint2(out, fmt, ap);
    va_end(ap);

    fclose(out);
    char *copy = strdup2(text);
    free(text);
    return copy;
}

const char *to_string(Type type) {
#define NAME(t) [t] = #t
    char *types[LAST + 1] = {
        // clang-format off
        NAME(ERR),
        NAME(ID),            NAME(SCOPE),         NAME(URA),

        NAME(VAR),           NAME(DECLARE),       NAME(INIT_VAR),
        NAME(ARG),           NAME(PARAM),         NAME(GLOBAL),

        NAME(VAL_CREATE),    NAME(TEMPLATE),      NAME(TEMPLATE_TYPE),
        NAME(TYPES),

        NAME(ANY),           NAME(VOID),          NAME(INT),
        NAME(FLOAT),         NAME(STRING_VALUE),  NAME(REF),
        NAME(POINT_TO),      NAME(ZERO),

        NAME(STRUCT),        NAME(STRUCT_CALL),   NAME(STRUCT_VALUE),
        NAME(DOT),           NAME(ATTR),          NAME(ENUM),
        NAME(DREF),          NAME(OWN),

        NAME(LPARENT),       NAME(RPARENT),       NAME(LBRACK),
        NAME(RBRACK),        NAME(LCBRACK),       NAME(RCBRACK),
        NAME(DOTS),          NAME(DOUBLE_DOTS),   NAME(COMA),
        NAME(OPERATOR),      NAME(PUB),

        NAME(ARRAY),         NAME(ARRAY_VALUE),   NAME(ACCESS),

        NAME(ASSIGN),        NAME(ADD_ASSIGN),    NAME(SUB_ASSIGN),
        NAME(MUL_ASSIGN),    NAME(DIV_ASSIGN),    NAME(MOD_ASSIGN),
        NAME(BAND_ASSIGN),   NAME(BOR_ASSIGN),    NAME(BXOR_ASSIGN),
        NAME(LSHIFT_ASSIGN), NAME(RSHIFT_ASSIGN),

        NAME(ADD),           NAME(SUB),           NAME(MUL),
        NAME(DIV),           NAME(MOD),
        NAME(BAND),          NAME(BOR),           NAME(BXOR),
        NAME(LSHIFT),        NAME(RSHIFT),

        NAME(GT),            NAME(LT),            NAME(GE),
        NAME(LE),            NAME(EQ),            NAME(NQ),

        NAME(AND),           NAME(OR),            NAME(NOT),
        NAME(NEG),           NAME(BNOT),

        NAME(PROTO),         NAME(FN_ENTRY),      NAME(FN_DEC),
        NAME(ARGS),          NAME(PARAMS),        NAME(VARIADIC),
        NAME(FN_CALL),
        NAME(RETURN),        NAME(FORMAT),
        NAME(LINK),          NAME(USE),
        NAME(MACRO_IF),      NAME(MACRO_ELIF),    NAME(MACRO_ELSE),
        NAME(MACRO_ERROR),   NAME(MACRO_NAME),    NAME(MACRO_VERSION),
        NAME(MACRO_ENTRY),   NAME(MACRO_SCRIPT),  NAME(MACRO_DEPENDENCY),
        NAME(MACRO_URL),     NAME(MACRO_PATH),    NAME(MACRO_CMD),
        NAME(SIZEOF),        NAME(TYPEOF),        NAME(DROP),
        NAME(COPY),          NAME(HEAP_ALLOC),    NAME(MEMCPY),
        NAME(FREE),          NAME(IS_ZERO),       NAME(STACK_ALLOC),

        NAME(IF),            NAME(ELIF),          NAME(ELSE),
        NAME(THEN),          NAME(END),           NAME(BLOC),
        NAME(LOOP),          NAME(BRK),           NAME(CNT),
        NAME(MATCH),         NAME(CASE),          NAME(DEFAULT),
        NAME(CLEAN),
        NAME(TRY),           NAME(CATCH),         NAME(THROW),
        NAME(CHECK),

        NAME(AS),            NAME(FROM),          NAME(AND_LIT),
        NAME(OR_LIT),        NAME(SELF),          NAME(FOR),
        NAME(IN),            NAME(MODULE),        NAME(ARGC),
        NAME(ARGV),          NAME(LINE_NUMBER),   NAME(FILE_NAME),
        NAME(FN_NAME),
        NAME(LAST),
    }; // clang-format on
#undef NAME

    if ((unsigned)type > LAST || types[type] == NULL)
        return format("UNKNOWN(%d)", type);
    return types[type];
}
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        fs.h                            */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 02:39:19    */
/*                                                             */
/*   updated: 2026/11/26 03:35:03                              */
/*                                                             */
/* *********************************************************** */

#pragma once

char *getcwd2(void) {
    char *path = getcwd(NULL, 0);
    if (path == NULL) {
        eprint("%s:%d getcwd failed\n", FILE, LINE);
        exit(1);
    }
    char *copy = strdup2(path);
    free(path);
    return copy;
}

char *home2(void) {
    char *home = getenv("HOME");
    if (home == NULL)
        home = getenv("USERPROFILE");
    return home ? home : ".";
}

char *dirname2(char *path) {
    return dirname(strdup2(path));
}

char *realpath2(char *path) {
    char *real = realpath(path, NULL);
    if (real == NULL)
        return path;
    char *copy = strdup2(real);
    free(real);
    return copy;
}

char *relative_path(char *path) {
    char *cwd = getcwd2();
    size_t cwd_size = strlen(cwd);
    if (strncmp2(path, cwd, cwd_size) && path[cwd_size] == '/')
        return path + cwd_size + 1;
    return path;
}

void write_file(char *path, char *text) {
    ioFile fp = fopen(path, "w");
    if (fp == NULL) {
        eprint("%s:%d can't write %s\n", FILE, LINE, path);
        exit(1);
    }
    fputs(text, fp);
    fclose(fp);
}

void mkdir2(char *path) {
    if (mkdir(path, 0755) != 0 && errno != EEXIST) {
        eprint("%s:%d mkdir failed\n", FILE, LINE);
        exit(1);
    }
}

void symlink2(char *target, char *path) {
#if WINDOWS_MACHINE
    DWORD flags =
        SYMBOLIC_LINK_FLAG_DIRECTORY | SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;
    RemoveDirectoryA(path);
    bool is_linked = CreateSymbolicLinkA(path, target, flags) != 0;
#else
    unlink(path);
    bool is_linked = symlink(target, path) == 0;
#endif
    if (!is_linked) {
        eprint("%s:%d can't link %s to %s\n", FILE, LINE, path, target);
        exit(1);
    }
}

void remove2(char *path) {
    char *command[] = { "rm", "-rf", path, NULL };
    run_command(command, NULL);
}

char **readdir2(char *path) {
    DIR *dir = opendir(path);
    expand(char *, names);
    zero_init(names);

    rewinddir(dir);
    do {
        struct dirent *entry = readdir(dir);
        if (entry == NULL)
            break;
        if (entry->d_name[0] != '.') {
            append(names, strdup2(entry->d_name));
        }
    } while (1);
    closedir(dir);
    return names;
}
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        ps.h                            */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 03:00:11    */
/*                                                             */
/*   updated: 2026/11/26 03:01:26                              */
/*                                                             */
/* *********************************************************** */

#pragma once

int run_command(char **argv, char *out_path) {
    pid_t pid = fork();
    if (pid == 0) {
        int quiet = open("/dev/null", O_WRONLY);
        int out = out_path ? open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0644) : quiet;
        dup2(out, 1);
        dup2(quiet, 2);
        execvp(argv[0], argv);
        _exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        assert.c                        */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 22:10:14    */
/*                                                             */
/*   updated: 2026/11/27 06:24:31                              */
/*                                                             */
/* *********************************************************** */
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        ucg.c                           */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/24 21:39:29    */
/*                                                             */
/*   updated: 2026/11/29 12:18:22                              */
/*                                                             */
/* *********************************************************** */


#include "./includes/libc.h"
#include "./includes/ucg.h"
#include "./includes/llvm.h"
#include "./includes/macros.h"

#define UCG_MAX_INT_BITS 256

struct {
    Context ctx;
    Module module;
    Builder builder;
    TargetMachine machine;

    expand(ucgFile *, files);

    Ucg *ints[UCG_MAX_INT_BITS + 1];
    Ucg *uints[UCG_MAX_INT_BITS + 1];
    Ucg *floats[UCG_MAX_INT_BITS + 1];

    expand(Ucg *, insts);
    expand(UcgError, errors);
} gb_ucg;


// UCG ABI
Ucg *ucg_new(Type type) {
    assert(type != 0);
    Ucg *new = arena_alloc(1, sizeof(Ucg));
    new->type = type;

    return new;
}

Ucg *ucg_number_type(Type type, int bits, bool is_uint) {
    assert(bits > 0 && bits <= UCG_MAX_INT_BITS);
    Ucg **cache = gb_ucg.ints;
    if (is_uint)
        cache = gb_ucg.uints;
    if (type == FLOAT)
        cache = gb_ucg.floats;
    if (cache[bits])
        return cache[bits];
    Ucg *new = ucg_new(type);
    new->bits = bits;
    new->is_uint = is_uint;
    return cache[bits] = new;
}

Ucg *ucg_ref_type(Ucg *to_ref) {
    Ucg *new = ucg_new(REF);
    new->to_ref = to_ref;
    return new;
}

Ucg *ucg_array_type(Ucg *elem, int count) {
    Ucg *new = ucg_new(ARRAY);
    new->arr.elem = elem;
    new->arr.items_count = count;
    return new;
}

Ucg *ucg_struct_type(char *name) {
    Ucg *new = ucg_new(STRUCT);
    new->name = name;
    return new;
}

Ucg *ucg_numeric_value(Ucg *data_type, char *value) {
    Ucg *new = ucg_new(VAL_CREATE);
    new->data_type = data_type;
    new->value = value;
    new->value_type = data_type;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_array_value(Ucg *elem, int count) {
    Ucg *new = ucg_new(VAL_CREATE);
    new->data_type = ucg_array_type(elem, count);
    new->value_type = new->data_type;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_string_value(char *text) {
    Ucg *type = ucg_number_type(INT, 8, false);
    int count = strlen(text) + 1;
    Ucg *new = ucg_array_value(type, count);
    for (int i = 0; i < count; i++)
        append(new->arr.items, ucg_numeric_value(type, format("%d", text[i])));
    return new;
}

Ucg *ucg_proto(char *name, Ucg *ret, Ucg **params, int params_count) {
    Ucg *new = ucg_new(FN_DEC);
    new->name = name;
    new->fn.ret = ret;

    for (int i = 0; i < params_count; i++) {
        Ucg *param = params[i];
        if (param->data_type->type == VARIADIC) {
            new->fn.is_varg = true;
            break;
        } else
            append(new->fn.params, param);
    }
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_entry(Ucg *fn) {
    Ucg *new = ucg_new(FN_ENTRY);
    new->to_enter = fn;
    append(gb_ucg.insts, new);
    // append(gb_ucg.blocks, fn);
    return new;
}

Ucg *ucg_ret(Ucg *ucg) {
    Ucg *new = ucg_new(RETURN);
    new->to_ret = ucg;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_var(char *name, Ucg *data_type) {
    Ucg *new = ucg_new(VAR);
    new->name = name;
    new->data_type = data_type;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_assign(Ucg *var, Ucg *value) {
    Ucg *new = ucg_new(ASSIGN);
    new->left = var;
    new->right = value;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_load(Ucg *to_load) {
    if (to_load && to_load->value_type)
        return to_load;
    Ucg *new = ucg_new(DREF);
    new->to_dref = to_load;
    if (to_load) {
        new->name = to_load->name;
        new->value_type = to_load->data_type;
    }
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_get_attr_by_index(Ucg *base, int index) {
    Ucg *type = base->data_type;
    if (base->value_type)
        type = base->value_type;
    Ucg *attr = type->obj.attrs[index];
    Ucg *new = ucg_new(ATTR);
    if (base->name)
        new->name = format("%s.%s", base->name, attr->name);
    if (base->value_type)
        new->value_type = attr->data_type;
    else
        new->data_type = attr->data_type;
    new->base = base;
    new->obj.index = index;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_get_attr(Ucg *base, char *name) {
    Ucg *type = base->data_type;
    for (int i = 0; i < type->obj.attrs_count; i++) {
        if (strcmp2(type->obj.attrs[i]->name, name))
            return ucg_get_attr_by_index(base, i);
    }
    return NULL;
}

Ucg *ucg_get_item(Ucg *base, Ucg *index) {
    Ucg *type = base->data_type;
    if (base->value_type)
        type = base->value_type;
    Ucg *new = ucg_new(ACCESS);
    if (base->name)
        new->name = format("%s[]", base->name);
    new->data_type = type->arr.elem;
    new->base = base;
    new->index = index;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_ref(Ucg *to_ref) {
    Ucg *new = ucg_new(OWN);
    new->to_ref = to_ref;
    new->value_type = ucg_ref_type(to_ref->data_type);
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_point_to(Ucg *ref) {
    Ucg *new = ucg_new(POINT_TO);
    new->name = ref->name;
    new->data_type = ref->data_type->to_ref;
    new->base = ref;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_stack_alloc(Ucg *elem, Ucg *count) {
    Ucg *new = ucg_new(STACK_ALLOC);
    new->data_type = elem;
    new->index = count;
    new->value_type = ucg_array_type(elem, 0);
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_array_from(Ucg *elem, Ucg **items, int count) {
    Ucg *i32 = ucg_number_type(INT, 32, false);
    Ucg *array = ucg_var(NULL, ucg_array_type(elem, 0));
    Ucg *size = ucg_numeric_value(i32, format("%d", count));
    ucg_assign(array, ucg_stack_alloc(elem, size));
    for (int i = 0; i < count; i++) {
        Ucg *index = ucg_numeric_value(i32, format("%d", i));
        ucg_assign(ucg_get_item(array, index), items[i]);
    }
    return ucg_load(array);
}

// TODO: to be verified
Ucg *ucg_stack_array(Ucg *elem, Ucg **sizes, int count) {
    Ucg *i32 = ucg_number_type(INT, 32, false);
    expand(Ucg *, totals);
    zero_init(totals);
    append(totals, sizes[0]);
    for (int i = 1; i < count; i++)
        append(totals, ucg_op(MUL, totals[i - 1], sizes[i]));

    Ucg *type = ucg_array_type(elem, 0);
    Ucg *below = ucg_var(NULL, type);
    ucg_assign(below, ucg_stack_alloc(elem, totals[count - 1]));
    for (int level = count - 2; level >= 0; level--) {
        Ucg *table = ucg_var(NULL, ucg_array_type(type, 0));
        ucg_assign(table, ucg_stack_alloc(type, totals[level]));
        Ucg *index = ucg_var(NULL, i32);
        ucg_assign(index, ucg_numeric_value(i32, "0"));

        Ucg *loop = ucg_branch(LOOP, NULL);
        ucg_then(loop, ucg_op(LT, ucg_load(index), totals[level]));
        Ucg *offset = ucg_op(MUL, ucg_load(index), sizes[level + 1]);
        Ucg *row = ucg_ref(ucg_get_item(below, offset));
        ucg_assign(ucg_get_item(table, ucg_load(index)), row);
        Ucg *one = ucg_numeric_value(i32, "1");
        ucg_assign(index, ucg_op(ADD, ucg_load(index), one));
        ucg_end(loop);

        below = table;
        type = ucg_array_type(type, 0);
    }
    return ucg_load(below);
}

Ucg *ucg_branch(Type type, Ucg *prev) {
    Ucg *new = ucg_new(type);
    while (prev && prev->next)
        prev = prev->next;
    if (prev)
        prev->next = new;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_then(Ucg *stmt, Ucg *cond) {
    Ucg *new = ucg_new(THEN);
    stmt->cond = cond;
    new->stmt = stmt;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_cast(Ucg *value, Ucg *to_type) {
    Ucg *new = ucg_new(AS);
    new->left = value;
    new->to_type = to_type;
    new->value_type = to_type;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_widen(Ucg *value, Ucg *type) {
    if (value == NULL)
        return value;
    Ucg *from = value->value_type;
    bool is_int = from && type && from->type == INT && type->type == INT;
    if (!is_int || from == type)
        return value;
    bool is_wider = from->bits < type->bits;
    bool same_sign = from->is_uint == type->is_uint;
    bool is_bool = from->bits == 1;
    bool widens = is_wider && !is_bool && (same_sign || from->is_uint);
    return widens ? ucg_cast(value, type) : value;
}

Ucg *ucg_op(Type type, Ucg *left, Ucg *right) {
    Ucg *new = ucg_new(type);
    new->left = left;
    new->right = right;
    bool is_cmp = includes(type, GT, LT, GE, LE, EQ, NQ, NULL);
    bool is_logic = includes(type, AND, OR, AND_LIT, OR_LIT, NULL);
    is_cmp = is_cmp || is_logic;
    if (left)
        new->value_type = left->value_type;
    if (is_cmp)
        new->value_type = ucg_number_type(INT, 1, true);
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_param(char *name, Ucg *data_type) {
    Ucg *new = ucg_new(PARAM);
    new->name = name;
    new->data_type = data_type;
    return new;
}

Ucg *ucg_call(Ucg *fn, Ucg **args, int args_count) {
    Ucg *new = ucg_new(FN_CALL);
    new->to_call = fn;
    for (int i = 0; i < args_count; i++)
        append(new->fn.params, args[i]);
    new->value_type = fn->fn.ret;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_jump(Type type, Ucg *loop) {
    Ucg *new = ucg_new(type);
    new->stmt = loop;
    append(gb_ucg.insts, new);
    return new;
}

Ucg *ucg_end(Ucg *stmt) {
    // ucg_close_block();
    Ucg *new = ucg_new(END);
    new->to_end = stmt;
    while (stmt) {
        stmt->end = new;
        stmt = stmt->next;
    }
    append(gb_ucg.insts, new);
    return new;
}

// LLVM ABI
void ucg_start(char *name, UcgOutputMode mode) {
    gb_ucg.ctx = LLVMContextCreate();
    gb_ucg.module = LLVMModuleCreateWithNameInContext(name, gb_ucg.ctx);
    gb_ucg.builder = LLVMCreateBuilderInContext(gb_ucg.ctx);

    if (LLVMInitializeNativeTarget()) {
        eprint("%s:%d Failed to initialize native target\n", FILE, LINE);
        exit(1);
    }

    if (LLVMInitializeNativeAsmPrinter()) {
        eprint("%s:%d Failed to initialize native asm printer\n", FILE, LINE);
        exit(1);
    }

    char *target_name = LLVMGetDefaultTargetTriple();
    LLVMSetTarget(gb_ucg.module, target_name);

    Target target;
    char *error = NULL;

    if (LLVMGetTargetFromTriple(target_name, &target, &error)) {
        eprint("%s:%d GetTargetFromTriple error: %s\n", FILE, LINE, error);
        exit(1);
    }
    RelocMode reloc = LLVMRelocDefault;
    if (mode == OUTPUT_SHARED)
        reloc = LLVMRelocPIC;
    gb_ucg.machine = LLVMCreateTargetMachine(
        target,
        target_name,
        "generic",
        "",
        LLVMCodeGenLevelDefault,
        reloc,
        LLVMCodeModelDefault
    );

    if (!gb_ucg.machine) {
        eprint("%s:%d Failed to create target machine\n", FILE, LINE);
        LLVMDisposeMessage(target_name);
        exit(1);
    }

    TargetData layout = LLVMCreateTargetDataLayout(gb_ucg.machine);
    LLVMSetModuleDataLayout(gb_ucg.module, layout);
    LLVMDisposeTargetData(layout);
    LLVMDisposeMessage(target_name);
}

void ucg_print_ll(char *path) {
    if (gb_ucg.errors_count)
        return;
    // char *text = LLVMPrintModuleToString(gb_ucg.module);
    char *error = NULL;
    if (LLVMPrintModuleToFile(gb_ucg.module, path, &error)) {
        eprint("%s:%d LLVMPrintModuleToFile error: \n%s\n", FILE, LINE, error);
        LLVMDisposeMessage(error);
    }
}

void ucg_finish(void) {
    LLVMDisposeBuilder(gb_ucg.builder);
    LLVMDisposeModule(gb_ucg.module);
    LLVMDisposeTargetMachine(gb_ucg.machine);
    LLVMContextDispose(gb_ucg.ctx);
    gb_ucg.module = NULL;
}

void ucg_bin(char *name) {
    if (gb_ucg.errors_count)
        return;
    Module mod = gb_ucg.module;
    TargetMachine machine = gb_ucg.machine;
    char *bin = WINDOWS_MACHINE ? format("%s.exe", name) : name;
    char *obj = format("%s.o", bin);

    char *error = NULL;
    bool failed =
        LLVMTargetMachineEmitToFile(machine, mod, obj, LLVMObjectFile, &error);
    if (failed)
        ucg_error(NULL, 0, 0, format("can't write %s: %s", obj, error), NULL);
    ucg_check_errors();

    char *link[] = { "clang", obj, "-o", bin, NULL };
    if (run_command(link, NULL) != 0)
        ucg_error(NULL, 0, 0, format("can't link %s", bin), "is clang installed?");
    remove(obj);
    ucg_check_errors();
}

bool is_bloc_terminated() {
    Bloc bloc = LLVMGetInsertBlock(gb_ucg.builder);
    return bloc != NULL && LLVMGetBasicBlockTerminator(bloc) != NULL;
}

Ucg *llvm_compile(Ucg *ucg) {
    if (ucg->is_set)
        return ucg;
    Type type = ucg->type;
    Module mod = gb_ucg.module;
    Context ctx = gb_ucg.ctx;
    Builder lmb = gb_ucg.builder;
    char *name = "";
    if (ucg->name)
        name = ucg->name;

    switch (type) {
    case VAR: {
        llvm_compile(ucg->data_type);
        ucg->elem = LLVMBuildAlloca(lmb, ucg->data_type->lltype, name);
        break;
    }
    case DREF: {
        Ucg *var = ucg->to_dref;
        ucg->elem = LLVMBuildLoad2(lmb, var->data_type->lltype, var->elem, name);
        break;
    }
    case VAL_CREATE: {
        Ucg *data_type = ucg->data_type;
        int base = 10; // TODO: handle base
        llvm_compile(data_type);
        TypeRef lltype = data_type->lltype;

        if (data_type->type == ARRAY) {
            TypeRef item_type = data_type->arr.elem->lltype;
            expand(Value, values);
            zero_init(values);
            for (int i = 0; i < ucg->arr.items_count; i++)
                append(values, llvm_compile(ucg->arr.items[i])->elem);
            Value init = LLVMConstArray(item_type, values, values_count);
            Value global = LLVMAddGlobal(mod, lltype, "");
            LLVMSetInitializer(global, init);
            LLVMSetGlobalConstant(global, true);
            LLVMSetLinkage(global, LLVMPrivateLinkage);
            TypeRef pointer = LLVMPointerType(item_type, 0);
            ucg->elem = LLVMConstPointerCast(global, pointer);
        } else if (data_type->type == FLOAT)
            ucg->elem = LLVMConstRealOfString(lltype, ucg->value);
        else
            ucg->elem = LLVMConstIntOfString(lltype, ucg->value, base);
        break;
    } // clang-format off
    case VOID: ucg->lltype = LLVMVoidTypeInContext(ctx);          break;
    case INT:  ucg->lltype = LLVMIntTypeInContext(ctx, ucg->bits); break;
    // clang-format on
    case FLOAT: {
        switch (ucg->bits) {
            // clang-format off
        case 16:  ucg->lltype = LLVMHalfTypeInContext(ctx);    break;
        case 32:  ucg->lltype = LLVMFloatTypeInContext(ctx);   break;
        case 64:  ucg->lltype = LLVMDoubleTypeInContext(ctx);  break;
        case 80:  ucg->lltype = LLVMX86FP80TypeInContext(ctx); break;
        case 128: ucg->lltype = LLVMFP128TypeInContext(ctx);   break;
        // clang-format on
        default:
            assert(0 && "float bits are checked by the front end");
        }
        break;
    }
    case REF: {
        llvm_compile(ucg->to_ref);
        ucg->lltype = LLVMPointerType(ucg->to_ref->lltype, 0);
        break;
    }
    case POINT_TO: {
        Ucg *ref = ucg->base;
        ucg->elem = LLVMBuildLoad2(lmb, ref->data_type->lltype, ref->elem, name);
        break;
    }
    case STRUCT: {
        ucg->lltype = LLVMStructCreateNamed(ctx, name);
        expand(TypeRef, types);
        zero_init(types);
        for (int i = 0; i < ucg->obj.attrs_count; i++)
            append(types, llvm_compile(ucg->obj.attrs[i]->data_type)->lltype);
        LLVMStructSetBody(ucg->lltype, types, types_count, false);
        break;
    }
    case ATTR: {
        Ucg *base = ucg->base;
        TypeRef lltype = base->data_type->lltype;
        int index = ucg->obj.index;
        if (base->value_type) {
            ucg->elem = LLVMBuildExtractValue(lmb, base->elem, index, name);
            break;
        }
        ucg->elem = LLVMBuildStructGEP2(lmb, lltype, base->elem, index, name);
        break;
    }
    case OWN: {
        ucg->elem = ucg->to_ref->elem;
        break;
    }
    case ARRAY: {
        llvm_compile(ucg->arr.elem);
        TypeRef elem = ucg->arr.elem->lltype;
        int count = ucg->arr.items_count;
        ucg->lltype = count ? LLVMArrayType(elem, count) : LLVMPointerType(elem, 0);
        break;
    }
    case ACCESS: {
        Ucg *array = ucg->base->data_type;
        if (ucg->base->value_type)
            array = ucg->base->value_type;
        TypeRef elem = array->arr.elem->lltype;
        Value index = ucg->index->elem;
        Value pointer = ucg->base->elem;
        if (array->arr.items_count) {
            Value zero = LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0);
            Value indexes[] = { zero, index };
            ucg->elem = LLVMBuildGEP2(lmb, array->lltype, pointer, indexes, 2, "");
            break;
        }
        if (ucg->base->value_type == NULL)
            pointer = LLVMBuildLoad2(lmb, array->lltype, pointer, "");
        ucg->elem = LLVMBuildGEP2(lmb, elem, pointer, &index, 1, "");
        break;
    }
    case ASSIGN: {
        LLVMBuildStore(lmb, ucg->right->elem, ucg->left->elem);
        break;
    } // clang-format off
    case ADD: case SUB: case MUL: case DIV: case MOD: {
        // clang-format on
        OpCode opcodes[LAST + 1] = {
            [ADD] = LLVMAdd,  [SUB] = LLVMSub,  [MUL] = LLVMMul,
            [DIV] = LLVMSDiv, [MOD] = LLVMSRem,
        };
        OpCode float_opcodes[LAST + 1] = {
            [ADD] = LLVMFAdd, [SUB] = LLVMFSub, [MUL] = LLVMFMul,
            [DIV] = LLVMFDiv, [MOD] = LLVMFRem,
        };
        Ucg *value_type = ucg->left->value_type;
        if (value_type->is_uint) {
            opcodes[DIV] = LLVMUDiv;
            opcodes[MOD] = LLVMURem;
        }
        bool is_float = value_type->type == FLOAT;
        OpCode op = is_float ? float_opcodes[type] : opcodes[type];
        Value left = ucg->left->elem;
        Value right = ucg->right->elem;
        ucg->elem = LLVMBuildBinOp(lmb, op, left, right, "");
        break;
    } // clang-format off
    case GT: case LT: case GE: case LE: case EQ: case NQ: {
        // clang-format on
        LLVMIntPredicate predicates[LAST + 1] = {
            [GT] = LLVMIntSGT, [LT] = LLVMIntSLT, [GE] = LLVMIntSGE,
            [LE] = LLVMIntSLE, [EQ] = LLVMIntEQ,  [NQ] = LLVMIntNE,
        };
        LLVMIntPredicate uint_predicates[LAST + 1] = {
            [GT] = LLVMIntUGT, [LT] = LLVMIntULT, [GE] = LLVMIntUGE,
            [LE] = LLVMIntULE, [EQ] = LLVMIntEQ,  [NQ] = LLVMIntNE,
        };
        LLVMRealPredicate float_predicates[LAST + 1] = {
            [GT] = LLVMRealOGT, [LT] = LLVMRealOLT, [GE] = LLVMRealOGE,
            [LE] = LLVMRealOLE, [EQ] = LLVMRealOEQ, [NQ] = LLVMRealUNE,
        };
        Ucg *value_type = ucg->left->value_type;
        Value left = ucg->left->elem;
        Value right = ucg->right->elem;
        if (value_type->type == FLOAT)
            ucg->elem = LLVMBuildFCmp(lmb, float_predicates[type], left, right, "");
        else if (value_type->is_uint)
            ucg->elem = LLVMBuildICmp(lmb, uint_predicates[type], left, right, "");
        else
            ucg->elem = LLVMBuildICmp(lmb, predicates[type], left, right, "");
        break;
    } // clang-format off
    case AND: case AND_LIT: case OR: case OR_LIT: {
        // clang-format on
        Value left = ucg->left->elem;
        Value right = ucg->right->elem;
        if (includes(type, AND, AND_LIT, NULL))
            ucg->elem = LLVMBuildAnd(lmb, left, right, "");
        else
            ucg->elem = LLVMBuildOr(lmb, left, right, "");
        break;
    }
    case FN_DEC: {
        llvm_compile(ucg->fn.ret);
        TypeRef ret_type = ucg->fn.ret->lltype;
        bool is_varg = ucg->fn.is_varg;

        expand(TypeRef, types);
        zero_init(types);

        for (int i = 0; i < ucg->fn.params_count; i++) {
            Ucg *param = ucg->fn.params[i];
            llvm_compile(param->data_type);
            append(types, param->data_type->lltype);
        }

        ucg->lltype = LLVMFunctionType(ret_type, types, types_count, is_varg);
        ucg->elem = LLVMGetNamedFunction(mod, name);
        if (ucg->elem == NULL || LLVMGlobalGetValueType(ucg->elem) != ucg->lltype)
            ucg->elem = LLVMAddFunction(mod, name, ucg->lltype);
        break;
    }
    case FN_CALL: {
        Ucg *fn = ucg->to_call;
        expand(Value, params);
        zero_init(params);
        for (int i = 0; i < ucg->fn.params_count; i++)
            append(params, ucg->fn.params[i]->elem);
        int count = params_count;
        ucg->elem = LLVMBuildCall2(lmb, fn->lltype, fn->elem, params, count, "");
        break;
    }
    case RETURN: {
        // assert(0);
        if (is_bloc_terminated())
            break;
        if (ucg->to_ret == NULL) {
            LLVMBuildRetVoid(lmb);
            break;
        }
        llvm_compile(ucg->to_ret);
        LLVMBuildRet(lmb, ucg->to_ret->elem);
        break;
    }
    case FN_ENTRY: {
        Value fn = ucg->to_enter->elem;
        ucg->to_enter->caller_bloc = LLVMGetInsertBlock(lmb);
        ucg->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "entry");
        LLVMPositionBuilderAtEnd(lmb, ucg->bloc);
        // in entry declare params as variables
        for (int i = 0; i < ucg->to_enter->fn.params_count; i++) {
            Ucg *param = ucg->to_enter->fn.params[i];
            TypeRef lltype = param->data_type->lltype;
            param->elem = LLVMBuildAlloca(lmb, lltype, param->name);
            LLVMBuildStore(lmb, LLVMGetParam(fn, i), param->elem);
        }
        break;
    }
    case STACK_ALLOC: {
        llvm_compile(ucg->data_type);
        TypeRef elem = ucg->data_type->lltype;
        TypeRef i64 = LLVMInt64TypeInContext(ctx);
        Value count = ucg->index->elem;
        ucg->elem = LLVMBuildArrayAlloca(lmb, elem, count, "");
        Value count64 = LLVMBuildZExt(lmb, count, i64, "");
        Value bytes = LLVMBuildMul(lmb, LLVMSizeOf(elem), count64, "");
        Value zero = LLVMConstInt(LLVMInt8TypeInContext(ctx), 0, 0);
        LLVMBuildMemSet(lmb, ucg->elem, zero, bytes, 1);
        break;
    }
    case AS: {
        llvm_compile(ucg->to_type);
        Ucg *from = ucg->left->value_type;
        Ucg *to = ucg->to_type;
        Value value = ucg->left->elem;
        TypeRef lltype = to->lltype;
        bool from_float = from->type == FLOAT;
        bool to_float = to->type == FLOAT;
        bool is_signed = !(from_float ? to : from)->is_uint;
        OpCode to_fp = is_signed ? LLVMSIToFP : LLVMUIToFP;
        OpCode from_fp = is_signed ? LLVMFPToSI : LLVMFPToUI;
        OpCode op = from_fp;
        if (to_float)
            op = to_fp;
        if (from_float && to_float)
            ucg->elem = LLVMBuildFPCast(lmb, value, lltype, "");
        else if (!from_float && !to_float)
            ucg->elem = LLVMBuildIntCast2(lmb, value, lltype, is_signed, "");
        else
            ucg->elem = LLVMBuildCast(lmb, op, value, lltype, "");
        break;
    }
    case IF: {
        Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
        ucg->end->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "end");
        break;
    }
        // clang-format off
    case ELIF: case ELSE: {
        // clang-format on
        if (!is_bloc_terminated())
            LLVMBuildBr(lmb, ucg->end->bloc);
        LLVMPositionBuilderAtEnd(lmb, ucg->bloc);
        break;
    }
    case THEN: {
        Ucg *stmt = ucg->stmt;
        if (stmt->cond == NULL)
            break;
        Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
        Bloc then = LLVMAppendBasicBlockInContext(ctx, fn, "then");
        if (stmt->next) {
            char *label = stmt->next->type == ELSE ? "else" : "elif";
            stmt->next->bloc = LLVMAppendBasicBlockInContext(ctx, fn, label);
        }
        Bloc other = stmt->next ? stmt->next->bloc : stmt->end->bloc;
        LLVMBuildCondBr(lmb, stmt->cond->elem, then, other);
        LLVMPositionBuilderAtEnd(lmb, then);
        break;
    }
    case LOOP: {
        Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
        ucg->end->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "end");
        ucg->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "loop");
        LLVMBuildBr(lmb, ucg->bloc);
        LLVMPositionBuilderAtEnd(lmb, ucg->bloc);
        break;
    } // clang-format off
    case BRK: LLVMBuildBr(lmb, ucg->stmt->end->bloc); break;
    case CNT: LLVMBuildBr(lmb, ucg->stmt->bloc);      break;
    // clang-format on
    case END: {
        Ucg *to_end = ucg->to_end;
        bool is_branch = includes(to_end->type, IF, LOOP, NULL);
        if (is_branch) {
            Bloc back = to_end->type == LOOP ? to_end->bloc : ucg->bloc;
            if (!is_bloc_terminated())
                LLVMBuildBr(lmb, back);
            LLVMPositionBuilderAtEnd(lmb, ucg->bloc);
            break;
        }
        if (to_end->type == FN_DEC) {
            Ucg *ret = to_end->fn.ret;
            bool is_open = !is_bloc_terminated();
            if (is_open && ret->type == VOID)
                LLVMBuildRetVoid(lmb);
            else if (is_open)
                LLVMBuildRet(lmb, LLVMConstNull(ret->lltype));
            if (to_end->caller_bloc)
                LLVMPositionBuilderAtEnd(lmb, to_end->caller_bloc);
            break;
        }
        break;
    }
    default: {
        eprint("%s:%d handle this case %t\n", FILE, LINE, type);
        break;
    }
    }
    ucg->is_set = true;
    return ucg;
}

void ucg_compile(void) {
    if (gb_ucg.errors_count)
        return;
    for (int i = 0; i < gb_ucg.insts_count; i++) {
        Ucg *ucg = gb_ucg.insts[i];
        if (!includes(ucg->type, FN_DEC, PROTO, 0))
            continue;
        llvm_compile(ucg);
    }
    for (int i = 0; i < gb_ucg.insts_count; i++) {
        Ucg *ucg = gb_ucg.insts[i];
        if (includes(ucg->type, FN_DEC, PROTO, 0))
            continue;
        llvm_compile(ucg);
    }
}

void ucg_print_insts(char *path) {
    ioFile out = fopen(path, "w");
    if (out == NULL) {
        ucg_error(NULL, 0, 0, format("can't write %s", path), NULL);
        return;
    }
    bool has_printed = false;
    for (int i = 0; i < gb_ucg.insts_count; i++) {
        Ucg *fn = gb_ucg.insts[i];
        bool is_proto_only = fn->type == FN_DEC && fn->end == NULL;
        if (!is_proto_only)
            continue;
        ucg_print_inst(out, fn, 0);
        has_printed = true;
    }
    for (int i = 0; i < gb_ucg.insts_count; i++) {
        if (gb_ucg.insts[i]->type != FN_ENTRY)
            continue;
        if (has_printed)
            fprint(out, "\n");
        ucg_print_fn(out, i);
        has_printed = true;
    }
    fclose(out);
}

void ucg_print_fn(ioFile out, int start) {
    Ucg *fn = gb_ucg.insts[start]->to_enter;
    int depth = 0;
    unsigned long count = 0;
    for (int i = start; i < gb_ucg.insts_count; i++) {
        Ucg *ucg = gb_ucg.insts[i];
        Type type = ucg->type;
        bool is_inner_fn = type == FN_ENTRY && ucg->to_enter != fn;
        if (is_inner_fn) {
            while (gb_ucg.insts[i] != ucg->to_enter->end)
                i++;
            continue;
        }
        bool is_statement = includes( // clang-format off
            type,
            VAL_CREATE,
            FN_DEC, FN_ENTRY,
            RETURN,
            LOOP, IF, ELIF, ELSE,
            THEN, BRK, CNT,
            ASSIGN,
            END,
            NULL
        ); // clang-format on

        bool is_slot = type == VAR && ucg->name;
        if (!is_statement && !is_slot)
            ucg->inst_index = count++;
        bool is_hidden = type == VAL_CREATE || type == FN_DEC;
        bool is_else_then = type == THEN && ucg->stmt->cond == NULL;
        if (type == END)
            depth--;
        if (!is_hidden && !is_else_then)
            ucg_print_inst(out, ucg, depth);
        if (includes(type, FN_ENTRY, IF, LOOP, NULL))
            depth++;
        if (ucg == fn->end)
            return;
    }
}

void ucg_print_inst(ioFile out, Ucg *ucg, int depth) {
    Type type = ucg->type;
    bool is_branch = includes(type, THEN, ELIF, ELSE, NULL);
    fprint(out, "%*s", (is_branch ? depth - 1 : depth) * 4, "");
    char *op = strdup2(to_string(type));
    for (int j = 0; op[j]; j++)
        op[j] = tolower(op[j]);
    switch (type) { // clang-format off
    case FN_DEC: case FN_ENTRY: { // clang-format on
        Ucg *fn = ucg;
        if (type == FN_ENTRY)
            fn = ucg->to_enter;
        fprint(out, "%s %U(", type == FN_DEC ? "proto" : "fn", fn);
        for (int j = 0; j < fn->fn.params_count; j++) {
            Ucg *param = fn->fn.params[j];
            fprint(out, "%s%U %U", j ? ", " : "", param, param->data_type);
        }
        fprint(out, ") %U%s\n", fn->fn.ret, type == FN_ENTRY ? ":" : "");
        break;
    }
        // clang-format off
    case VAR:         fprint(out, "declare %U %U\n", ucg, ucg->data_type);             break;
    case DREF:        fprint(out, "%U = load %U\n", ucg, ucg->to_dref);             break;
    case ASSIGN:      fprint(out, "assign %U, %U\n", ucg->left, ucg->right);           break;
    case OWN:         fprint(out, "%U = ref %U\n", ucg, ucg->to_ref);               break;
    case AS:          fprint(out, "%U = cast %U to %U\n", ucg, ucg->left, ucg->to_type); break;
    case ATTR:        fprint(out ,"%U = field %U, %d\n", ucg, ucg->base, ucg->obj.index); break;
    case ACCESS:      fprint(out, "%U = item %U, %U\n", ucg, ucg->base, ucg->index); break;
    case POINT_TO:    fprint(out, "%U = deref %U\n", ucg, ucg->base);               break;
    case STACK_ALLOC: fprint(out, "%U = stack_alloc %U, %U\n", ucg, ucg->data_type, ucg->index); break;
    // clang-format on
    case FN_CALL: {
        if (ucg->to_call->fn.ret->type != VOID)
            fprint(out, "%U = ", ucg);
        fprint(out, "call %U(", ucg->to_call);
        for (int j = 0; j < ucg->fn.params_count; j++)
            fprint(out, "%s%U", j ? ", " : "", ucg->fn.params[j]);
        fprint(out, ")\n");
        break;
    }
    case RETURN: {
        fprint(out, "return");
        if (ucg->to_ret)
            fprint(out, " %U", ucg->to_ret);
        fprint(out, "\n");
        break;
    } // clang-format off
    case IF:   fprint(out, "if:\n");      break;
    case LOOP: fprint(out, "while:\n");   break;
    case ELIF: fprint(out, "elif:\n");    break;
    case ELSE: fprint(out, "else:\n");    break;
    case BRK:  fprint(out, "break\n");    break;
    case CNT:  fprint(out, "continue\n"); break;
    case END:  fprint(out, "end\n");      break;
    // clang-format on
    case THEN: {
        char *word = ucg->stmt->type == LOOP ? "do" : "then";
        fprint(out, "%s %U:\n", word, ucg->stmt->cond);
        break;
    }
    default: {
        fprint(out, "%U = %s %U, %U\n", ucg, op, ucg->left, ucg->right);
        break;
    }
    }
}

// TESTING
bool compile_test(int p) {
    // print(CYAN("Test %d: ================================\n"), p);
    // ucg_start(format("test%d", p));
    // bool r = run_test(p);
    // ucg_print();
    // // ucg_compile();
    // // mkdir2("build");
    // // ucg_path("build/out.ll");
    // // ucg_bin_path(r ? "build/exe.out" : NULL);
    // // ucg_gen();
    // // if (r)
    // //     ucg_run_bin();
    // ucg_finish();
    // return r;
    return true;
}

// UTILS
__attribute__((sentinel)) bool includes(Type to_find, ...) {
    va_list ap;
    va_start(ap, to_find);
    bool found = false;
    Type type = va_arg(ap, Type);
    while (type && !found) {
        found = type == to_find;
        type = va_arg(ap, Type);
    }
    va_end(ap);
    return found;
}

// UCG FILES
ucgFile *ucg_find_file(char *path) {
    for (int i = 0; i < gb_ucg.files_count; i++) {
        if (strcmp2(gb_ucg.files[i]->path, path))
            return gb_ucg.files[i];
    }
    return NULL;
}

ucgFile *ucg_open_file(char *path) {
    ucgFile *file = arena_alloc(1, sizeof(ucgFile));
    file->path = realpath2(path);
    ioFile fp = fopen(file->path, "r");
    if (fp == NULL)
        return NULL;
    fseek(fp, 0, SEEK_END);
    file->len = ftell(fp);
    rewind(fp);
    file->buff = arena_alloc(file->len + 1, sizeof(char));
    fread(file->buff, file->len, sizeof(char), fp);
    fclose(fp);
    append(gb_ucg.files, file);
    return file;
}

// UCG ERRORS
void ucg_error(ucgFile *file, int s, int e, char *msg, char *help) {
    UcgError error = { .file = file, .s = s, .e = e, .msg = msg, .help = help };
    append(gb_ucg.errors, error);
}

bool ucg_has_errors(void) {
    return gb_ucg.errors_count > 0;
}

void ucg_check_errors(void) {
    if (gb_ucg.errors_count == 0)
        return;
    for (int i = 0; i < gb_ucg.errors_count; i++) {
        UcgError *error = &gb_ucg.errors[i];
        if (error->file == NULL) {
            eprint("%s: %s\n", RED("error"), error->msg);
            if (error->help)
                eprint("%s: %s\n", CYAN("help"), error->help);
            continue;
        }
        char *buff = error->file->buff;
        char *path = relative_path(error->file->path);
        int line = 1;
        for (int j = 0; j < error->s; j++)
            line += buff[j] == '\n';
        int start = error->s;
        while (start > 0 && buff[start - 1] != '\n')
            start--;
        int end = error->s;
        while (buff[end] && buff[end] != '\n')
            end++;
        int col = error->s - start;
        int width = snprintf(NULL, 0, "%d", line);

        eprint("%s: %s\n", RED("error"), error->msg);
        eprint("at %s:%d:%d\n", path, line, col + 1);
        eprint("%*s |\n", width, "");
        eprint("%d | %.*s\n", line, end - start, buff + start);
        eprint("%*s | %*s", width, "", col, "");
        for (int j = error->s; j < error->e || j == error->s; j++)
            eprint(RED("^"));
        eprint("\n");
        if (error->help)
            eprint("%s: %s\n", CYAN("help"), error->help);
    }
    eprint(
        "%s: aborting due to %d error%s\n",
        RED("error"),
        (int)gb_ucg.errors_count,
        gb_ucg.errors_count > 1 ? "s" : ""
    );
    exit(1);
}
/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        main.c                          */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\    created: 2026/11/26 01:00:44    */
/*                                                             */
/*   updated: 2026/11/30 02:13:17                              */
/*                                                             */
/* *********************************************************** */

#include "./includes/libc.h"
#include "./includes/llvm.h"
#include "./includes/macros.h"
#include "./includes/ucg.h"
#include "./includes/ura.h"
#include "./includes/protos.h"
#include "./includes/arena.h"
#include "./includes/string.h"
#include "./includes/fmt.h"
#include "./includes/fs.h"
#include "./includes/ps.h"

#include "./ucg.c"

struct {
    ucgFile *file;
    int line;
    int space;

    expand(Token *, tokens);

    Node *tree;

    expand(Node *, scopes);
    Node *scope;

    int exe_pos;

    expand(char *, paths);
    bool print_tokens;
    bool print_tree;
    bool print_insts;
    bool print_ll;
} ura;

Keyword keywords[] = {
    // clang-format off
    { "void",     { .type = VOID,  .is_type = true } },

    // Signed integers
    { "bool",     { .type = INT,   .is_type = true, .is_uint = true, .bits = 1 } },
    { "i1",       { .type = INT,   .is_type = true, .bits = 1 } },
    { "char",     { .type = INT,   .is_type = true, .bits = 8 } },
    { "i8",       { .type = INT,   .is_type = true, .bits = 8 } },
    { "i16",      { .type = INT,   .is_type = true, .bits = 16 } },
    { "i32",      { .type = INT,   .is_type = true, .bits = 32 } },
    { "i64",      { .type = INT,   .is_type = true, .bits = 64 } },
    { "i128",     { .type = INT,   .is_type = true, .bits = 128 } },
    { "i256",     { .type = INT,   .is_type = true, .bits = 256 } },

    // Unsigned integers
    { "u8",       { .type = INT,   .is_type = true, .bits = 8,   .is_uint = true } },
    { "u16",      { .type = INT,   .is_type = true, .bits = 16,  .is_uint = true } },
    { "u32",      { .type = INT,   .is_type = true, .bits = 32,  .is_uint = true } },
    { "u64",      { .type = INT,   .is_type = true, .bits = 64,  .is_uint = true } },
    { "u128",     { .type = INT,   .is_type = true, .bits = 128, .is_uint = true } },
    { "u256",     { .type = INT,   .is_type = true, .bits = 256, .is_uint = true } },

	// Unicode
    { "unic",     { .type = INT,   .is_type = true, .bits = 21 } },

    // Floating-point
    { "f16",      { .type = FLOAT, .is_type = true, .bits = 16 } },
    { "f32",      { .type = FLOAT, .is_type = true, .bits = 32 } },
    { "f64",      { .type = FLOAT, .is_type = true, .bits = 64 } },
    { "f80",      { .type = FLOAT, .is_type = true, .bits = 80 } },
    { "f128",     { .type = FLOAT, .is_type = true, .bits = 128 } },

    // Boolean values
	{ "True",     { .type = INT,   .is_uint = true, .bits = 1, .num = "1" } },
    { "False",    { .type = INT,   .is_uint = true, .bits = 1, .num = "0" } },

    // Declarations and definitions
    { "struct",   { .type = STRUCT } }, { "enum",     { .type = ENUM } },
    { "fn",       { .type = FN_DEC } },
    { "proto",    { .type = PROTO } },
    { "operator", { .type = OPERATOR } },
    { "template", { .type = TEMPLATE } },
    { "pub",      { .type = PUB } },
    { "use",      { .type = USE } },
    { "link",     { .type = LINK } },
    { "mod",      { .type = MODULE } },

    // Operators and conditions
    { "and",      { .type = AND_LIT } }, { "or",       { .type = OR_LIT } },
    { "not",      { .type = NOT } },     { "is",       { .type = EQ } },
    { "as",       { .type = AS } },

    // Control flow
    { "if",       { .type = IF } },      { "elif",     { .type = ELIF } },
    { "else",     { .type = ELSE } },
    { "while",    { .type = LOOP } },
    { "for",      { .type = FOR } },     { "in",       { .type = IN } },
    { "break",    { .type = BRK } },     { "continue", { .type = CNT } },
    { "match",    { .type = MATCH } },
    { "case",     { .type = CASE } },    { "default",  { .type = DEFAULT } },
    { "return",   { .type = RETURN } },
    { "try",      { .type = TRY } },     { "catch",    { .type = CATCH } },
    { "throw",    { .type = THROW } },

    // Other keywords
    { "null",     { .type = ZERO } },
    { "from",     { .type = FROM } },
    { "self",     { .type = SELF, .name = "self" } },

    // Macros
    { "@if",      { .type = MACRO_IF } },      { "@elif",    { .type = MACRO_ELIF } },
    { "@else",    { .type = MACRO_ELSE } },
    { "@error",   { .type = MACRO_ERROR } },
    { "@name",    { .type = MACRO_NAME } },
    { "@version", { .type = MACRO_VERSION } },
    { "@entry",   { .type = MACRO_ENTRY } },
    { "@script",  { .type = MACRO_SCRIPT } },
    { "@dep",     { .type = MACRO_DEPENDENCY } },
    { "@url",     { .type = MACRO_URL } },
    { "@cmd",     { .type = MACRO_CMD } },
    { "@path",    { .type = MACRO_PATH } },

    { NULL },
    // clang-format on
};

Keyword specials[] = {
    // clang-format off
    // Delimiters
    { "(",   { .type = LPARENT } },       { ")",   { .type = RPARENT } },
    { "[",   { .type = LBRACK } },        { "]",   { .type = RBRACK } },
    { "{",   { .type = LCBRACK } },       { "}",   { .type = RCBRACK } },
    { "::",  { .type = DOUBLE_DOTS } },   { ":",   { .type = DOTS } },
    { "...", { .type = VARIADIC } },      { ".",   { .type = DOT } },
    { ",",   { .type = COMA } },

    // Assignment
    { "=",   { .type = ASSIGN } },
    { "+=",  { .type = ADD_ASSIGN } },    { "-=",  { .type = SUB_ASSIGN } },
    { "*=",  { .type = MUL_ASSIGN } },    { "/=",  { .type = DIV_ASSIGN } },
    { "%=",  { .type = MOD_ASSIGN } },
    { "<<=", { .type = LSHIFT_ASSIGN } }, { ">>=", { .type = RSHIFT_ASSIGN } },
    { "&=",  { .type = BAND_ASSIGN } },   { "|=",  { .type = BOR_ASSIGN } },
    { "^=",  { .type = BXOR_ASSIGN } },

    // Arithmetic
    { "+",   { .type = ADD } },           { "-",   { .type = SUB } },
    { "*",   { .type = MUL } },           { "/",   { .type = DIV } },
    { "%",   { .type = MOD } },

    // Comparison
    { "==",  { .type = EQ } },            { "!=",  { .type = NQ } },
    { ">=",  { .type = GE } },            { "<=",  { .type = LE } },
    { ">",   { .type = GT } },            { "<",   { .type = LT } },

    // Bitwise and logical
    { "&&",  { .type = AND } },           { "||",  { .type = OR } },
    { "&",   { .type = REF } },           { "|",   { .type = BOR } },
    { "^",   { .type = BXOR } },
    { "<<",  { .type = LSHIFT } },        { ">>",  { .type = RSHIFT } },
    { "!",   { .type = NOT } },           { "~",   { .type = BNOT } },

    // Other
    { "$",   { .type = FORMAT } },

    { NULL },
    // clang-format on
};

int precedence[LAST + 1] = {
    // clang-format off
    // Assignment
    [ASSIGN] = 1,
    [ADD_ASSIGN] = 1,  [SUB_ASSIGN] = 1,  [MUL_ASSIGN] = 1,
    [DIV_ASSIGN] = 1,   [MOD_ASSIGN] = 1,
    [BAND_ASSIGN] = 1, [BOR_ASSIGN] = 1,  [BXOR_ASSIGN] = 1,
    [LSHIFT_ASSIGN] = 1, [RSHIFT_ASSIGN] = 1,

    // Logical
    [OR] = 11,          [AND] = 12,
    [OR_LIT] = 11,      [AND_LIT] = 12,

    // Comparison
    [EQ] = 21,           [NQ] = 21,
    [GT] = 22,           [LT] = 22,       [GE] = 22,       [LE] = 22,

    // Bitwise
    [BOR] = 23,          [BXOR] = 24,     [BAND] = 25,
    [LSHIFT] = 28,       [RSHIFT] = 28,

    // Arithmetic
    [ADD] = 30,          [SUB] = 30,
    [MUL] = 31,          [DIV] = 31,      [MOD] = 31,

    // Cast
    [AS] = 35,

    // Access
    [DOT] = 51,          [DOUBLE_DOTS] = 51, [LBRACK] = 51,
    // clang-format on
};

char *escaped[256] = {
    // clang-format off
    // Escape sequences
    ['n'] = "\n",   ['t'] = "\t",   ['r'] = "\r",   ['b'] = "\b",
    ['f'] = "\f",   ['v'] = "\v",   ['a'] = "\a",   ['?'] = "\?",
    ['0'] = "\0",   ['"'] = "\"",   ['\''] = "\'",  ['\\'] = "\\",
    ['e'] = "\033",

    // Braces
    ['{'] = "{",    ['}'] = "}",

    // Escape display strings
    ['\n'] = "\\n", ['\t'] = "\\t", ['\r'] = "\\r", ['\0'] = "\\0",
    // clang-format on
};

// TOKENIZE
Token *new_token(Type type, int s, int e) {
    Token *new = arena_alloc(1, sizeof(Token));
    new->type = type;
    new->filename = ura.file->path;
    new->line = ura.line;
    new->space = ura.space;
    new->s = s;
    new->e = e;

#if DEBUG
    static int debug_index;
    new->tk_index = ++debug_index;
    // if(new->tk_index == 125) {
    // 	raise(SIGSEGV);
    // }
#endif
    append(ura.file->tokens, new);
    return new;
}

int align_space(int space) {
    return space / TAB + ((space % TAB) != 0);
}

bool fits_int(char *num, bool negative, bool is_uint, int bits) {
    assert(bits > 0 && bits <= UCG_MAX_INT_BITS);

    int power = is_uint ? bits : bits - 1;
    char limit[80] = "1";
    for (int i = 0; i < power; i++) {
        int carry = 0;
        for (int j = (int)strlen(limit) - 1; j >= 0; j--) {
            int digit = (limit[j] - '0') * 2 + carry;
            limit[j] = '0' + digit % 10;
            carry = digit / 10;
        }
        if (carry) {
            memmove(limit + 1, limit, strlen(limit) + 1);
            limit[0] = '0' + carry;
        }
    }

    while (*num == '0')
        num++;

    size_t num_len = strlen(num);
    size_t limit_len = strlen(limit);
    int cmp;
    if (num_len != limit_len)
        cmp = (num_len < limit_len) ? -1 : 1;
    else
        cmp = strcmp(num, limit);

    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;

    return negative && !is_uint;
}

int parse_number(int s) {
    char *buff = ura.file->buff;
    int e = s;
    while (isdigit(buff[e]))
        e++;
    bool is_float = buff[e] == '.' && isdigit(buff[e + 1]);
    if (is_float) {
        e++;
        while (isdigit(buff[e]))
            e++;
    }
    bool has_sign = buff[e + 1] == '-' || buff[e + 1] == '+';
    bool is_exponent =
        (buff[e] == 'e' || buff[e] == 'E') && isdigit(buff[e + 1 + has_sign]);
    if (is_exponent) {
        is_float = true;
        e += 1 + has_sign;
        while (isdigit(buff[e]))
            e++;
    }
    int end = e;
    bool is_uint = buff[e] == 'u' && !is_float;
    if (is_uint)
        e++;
    bool has_width = buff[e] == 'f';
    int bits = 0;
    if (has_width) {
        is_float = true;
        e++;
        while (isdigit(buff[e]))
            bits = bits * 10 + (buff[e++] - '0');
    }

    Token *new = new_token(is_float ? FLOAT : INT, s, e);
    new->num = strndup2(buff + s, end - s);
    new->is_uint = is_uint;
    if (is_float) {
        if (has_width && bits == 0)
            bits = 32;
        if (!has_width)
            bits = 64;
        new->bits = bits;
        bool ok = bits == 16 || bits == 32 || bits == 64 || bits == 80 || bits == 128;
        if (!ok)
            ucg_error(
                ura.file,
                s,
                e,
                format("invalid float width f%d", bits),
                "use f16, f32, f64, f80 or f128"
            );
        return e;
    }
    int widths[] = { 32, 64, 128, 256 };
    for (int i = 0; i < 4; i++) {
        if (fits_int(new->num, false, is_uint, widths[i])) {
            new->bits = widths[i];
            return e;
        }
    }
    ucg_error(
        ura.file,
        s,
        e,
        format("integer %s is too big", new->num),
        "the biggest integer is 256 bits"
    );
    return e;
}

int parse_id(int s) {
    char *buff = ura.file->buff;
    int e = s + 1;
    while (isalnum(buff[e]) || buff[e] == '_')
        e++;

    Token *new = new_token(ID, s, e);

    for (int i = 0; keywords[i].value; i++) {
        char *value = keywords[i].value;
        size_t len = strlen(value);
        if (e - s == len && strncmp2(buff + s, value, e - s)) {
            *new = keywords[i].token;
            break;
        }
    }
    if (new->type == ID)
        new->name = strndup2(buff + s, e - s);

    new->filename = ura.file->path;
    new->line = ura.line;
    new->space = ura.space;
    new->s = s;
    new->e = e;
    return e;
}

int parse_quoted(int s) {
    char *buff = ura.file->buff;
    char quote = buff[s];
    int e = s;
    bool joins = false;
    do {
        e++;
        while (buff[e] && buff[e] != quote && buff[e] != '\n')
            e += buff[e] == '\\' && buff[e + 1] ? 2 : 1;
        if (buff[e] != quote) {
            ucg_error(
                ura.file,
                s,
                e,
                format("unterminated %c", quote),
                format("close it with %c on the same line", quote)
            );
            return e;
        }
        e++;
        int next = e;
        while (isspace(buff[next]))
            next++;
        bool has_newline = memchr(buff + e, '\n', next - e) != NULL;
        joins = quote == '"' && buff[next] == '"' && has_newline;
        if (joins)
            e = next;
    } while (joins);

    char *text = parse_escaped(escaped, ura.file, s + 1, e - 1);
    if (quote == '"')
        new_token(STRING_VALUE, s, e)->string = text;
    if (quote == '\'') {
        unsigned char *bytes = (unsigned char *)text;
        int count = 1;
        int value = bytes[0];
        if (bytes[0] >= 0xF0) {
            count = 4;
            value = bytes[0] - 0xF0;
        } else if (bytes[0] >= 0xE0) {
            count = 3;
            value = bytes[0] - 0xE0;
        } else if (bytes[0] >= 0xC0) {
            count = 2;
            value = bytes[0] - 0xC0;
        }
        for (int i = 1; i < count; i++)
            value = value * 64 + (bytes[i] - 0x80);
        Token *new = new_token(INT, s, e);
        new->num = format("%d", value);
        new->bits = count > 1 ? 21 : 8;
    }
    for (int i = s; i < e; i++)
        ura.line += buff[i] == '\n';
    return e;
}

int parse_comment(int s) {
    char *buff = ura.file->buff;
    char *close = strstr(buff + s + 2, "*/");
    if (close == NULL) {
        ucg_error(ura.file, s, s + 2, "unterminated comment", "close it with */");
        return ura.file->len;
    }
    int e = close - buff + 2;
    for (int i = s; i < e; i++)
        ura.line += buff[i] == '\n';
    return e;
}

int parse_special(int s) {
    char *buff = ura.file->buff;
    int found = -1;
    int found_len = 0;
    for (int i = 0; specials[i].value; i++) {
        int len = (int)strlen(specials[i].value);
        bool is_longer = len > found_len;
        if (is_longer && strncmp2(specials[i].value, buff + s, len)) {
            found = i;
            found_len = len;
        }
    }
    if (found < 0) {
        ucg_error(ura.file, s, s + 1, format("unexpected '%c'", buff[s]), NULL);
        return s + 1;
    }
    Type type = specials[found].token.type;
    new_token(type, s, s + found_len);
    if (type == DOTS)
        ura.space++;
    return s + found_len;
}

void tokenize_range(int start, int end) {
    char *buff = ura.file->buff;
    int s = start;
    while (s < end && buff[s]) {
        char c = buff[s];
        bool is_blank = c == ' ' || c == '\r';
        bool is_comment = strncmp2(buff + s, "//", 2);
        bool is_multi_comment = strncmp2(buff + s, "/*", 2);
        bool is_quote = c == '"' || c == '\'';
        bool is_at = c == '@' && isalpha(buff[s + 1]);
        bool is_name = isalpha(c) || c == '_' || is_at;
        int e = s + 1;
        if (c == '\n') {
            while (buff[e] == ' ')
                e++;
            ura.line++;
            ura.space = align_space(e - s - 1);
            // e = parse_indent(s);
        } else if (is_blank) {
        } else if (is_comment) {
            while (buff[e] && buff[e] != '\n')
                e++;
        } else if (is_multi_comment)
            e = parse_comment(s);
        else if (is_quote)
            e = parse_quoted(s);
        else if (isdigit(c))
            e = parse_number(s);
        else if (is_name)
            e = parse_id(s);
        else
            e = parse_special(s);

        s = e;
    }
}

ucgFile *open_file(char *path) {
    ucgFile *found = ucg_find_file(realpath2(path));
    if (found)
        return found;
    ucgFile *file = ucg_open_file(path);
    if (file == NULL)
        return NULL;
    ura.file = file;
    ura.line = 1;
    ura.space = 0;
    tokenize_range(0, file->len);
    return file;
}

void use_file(ucgFile *file, int space) {
    file->parsed = true;
    for (int i = 0; i < file->tokens_count; i++) {
        Token *token = file->tokens[i];
        Token *name = NULL;
        if (i + 1 < file->tokens_count)
            name = file->tokens[i + 1];
        bool is_use = token->type == USE && name && name->type == STRING_VALUE;
        if (!is_use) {
            token->space += space;
            append(ura.tokens, token);
            continue;
        }
        i++;
        char *path = format("%s/%s.ura", dirname2(file->path), name->string);
        ucgFile *used = open_file(path);
        if (used == NULL) {
            ucg_error(
                file,
                name->s,
                name->e,
                format("can't find %s", name->string),
                "check the path"
            );
            continue;
        }
        if (!used->parsed)
            use_file(used, space + token->space);
    }
}

// AST
void add_error(Token *token, char *msg, char *help) {
    ucg_error(ucg_find_file(token->filename), token->s, token->e, msg, help);
}

Node *new_node(Token *token) {
    Node *new = arena_alloc(1, sizeof(Node));
    new->token = token;
    return new;
}

Node *new_type(Type type, int bits, bool is_uint) {
    Token *token = new_token(type, 0, 0);
    token->is_type = true;
    token->bits = bits;
    token->is_uint = is_uint;
    return new_node(token);
}

Token *peek(int pos) {
    int index = ura.exe_pos + pos;
    if (index >= ura.tokens_count)
        index = ura.tokens_count - 1;
    return ura.tokens[index];
}

Token *next(void) {
    Token *token = peek(0);
    if (token->type != LAST)
        ura.exe_pos++;
    return token;
}

Token *expect(Type type, char *msg, char *help) {
    Token *token = peek(0);
    if (token->type == type)
        return next();
    add_error(token, msg, help);
    return NULL;
}

void parse_block(Node *node) {
    enter_scope(node);
    Token *token = node->token;
    while (peek(0)->space > token->space) {
        // TODO: to be checked
        bool is_chain = includes(peek(0)->type, ELIF, ELSE, NULL);
        bool same_line = peek(0)->line == token->line;
        if (is_chain && same_line)
            break;
        Node *child = parse_expr(0);
		append(node->children, child);
    }
    exit_scope();
}

Node *parse_type(Token *token) {
    Node *root = new_node(token);
    Node *base = root;
    Node *last = NULL;
    while (peek(0)->type == LBRACK && peek(0)->line == token->line) {
        Node *array = new_node(next());
        array->token->type = ARRAY;
        array->data_type = base;
        if (last)
            last->data_type = array;
        else
            root = array;
        last = array;
        if (peek(0)->type != RBRACK)
            append(array->children, parse_expr(0));
        expect(RBRACK, "expected ']'", "i32[2][3]");
    }
    return root;
}

Node *parse_list(Token *open, Type close) {
    Node *list = new_node(open);
    list->token->type = PARAMS;
    while (!includes(peek(0)->type, close, LAST, NULL)) {
        append(list->children, parse_expr(0));
        if (peek(0)->type != COMA)
            break;
        next();
    }
    expect(close, close == RBRACK ? "expected ']'" : "expected ')'", NULL);
    return list;
}

Node *parse_fn(Token *token) {
    Node *node = new_node(token);
    Token *name = expect(ID, "expected a function name", "fn main() i32:");
    if (name)
        token->name = name->name;
    Token *open = expect(LPARENT, "expected '(' after the function name", NULL);
    if (open)
        node->params = parse_list(open, RPARENT);
    else
        node->params = new_node(new_token(PARAMS, token->s, token->e));
    for (int i = 0; i < node->params->children_count; i++)
        append(node->children, node->params->children[i]);
    bool has_type = peek(0)->is_type || peek(0)->type == ID;
    if (has_type)
        node->ret_type = parse_type(next());
    if (token->type == PROTO)
        return node;
    expect(DOTS, "expected ':' before the function body", NULL);
    parse_block(node);
    return node;
}

Node *parse_prime(void) {
    Token *token = next();
    switch (token->type) {
    case ID: {
        Node *node = new_node(token);
        bool is_call = peek(0)->type == LPARENT && peek(0)->line == token->line;
        if (is_call) {
            token->type = FN_CALL;
            node->params = parse_list(next(), RPARENT);
            return node;
        }
        Token *after = peek(0);
        bool is_type = after->is_type || after->type == ID;
        bool is_declare = is_type && after->line == token->line;
        if (is_declare) {
			token->type = VAR;
            node->data_type = parse_type(next());

			Node *dec = new_node(new_token(DECLARE, token->s, token->e));
			dec->var = node;
			append(ura.scope->children, dec);
        }
        return node;
    } // clang-format off
    case INT: case FLOAT: case STRING_VALUE: { // clang-format on
        if (token->is_type)
            return parse_type(token);
        return new_node(token);
    }
    case STRUCT: {
        Node *node = new_node(token);
        Token *name = expect(ID, "expected a struct name", "struct Point:");
        if (name)
            token->name = name->name;
        expect(DOTS, "expected ':' after the struct name", NULL);
        parse_block(node);
        return node;
    }
    case LPARENT: {
        Node *node = parse_expr(0);
        expect(RPARENT, "expected ')'", NULL);
        return node;
    }
    case LBRACK: {
        Node *node = parse_list(token, RBRACK);
        node->token->type = ARRAY_VALUE;
        return node;
    }
    case SUB: {
        Node *node = new_node(token);
        token->type = NEG;
        node->operand = parse_prime();
        return node;
    } // clang-format off
    case PROTO: case FN_DEC: return parse_fn(token); // clang-format on
    case VARIADIC: {
        Node *node = new_node(token);
        node->data_type = new_node(token);
        return node;
    }
    case RETURN: {
        Node *node = new_node(token);
        bool has_value = peek(0)->line == token->line && peek(0)->type != LAST;
        if (has_value)
            node->to_ret = parse_expr(0);
        return node;
    } // clang-format off
    case IF: case ELIF: case ELSE: case LOOP: { // clang-format on
        Node *node = new_node(token);
        if (token->type != ELSE)
            node->cond = parse_expr(0);
        expect(DOTS, "expected ':'", NULL);
        parse_block(node);
        bool can_chain = includes(token->type, IF, ELIF, NULL);
        bool is_next = includes(peek(0)->type, ELIF, ELSE, NULL);
        bool same_space = peek(0)->space == token->space;
        bool same_line = peek(0)->line == token->line;
        if (can_chain && is_next && (same_space || same_line))
            node->next = parse_prime();
        return node;
    } // clang-format off
    case BRK: case CNT: return new_node(token); // clang-format on
    default: {
        add_error(token, format("unexpected %t", token->type), NULL);
        return new_node(token);
    }
    }
}

Node *parse_expr(int level) {
    Node *left = parse_prime();
    while (precedence[peek(0)->type] > level) {
        Node *node = new_node(next());
        node->left = left;
        if (node->token->type == LBRACK)
            node->token->type = ACCESS;
        node->right = parse_expr(precedence[node->token->type]);
        if (node->token->type == ACCESS)
            expect(RBRACK, "expected ']'", NULL);
        // if(node->left->token->type == DECLARE) {
        // 	assert(ura.scope);
        // 	append(ura.scope->children, node->left);
        // }
        left = node;
    }
    return left;
}

// ANALYZE
void enter_scope(Node *node) {
    print("%s %k\n", CYAN("enter scope"), node->token);
    append(ura.scopes, node);
    ura.scope = node;
}

void exit_scope() {
    print("%s %k\n", CYAN("exit scope"), ura.scope->token);
    ura.scopes_count--;
    ura.scope = ura.scopes[ura.scopes_count];
}

Node *analyze_capture(Node *fn, Node *decl) {
    for (int i = 0; i < fn->children_count; i++) {
        Node *local = fn->children[i];
        if (local->from_parent == decl)
            return local;
    }
    Node *param = new_node(decl->token);
    param->data_type = decl->data_type;
    analyze(decl->data_type, NULL);
    param->value_type = decl->data_type;
    param->from_parent = decl;
    append(fn->params->children, param);
    append(fn->children, param);
    return param;
}

Node *find_local(Token *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        print("search for %s in %k\n", name->name, scope->token);
        for (int j = scope->children_count - 1; j >= 0; j--) {
            Node *decl = scope->children[j];
            if (decl->token->type != DECLARE)
                continue;
            assert(decl);
            assert(name);
            assert(decl->var->token->name);
            assert(name->name);
            if (strcmp2(decl->var->token->name, name->name))
                return decl->var;
        }
    }
    return NULL;
}

void analyze_closure(Node *children, Node *fn, Node *node) {
    if (node == NULL)
        return;
    Token *token = node->token;
    if (token->type == DECLARE)
        append(children->children, node);
    bool is_local = false;
    for (int i = 0; token->type == ID && i < children->children_count; i++)
        is_local =
            is_local || strcmp2(children->children[i]->token->name, token->name);
    Node *decl = NULL;
    if (token->type == ID && !is_local)
        decl = find_node(DECLARE, token->name);
    if (decl && decl->token->space > 0)
        analyze_capture(fn, decl);
    switch (token->type) { // clang-format off
    case DOT:     analyze_closure(children, fn, node->base);    return;
    case AS:      analyze_closure(children, fn, node->operand); return;
    case DECLARE: return;
    case ARRAY: case FN_DEC: break;
    default: // clang-format on
        analyze_closure(children, fn, node->left);
        analyze_closure(children, fn, node->right);
    }
    for (int i = 0; i < node->children_count; i++)
        analyze_closure(children, fn, node->children[i]);
}

void analyze_block(Node *node, Node *type) {
    enter_scope(node);
    // Node *outer = ura.scope;
    // append(ura.scopes, node);
    // ura.scope = node;
    Node *cond_type = NULL;
    if (includes(node->token->type, IF, ELIF, LOOP, NULL))
        cond_type = new_type(INT, 1, true);
    analyze(node->left, cond_type);
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        Type kind = child->token->type;
        if (kind == STRUCT)
            analyze(child, NULL);
        bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
        for (int j = 0; is_fn && j < child->params->children_count; j++) {
            Node *param = child->params->children[j];
            analyze(param->data_type, NULL);
            param->value_type = param->data_type;
        }
        if (is_fn)
            analyze(child->ret_type, NULL);
        if (kind == FN_DEC && find_scope(FN_DEC))
            analyze_closure(new_node(child->token), child, child);
    }
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (child->token->type == FN_DEC)
            analyze(child, NULL);
    }
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (includes(child->token->type, FN_DEC, STRUCT, NULL))
            continue;
        Node *expected = NULL;
        if (i == node->children_count - 1)
            expected = type;
        analyze(child, expected);
    }
    // ura.scopes_count--;
    // ura.scope = outer;
    exit_scope();
    if (includes(node->token->type, IF, ELIF, NULL)) {
        if (type && node->next == NULL)
            add_error(
                node->token, "an if used as a value needs an else", "if a: 1 else: 2"
            );
        analyze(node->next, type);
    }
}

bool widens(Node *from, Node *to) {
    Token *token0 = from->token;
    Token *token1 = to->token;
    bool is_int = token0->type == INT && token1->type == INT;
    bool is_wider = token0->bits < token1->bits;
    bool same_sign = token0->is_uint == token1->is_uint;
    bool is_bool = token0->bits == 1;
    return is_int && is_wider && !is_bool && (same_sign || token0->is_uint);
}

bool same_type(Node *type0, Node *type1) {
    Token *token0 = type0->token;
    Token *token1 = type1->token;
    if (token0->type != token1->type)
        return false;
    if (token0->type == ARRAY)
        return same_type(type0->data_type, type1->data_type);
    if (token0->type == STRUCT_CALL)
        return type0->declared == type1->declared;
    return token0->bits == token1->bits && token0->is_uint == token1->is_uint;
}

bool is_number_value(Node *node) {
    Node *number = node->token->type == NEG ? node->operand : node;
    return includes(number->token->type, INT, FLOAT, NULL) && !number->token->is_type;
}

Node *analyze_number(Node *node, Node *type) {
    bool is_neg = node->token->type == NEG;
    Node *number = node;
    if (is_neg)
        number = node->operand;
    Token *token = number->token;
    bool is_same_kind = type && type->token->type == token->type;
    if (!is_same_kind)
        return new_type(token->type, token->bits, token->is_uint);
    Token *expected = type->token;
    bool fits = fits_int(token->num, is_neg, expected->is_uint, expected->bits);
    if (token->type == FLOAT) {
        double value = strtod(token->num, NULL);
        int bits = expected->bits;
        double max = bits == 16 ? 65504.0 : bits == 32 ? FLT_MAX : DBL_MAX;
        fits = !isinf(value) && value <= max;
    }
    char *num = token->num;
    if (is_neg)
        num = format("-%s", token->num);
    if (!fits)
        add_error(node->token, format("%s doesn't fit in %T", num, type), NULL);
    return type;
}

void analyze(Node *node, Node *type) {
    if (node == NULL)
        return;
    Token *token = node->token;
    switch (token->type) {
    case ID: {
        node->declared = find_node(STRUCT, token->name);
        if (node->declared) {
            token->type = STRUCT_CALL;
            break;
        }
        node->declared = find_local(token);
        if (node->declared == NULL) {
            print("%n\n", ura.tree);
            add_error(token, format("'%s' is not declared", token->name), NULL);
            break;
        }
        token->type = VAR;
        node->value_type = node->declared->value_type;
        break;
    }
    case DECLARE: {
        // print("%n", node);
        // exit(1);
        if (find_node(STRUCT, token->name))
            add_error(token, format("'%s' is a struct name", token->name), NULL);
        analyze(node->data_type, NULL);
        node->value_type = node->data_type;
        Node *array = node->data_type;
        while (array->token->type == ARRAY && array->children_count == 0)
            array = array->data_type;
        if (array->token->type == ARRAY)
            add_error(array->token, "a type has no size", "a i32[] = i32[3]");
        // append(ura.scope->children, node);
        break;
    } // clang-format off
    case INT: case FLOAT: { // clang-format on
        if (!token->is_type)
            node->value_type = analyze_number(node, type);
        break;
    }
    case STRING_VALUE: {
        node->value_type = new_type(ARRAY, 0, false);
        node->value_type->data_type = new_type(INT, 8, false);
        break;
    } // clang-format off
    case ASSIGN: case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN:
    case DIV_ASSIGN: case MOD_ASSIGN: { // clang-format on
        analyze(node->var, NULL);
        analyze(node->value, node->var->value_type);
        break;
    } // clang-format off
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case GT: case LT: case GE: case LE: case EQ: case NQ:
    case AND: case OR: case AND_LIT: case OR_LIT: { // clang-format on
        Node *first = node->left;
        Node *second = node->right;
        if (is_number_value(first)) {
            first = node->right;
            second = node->left;
        }
        analyze(first, NULL);
        analyze(second, first->value_type);
        node->value_type = first->value_type;
        if (precedence[token->type] <= precedence[GT])
            node->value_type = new_type(INT, 1, true);
        break;
    }
    case NEG: {
        if (is_number_value(node)) {
            node->value_type = analyze_number(node, type);
            break;
        }
        analyze(node->operand, NULL);
        node->value_type = node->operand->value_type;
        break;
    }
    case URA: {
        if (ucg_has_errors())
            return;
        analyze_block(node, NULL);
        break;
    } // clang-format off
    case STRUCT: case PROTO: case FN_DEC: case LOOP: { // clang-format on
        analyze_block(node, NULL);
        break;
    } // clang-format off
    case IF: case ELIF: case ELSE: { // clang-format on
        analyze_block(node, type);
        node->value_type = type;
        break;
    }
    case RETURN: {
        Node *fn = find_scope(FN_DEC);
        if (fn == NULL) {
            add_error(token, "'return' outside a function", NULL);
            break;
        }
        analyze(node->to_ret, fn->ret_type);
        break;
    } // clang-format off
    case BRK: case CNT: { // clang-format on
        char *name = token->type == BRK ? "break" : "continue";
        if (find_scope(LOOP) == NULL)
            add_error(token, format("'%s' outside a loop", name), NULL);
        break;
    }
    case DOT: {
        analyze(node->base, NULL);
        Node *base = node->base->value_type;
        if (base == NULL)
            break;
        Token *attr = node->attr->token;
        bool is_struct = base->token->type == STRUCT_CALL;
        int index = 0;
        for (int i = 0; is_struct && i < base->declared->children_count; i++) {
            Node *child = base->declared->children[i];
            if (child->token->type != DECLARE)
                continue;
            if (strcmp2(child->token->name, attr->name)) {
                node->value_type = child->value_type;
                attr->index = index;
                break;
            }
            index++;
        }
        if (node->value_type == NULL)
            add_error(attr, format("no attribute '%s'", attr->name), NULL);
        break;
    }
    case ARRAY: {
        analyze(node->data_type, NULL);
        for (int i = 0; i < node->children_count; i++)
            analyze(node->children[i], new_type(INT, 32, false));
        if (node->children_count)
            node->value_type = node;
        break;
    }
    case ARRAY_VALUE: {
        Node *elem = NULL;
        if (type && type->token->type == ARRAY)
            elem = type->data_type;
        if (node->children_count == 0 && elem == NULL) {
            add_error(
                node->token, "can't tell the type of an empty array", "a i32[] = []"
            );
            break;
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            analyze(child, elem);
            if (elem == NULL)
                elem = child->value_type;
        }
        node->value_type = new_type(ARRAY, 0, false);
        node->value_type->data_type = elem;
        break;
    }
    case ACCESS: {
        analyze(node->base, NULL);
        analyze(node->index, new_type(INT, 32, false));
        Type kind = node->base->token->type;
        Node *elem = node->base->value_type;
        if (kind == STRUCT_CALL)
            elem = node->base;
        if (includes(kind, STRUCT_CALL, STACK_ALLOC, NULL)) {
            token->type = STACK_ALLOC;
            node->value_type = new_type(ARRAY, 0, false);
            node->value_type->data_type = elem;
        } else if (elem && elem->token->type == ARRAY)
            node->value_type = elem->data_type;
        break;
    }
    case AS: {
        analyze(node->operand, NULL);
        analyze(node->to_type, NULL);
        node->value_type = node->to_type;
        break;
    }
    case FN_CALL: {
        Node *fn = find_node(FN_DEC, token->name);
        if (fn == NULL)
            fn = find_node(PROTO, token->name);
        if (fn == NULL) {
            add_error(token, format("'%s' is not declared", token->name), NULL);
            break;
        }
        node->declared = fn;
        Node *params = fn->params;
        int expected = 0;
        bool is_varg = false;
        for (int i = 0; i < params->children_count; i++) {
            Node *param = params->children[i];
            is_varg = param->token->type == VARIADIC;
            expected += param->from_parent == NULL && !is_varg;
        }
        int count = node->params->children_count;
        bool ok = count == expected || (is_varg && count > expected);
        if (!ok) {
            char *msg = format("'%s' takes %d arguments", token->name, expected);
            add_error(token, msg, NULL);
        }
        for (int i = 0; i < node->params->children_count; i++) {
            Node *param_type = NULL;
            if (i < expected)
                param_type = params->children[i]->value_type;
            analyze(node->params->children[i], param_type);
        }
        node->value_type = fn->ret_type;
        for (int i = 0; i < params->children_count; i++) {
            Node *param = params->children[i];
            if (param->from_parent == NULL)
                continue;
            Node *arg = new_node(param->token);
            arg->declared = find_local(param->token);
            append(node->children, arg);
        }
        break;
    }
    default: {
		eprint("%s:%d handle this case %k\n", FILE, LINE, node->token);
		break;
        // analyze(node->left, NULL);
        // analyze(node->right, NULL);
        // for (int i = 0; i < node->children_count; i++)
        //     analyze(node->children[i], NULL);
        // break;
    }
    }
    if (type == NULL || node->value_type == NULL)
        return;
    if (widens(node->value_type, type))
        node->value_type = type;
    if (!same_type(node->value_type, type))
        add_error(token, format("expected %T, got %T", type, node->value_type), NULL);
}

// CODEGEN
Ucg *type_of(Node *node) {
    Token *token = node->token;
    if (includes(token->type, INT, FLOAT, NULL))
        return ucg_number_type(token->type, token->bits, token->is_uint);
    if (token->type == ARRAY)
        return ucg_array_type(type_of(node->data_type), 0);
    if (token->type == STRUCT_CALL)
        return codegen_struct(node->declared);
    if (token->type == VARIADIC)
        return ucg_new(VARIADIC);
    add_error(token, format("type %t is not supported yet", token->type), NULL);
    return NULL;
}

Node *find_node(Type type, char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        for (int j = 0; j < scope->children_count; j++) {
            Node *child = scope->children[j];
            Node *found = child->token->type == ASSIGN ? child->var : child;
            bool is_type = found->token->type == type;
            if (is_type && strcmp2(found->token->name, name))
                return found;
        }
    }
    return NULL;
}

Ucg *codegen_var(Node *node) {
    Token *token = node->token;
    if (token->type == DOT)
        return ucg_get_attr_by_index(
            codegen_var(node->base), node->attr->token->index
        );
    if (token->type == ACCESS)
        return ucg_get_item(codegen_var(node->base), codegen(node->index));
    if (!includes(token->type, VAR, DECLARE, NULL))
        return codegen(node);
    Node *decl = node->declared;
    if (decl->from_parent)
        return ucg_point_to(decl->ucg);
    return decl->ucg;
}

Node *find_scope(Type type) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        if (ura.scopes[i]->token->type == type)
            return ura.scopes[i];
    }
    return NULL;
}

Ucg *codegen_block(Node *node) {
    // Node *outer = ura.scope;
    // append(ura.scopes, node);
    // ura.scope = node;
    enter_scope(node);
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (includes(child->token->type, FN_DEC, PROTO, NULL))
            codegen_proto(child);
    }
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (child->token->type != FN_DEC)
            continue;
        ucg_entry(child->ucg);
        codegen_block(child);
        ucg_end(child->ucg);
    }
    Ucg *value = NULL;
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (child->token->type == FN_DEC)
            continue;
        value = codegen(child);
        if (includes(child->token->type, RETURN, BRK, CNT, NULL))
            break;
    }
    // ura.scopes_count--;
    // ura.scope = outer;
    exit_scope();
    return value;
}

Ucg *codegen_if(Node *node) {
    Ucg *result = NULL;
    if (node->value_type)
        result = ucg_var("result", type_of(node->value_type));
    Ucg *stmt = ucg_branch(IF, NULL);
    for (Node *branch = node; branch; branch = branch->next) {
        bool is_first = branch == node;
        Ucg *part = is_first ? stmt : ucg_branch(branch->token->type, stmt);
        Ucg *cond = NULL;
        if (branch->cond)
            cond = codegen(branch->cond);
        ucg_then(part, cond);
        Ucg *value = codegen_block(branch);
        bool has_value = value && value->value_type;
        if (result && has_value)
            ucg_assign(result, value);
    }
    ucg_end(stmt);
    if (result == NULL)
        return stmt;
    return ucg_load(result);
}

Ucg *codegen_proto(Node *node) {
    Ucg *ret = node->ret_type ? type_of(node->ret_type) : ucg_new(VOID);
    expand(Ucg *, params);
    zero_init(params);
    for (int i = 0; i < node->params->children_count; i++) {
        Node *param = node->params->children[i];
        Ucg *type = type_of(param->value_type);
        if (param->from_parent)
            type = ucg_ref_type(type);
        append(params, param->ucg = ucg_param(param->token->name, type));
    }
    Node *parent = find_scope(FN_DEC);
    char *name = node->token->name;
    bool is_local = parent && node->token->type == FN_DEC;
    if (is_local && ura.scope != parent)
        name = format("%s.%d.%s", parent->ucg->name, ura.scope->token->line, name);
    else if (is_local)
        name = format("%s.%s", parent->ucg->name, name);
    return node->ucg = ucg_proto(name, ret, params, params_count);
}

Ucg *codegen_struct(Node *node) {
    Token *token = node->token;
    if (node->ucg)
        return node->ucg;
    Ucg *type = node->ucg = ucg_struct_type(token->name);
    for (int i = 0; i < node->children_count; i++) {
        Node *attr = node->children[i];
        if (attr->token->type != DECLARE)
            continue;
        Ucg *attr_type = type_of(attr->value_type);
        append(type->obj.attrs, ucg_param(attr->token->name, attr_type));
    }
    return type;
}

Node *sizes_of(Node *sizes, Node *node) {
    Token *token = node->token;
    if (token->type == STACK_ALLOC) {
        Node *elem = sizes_of(sizes, node->base);
        append(sizes->children, node->index);
        return elem;
    }
    if (token->type != ARRAY)
        return node;
    if (node->children_count == 0) {
        add_error(token, "a stack array needs a size", "i32[3]");
        return NULL;
    }
    append(sizes->children, node->children[0]);
    return sizes_of(sizes, node->data_type);
}

Ucg *codegen_stack_array(Node *node) {
    Node *sizes = new_node(node->token);
    Node *elem = sizes_of(sizes, node);
    if (elem == NULL)
        return NULL;
    expand(Ucg *, values);
    zero_init(values);
    for (int i = 0; i < sizes->children_count; i++)
        append(values, codegen(sizes->children[i]));
    return ucg_stack_array(type_of(elem), values, values_count);
}

// TODO: to be checked
Ucg *codegen_array(Node *node) {
    Ucg *elem = type_of(node->value_type->data_type);
    expand(Ucg *, items);
    zero_init(items);
    for (int i = 0; i < node->children_count; i++)
        append(items, codegen(node->children[i]));
    return ucg_array_from(elem, items, items_count);
}

Ucg *codegen(Node *node) {
    Token *token = node->token;
    Ucg *value = NULL;
    switch (token->type) {
    case URA: {
        if (ucg_has_errors())
            break;
        ucg_start("ura", OUTPUT_EXE);
        value = codegen_block(node);
        break;
    } // clang-format off
    case VAR: case DOT: case ACCESS: value = ucg_load(codegen_var(node)); break;
    case DECLARE: { // clang-format on
        if (node->ucg == NULL)
            node->ucg = ucg_var(token->name, type_of(node->value_type));
        value = node->ucg;
        break;
    } // clang-format off
    case INT: case FLOAT: value = ucg_numeric_value(type_of(node->value_type), token->num); break;
    case STRING_VALUE:    value = ucg_string_value(token->string);  break;
    case STRUCT:          value = codegen_struct(node);             break;
    case ARRAY:           value = codegen_stack_array(node);        break;
    case ARRAY_VALUE:     value = codegen_array(node);              break;
    case STACK_ALLOC:     value = codegen_stack_array(node);        break;
    // clang-format on
    case ASSIGN: {
        Ucg *var = NULL;
        if (node->var->token->type == DECLARE)
            var = codegen(node->var);
        else
            var = codegen_var(node->var);
        value = ucg_assign(var, codegen(node->value));
        break;
    } // clang-format off
    case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN:
    case DIV_ASSIGN: case MOD_ASSIGN: { // clang-format on
        Type ops[LAST + 1] = {
            [ADD_ASSIGN] = ADD, [SUB_ASSIGN] = SUB, [MUL_ASSIGN] = MUL,
            [DIV_ASSIGN] = DIV, [MOD_ASSIGN] = MOD,
        };
        Ucg *var = codegen_var(node->var);
        Ucg *right = codegen(node->value);
        Ucg *result = ucg_op(ops[token->type], ucg_load(var), right);
        value = ucg_assign(var, result);
        break;
    } // clang-format off
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case GT: case LT: case GE: case LE: case EQ: case NQ:
    case AND: case OR: case AND_LIT: case OR_LIT: { // clang-format on
        Ucg *left = codegen(node->left);
        value = ucg_op(token->type, left, codegen(node->right));
        break;
    }
    case NEG: {
        if (is_number_value(node)) {
            char *num = format("-%s", node->operand->token->num);
            value = ucg_numeric_value(type_of(node->value_type), num);
            break;
        }
        Ucg *operand = codegen(node->operand);
        Ucg *zero = ucg_numeric_value(operand->value_type, "0");
        value = ucg_op(SUB, zero, operand);
        break;
    }
    case PROTO: {
        value = node->ucg;
        break;
    }
    case FN_CALL: {
        Ucg *proto = node->declared->ucg;
        expand(Ucg *, args);
        zero_init(args);
        for (int i = 0; i < node->params->children_count; i++)
            append(args, codegen(node->params->children[i]));
        for (int i = 0; i < node->children_count; i++)
            append(args, ucg_ref(codegen_var(node->children[i])));
        value = ucg_call(proto, args, args_count);
        break;
    }
    case RETURN: {
        Ucg *result = NULL;
        if (node->to_ret)
            result = codegen(node->to_ret);
        value = ucg_ret(result);
        break;
    }
    case AS: {
        Ucg *operand = codegen(node->operand);
        value = ucg_cast(operand, type_of(node->to_type));
        break;
    }
    case IF:
        value = codegen_if(node);
        break;
    case LOOP: {
        Ucg *loop = ucg_branch(LOOP, NULL);
        node->ucg = loop;
        ucg_then(loop, codegen(node->cond));
        codegen_block(node);
        ucg_end(loop);
        value = loop;
        break;
    } // clang-format off
    case BRK: case CNT: value = ucg_jump(token->type, find_scope(LOOP)->ucg); break;
    default: { // clang-format on
        add_error(token, format("%t is not supported yet", token->type), NULL);
        break;
    }
    }
    if (node->value_type)
        value = ucg_widen(value, type_of(node->value_type));
    return value;
}

void read_args(int ac, char **av) {
    for (int i = 1; i < ac; i++) {
        char *arg = av[i];
        if (arg[0] != '-') {
            append(ura.paths, arg);
            continue;
        }
        bool is_help = strcmp2(arg, "-help") || strcmp2(arg, "-h");
        bool is_version = strcmp2(arg, "-version") || strcmp2(arg, "-v");
        if (is_help)
            print_help();
        if (is_version)
            help("ura %s (LLVM %s)\n", URA_VERSION, LLVM_VERSION_STRING);
        if (is_help || is_version)
            exit(0);
        if (strcmp2(arg, "-tokens"))
            ura.print_tokens = true;
        else if (strcmp2(arg, "-ast"))
            ura.print_tree = true;
        else if (strcmp2(arg, "-ucg"))
            ura.print_insts = true;
        else if (strcmp2(arg, "-ll"))
            ura.print_ll = true;
        else
            ucg_error(
                NULL,
                0,
                0,
                format("unknown flag %s", arg),
                "ura main.ura -tokens -ast -ucg -ll"
            );
    }
    if (ura.paths_count == 0)
        ucg_error(NULL, 0, 0, "expected a .ura file", "ura main.ura");
    ucg_check_errors();
}

void tokenize(void) {
    for (int i = 0; i < ura.paths_count; i++) {
        char *path = ura.paths[i];
        ucgFile *file = open_file(path);
        if (file == NULL)
            ucg_error(NULL, 0, 0, format("can't open %s", path), "check the path");
        else if (!file->parsed)
            use_file(file, 0);
    }
    ucg_check_errors();
    ura.space = -1;
    append(ura.tokens, new_token(LAST, ura.file->len, ura.file->len));
}

int main(int ac, char **av) {
    atexit(arena_free);
    arena_reserve(10000);
    read_args(ac, av);
    tokenize();
    for (int i = 0; ura.print_tokens && i < ura.tokens_count; i++) {
        Token *token = ura.tokens[i];
        bool is_new_line = i == 0 || token->line != ura.tokens[i - 1]->line;
        if (is_new_line)
            print("%8d│ ", token->line);
        else
            print("        │ ");
        print("%k\n", token);
    }
    if (ura.print_tokens)
        print("\n");
    char *slash = strrchr(ura.paths[0], '/');
    char *name = strdup2(slash ? slash + 1 : ura.paths[0]);
    char *dot = strrchr(name, '.');
    if (dot)
        dot[0] = '\0';
    ura.tree = new_node(new_token(URA, 0, 0));
    parse_block(ura.tree);
    analyze(ura.tree, NULL);
    if (ura.print_tree) {
        write_file(format("%s.ast", name), format("%n", ura.tree));
    }
    codegen(ura.tree);
    if (ura.print_insts) {
        ucg_print_insts(format("%s.ucg", name));
    }
    print("%n\n", ura.tree);
    ucg_compile();
    if (ura.print_ll) {
        ucg_print_ll(format("%s.ll", name));
    }
    ucg_bin(name);
    ucg_check_errors();
    ucg_finish();
    return 0;
}

char *compile_flags[][2] = {
    { "-tokens", "print the tokens" },
    { "-ast", "write the analyzed tree to <name>.ast" },
    { "-ucg", "write the ucg instructions to <name>.ucg" },
    { "-ll", "write the LLVM IR to <name>.ll" },
    { NULL, NULL },
};

void print_help(void) {
    help("compile files into an executable named after the first one:\n");
    help("  ura <file>.ura [more.ura] [flags]\n");
    help("\n");
    help("flags:\n");
    for (int i = 0; compile_flags[i][0]; i++) {
        help("  %-12s%s\n", compile_flags[i][0], compile_flags[i][1]);
    }
    help("\n");
    help("projects (ura.conf):\n");
    help("  ura init <name>         create a project\n");
    help("  ura deps install        get the dependencies\n");
    help("  ura deps add <name>[@version] [repo url | ./folder]\n");
    help(
        "                          add a dependency (no url: "
        "ura-computing/ura-<name>)\n"
    );
    help("  ura deps update [name]  move dependencies to their latest version\n");
    help("  ura deps remove <name>[@version] ...\n");
    help(
        "                          remove dependencies (no version: every version)\n"
    );
    help("  ura deps list           show the dependencies\n");
    help("  ura <script>            run a @script (run, build, ...)\n");
    help("\n");
    help("  ura -version / -v       print the ura and LLVM versions\n");
    help("  ura -help / -h          show this help\n");
}