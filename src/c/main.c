/*
 * ┌─────────────────────────────────────────────────────────────────┐
 * │                                                                 │
 * │    _    _   _____                                               │
 * │   | |  | | |  __ \      /\           main.c                     │
 * │   | |  | | | |__) |    /  \          the ura compiler           │
 * │   | |  | | |  _  /    / /\ \                                    │
 * │   | |__| | | | \ \   / ____ \        Mohammed Hrima             │
 * │    \____/  |_|  \_\ /_/    \_\       mohammedxhrima@gmail.com   │
 * │                                                                 │
 * │   old version had 10000 lines. this one has feelings.           │
 * │                                                                 │
 * └─────────────────────────────────────────────────────────────────┘
 */

#include "./header.h"

GlobalUra ura;
GlobalUcg ucg;

/* ============================================================ */
/*  COMPILER                                                  */
/* ============================================================ */

// TABLES
Keyword keywords[] = {
    // clang-format off
    { "void",     { .type = VOID,  .flags = TOKEN_TYPE } },

    // signed ints
    { "bool",     { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 1 } },
    { "i1",       { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 1 } },
    { "char",     { .type = INT,   .flags = TOKEN_TYPE | TOKEN_CHAR, .bits = 8 } },
    { "i8",       { .type = INT,   .flags = TOKEN_TYPE, .bits = 8 } },
    { "i16",      { .type = INT,   .flags = TOKEN_TYPE, .bits = 16 } },
    { "i32",      { .type = INT,   .flags = TOKEN_TYPE, .bits = 32 } },
    { "i64",      { .type = INT,   .flags = TOKEN_TYPE, .bits = 64 } },
    { "i128",     { .type = INT,   .flags = TOKEN_TYPE, .bits = 128 } },
    { "i256",     { .type = INT,   .flags = TOKEN_TYPE, .bits = 256 } },

    // unsigned ints
    { "u8",       { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 8 } },
    { "u16",      { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 16 } },
    { "u32",      { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 32 } },
    { "u64",      { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 64 } },
    { "u128",     { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 128 } },
    { "u256",     { .type = INT,   .flags = TOKEN_TYPE | TOKEN_UINT, .bits = 256 } },

    // unicode
    { "unic",     { .type = INT,   .flags = TOKEN_TYPE, .bits = 21 } },

    // floats
    { "f16",      { .type = FLOAT, .flags = TOKEN_TYPE, .bits = 16 } },
    { "f32",      { .type = FLOAT, .flags = TOKEN_TYPE, .bits = 32 } },
    { "f64",      { .type = FLOAT, .flags = TOKEN_TYPE, .bits = 64 } },
    { "f80",      { .type = FLOAT, .flags = TOKEN_TYPE, .bits = 80 } },
    { "f128",     { .type = FLOAT, .flags = TOKEN_TYPE, .bits = 128 } },

    // bool values
    { "True",     { .type = INT,   .flags = TOKEN_UINT, .bits = 1, .num = "1" } },
    { "False",    { .type = INT,   .flags = TOKEN_UINT, .bits = 1, .num = "0" } },

    // declarations
    { "struct",   { .type = STRUCT } }, { "enum",     { .type = ENUM } },
    { "spec",     { .type = SPEC } },
    { "fn",       { .type = FN_DEC } },
    { "proto",    { .type = PROTO } },
    { "operator", { .type = OPERATOR } },
    { "template", { .type = TEMPLATE } },
    { "pub",      { .type = PUB } },
    { "use",      { .type = USE } },
    { "link",     { .type = LINK } },
    { "mod",      { .type = MODULE } },

    // word operators
    { "and",      { .type = AND } }, 	 { "or",       { .type = OR } },
    { "not",      { .type = NOT } },     { "is",       { .type = EQ } },
    { "as",       { .type = CAST } },
    { "sizeof",   { .type = SIZEOF } },
    { "typeof",   { .type = TYPEOF } },
    { "assert",   { .type = ASSERT } },

    // control flow
    { "if",       { .type = IF } },      { "elif",     { .type = ELIF } },
    { "else",     { .type = ELSE } },
    { "while",    { .type = LOOP } },
    { "for",      { .type = FOR } },     { "in",       { .type = IN } },
    { "break",    { .type = BRK } },     { "continue", { .type = CNT } },
    { "match",    { .type = MATCH } },
    { "case",     { .type = CASE } },    { "default",  { .type = DEFAULT } },
    { "return",   { .type = RETURN } },

    // other keywords
    { "from",     { .type = FROM } },

    // macros
    { "@if",      { .type = MACRO_IF } },      { "@elif",    { .type = MACRO_ELIF } },
    { "@heap", { .type = ALLOCATOR } },
    { "@run", { .type = RUN } },
    { "@else",    { .type = MACRO_ELSE } },
    { "@end",     { .type = MACRO_END } },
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
    // delimiters
    { "(",   { .type = LPARENT } },       { ")",   { .type = RPARENT } },
    { "[",   { .type = LBRACK } },        { "]",   { .type = RBRACK } },
    { "{",   { .type = LCBRACK } },       { "}",   { .type = RCBRACK } },
    { "::",  { .type = DOUBLE_DOTS } },   { ":",   { .type = DOTS } },
    { "...", { .type = VARIADIC } },      { ".",   { .type = DOT } },
    { ",",   { .type = COMA } },

    // assignment
    { "=",   { .type = ASSIGN } },
    { "+=",  { .type = ADD_ASSIGN } },    { "-=",  { .type = SUB_ASSIGN } },
    { "*=",  { .type = MUL_ASSIGN } },    { "/=",  { .type = DIV_ASSIGN } },
    { "%=",  { .type = MOD_ASSIGN } },
    { "<<=", { .type = LSHIFT_ASSIGN } }, { ">>=", { .type = RSHIFT_ASSIGN } },
    { "&=",  { .type = BAND_ASSIGN } },   { "|=",  { .type = BOR_ASSIGN } },
    { "^=",  { .type = BXOR_ASSIGN } },

    // arithmetic
    { "+",   { .type = ADD } },           { "-",   { .type = SUB } },
    { "*",   { .type = MUL } },           { "/",   { .type = DIV } },
    { "%",   { .type = MOD } },

    // comparison
    { "==",  { .type = EQ } },            { "!=",  { .type = NQ } },
    { ">=",  { .type = GE } },            { "<=",  { .type = LE } },
    { ">",   { .type = GT } },            { "<",   { .type = LT } },

    // bitwise and logical
    { "&&",  { .type = AND } },           { "||",  { .type = OR } },
    { "&",   { .type = REF } },           { "|",   { .type = BOR } },
    { "^",   { .type = BXOR } },
    { "<<",  { .type = LSHIFT } },        { ">>",  { .type = RSHIFT } },
    { "!",   { .type = NOT } },           { "~",   { .type = BNOT } },
    { "?",   { .type = COALESCE } },

    // other
    { "$",   { .type = FORMAT } },

    { NULL },
    // clang-format on
};

Keyword sources[] = {
    { "line", { .type = LINE_NUMBER } },
    { "filename", { .type = FILE_NAME } },
    { "function", { .type = FN_NAME } },
    { "argc", { .type = ARGC } },
    { "argv", { .type = ARGV } },
    { NULL },
};

int precedence[LAST + 1] = {
    // clang-format off
    // assignment
    [ASSIGN] = 1,
    [ADD_ASSIGN] = 1,  [SUB_ASSIGN] = 1,  [MUL_ASSIGN] = 1,
    [DIV_ASSIGN] = 1,   [MOD_ASSIGN] = 1,
    [BAND_ASSIGN] = 1, [BOR_ASSIGN] = 1,  [BXOR_ASSIGN] = 1,
    [LSHIFT_ASSIGN] = 1, [RSHIFT_ASSIGN] = 1,

    // logical
    [COALESCE] = 10,
    [OR] = 11,          [AND] = 12,

    // comparison
    [EQ] = 21,           [NQ] = 21,
    [GT] = 22,           [LT] = 22,       [GE] = 22,       [LE] = 22,

    // bitwise
    [BOR] = 23,          [BXOR] = 24,     [BAND] = 25,
    [LSHIFT] = 28,       [RSHIFT] = 28,

    // arithmetic
    [ADD] = 30,          [SUB] = 30,
    [MUL] = 31,          [DIV] = 31,      [MOD] = 31,

    // cast
    [CAST] = 35,

    // access
    [DOT] = 51,          [DOUBLE_DOTS] = 51, [LBRACK] = 51,
    // clang-format on
};

char *escaped[256] = {
    // clang-format off
    // escape sequences
    ['n'] = "\n",   ['t'] = "\t",   ['r'] = "\r",   ['b'] = "\b",
    ['f'] = "\f",   ['v'] = "\v",   ['a'] = "\a",   ['?'] = "\?",
    ['0'] = "\0",   ['"'] = "\"",   ['\''] = "\'",  ['\\'] = "\\",
    ['e'] = "\033",

    // braces
    ['{'] = "{",    ['}'] = "}",

    // escapes as printed
    ['\n'] = "\\n", ['\t'] = "\\t", ['\r'] = "\\r", ['\0'] = "\\0",
    // clang-format on
};

char *stages[][3] = {
    { "tokens", "the tokens",           NULL  },
    { "ast",    "the analyzed tree",    "ast" },
    { "ucg",    "the ucg instructions", "ucg" },
    { "ll",     "the LLVM IR",          "ll"  },
};

Type base_op[LAST + 1] = {
    [ADD_ASSIGN] = ADD,       [SUB_ASSIGN] = SUB,   [MUL_ASSIGN] = MUL,
    [DIV_ASSIGN] = DIV,       [MOD_ASSIGN] = MOD,   [BAND_ASSIGN] = BAND,
    [BOR_ASSIGN] = BOR,       [BXOR_ASSIGN] = BXOR, [LSHIFT_ASSIGN] = LSHIFT,
    [RSHIFT_ASSIGN] = RSHIFT,
};

//     t3 = add t1, t2
//          ^^^
//     a and b     a & b      both print "and"
char *ucg_words[LAST + 1] = {
    // clang-format off
    [ADD] = "add", [SUB] = "sub", [MUL] = "mul", [DIV] = "div", [MOD] = "mod",
    [EQ] = "eq",   [NQ] = "nq",   [GT] = "gt",   [LT] = "lt",   [GE] = "ge",
    [LE] = "le",
    [AND] = "and", [BAND] = "and", [OR] = "or", [BOR] = "or",
    [BXOR] = "xor", [LSHIFT] = "shl", [RSHIFT] = "shr",
    [NOT] = "not", [BNOT] = "not", [NEG] = "neg",
    [DREF] = "load", [DOT] = "attr", [ACCESS] = "access", [ADDR] = "ref",
    [SIZEOF] = "sizeof", [ANY] = "any",
    // clang-format on
};

char *code_words[] = {
    // clang-format off
    "fn", "return", "end", "declare", "to", "load", "cast",
    "add", "sub", "mul", "div", "mod", "eq", "nq", "gt", "lt", "ge", "le",
    "and", "or", "xor", "shl", "shr", "not", "neg",
    "if", "then", "elif", "else", "while", "break", "continue",
    "call", "proto", "define", "ret", "array", "access", "ref", "global",
    "struct", "attr", NULL,
    // clang-format on
};

// TOKENIZER
Token *new_token(Type type, int s, int e) {
    Token *new = arena_alloc(1, sizeof(Token));
    new->type = type;
    new->file = ura.file;
    new->line = ura.line;
    new->space = ura.space;
    new->s = s;
    new->e = e;

#if DEBUG
    static int debug_index;
    new->tk_index = ++debug_index;
#endif
    append(ura.file->tokens, new);
    append(ura.tokens, new);
    return new;
}

Token *copy_token(Token *from, Type type) {
    Token *new = arena_alloc(1, sizeof(Token));
    if (from)
        new[0] = from[0];
    new->type = type;
    return new;
}

//     "hi\n"          STRING_VALUE
//     'a'             INT 97
//     'é'             INT 233
//
//     x = "hello "
//         "world"      ->   "hello world"
//
//     $"x is {x}"     text piece: '"' or '}'  ..  '{'
int tokenize_quoted(char *buff, int s, int e) {
    char quote = buff[s];
    bool is_format = quote == '}' || (s > 0 && buff[s - 1] == '$');
    if (is_format)
        quote = '"';
    int e1 = s + 1;
    char *text = NULL;
    int count = 0;

    while (true) {
        bool cond0 = e1 < e && buff[e1] && buff[e1] != '\n';
        if (!cond0) break;
        bool has_next = e1 + 1 < e;
        bool cond1 = has_next && buff[e1] == '\\';
        if (cond1) {
            e1 += 2;
            continue;
        }
        bool is_brace = is_format && buff[e1] == '{';
        if (is_brace) {
            e1++;
            goto closed;
        }
        if (buff[e1] != quote) {
            e1++;
            continue;
        }

        int next = e1 + 1;
        while (true) {
            bool cond2 = next < e && isspace((unsigned char)buff[next]);
            if (!cond2) break;
            next++;
        }
        //     "hello "
        //         "world"     joined
        bool is_quote_next = next < e && buff[next] == '"';
        bool is_below = memchr(buff + e1 + 1, '\n', next - e1 - 1) != NULL;
        bool joins = quote == '"' && is_quote_next && is_below;
        if (!joins) {
            e1++;
            goto closed;
        }
        e1 = next + 1;
    }
    char *fix = fmt("close it with %c on the same line", quote);
    assert_error_at(ura.file, s, e1, fmt("unterminated %c", quote), fix);
    goto done;

closed:
    //     "hi\n"   ->   hi + newline     quotes dropped
    text = arena_alloc(e1 - s, sizeof(char));
    int i = s + 1;
    int e2 = e1 - 1;
    while (i < e2) {
        bool cond3 = buff[i] == '"' && i + 1 < e2;
        if (cond3) {
            i = strchr(buff + i + 1, '"') - buff + 1;
            continue;
        }
        bool cond4 = buff[i] != '\\' || i + 1 == e2;
        if (cond4) {
            text[count++] = buff[i++];
            continue;
        }
        char *escape = escaped[(unsigned char)buff[i + 1]];
        bool is_error = escape == NULL;
        if (is_error) {
            char *msg = fmt("unknown escape '\\%c'", buff[i + 1]);
            assert_error_at(ura.file, i, i + 2, msg, NULL);
        }
        if (!is_error)
            text[count++] = escape[0];
        i += 2;
    }

    if (quote == '"') {
        new_token(STRING_VALUE, s, e1)->string = text;
        goto done;
    }

    //     'a'     97     'é'     233
    //
    //     first byte   0xxxxxxx   1 byte     'a'  -> 97
    //                  110xxxxx   2 bytes    'é'  -> 233
    //                  1110xxxx   3 bytes    '€'  -> 8364
    //                  11110xxx   4 bytes
    //
    //     next bytes 10xxxxxx     value * 64 + xxxxxx
    unsigned char *b = (unsigned char *)text;
    int length = 1;
    int value = b[0];
    if (b[0] >= 0xC0) {
        length = 2;
        value = b[0] & 0x1F;
    }
    if (b[0] >= 0xE0) {
        length = 3;
        value = b[0] & 0x0F;
    }
    if (b[0] >= 0xF0) {
        length = 4;
        value = b[0] & 0x07;
    }
    for (int k = 1; ; k++) {
        bool cond5 = k < length && b[k];
        if (!cond5) break;
        value = value * 64 + (b[k] & 0x3F);
    }
    if (strlen(text) > (size_t)length) {
        char *msg = fmt("a character holds one letter, found '%s'", text);
        assert_error_at(ura.file, s, e1, msg, fmt("use \"%s\" for a string", text));
    }

    Token *token = new_token(INT, s, e1);
    token->num = fmt("%d", value);
    token->bits = 8;
    if (length > 1)
        token->bits = 21;
    FLAG_PUT(token->flags, TOKEN_CHAR, length == 1);

done:
    for (int k = s; k < e1; k++)
        ura.line += buff[k] == '\n';
    return e1;
}

//     $"x is {x}, y is {y + 1}"
//
//     FORMAT ( "x is {"  ,  x  ,  "}, y is {"  ,  y + 1  ,  "}" )
//              text         code   text             code      text
//
//     {a.b[i] + 1}     tokenized like any other code
int tokenize_format(char *buff, int s, int e) {
    new_token(FORMAT, s, s + 1);
    new_token(LPARENT, s, s + 1);
    int e1 = tokenize_quoted(buff, s + 1, e);
    //     $"x is {x + 1}"     text stops on {, code until }
    while (buff[e1 - 1] == '{') {
        int close = e1 + strcspn(buff + e1, "}\n");
        if (buff[close] != '}') {
            char *fix = "close it on the same line, or write \\{ for a brace";
            assert_error_at(ura.file, e1 - 1, e1, "expected '}'", fix);
            e1 = close;
            break;
        }
        new_token(COMA, e1 - 1, e1);
        tokenize_range(e1, close);
        new_token(COMA, close, close + 1);
        e1 = tokenize_quoted(buff, close, e);
    }
    new_token(RPARENT, e1 - 1, e1);
    return e1;
}

//     100_000_000     100 000 000     1_000.000_5     1 000.5
int scan_digits(char *buff, int e1, int e) {
    while (true) {
        bool is_digit = e1 < e && isdigit((unsigned char)buff[e1]);
        if (is_digit) {
            e1++;
            continue;
        }
        bool is_sep = e1 < e && buff[e1] == '_';
        bool prev_digit = is_sep && isdigit((unsigned char)buff[e1 - 1]);
        bool next_digit = is_sep && e1 + 1 < e && isdigit((unsigned char)buff[e1 + 1]);
        bool cond0 = prev_digit && next_digit;
        if (cond0) {
            e1++;
            continue;
        }
        bool spaced = e1 + 3 < e && buff[e1] == ' ';
        bool group = spaced
            && isdigit((unsigned char)buff[e1 + 1])
            && isdigit((unsigned char)buff[e1 + 2])
            && isdigit((unsigned char)buff[e1 + 3]);
        bool more = group && e1 + 4 < e && isdigit((unsigned char)buff[e1 + 4]);
        if (!group || more)
            break;
        e1 += 4;
    }
    return e1;
}

//     100_000_000   100 000 000   123\n    456     ->   100000000 / 123456
char *plain_number(char *buff, int s, int e2) {
    char *text = arena_alloc(e2 - s + 1, sizeof(char));
    int n = 0;
    for (int i = s; i < e2; i++) {
        bool drop = buff[i] == '_' || isspace((unsigned char)buff[i]);
        if (!drop)
            text[n++] = buff[i];
    }
    text[n] = 0;
    return text;
}

//     42        smallest of i32, i64, i128, ...
//     42u       unsigned
//     1.5       f64         1.5f   f32       1.5f16   f16
//     1e10      FLOAT
//     100_000   100 000     same as 100000
//     123
//         456   same as 123456
int tokenize_number(char *buff, int s, int e) {
    int e1 = scan_digits(buff, s + 1, e);
    //     123
    //         456     same as 123456
    while (true) {
        int next = e1;
        bool below = false;
        while (next < e && isspace((unsigned char)buff[next])) {
            below = below || buff[next] == '\n';
            next++;
        }
        bool joins = below && next < e && isdigit((unsigned char)buff[next]);
        if (!joins)
            break;
        e1 = scan_digits(buff, next, e);
    }

    bool has_dot = e1 + 1 < e && buff[e1] == '.';
    bool is_float = has_dot && isdigit((unsigned char)buff[e1 + 1]);
    if (is_float)
        e1 = scan_digits(buff, e1 + 2, e);

    bool has_sign = e1 + 1 < e && strchr2("+-", buff[e1 + 1]);
    int digit_at = e1 + 1;
    if (has_sign)
        digit_at = e1 + 2;
    bool is_exponent = e1 < e && strchr2("eE", buff[e1]);
    bool has_digit = digit_at < e && isdigit((unsigned char)buff[digit_at]);
    bool cond0 = is_exponent && has_digit;
    if (cond0) {
        is_float = true;
        e1 = scan_digits(buff, digit_at + 1, e);
    }
    int e2 = e1;
    bool bad_sep = e2 < e && buff[e2] == '_';
    if (bad_sep) {
        do {
            e1++;
        } while (e1 < e && (isdigit((unsigned char)buff[e1]) || buff[e1] == '_'));
        e2 = e1;
        char *fix = "write it like 100_000";
        assert_error_at(ura.file, s, e2, "underscore in a number must sit between digits", fix);
    }

    bool has_u = e1 < e && buff[e1] == 'u';
    bool is_uint = !is_float && has_u;
    if (is_uint)
        e1++;

    bool has_width = e1 < e && buff[e1] == 'f';
    int bits = 0;
    if (has_width) {
        is_float = true;
        e1++;
        while (true) {
            bool cond1 = e1 < e && isdigit((unsigned char)buff[e1]);
            if (!cond1) break;
            bits = bits * 10 + (buff[e1++] - '0');
        }
    }

    Type type = INT;
    if (is_float)
        type = FLOAT;
    Token *token = new_token(type, s, e1);
    token->num = plain_number(buff, s, e2);
    FLAG_PUT(token->flags, TOKEN_UINT, is_uint);

    if (is_float) {
        //     1.5f     f32     1.5     f64
        // clang-format off
        if (bits == 0) bits = 32;
        if (!has_width) bits = 64;
        // clang-format on
        token->bits = bits;

        bool is_common = bits == 16 || bits == 32 || bits == 64;
        bool is_wide = bits == 80 || bits == 128;
        bool cond2 = !is_common && !is_wide;
        if (cond2) {
            char *fix = "use f16, f32, f64, f80 or f128";
            char *msg = fmt("invalid float width f%d", bits);
            assert_error_at(ura.file, s, e1, msg, fix);
        }
        for (int k = s; k < e1; k++)
            ura.line += buff[k] == '\n';
        return e1;
    }

    //     1 -> 2 -> 4 -> ... -> 2147483648     2^31, first i32 that fails
    //     i32    below 2^31      u32    below 2^32
    //     bigger                 i64, i128, ...
    int max_bits = 0;
    for (int i = 0; keywords[i].value; i++) {
        Token kind = keywords[i].token;
        bool cond3 = kind.type == INT && (kind.flags & TOKEN_TYPE) && kind.bits > max_bits;
        if (cond3)
            max_bits = kind.bits;
    }
    char *digits = token->num;
    while (digits[0] == '0')
        digits++;

    char *limit = "1";
    int power = 0;
    for (int width = 32; width <= max_bits; width *= 2) {
        int target = width;
        if (!is_uint)
            target--;
        while (power < target) {
            int size = strlen(limit);
            char *double_text = arena_alloc(size + 2, sizeof(char));
            int carry = 0;
            for (int k = size - 1; k >= 0; k--) {
                int sum = (limit[k] - '0') * 2 + carry;
                double_text[k + 1] = '0' + sum % 10;
                carry = sum / 10;
            }
            double_text[0] = '0' + carry;
            limit = double_text;
            if (carry == 0)
                limit++;
            power++;
        }
        bool is_shorter = strlen(digits) < strlen(limit);
        bool is_same_size = strlen(digits) == strlen(limit);
        bool is_lower = is_same_size && strcmp(digits, limit) < 0;
        bool cond4 = is_shorter || is_lower;
        if (cond4) {
            token->bits = width;
            for (int k = s; k < e1; k++)
                ura.line += buff[k] == '\n';
            return e1;
        }
    }
    char *fix = fmt("the biggest integer is %d bits", max_bits);
    assert_error_at(ura.file, s, e1, fmt("integer %s is too big", token->num), fix);
    for (int k = s; k < e1; k++)
        ura.line += buff[k] == '\n';
    return e1;
}

//     use "./math"      USE  "./math"
//     link "SDL2"       LINK "SDL2"
int tokenize_path(char *buff, Token *keyword, int e) {
    int s = keyword->e;
    char *word = fmt("%.*s", keyword->e - keyword->s, buff + keyword->s);
    while (true) {
        bool cond0 = s < e && buff[s] == ' ';
        if (!cond0) break;
        s++;
    }
    if (buff[s] != '"') {
        char *fix = fmt("write the path in quotes, like: %s \"name\"", word);
        assert_error(keyword, fmt("expected '\"' after '%s'", word), fix);
        return s + strcspn(buff + s, "\n");
    }
    int close = s + 1;
    while (true) {
        bool cond1 = close < e && buff[close] != '"' && buff[close] != '\n';
        if (!cond1) break;
        close++;
    }
    if (buff[close] != '"') {
        char *msg = fmt("unterminated '%s' path, expected closing '\"'", word);
        assert_error_at(ura.file, s, close, msg, NULL);
        return close;
    }
    char *text = fmt("%.*s", close - s - 1, buff + s + 1);
    new_token(STRING_VALUE, s, close + 1)->string = text;
    return close + 1;
}

int tokenize_id(char *buff, int s, int e) {
    int e1 = s + 1;
    while (e1 < e) {
        bool is_name = isalnum((unsigned char)buff[e1]) || buff[e1] == '_';
        if (!is_name)
            break;
        e1++;
    }

    Token *token = new_token(ID, s, e1);
    for (int i = 0; keywords[i].value; i++) {
        char *value = keywords[i].value;
        bool same_size = e1 - s == (int)strlen(value);
        bool cond0 = same_size && strncmp2(buff + s, value, e1 - s);
        if (cond0) {
            *token = keywords[i].token;
            break;
        }
    }
    if (token->type == ID)
        token->name = fmt("%.*s", e1 - s, buff + s);

    token->file = ura.file;
    token->line = ura.line;
    token->space = ura.space;
    token->s = s;
    token->e = e1;

    if (includes(token->type, USE, LINK, NULL))
        return tokenize_path(buff, token, e);
    return e1;
}

//     <<=     wins over << and <
//     if x: y = 1     y = 1 is inside the if
int tokenize_special(char *buff, int s, int e) {
    int found = -1;
    int found_size = 0;

    for (int i = 0; specials[i].value; i++) {
        int size = (int)strlen(specials[i].value);
        bool is_longer = size > found_size && size <= e - s;
        bool cond0 = is_longer && strncmp2(specials[i].value, buff + s, size);
        if (cond0) {
            found = i;
            found_size = size;
        }
    }

    if (found < 0) {
        assert_error_at(ura.file, s, s + 1, fmt("unexpected '%c'", buff[s]), NULL);
        return s + 1;
    }

    Type type = specials[found].token.type;
    new_token(type, s, s + found_size);

    if (type == DOTS)
        ura.space++;

    return s + found_size;
}

//     fn main():           space 0
//         x = 1            space 1
//         if x:            space 1
//             y = 2        space 2
//
//     inside(if)           y = 2 is deeper than the if
void tokenize_range(int s, int e) {
    char *buff = ura.file->buff;

    while (true) {
        bool cond0 = s < e && buff[s];
        if (!cond0) break;
        char c = buff[s];

        if (c == '\n') {
            int indent = strspn(buff + s + 1, " ");
            ura.line++;
            ura.space = (indent + TAB - 1) / TAB;
            s += 1 + indent;
            continue;
        }
        if (isspace((unsigned char)c)) {
            s++;
            continue;
        }
        if (strncmp2(buff + s, "//", 2)) {
            s += strcspn(buff + s, "\n");
            continue;
        }

        bool is_block = strncmp2(buff + s, "/*", 2);
        char *closing = NULL;
        if (is_block)
            closing = strstr(buff + s + 2, "*/");
        bool cond1 = is_block && closing == NULL;
        if (cond1) {
            char *fix = "close it with */";
            assert_error_at(ura.file, s, s + 2, "unterminated comment", fix);
            s = e;
            continue;
        }
        while (true) {
            bool cond2 = is_block && buff + s < closing;
            if (!cond2) break;
            ura.line += buff[s++] == '\n';
        }
        if (is_block) {
            s += 2;
            continue;
        }

        if (strncmp2(buff + s, "$\"", 2)) {
            s = tokenize_format(buff, s, e);
            continue;
        }
        bool cond3 = c == '"' || c == '\'';
        if (cond3) {
            s = tokenize_quoted(buff, s, e);
            continue;
        }
        if (isdigit((unsigned char)c)) {
            s = tokenize_number(buff, s, e);
            continue;
        }
        bool is_letter = isalpha((unsigned char)c) || c == '_';
        bool is_at = c == '@' && isalpha((unsigned char)buff[s + 1]);
        bool cond4 = is_letter || is_at;
        if (cond4) {
            s = tokenize_id(buff, s, e);
            continue;
        }
        s = tokenize_special(buff, s, e);
    }
}

// USE
bool ura_use_file(char *path) {
    ucgFile *file = open_file(path);
    if (file == NULL)
        return false;
    if ((file->flags & FILE_PARSED))
        return true;
    file->flags |= FILE_PARSED;

    ura.file = file;
    ura.line = 1;
    ura.space = 0;
    tokenize_range(0, file->len);
    return true;
}

//     ura.lock / AGENTS.md     raw bytes, skip the compiler cache
char *read_raw_file(char *path) {
    ioFile in = fopen(path, "rb");
    if (in == NULL)
        return NULL;
    if (fseek(in, 0, SEEK_END) != 0) {
        fclose(in);
        return NULL;
    }
    long size = ftell(in);
    if (size < 0) {
        fclose(in);
        return NULL;
    }
    rewind(in);
    char *buff = arena_alloc(size + 1, sizeof(char));
    if (fread(buff, 1, size, in) != (size_t)size) {
        fclose(in);
        return NULL;
    }
    fclose(in);
    buff[size] = 0;
    return buff;
}

//     dep core 0.0.3 https://github.com/uranest/core fe64c1d
//         name version  url                              commit
//
//     read once  ->  ura.locks     write_lock  ->  ura.lock
void read_lock(char *path) {
    char *at = NULL;
    if (ura.locks_size == 0)
        at = read_raw_file(path);
    if (at == NULL)
        return;
    while (at[0]) {
        int size = strcspn(at, "\n");
        if (size)
            append(ura.locks, fmt("%.*s", size, at));
        at += size;
        if (at[0])
            at++;
    }
}

char *find_lock(char *name) {
    read_lock(fmt("%s/ura.lock", dirname2(ura.paths[0])));
    char *head = fmt("dep %s ", name);
    int size = strlen(head);
    for (int i = 0; i < ura.locks_count; i++) {
        char *line = ura.locks[i];
        if (strncmp2(line, head, size)) {
            char *version = fmt("%.*s", (int)strcspn(line + size, " "), line + size);
            //     dep core     the version is filled in by ura install
            if (version[0] == 0 || strchr(version, '/'))
                return NULL;
            return version;
        }
    }
    return NULL;
}

//     write_lock("core", "dep core 0.0.3 <url> def")
//
//     dep core 0.0.1 <url> abc    ->    dep core 0.0.3 <url> def
//     dep json 1.0.0 <url> 123          dep json 1.0.0 <url> 123
//
//     line == NULL     drop the line     new name     append
void write_lock(char *name, char *line) {
    read_lock("ura.lock");
    char *head = fmt("dep %s", name);
    int head_size = strlen(head);
    char *text = "";
    int count = 0;
    for (int i = 0; i < ura.locks_count; i++) {
        char *kept = ura.locks[i];
        //     dep core ...     new line takes its place, or drops it
        //     dep core         init wrote the name before the version was known
        bool same = strncmp2(kept, head, head_size) && (kept[head_size] == 0 || kept[head_size] == ' ');
        if (same) {
            kept = line;
            line = NULL;
        }
        if (kept == NULL)
            continue;
        ura.locks[count++] = kept;
        text = fmt("%s%s\n", text, kept);
    }
    ura.locks_count = count;
    if (line) {
        append(ura.locks, line);
        text = fmt("%s%s\n", text, line);
    }
    write_file("ura.lock", text);
}

//     shell_line("git rev-parse --short HEAD")   ->   "fe64c1d"
//     stderr / empty                             ->   ""
char *shell_line(char *cmd) {
    ioFile fp = popen(shell_cmd(fmt("%s 2>/dev/null", cmd)), "r");
    char *read = NULL;
    size_t size = 0;
    bool ok = getline(&read, &size, fp) > 0;
    pclose(fp);
    char *line = "";
    if (ok)
        line = fmt("%.*s", (int)strcspn(read, "\r\n"), read);
    free(read);
    return line;
}

//     have 1.4.0   tags 1.4.2 1.9.0 2.0.0   ->  1.9.0
//     have 0.0.2   tags 0.0.5 0.1.0         ->  0.0.5
char *newest_tag(char *dir, char *version) {
    int keep = strcspn(version, ".");
    if (strncmp2(version, "0.", 2))
        keep = 2 + strcspn(version + 2, ".");
    char *pattern = fmt("%.*s.*", keep, version);
    char *cmd = fmt("git -C '%s' tag --list '%s' --sort=-v:refname", dir, pattern);
    return shell_line(cmd);
}

//     0.0.1  0.1.0  0.5.0     digits and dots
bool version_tag(char *tag) {
    if (tag[0] < '0' || tag[0] > '9')
        return false;
    for (int i = 0; tag[i]; i++) {
        if (tag[i] == '.')
            continue;
        if (tag[i] < '0' || tag[i] > '9')
            return false;
    }
    return true;
}

//     0.1.0 newer than 0.0.1
bool version_newer(char *got, char *best) {
    char *a = got;
    char *b = best;
    while (a[0] || b[0]) {
        int na = 0;
        int nb = 0;
        while (a[0] >= '0' && a[0] <= '9')
            na = na * 10 + (*a++ - '0');
        while (b[0] >= '0' && b[0] <= '9')
            nb = nb * 10 + (*b++ - '0');
        if (na != nb)
            return na > nb;
        if (a[0] == '.')
            a++;
        if (b[0] == '.')
            b++;
    }
    return false;
}

//     a quote in the url would break the shell line
bool plain_git_url(char *url) {
    return url && url[0] && strchr(url, '\'') == NULL;
}

//     git ls-remote --tags     newest version tag, or ""
char *latest_remote_tag(char *url) {
    char *best = "";
    if (!plain_git_url(url))
        return best;
    ioFile fp = popen(shell_cmd(fmt("git ls-remote --tags --refs '%s' 2>/dev/null", url)), "r");
    if (fp == NULL)
        return best;
    char *read = NULL;
    size_t size = 0;
    while (getline(&read, &size, fp) > 0) {
        char *tab = strchr(read, '\t');
        if (tab == NULL)
            continue;
        char *ref = tab + 1;
        if (!strncmp2(ref, "refs/tags/", 10))
            continue;
        char *tag = fmt("%.*s", (int)strcspn(ref + 10, "\r\n"), ref + 10);
        if (!version_tag(tag))
            continue;
        if (best[0] == 0 || version_newer(tag, best))
            best = tag;
    }
    free(read);
    pclose(fp);
    return best;
}

//     ref: refs/heads/main     ->  main
char *remote_branch(char *url) {
    if (!plain_git_url(url))
        return "";
    char *line = shell_line(fmt("git ls-remote --symref '%s' HEAD", url));
    if (!strncmp2(line, "ref: refs/heads/", 16))
        return "";
    char *name = fmt("%.*s", (int)strcspn(line + 16, "\t\r\n"), line + 16);
    if (name[0] == 0 || strchr(name, '\''))
        return "";
    return name;
}

//     ura install core
//
//     git clone .../core     ~/.ura/deps/core@<tag>
//     git checkout <tag>     fresh clone + tag exists
//     ura.lock  +=  dep core <tag> <url> <commit>
//     then core/ura.lock
//
//     no version     newest tag on that url, else the default branch
//     folder already there     leave it
//     pin                      write this project's ura.lock
//     nested deps              cache only
void ura_install_ex(char *name, char *url, char *version, bool pin) {
    if (url == NULL)
        url = fmt("https://github.com/uranest/%s", name);
    if (version == NULL) {
        version = latest_remote_tag(url);
        if (version[0] == 0)
            version = remote_branch(url);
        if (version[0] == 0) {
            assert_error_at(NULL, 0, 0, fmt("can't read a version for '%s' from %s", name, url), "ura install <name> <url> <version>");
            return;
        }
    }
    char *deps = fmt("%s/.ura/deps", home2());
    char *dir = fmt("%s/%s@%s", deps, name, version);
    mkdir2(fmt("%s/.ura", home2()));
    mkdir2(deps);

    bool cloned = access(dir, F_OK) != 0;
    bool ok = !cloned;
    //     git clone -q 'url' 'dir'     ' in the url breaks this
    if (cloned)
        ok = system(shell_cmd(fmt("git clone -q '%s' '%s'", url, dir))) == 0;
    if (!ok) {
        char *fix = fmt("check the url: ura install %s <url> [version]", name);
        assert_error_at(NULL, 0, 0, fmt("can't get '%s' from %s", name, url), fix);
        return;
    }

    if (cloned) {
        char *tag = fmt("git -C '%s' rev-parse -q --verify 'refs/tags/%s'", dir, version);
        bool has_tag = system(shell_cmd(fmt("%s >/dev/null", tag))) == 0;
        if (has_tag)
            system(shell_cmd(fmt("git -C '%s' checkout -q '%s'", dir, version)));
    }

    char *commit = shell_line(fmt("git -C '%s' rev-parse --short HEAD", dir));
    if (pin)
        write_lock(name, fmt("dep %s %s %s %s", name, version, url, commit));
    //     ~/.ura/deps/core  ->  core@0.0.1
    symlink2(fmt("%s@%s", name, version), fmt("%s/%s", deps, name));
    ura_install_deps(dir);
    //     core installed json     json already linked itself
    ura_link_pkg_deps(dir);
    if ((ura.flags & URA_COLORS))
        fprint(stdout, "  %s %s %s\n", GREEN("installed"), name, version);
    else
        fprint(stdout, "  installed %s %s\n", name, version);
}

void ura_install(char *name, char *url, char *version) {
    ura_install_ex(name, url, version, true);
}

//     ~/.ura/deps/core@0.0.1     dep core     skip, same package
//     ~/.ura/deps/json@0.0.1     dep core     link
bool ura_dep_is_self(char *pkg_dir, char *dep) {
    char *base = folder_name(pkg_dir);
    int size = strlen(dep);
    if (!strncmp2(base, dep, size))
        return false;
    return base[size] == 0 || base[size] == '@';
}

//     ura.lock
//     dep core 0.0.3 https://... abc
//     ura_pkg_lock_version(..., "core")   ->  "0.0.3"
//     no line                             ->  ""
char *ura_pkg_lock_version(char *pkg_dir, char *dep) {
    char *at = read_raw_file(fmt("%s/ura.lock", pkg_dir));
    if (at == NULL)
        return "";
    while (at[0]) {
        int size = strcspn(at, "\n");
        bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
        if (is_dep) {
            char *words[4];
            lock_words(fmt("%.*s", size - 4, at + 4), words);
            if (strcmp2(words[0], dep))
                return words[1];
        }
        at += size;
        if (at[0])
            at++;
    }
    return "";
}

//     ~/.ura/deps/core  ->  core@0.0.1
//     ura_cache_dep_version("core")  ->  "0.0.1"
//     no link                        ->  ""
char *ura_cache_dep_version(char *dep) {
    char *short_path = fmt("%s/.ura/deps/%s", home2(), dep);
    if (access(short_path, F_OK) != 0)
        return "";
    char *base = folder_name(realpath2(short_path));
    int size = strlen(dep);
    if (strncmp2(base, dep, size) && base[size] == '@' && base[size + 1])
        return base + size + 1;
    return "";
}

//     lock version first
//     no lock     pin ~/.ura/deps/name -> name@version at link time
char *ura_dep_version(char *pkg_dir, char *dep) {
    char *version = ura_pkg_lock_version(pkg_dir, dep);
    if (version[0])
        return version;
    return ura_cache_dep_version(dep);
}

//     ~/.ura/deps/core@0.0.1/@/cstd -> ../../cstd@0.0.1
//     real folder stays     leftover core/cstd link dropped
void ura_link_one_dep(char *pkg_dir, char *dep) {
    if (ura_dep_is_self(pkg_dir, dep))
        return;
    char *version = ura_dep_version(pkg_dir, dep);
    char *versioned = version[0]
        ? fmt("%s/.ura/deps/%s@%s", home2(), dep, version)
        : "";
    bool have_versioned = version[0] && access(versioned, F_OK) == 0;
    char *cached = have_versioned
        ? versioned
        : fmt("%s/.ura/deps/%s", home2(), dep);
    if (access(cached, F_OK) != 0)
        return;

    ura_unlink_symlink(fmt("%s/%s", pkg_dir, dep));

    char *folder = fmt("%s/@", pkg_dir);
    mkdir2(folder);
    char *local = fmt("%s/%s", folder, dep);
    struct stat st;
    bool exists = lstat(local, &st) == 0;
    bool is_dir = exists && S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode);
    if (is_dir)
        return;
    char *target = have_versioned
        ? fmt("../../%s@%s", dep, version)
        : fmt("../../%s", dep);
    symlink2(target, local);
}

void ura_link_uses_in(char *pkg_dir, char *text) {
    char *at = text;
    while (true) {
        char *use = strstr(at, "use \"");
        if (use == NULL)
            break;
        char *path = use + 5;
        char *end = strchr(path, '"');
        if (end == NULL)
            break;
        if (strncmp2(path, "@/", 2)) {
            char *name = path + 2;
            int size = strcspn(name, "/\"");
            if (size)
                ura_link_one_dep(pkg_dir, fmt("%.*s", size, name));
        }
        at = end + 1;
    }
}

void ura_link_pkg_scan(char *pkg_root, char *dir) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.' || strcmp2(entry->d_name, "@"))
            continue;
        char *path = fmt("%s/%s", dir, entry->d_name);
        struct stat st;
        if (lstat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode)) {
            ura_link_pkg_scan(pkg_root, path);
            continue;
        }
        int len = strlen(entry->d_name);
        bool is_ura = len > 4 && strcmp2(entry->d_name + len - 4, ".ura");
        if (!is_ura)
            continue;
        ucgFile *file = open_file(path);
        if (file)
            ura_link_uses_in(pkg_root, file->buff);
    }
    closedir(d);
}

bool ura_text_uses_at(char *text, char *dep) {
    char *at = text;
    int size = strlen(dep);
    while (true) {
        char *use = strstr(at, "use \"");
        if (use == NULL)
            return false;
        char *path = use + 5;
        if (strncmp2(path, "@/", 2) && strncmp2(path + 2, dep, size)) {
            char next = path[2 + size];
            if (next == '"' || next == '/')
                return true;
        }
        char *end = strchr(path, '"');
        if (end == NULL)
            return false;
        at = end + 1;
    }
}

bool ura_pkg_uses_at(char *pkg_root, char *dir, char *dep) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return false;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.' || strcmp2(entry->d_name, "@"))
            continue;
        char *path = fmt("%s/%s", dir, entry->d_name);
        struct stat st;
        if (lstat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode)) {
            if (ura_pkg_uses_at(pkg_root, path, dep)) {
                closedir(d);
                return true;
            }
            continue;
        }
        int len = strlen(entry->d_name);
        bool is_ura = len > 4 && strcmp2(entry->d_name + len - 4, ".ura");
        if (!is_ura)
            continue;
        char *text = read_raw_file(path);
        if (text && ura_text_uses_at(text, dep)) {
            closedir(d);
            return true;
        }
    }
    closedir(d);
    return false;
}

//     pkg/@/json     gone from ura.lock and from use "@/json"
//     pkg/@/core     still in the lock     keep
void ura_pkg_drop_stale(char *pkg_dir) {
    char *folder = fmt("%s/@", pkg_dir);
    DIR *d = opendir(folder);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.')
            continue;
        char *dep = entry->d_name;
        if (ura_pkg_lock_version(pkg_dir, dep)[0])
            continue;
        if (ura_pkg_uses_at(pkg_dir, pkg_dir, dep))
            continue;
        ura_unlink_symlink(fmt("%s/%s", folder, dep));
    }
    closedir(d);
}

void ura_link_pkg_deps(char *pkg_dir) {
    char *at = read_raw_file(fmt("%s/ura.lock", pkg_dir));
    if (at != NULL) {
        while (at[0]) {
            int size = strcspn(at, "\n");
            bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
            if (is_dep) {
                char *words[4];
                lock_words(fmt("%.*s", size - 4, at + 4), words);
                ura_link_one_dep(pkg_dir, words[0]);
            }
            at += size;
            if (at[0])
                at++;
        }
    }
    //     no ura.lock     use "@/core" still makes @/core
    ura_link_pkg_scan(pkg_dir, pkg_dir);
    ura_pkg_drop_stale(pkg_dir);
}

//     hello/@/core  ->  ~/.ura/deps/core@0.0.1
//     version from ura.lock next to main.ura
void ura_link_project_deps(char *root) {
    char *lock_path = fmt("%s/ura.lock", root);
    if (access(lock_path, F_OK) != 0)
        return;
    char *at = read_raw_file(lock_path);
    if (at == NULL)
        return;
    char *folder = fmt("%s/@", root);
    mkdir2(folder);
    char *cache = fmt("%s/.ura/deps", home2());
    while (at[0]) {
        int size = strcspn(at, "\n");
        bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
        if (is_dep) {
            char *words[4];
            lock_words(fmt("%.*s", size - 4, at + 4), words);
            char *src = fmt("%s/%s@%s", cache, words[0], words[1]);
            if (access(src, F_OK) != 0)
                src = fmt("%s/%s", cache, words[0]);
            if (access(src, F_OK) == 0)
                symlink2(src, fmt("%s/%s", folder, words[0]));
        }
        at += size;
        if (at[0])
            at++;
    }
}

//     /tmp/json      ->  json
//     /tmp/json/     ->  json
char *folder_name(char *path) {
    int size = strlen(path);
    while (size > 1 && (path[size - 1] == '/' || path[size - 1] == '\\'))
        size--;
    int start = size;
    while (start > 0 && path[start - 1] != '/' && path[start - 1] != '\\')
        start--;
    return fmt("%.*s", size - start, path + start);
}

//     AGENTS.md     tabs stay tabs
bool copy_raw_file(char *src, char *dest) {
    char *buff = read_raw_file(src);
    if (buff == NULL)
        return false;
    write_file(dest, buff);
    return true;
}

//     hello/@/agent/AGENTS.md          use the project link
//     ~/.ura/deps/agent/AGENTS.md      else the cache
char *agent_pkg_dir(char *root) {
    char *local = fmt("%s/@/agent", root);
    if (access(fmt("%s/AGENTS.md", local), F_OK) == 0)
        return local;
    char *cache = fmt("%s/.ura/deps/agent", home2());
    if (access(fmt("%s/AGENTS.md", cache), F_OK) == 0)
        return cache;
    return NULL;
}

//     @/agent/AGENTS.md      ->  hello/AGENTS.md
//     LANGUAGE.md PACKAGES.md CLI.md STYLE.md
void sync_agent_guide(char *root) {
    if (root == NULL || root[0] == 0)
        root = ".";
    char *dir = agent_pkg_dir(root);
    if (dir != NULL) {
        char *files[] = { "AGENTS.md", "LANGUAGE.md", "PACKAGES.md", "CLI.md", "STYLE.md", NULL };
        bool wrote_agents = false;
        for (int i = 0; files[i] != NULL; i++) {
            char *src = fmt("%s/%s", dir, files[i]);
            if (access(src, F_OK) != 0)
                continue;
            if (copy_raw_file(src, fmt("%s/%s", root, files[i])) && strcmp2(files[i], "AGENTS.md"))
                wrote_agents = true;
        }
        if (wrote_agents)
            return;
    }
    write_file(fmt("%s/AGENTS.md", root),
        "# AGENTS\n"
        "\n"
        "Read [uranest/agent](https://github.com/uranest/agent) before writing Ura.\n"
        "After `ura install`, the same guides are in `@/agent`.\n"
    );
}

//     @/agent/AGENTS.md     ura install / ura update refreshes the copies
void sync_agent_guide_here(void) {
    if (access("@/agent/AGENTS.md", F_OK) == 0)
        sync_agent_guide(".");
}

//     ura init --agent [name]
//
//     lock uranest/agent, install it, copy its guides into the project
void prepare_agent(char *root) {
    if (root == NULL || root[0] == 0)
        root = ".";
    char *cwd = getcwd2();
    if (chdir(root) != 0) {
        assert_error_at(NULL, 0, 0, fmt("can't enter '%s'", root), NULL);
        return;
    }
    if (access("ura.lock", F_OK) != 0)
        write_file("ura.lock", "");
    write_lock("agent", "dep agent");
    ura_install("agent", NULL, NULL);
    ura_link_project_deps(".");
    sync_agent_guide(".");
    chdir(cwd);
}

void mkdir_tree(char *path) {
    char *copy = fmt("%s", path);
    for (int i = 1; copy[i]; i++) {
        if (copy[i] != '/' || copy[i - 1] == ':')
            continue;
        copy[i] = 0;
        mkdir2(copy);
        copy[i] = '/';
    }
    mkdir2(copy);
}

void write_tree(char *path, char *text) {
    char *dir = fmt("%s", path);
    int cut = -1;
    for (int i = 0; dir[i]; i++) {
        if (dir[i] == '/')
            cut = i;
    }
    if (cut > 0) {
        dir[cut] = 0;
        mkdir_tree(dir);
    }
    write_file(path, text);
}

//     ura init --backend [name]
//
//     app.ura
//     settings/settings.ura
//     shared/{_.ura,body.ura}     serveUi comes from @/http
//     modules/health/{_.ura,model.ura,service.ura,router.ura}
void ura_init_backend(char *name, int flags) {
    if (name == NULL || name[0] == 0)
        name = ".";
    char *entry_path = fmt("%s/app.ura", name);
    if (access(entry_path, F_OK) == 0) {
        assert_error_at(NULL, 0, 0, fmt("'%s' already exists", entry_path), "pick an empty folder");
        return;
    }
    mkdir2(name);
    write_tree(fmt("%s/settings/settings.ura", name),
        "PORT i32 = 8080\n"
    );
    write_tree(fmt("%s/shared/body.ura", name),
        "type Req = Http::Request\n"
        "type Res = Http::Response\n"
        "\n"
        "fn readDoc(req &Req) Promise<Json>:\n"
        "    doc Json = match req.json():\n"
        "               case fail(e):\n"
        "                   return Promise::fail(e)\n"
        "               case pending():\n"
        "                   return Promise::pending()\n"
        "               case ok(got):\n"
        "                   got\n"
        "    if doc.kind != Json::JsonKind::MAP:\n"
        "        return Promise::fail(\"input wants an object\\n\")\n"
        "    return Promise::ok(doc)\n"
    );
    write_tree(fmt("%s/shared/_.ura", name),
        "use \"./body\"\n"
    );
    write_tree(fmt("%s/modules/health/model.ura", name),
        "struct HealthDTO from Orm::DTO:\n"
        "    status String\n"
        "\n"
        "    fn json() Json:\n"
        "        node Json = Json::object()\n"
        "        node.put(\"status\", Json::text(self.status))\n"
        "        return node\n"
        "\n"
        "operator = (left &HealthDTO, right &HealthDTO):\n"
        "    left.status = right.status\n"
    );
    write_tree(fmt("%s/modules/health/service.ura", name),
        "fn check() HealthDTO:\n"
        "    health HealthDTO\n"
        "    health.status = \"ok\"\n"
        "    return health\n"
    );
    write_tree(fmt("%s/modules/health/router.ura", name),
        "type Req = Http::Request\n"
        "type Res = Http::Response\n"
        "\n"
        "fn routes() Http:\n"
        "    app Http\n"
        "\n"
        "    app.get(\"/api/health\", req &Req) Res:\n"
        "        health HealthDTO = check()\n"
        "        return Res::ok().json(health.json())\n"
        "\n"
        "    app.docGet<HealthDTO>(\"/api/health\")\n"
        "    return app\n"
    );
    write_tree(fmt("%s/modules/health/_.ura", name),
        "use \"./model\"\n"
        "\n"
        "mod health:\n"
        "    use \"./service\"\n"
        "    use \"./router\"\n"
    );
    write_tree(fmt("%s/app.ura", name),
        "use \"@/core\"\n"
        "use \"@/http\"\n"
        "use \"@/json\"\n"
        "use \"@/orm\"\n"
        "\n"
        "use \"./settings/settings\"\n"
        "use \"./shared\"\n"
        "use \"./modules/health\"\n"
        "\n"
        "app Http\n"
        "app = app.mount(health::routes()).fallback(serveUi)\n"
        "\n"
        "match app.listen(PORT):\n"
        "    case fail(e):\n"
        "        io::err(e.chars())\n"
        "        return 1\n"
        "    case pending():\n"
        "        return 1\n"
        "return 0\n"
    );
    write_tree(fmt("%s/tests/_.ura", name),
        "use \"@/core\"\n"
        "use \"@/test\"\n"
        "\n"
        "test::same(\"health\", \"ok\", \"ok\")\n"
        "return test::finish()\n"
    );
    write_tree(fmt("%s/Makefile", name),
        ".PHONY: backend run test clean\n"
        "\n"
        "PORT ?= 8080\n"
        "URL  := http://127.0.0.1:$(PORT)\n"
        "\n"
        "backend:\n"
        "\tura app.ura -o app\n"
        "\n"
        "run: backend\n"
        "\t@echo \"open  $(URL)\"\n"
        "\t@echo \"docs  $(URL)/docs\"\n"
        "\t./app\n"
        "\n"
        "test: backend\n"
        "\tura tests\n"
        "\t./check\n"
        "\n"
        "clean:\n"
        "\trm -f app check\n"
    );
    char *pkg = folder_name(strcmp2(name, ".") ? getcwd2() : name);
    write_tree(fmt("%s/README.md", name), fmt(
        "# %s\n"
        "\n"
        "HTTP backend.\n"
        "\n"
        "```\n"
        "app.ura\n"
        "settings/\n"
        "shared/\n"
        "modules/health/\n"
        "```\n"
        "\n"
        "```\n"
        "ura install\n"
        "make run\n"
        "```\n"
        "\n"
        "`GET /api/health` and `/docs`.\n",
        pkg
    ));
    write_tree(fmt("%s/.gitignore", name), "@/\napp\ncheck\n*.ll\n*.o\n");

    char *cwd = getcwd2();
    if (chdir(name) != 0) {
        assert_error_at(NULL, 0, 0, fmt("can't enter '%s'", name), NULL);
        return;
    }
    write_lock("core", "dep core");
    write_lock("http", "dep http");
    write_lock("json", "dep json");
    write_lock("orm", "dep orm");
    write_lock("test", "dep test");
    chdir(cwd);
    if (flags & INIT_AGENT)
        prepare_agent(name);

    char *folder = strcmp2(name, ".") ? "." : name;
    char *enter = "";
    if (!strcmp2(name, "."))
        enter = fmt("  cd %-26s enter the project\n", name);
    phelp(fmt(
        "backend ready\n"
        "  %s/                          app.ura + modules/health\n"
        "\n"
        "next\n"
        "%s"
        "  ura install                   get packages, link ./@/\n"
        "  ura app.ura -o app            compile the server\n"
        "  ./app                         listen on 8080\n"
        "  /api/health                   health route\n"
        "  /docs                         route docs\n",
        folder,
        enter
    ));
}

//     ura init [name]            main.ura  tests/_.ura  ura.lock (core, test)
//     ura init --dep [name]      _.ura     tests/_.ura  ura.lock (empty)
//     ura init --backend [name]  app.ura + modules/health
//     ura init --agent [name]    copy agent guides; existing project: refresh
//
//     entry already there     stop     --agent     refresh
void ura_init(char *name, int flags) {
    if (flags & INIT_BACKEND) {
        if (flags & INIT_DEP) {
            assert_error_at(NULL, 0, 0, "use --backend or --dep", "pick one project kind");
            return;
        }
        ura_init_backend(name, flags);
        return;
    }
    if (name == NULL || name[0] == 0)
        name = ".";
    char *entry = (flags & INIT_DEP) ? "_.ura" : "main.ura";
    char *entry_path = fmt("%s/%s", name, entry);
    char *tests_path = fmt("%s/tests/_.ura", name);
    bool has_entry = access(entry_path, F_OK) == 0;
    bool has_lib = access(fmt("%s/_.ura", name), F_OK) == 0;
    bool has_app = access(fmt("%s/main.ura", name), F_OK) == 0;
    bool has_tests = access(tests_path, F_OK) == 0;
    if ((flags & INIT_AGENT) && (has_lib || has_app)) {
        prepare_agent(name);
        phelp(fmt(
            "agent ready\n"
            "  %s/AGENTS.md                   copied from uranest/agent\n"
            "  LANGUAGE.md PACKAGES.md        the rest of those guides\n"
            "  CLI.md STYLE.md\n"
            "\n"
            "next\n"
            "  read AGENTS.md                 language rules for the agent\n"
            "  ura install                    refresh the guides with the package\n",
            strcmp2(name, ".") ? "." : name
        ));
        return;
    }
    if (has_entry) {
        assert_error_at(NULL, 0, 0, fmt("'%s' already exists", entry_path), "pick an empty folder");
        return;
    }
    mkdir2(name);
    mkdir2(fmt("%s/tests", name));
    if (!has_tests) {
        write_file(tests_path,
            "use \"@/core\"\n"
            "use \"@/test\"\n"
            "\n"
            "test::same(\"hello\", \"ura\", \"ura\")\n"
            "return test::finish()\n"
        );
    }

    if (flags & INIT_DEP) {
        char *pkg = folder_name(strcmp2(name, ".") ? getcwd2() : name);
        write_file(entry_path, fmt("// %s\n", pkg));
        write_file(fmt("%s/README.md", name), fmt(
            "# %s\n"
            "\n"
            "```ura\n"
            "use \"@/%s\"\n"
            "```\n",
            pkg, pkg
        ));
        write_file(fmt("%s/.gitignore", name), "@/\ncheck\n");
        write_file(fmt("%s/ura.lock", name), "");
        if (flags & INIT_AGENT)
            prepare_agent(name);

        char *folder = strcmp2(name, ".") ? "." : name;
        char *enter = "";
        if (!strcmp2(name, "."))
            enter = fmt("  cd %-26s enter the library\n", name);
        phelp(fmt(
            "library ready\n"
            "  %s/                          _.ura + tests/_.ura + ura.lock\n"
            "\n"
            "next\n"
            "%s"
            "  ura install core              add a package when you need one\n"
            "  ura install test              checks for ura tests\n"
            "  ura tests                     compile tests/_.ura\n"
            "  use \"@/%s\"                    load this library\n",
            folder,
            enter,
            pkg
        ));
        return;
    }

    char *main_path = entry_path;
    //     hello from Amestris     String Array for Maybe $"..." io::
    char *sample =
        "use \"@/core\"\n"
        "\n"
        "fn alchemist() String:\n"
        "    key String = \"USER\"\n"
        "    @if os(\"windows\"):\n"
        "        key = \"USERNAME\"\n"
        "    @end\n"
        "    who String = env::get(key) ? \"stranger\"\n"
        "    return who\n"
        "\n"
        "fn main() i32:\n"
        "    who String = alchemist()\n"
        "    sins Array<String> = [\"Lust\", \"Gluttony\", \"Envy\", \"Greed\", \"Wrath\", \"Sloth\", \"Pride\"]\n"
        "\n"
        "    io::out($\"hello, {io::cyan}{who}{io::reset}\\n\")\n"
        "    io::out($\"{io::dim}equivalent exchange: a road through Amestris.{io::reset}\\n\")\n"
        "    io::out($\"\\n{io::bold}{io::mag}the Homunculi:{io::reset}\\n\")\n"
        "    for name in sins:\n"
        "        io::out($\"  {io::dim}·{io::reset} {io::yellow}{name}{io::reset}\\n\")\n"
        "\n"
        "    n i32 = Maybe<i32>::some(sins.size) ? 0\n"
        "    io::out($\"\\n{io::green}{n}{io::reset} names wait beyond the Gate.\\n\")\n"
        "    return 0\n";
    write_file(main_path, sample);

    char *readme = fmt(
        "# %s\n"
        "\n"
        "A small transmutation — `Array`, `for`, `Maybe`, `$\"...\"`, `io::` colors.\n"
        "\n"
        "```\n"
        "ura install\n"
        "ura main.ura\n"
        "./main\n"
        "```\n",
        strcmp2(name, ".") ? "ura" : name
    );
    write_file(fmt("%s/README.md", name), readme);
    write_file(fmt("%s/.gitignore", name), "@/\nmain\ncheck\n*.ll\n*.o\n");

    char *cwd = getcwd2();
    if (chdir(name) != 0) {
        assert_error_at(NULL, 0, 0, fmt("can't enter '%s'", name), NULL);
        return;
    }
    //     ura.lock     dep core
    //     ura install  reads the newest tag and fills the version
    write_lock("core", "dep core");
    write_lock("test", "dep test");
    chdir(cwd);
    if (flags & INIT_AGENT)
        prepare_agent(name);

    char *folder = strcmp2(name, ".") ? "." : name;
    char *enter = "";
    if (!strcmp2(name, "."))
        enter = fmt("  cd %-26s enter the project\n", name);
    phelp(fmt(
        "project ready\n"
        "  %s/                          main.ura + tests/_.ura + ura.lock\n"
        "\n"
        "next\n"
        "%s"
        "  ura install                   get packages, link ./@/\n"
        "  ura init --agent              add AI guides when an agent writes the code\n"
        "  ura main.ura                  makes ./main from main.ura\n"
        "  ura tests                     compile tests/_.ura to ./check\n"
        "  ./main                        run it\n",
        folder,
        enter
    ));
}

//     core 0.0.1 https://... abc
//     words  [0]  [1]   [2]      [3]
//     missing field              ""
void lock_words(char *line, char *words[4]) {
    words[0] = words[1] = words[2] = words[3] = "";
    for (int k = 0; k < 4 && line[0]; k++) {
        int size = strcspn(line, " ");
        words[k] = fmt("%.*s", size, line);
        line += size;
        if (line[0] == ' ')
            line++;
    }
}

//     core/ura.lock     fetched, not copied onto the app lock
//     parsed            this process already walked it
void ura_install_deps(char *dir) {
    ucgFile *lock = open_file(fmt("%s/ura.lock", dir));
    if (lock == NULL || (lock->flags & FILE_PARSED))
        return;
    lock->flags |= FILE_PARSED;
    char *at = lock->buff;
    while (at[0]) {
        int size = strcspn(at, "\n");
        bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
        if (is_dep) {
            char *words[4];
            lock_words(fmt("%.*s", size - 4, at + 4), words);
            ura_install_ex(words[0], words[2][0] ? words[2] : NULL, words[1][0] ? words[1] : NULL, false);
        }
        at += size;
        if (at[0])
            at++;
    }
}

//     ura install                         every package in ura.lock
//     ura install core [url] [version]    clone, add lock line
//     ura remove core                     drop lock line, folder stays
//     ura list                            print ura.lock
//     ura update [core]                   newest safe tag, install
void ura_deps(char *cmd, char **args, int count) {
    char *name = NULL;
    char *url = NULL;
    char *version = NULL;
    // clang-format off
    if (count > 0) name = args[0];
    if (count > 1) url = args[1];
    if (count > 2) version = args[2];
    // clang-format on
    int flags = 0;
    if (strcmp2(cmd, "install"))
        flags |= DEP_INSTALL;
    if (strcmp2(cmd, "update"))
        flags |= DEP_UPDATE;
    if (strcmp2(cmd, "list"))
        flags |= DEP_LIST;
    if (strcmp2(cmd, "remove"))
        flags |= DEP_REMOVE;

    //     ura install     every line of ura.lock here
    if ((flags & DEP_INSTALL) && name == NULL) {
        if (access("ura.lock", F_OK) != 0) {
            assert_error_at(NULL, 0, 0, "no ura.lock here", "ura init   or   ura install core");
            return;
        }
        read_lock("ura.lock");
        if (ura.locks_count == 0) {
            phelp(
                "no packages\n"
                "\n"
                "next\n"
                "  ura install core              add a package\n"
            );
            return;
        }
        phelp("packages\n");
        for (int i = 0; i < ura.locks_count; i++) {
            char *line = ura.locks[i] + strlen("dep ");
            char *words[4];
            lock_words(line, words);
            ura_install_ex(words[0], words[2][0] ? words[2] : NULL, words[1][0] ? words[1] : NULL, true);
        }
        ura_link_project_deps(".");
        sync_agent_guide_here();
        if (access("main.ura", F_OK) == 0)
            phelp(
                "\n"
                "next\n"
                "  ura main.ura                  makes ./main from main.ura\n"
                "  ./main                        run it\n"
            );
        else if (access("app.ura", F_OK) == 0)
            phelp(
                "\n"
                "next\n"
                "  ura app.ura -o app            compile the server\n"
                "  ./app                         listen on 8080\n"
            );
        else if (access("backend/app.ura", F_OK) == 0)
            phelp(
                "\n"
                "next\n"
                "  ura backend/app.ura -o app    compile the server\n"
                "  ./app                         listen on 8080\n"
            );
        else
            phelp(fmt(
                "\n"
                "next\n"
                "  use \"@/%s\"                    load this library\n",
                folder_name(getcwd2())
            ));
        return;
    }
    if ((flags & DEP_REMOVE) && name == NULL) {
        assert_error_at(NULL, 0, 0, "expected a name", "ura remove core");
        return;
    }
    if (flags & DEP_INSTALL) {
        ura_install(name, url, version);
        ura_link_project_deps(".");
        sync_agent_guide_here();
        return;
    }
    if (flags & DEP_REMOVE) {
        write_lock(name, NULL);
        //     @/core  ->  ~/.ura/deps/core@0.0.1     unlink
        //     @/core/   real folder                  leave it
        ura_unlink_symlink(fmt("@/%s", name));
        fprint(stdout, "removed %s\n", name);
        return;
    }

    read_lock("ura.lock");
    for (int i = 0; i < ura.locks_count; i++) {
        char *line = ura.locks[i] + strlen("dep ");
        if (flags & DEP_LIST) {
            fprint(stdout, "%s\n", line);
            continue;
        }
        char *words[4];
        lock_words(line, words);
        bool is_other = name && !strcmp2(name, words[0]);
        if (is_other)
            continue;
        char *dir = fmt("%s/.ura/deps/%s@%s", home2(), words[0], words[1]);
        system(shell_cmd(fmt("git -C '%s' fetch -q --tags 2>/dev/null", dir)));
        char *tag = newest_tag(dir, words[1]);
        bool is_newer = tag[0] && !strcmp2(tag, words[1]);
        if (!is_newer) {
            fprint(stdout, "%s %s is up to date\n", words[0], words[1]);
            continue;
        }
        ura_install(words[0], words[2], tag);
    }
    if (flags & DEP_UPDATE) {
        ura_link_project_deps(".");
        sync_agent_guide_here();
    }
}

//     ura upgrade     latest GitHub release replaces this binary
void ura_upgrade(void) {
    char *self = ura_self_path();
    if (self == NULL) {
        assert_error_at(NULL, 0, 0, "can't find this ura binary", "ura -version");
        return;
    }

    char *url = getenv("URA_RELEASE_URL");
    if (url == NULL || url[0] == 0)
        url = fmt("https://github.com/uranest/ura/releases/latest/download/%s", ura_release_asset());

    char *tmp = fmt("%s.upgrade%s", self, EXE_EXTENSION);
    fprint(stdout, "downloading %s\n", url);
    if (system(shell_cmd(fmt("curl -fsSL -o '%s' '%s'", tmp, url))) != 0) {
        remove(tmp);
        assert_error_at(NULL, 0, 0, "can't download the latest ura", "curl -fsSL https://uranest.github.io/website/install.sh | sh");
        return;
    }
    chmod(tmp, 0755);
    if (system(shell_cmd(fmt("'%s' -version", tmp))) != 0) {
        char *prefix = dirname2(dirname2(self));
        remove(tmp);
        fprint(stdout, "release binary did not run, falling back to the website installer\n");
        if (system(installer_command(prefix)) != 0) {
            assert_error_at(NULL, 0, 0, "can't upgrade ura", "curl -fsSL https://uranest.github.io/website/install.sh | sh");
            return;
        }
        return;
    }

    if (!replace_file(tmp, self)) {
        assert_error_at(NULL, 0, 0, fmt("can't replace %s", self), "check write permission on that path");
        return;
    }

    fprint(stdout, "upgraded %s\n", self);
    system(shell_cmd(fmt("'%s' -version", self)));
}

//     hello/src/main.ura     use "@/core"
//     hello/src/@/core/_.ura
//     hello/@/core/_.ura     walk up until found
char *ura_find_at(char *from, char *folder) {
    char *dir = from;
    while (true) {
        char *path = fmt("%s/@/%s/_.ura", dir, folder);
        if (access(path, F_OK) == 0)
            return path;
        path = fmt("%s/@/%s.ura", dir, folder);
        if (access(path, F_OK) == 0)
            return path;
        char *up = dirname2(dir);
        if (strcmp2(up, dir))
            return NULL;
        dir = up;
    }
}

bool ura_use_path(char *name) {
    ucgFile *prev = ura.file;
    int line = ura.line;
    int space = ura.space;
    int first = ura.tokens_count;
    char *path = fmt("%s/%s.ura", dirname2(prev->path), name);
    if (access(path, F_OK) != 0)
        path = fmt("%s/%s/_.ura", dirname2(prev->path), name);
    if (strncmp2(name, "@/", 2)) {
        char *folder = name + 2;
        char *local = ura_find_at(dirname2(prev->path), folder);
        if (local)
            path = local;
        else {
            char *version = find_lock(folder);
            if (version)
                folder = fmt("%s@%s", name + 2, version);
            path = fmt("%s/.ura/deps/%s/_.ura", home2(), folder);
            if (access(path, F_OK) != 0)
                path = fmt("%s/.ura/deps/%s/%s.ura", home2(), folder, name + 2);
        }
    }
    ura.last_use_path = path;
    bool ok = ura_use_file(path);
    for (int i = first; i < ura.tokens_count; i++)
        ura.tokens[i]->space += space;
    ura.file = prev;
    ura.line = line;
    ura.space = space;
    return ok;
}

//     USE "./math"   fn add(): ...     ->     fn add(): ...
//     use inside the pasted file       pasted too
//     missing file                     error, use line dropped
void ura_paste(void) {
    int i = 0;
    while (i < ura.tokens_count) {
        bool is_use = ura.tokens[i]->type == USE;
        bool has_next = i + 1 < ura.tokens_count;
        bool is_path = is_use && has_next && ura.tokens[i + 1]->type == STRING_VALUE;
        if (!is_path) {
            i++;
            continue;
        }
        Token *token = ura.tokens[i];
        Token *path = ura.tokens[i + 1];
        int first = ura.tokens_count;
        ura.file = token->file;
        ura.line = token->line;
        ura.space = token->space;
        bool ok = ura_use_path(path->string);
        if (!ok) {
            char *text = path->string;
            char *fix = NULL;
            if (strncmp2(text, "@/", 2))
                fix = fmt("install it first, like: ura install %s", text + 2);
            assert_error(path, fmt("can't find '%s'", text), fix);
        }
        //     use "@/orm"     Table from orm is visible in this file
        if (ok) {
            char *pkg = path->string;
            if (strncmp2(pkg, "@/", 2))
                pkg = pkg + 2;
            append(ura.use_files, token->file);
            append(ura.use_pkgs, pkg);
            append(ura.use_paths, ura.last_use_path);
        }
        int count = ura.tokens_count - first;
        Token **items = NULL;
        if (count)
            items = arena_alloc(count, sizeof(Token *));
        for (int k = 0; k < count; k++)
            items[k] = ura.tokens[first + k];
        ura.tokens_count = first;
        replace_tokens(i, i + 2, items, count);
    }
}

// PARSER
Node *new_node(Token *token) {
    Node *new = arena_alloc(1, sizeof(Node));
    new->token = token;
    return new;
}

Token *peek(int pos) {
    assert(ura.exe_pos + pos < ura.tokens_count);
    return ura.tokens[ura.exe_pos + pos];
}

Token *next(void) {
    Token *token = peek(0);
    if (token->type != LAST)
        ura.exe_pos++;
    return token;
}

bool inside(int space) {
    return peek(0)->space > space;
}

bool expect(Type type, char *msg, char *fix) {
    if (peek(0)->type == type) {
        next();
        return true;
    }
    Token *prev = ura.tokens[ura.exe_pos - 1];
    Token *at = prev;
    if (peek(0)->line == prev->line)
        at = peek(0);

    char *buff = prev->file->buff;
    int s = prev->s;
    while (true) {
        bool cond0 = s > 0 && buff[s - 1] != '\n';
        if (!cond0) break;
        s--;
    }
    s += strspn(buff + s, " ");
    int e1 = prev->e;
    int e2 = e1 + strcspn(buff + e1, "\n");

    char *help = fmt("use %.*s%s%.*s", e1 - s, buff + s, fix, e2 - e1, buff + e1);
    return assert_error(at, msg, help);
}

//     p Point      Point is a type     declaration
//     p x          two names           error
//     mark runs before parse, even above the struct
void find_types(void) {
    Token **tokens = ura.tokens;
    for (int i = 0; i + 1 < ura.tokens_count; i++) {
        //     type Name =     type is a word here
        //     fn f(type i32)  param name type is still ok
        bool is_alias = tokens[i]->type == ID && strcmp2(tokens[i]->name, "type");
        is_alias = is_alias && i + 2 < ura.tokens_count && tokens[i + 2]->type == ASSIGN;
        bool is_decl = includes(tokens[i]->type, STRUCT, ENUM, SPEC, TYPE_ALIAS, NULL);
        bool cond0 = (is_decl || is_alias) && tokens[i + 1]->type == ID;
        if (!cond0)
            continue;
        char *name = tokens[i + 1]->name;
        for (int j = 0; j < ura.tokens_count; j++) {
            bool is_name = tokens[j]->type == ID && strcmp2(tokens[j]->name, name);
            if (is_name)
                tokens[j]->flags |= TOKEN_TYPE;
        }
    }
}

int find_type_from(int start) {
    int at = start;
    while (true) {
        bool cond0 = peek(at)->type == ID && peek(at + 1)->type == DOUBLE_DOTS;
        if (!cond0) break;
        at += 2;
    }
    if ((peek(at)->flags & TOKEN_TYPE))
        return at;
    return -1;
}

int find_type_at(void) {
    return find_type_from(0);
}

//     x Foo          fn f(a Foo)          fn f() Foo:
//     Foo unknown     "unknown type 'Foo'"
Node *parse_decl_type(void) {
    Node *type = parse_type();
    Token *prev = ura.tokens[ura.exe_pos - 1];
    bool is_name = peek(0)->type == ID && peek(1)->type != DOUBLE_DOTS;
    bool cond0 = type == NULL && is_name && peek(0)->line == prev->line;
    if (cond0)
        type = new_node(copy_token(next(), STRUCT));
    return type;
}

//     fn(i32, i32) i32
//         children    i32, i32
//         data_type   i32
Node *parse_fn_type(Token *token) {
    token->type = FN_TYPE;
    token->flags |= TOKEN_TYPE;
    token->name = "fn";
    Node *node = new_node(token);
    next(); // (
    while (!includes(peek(0)->type, RPARENT, LAST, NULL)) {
        Node *param = parse_type();
        if (param == NULL)
            break;
        append(node->children, param);
        if (peek(0)->type != COMA)
            break;
        next();
    }
    expect(RPARENT, "expected ')' after fn parameter types", ")");
    node->data_type = parse_type();
    if (node->data_type == NULL)
        node->data_type = new_type(VOID, 0, false);
    return node;
}

Node *parse_type(void) {
    //     fn(i32) i32     type, not a fn declaration
    if (peek(0)->type == FN_DEC && peek(1)->type == LPARENT)
        return parse_fn_type(next());
    //     {name String, age i32}     unnamed struct
    if (peek(0)->type == LCBRACK)
        return parse_unnamed_type();
    //     (&Node)[]     array of refs
    //     &Node[]       ref to Node[]
    //     (a + b)       group, not a type     rewind
    if (peek(0)->type == LPARENT) {
        int at = ura.exe_pos;
        next();
        Node *type = parse_type();
        bool closed = type && peek(0)->type == RPARENT;
        if (!closed) {
            ura.exe_pos = at;
            return NULL;
        }
        next();
        while (true) {
            bool cond5 = peek(0)->type == LBRACK && peek(1)->type == RBRACK;
            if (!cond5) break;
            Node *array = new_type(ARRAY, 0, false);
            array->token->s = next()->s;
            array->token->e = next()->e;
            array->data_type = type;
            type = array;
        }
        return type;
    }
    //     &i32            ref
    //     &&i32           ref to a ref
    //     & &i32          ref to a ref
    //     &cstd::pollfd   skip the module path, then the type
    bool next_is_type = find_type_from(1) >= 0;
    bool is_and = peek(0)->type == AND && next_is_type;
    bool is_one = peek(0)->type == REF && next_is_type;
    bool is_two = peek(0)->type == REF && peek(1)->type == REF;
    bool is_error = is_and || is_two;
    if (is_error) {
        Token *bad = next();
        Token *end = bad;
        if (is_two)
            end = next();
        Node *ref = new_type(REF, 0, false);
        ref->token->file = bad->file;
        ref->token->s = bad->s;
        ref->token->e = end->e;
        assert_error(ref->token, "a ref can't point to a ref", "write one &: &i32");
        ref->data_type = parse_type();
        return ref;
    }
    if (is_one) {
        Node *ref = new_type(REF, 0, false);
        Token *amp = next();
        ref->token->s = amp->s;
        ref->token->e = amp->e;
        ref->data_type = parse_type();
        return ref;
    }
    int at = find_type_at();
    if (at < 0)
        return NULL;
    Node *type = new_node(peek(at));
    for (int i = 0; i < at; i += 2) {
        append(type->children, new_node(next()));
        next();
    }
    next();
    //     peek name, maybe step back, read it again
    if (type->token->type == ID)
        type->token = copy_token(type->token, STRUCT);
    while (true) {
        bool cond0 = peek(0)->type == LBRACK && peek(1)->type == RBRACK;
        if (!cond0) break;
        Node *array = new_type(ARRAY, 0, false);
        array->token->s = next()->s;
        array->token->e = next()->e;
        array->data_type = type;
        type = array;
    }
    return type;
}

void parse_params(Node *node) {
    while (peek(0)->type == ID) {
        Token *name = next();
        name->type = PARAM;
        Node *param = new_node(name);
        param->data_type = parse_decl_type();
        if (param->data_type == NULL)
            assert_error(name, fmt("expected a type after '%s'", name->name), NULL);
        append(node->params, param);
        if (peek(0)->type != COMA)
            break;
        next();
    }
    if (peek(0)->type == VARIADIC) {
        Token *dots = next();
        node->token->flags |= TOKEN_VARG;
        //     f(..., a i32)     rest can't be named after ...
        if (peek(0)->type != RPARENT) {
            char *msg = "'...' must be the last parameter";
            assert_error(dots, msg, "move it to the end");
            while (!includes(peek(0)->type, RPARENT, LAST, NULL))
                next();
        }
        bool is_fn = node->token->type == FN_DEC;
        if (is_fn)
            assert_error(dots, "a Ura fn packs extras with '...args'", "write proto for C '...'");
    }
}

Node *parse_items(Node *node, Type close, char *msg, char *fix) {
    bool is_call = node->token->type == FN_CALL;
    while (!includes(peek(0)->type, close, LAST, NULL)) {
        append(node->children, parse_expr(0));
        if (peek(0)->type != COMA)
            break;
        Token *comma = next();
        bool cond0 = is_call && peek(0)->type == close;
        if (cond0)
            assert_error(comma, "expected an argument after ','", "remove the ','");
    }
    expect(close, msg, fix);
    return node;
}

//     {x: 1, y: 2}  ->  STRUCT_VALUE
//                         ├── ATTR x   left: 1
//                         └── ATTR y   left: 2
//
//     {x = 1, y = 2}     same
//     {name, age}        unpack, ATTR with no value
//     no type here       set_literal_type fills it
Node *parse_struct_value(Node *node) {
    node->token->type = STRUCT_VALUE;
    while (peek(0)->type == ID) {
        Node *attr = new_node(next());
        attr->token->type = ATTR;
        Token *sep = peek(0);
        bool is_sep = includes(sep->type, DOTS, ASSIGN, NULL);
        bool is_bare = includes(sep->type, COMA, RCBRACK, NULL);
        if (!is_bare) {
            if (!is_sep)
                expect(DOTS, "expected ':' or '=' after the attribute name", ":");
            if (is_sep)
                next();
            bool has_value = !includes(peek(0)->type, COMA, RCBRACK, LAST, NULL);
            if (has_value)
                attr->left = parse_expr(0);
        }
        append(node->children, attr);
        if (peek(0)->type != COMA)
            break;
        next();
    }
    expect(RCBRACK, "expected '}' to close the struct value", "}");
    return node;
}

char *type_sig(Node *type) {
    if (type == NULL)
        return "?";
    Token *token = type->token;
    if (token->type == REF)
        return fmt("&%s", type_sig(type->data_type));
    if (token->type == ARRAY)
        return fmt("%s[]", type_sig(type->data_type));
    if (token->type == FN_TYPE) {
        char *text = "fn(";
        for (int i = 0; i < type->children_count; i++) {
            if (i)
                text = fmt("%s, ", text);
            text = fmt("%s%s", text, type_sig(type->children[i]));
        }
        text = fmt("%s)", text);
        if (type->data_type && type->data_type->token->type != VOID)
            text = fmt("%s %s", text, type_sig(type->data_type));
        return text;
    }
    if (token->name)
        return token->name;
    if (token->type == VOID)
        return "void";
    bool is_bool = token->type == INT && token->bits == 1 && (token->flags & TOKEN_UINT);
    if (is_bool)
        return "bool";
    if (token->type == FLOAT)
        return fmt("f%d", token->bits);
    if (token->type == INT)
        return fmt("%c%d", type_char(token), token->bits);
    return fmt("%d", token->bits);
}

char *unnamed_sig(Node *decl) {
    char *sig = "{";
    for (int i = 0; i < decl->children_count; i++) {
        Node *field = decl->children[i];
        if (i)
            sig = fmt("%s, ", sig);
        sig = fmt("%s%s %s", sig, field->token->name, type_sig(field->data_type));
    }
    return fmt("%s}", sig);
}

//     {name String, age i32}     one type, unnamed0 unnamed1 ...
Node *intern_unnamed(Node *decl) {
    char *sig = unnamed_sig(decl);
    int count = 0;
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *child = ura.tree->children[i];
        bool is_struct = child->token->type == STRUCT;
        bool is_same = is_struct && child->token->string && strcmp2(child->token->string, sig);
        if (is_same)
            return child;
        bool is_unnamed = is_struct && child->token->name && strncmp(child->token->name, "unnamed", 7) == 0;
        if (is_unnamed)
            count++;
    }
    decl->token->name = fmt("unnamed%d", count);
    decl->token->string = sig;
    if (decl->children_count)
        assert_attrs(decl);
    append(ura.tree->children, decl);
    return decl;
}

Node *parse_unnamed_type(void) {
    Token *open = next();
    Node *decl = new_node(copy_token(open, STRUCT));
    while (peek(0)->type == ID) {
        Token *name = next();
        name->type = DECLARE;
        Node *field = new_node(name);
        field->data_type = parse_decl_type();
        if (field->data_type == NULL)
            assert_error(name, fmt("expected a type after '%s'", name->name), NULL);
        append(decl->children, field);
        if (peek(0)->type != COMA)
            break;
        next();
    }
    expect(RCBRACK, "expected '}' to close the unnamed struct type", "}");
    Node *found = intern_unnamed(decl);
    Node *type = new_node(copy_token(found->token, STRUCT));
    type->token->flags |= TOKEN_TYPE;
    type->declared = found;
    while (true) {
        bool is_array = peek(0)->type == LBRACK && peek(1)->type == RBRACK;
        if (!is_array)
            break;
        Node *array = new_type(ARRAY, 0, false);
        array->token->s = next()->s;
        array->token->e = next()->e;
        array->data_type = type;
        type = array;
    }
    return type;
}

//     app.get("/x", req Req) Res: body
//         last DECLARE     handler param
//         fn value         last arg
//
//     bar()
//     fn () i32:           next declaration, not a handler
Node *parse_call(Node *node) {
    node->token->type = FN_CALL;
    next();
    parse_items(node, RPARENT, "expected ')' after the arguments", ")");
    int save = ura.exe_pos;
    Token *close = ura.tokens[save - 1];
    //     get(...) Res:     handler
    //     get(...)
    //     Res:              new declaration
    bool same_line = peek(0)->line == close->line;
    if (!same_line)
        return node;
    Node *ret = parse_type();
    bool is_handler = ret && peek(0)->type == DOTS && peek(0)->line == close->line;
    if (!is_handler) {
        ura.exe_pos = save;
        return node;
    }
    next(); // :
    Node *last = NULL;
    if (node->children_count)
        last = node->children[node->children_count - 1];
    bool is_param = last && last->token->type == DECLARE;
    if (!is_param) {
        assert_error(node->token, "expected a parameter before ')' for the handler",
            "app.get(\"/x\", req Req) Res:");
        return node;
    }
    Token *tok = copy_token(node->token, FN_DEC);
    tok->name = "handler";
    tok->space = node->token->space;
    Node *fn = new_node(tok);
    if (ret->token->type != VOID)
        fn->ret_type = ret;
    last->token->type = PARAM;
    append(fn->params, last);
    node->children_count--;
    while (inside(tok->space))
        append(fn->children, parse_expr(0));
    append(node->children, fn);
    return node;
}

Node *parse_fn(Node *node) {
    Token *token = node->token;
    if (peek(0)->type == ID)
        token->name = next()->name;
    if (token->name == NULL) {
        assert_error(token, "expected a name after 'fn'", "use fn name() i32:");
        token->name = "?";
    }
    if (expect(LPARENT, "expected '(' after the function name", "()")) {
        parse_params(node);
        expect(RPARENT, "expected ')' after the parameters", ")");
    }
    node->ret_type = parse_decl_type();
    //     fn f() void:     same as fn f():     ret_type NULL
    Node *ret = node->ret_type;
    bool is_void = ret && ret->token->type == VOID;
    if (is_void)
        node->ret_type = NULL;
    if (token->type == PROTO)
        return node;
    expect(DOTS, "expected ':' after the function header", ":");
    while (inside(token->space))
        append(node->children, parse_expr(0));
    return node;
}

Node *parse_for(Node *node) {
    Token *token = node->token;
    Token *name = copy_token(token, DECLARE);
    name->name = "x";
    bool is_name = peek(0)->type == ID;
    if (!is_name)
        expect(ID, "expected a name after 'for'", " x");
    if (is_name) {
        name = next();
        name->type = DECLARE;
    }
    append(node->children, new_node(name));
    expect(IN, "expected 'in' after the loop name", " in");
    node->left = parse_expr(0);
    expect(DOTS, "expected ':' after the for line", ":");
    while (inside(token->space))
        append(node->children, parse_expr(0));
    return node;
}

Node *parse_operator(Node *node) {
    Token *token = node->token;
    token->type = FN_DEC;
    token->name = "operator";
    Token *symbol = peek(0);
    Type type = symbol->type;
    //     a & b     bit and, same as parse_expr
    if (type == REF)
        type = BAND;
    bool cond0 = type == ID && strcmp2(symbol->name, "clean");
    if (cond0)
        type = CLEAN;
    bool is_binary = precedence[type] > 1 && precedence[type] < precedence[CAST];
    bool is_logic = includes(type, AND, OR, COALESCE, NULL);
    bool is_word = includes(type, IN, CLEAN, NULL);
    bool is_op = (is_binary && !is_logic) || base_op[type] || is_word;
    is_op = is_op || type == ASSIGN;
    is_op = is_op || type == FORMAT;
    bool is_index = type == LBRACK && peek(1)->type == RBRACK;
    bool is_index_set = is_index && peek(2)->type == ASSIGN;
    is_op = is_op || is_index;
    if (!is_op) {
        char *fix = "write one, like: operator + (left &Vec, right &Vec) Vec:";
        assert_error(token, "expected an operator after 'operator'", fix);
        return parse_fn(node);
    }
    Token *last = next();
    if (is_index)
        last = next();
    if (is_index_set)
        last = next();
    char *buff = symbol->file->buff;
    char *dot = "";
    if (is_word)
        dot = ".";
    token->name = fmt("operator%s%.*s", dot, last->e - symbol->s, buff + symbol->s);
    return parse_fn(node);
}

Node *parse_scope(Node *node, char *kind) {
    Token *token = node->token;
    if (peek(0)->type == ID)
        token->name = next()->name;
    if (token->name == NULL) {
        char *msg = fmt("expected a %s name after '%s'", kind, kind);
        assert_error(token, msg, fmt("use %s Name:", kind));
        token->name = "?";
    }
    expect(DOTS, fmt("expected ':' after the %s name", kind), ":");
    while (inside(token->space))
        append(node->children, parse_expr(0));
    return node;
}

Node *parse_enum(Node *node) {
    Token *token = node->token;
    if (peek(0)->type == ID)
        token->name = next()->name;
    expect(DOTS, "expected ':' after the enum name", ":");
    int value = 0;
    while (true) {
        Token *name = peek(0);
        bool is_near = name->line == token->line || inside(token->space);
        bool cond0 = name->type != ID || !is_near;
        if (cond0)
            break;
        Node *variant = new_node(next());
        if (peek(0)->type == ASSIGN) {
            next();
            variant->left = parse_prime();
            if (variant->left->token->type == INT)
                value = atoi(variant->left->token->num);
        }
        name->index = value++;
        append(node->children, variant);
        if (peek(0)->type == COMA)
            next();
    }
    //     enum Flag:
    //         fn has(bits i32) bool:     method under Flag
    while (inside(token->space))
        append(node->children, parse_expr(0));
    return node;
}

//     spec Shape:                      SPEC Shape
//         circle(radius f32)    ->     ├── CASE circle   params: radius f32
//         rect(w f32, h f32)           ├── CASE rect     params: w f32, h f32
//         empty()                      └── CASE empty
//
//     empty()     () even with no data
//     tag         0, 1, 2  like enum names
Node *parse_spec(Node *node) {
    Token *token = node->token;
    if (peek(0)->type == ID)
        token->name = next()->name;
    expect(DOTS, "expected ':' after the spec name", ":");
    int tag = 0;
    while (true) {
        Token *name = peek(0);
        bool inside_spec = inside(token->space);
        bool is_op = inside_spec && name->type == OPERATOR;
        if (is_op) {
            char *msg = "'operator' must be declared outside the spec";
            char *fix = "move it out, like: operator == (left &%s, right &%s) bool:";
            assert_error(name, msg, fmt(fix, token->name, token->name));
            parse_prime();
            continue;
        }
        bool cond0 = name->type != ID || !inside_spec;
        if (cond0)
            break;
        Node *one = new_node(next());
        name->type = CASE;
        name->index = tag++;
        if (expect(LPARENT, "expected '(' after the case name", "()")) {
            parse_params(one);
            expect(RPARENT, "expected ')' after the case data", ")");
        }
        append(node->children, one);
    }
    return node;
}

//     type Opt = Maybe<i32>     Opt is Maybe<i32>
Node *parse_type_alias(Node *node) {
    Token *token = node->token;
    if (peek(0)->type == ID)
        token->name = next()->name;
    else
        assert_error(token, "expected a name after 'type'", "type Name = T");
    expect(ASSIGN, "expected '=' after the type name", "=");
    node->data_type = parse_type();
    if (node->data_type == NULL)
        assert_error(peek(0), "expected a type after '='", "type Name = T");
    return node;
}

bool is_operator(Token *token) {
    char *name = token->name;
    bool has_name = name != NULL;
    bool has_head = has_name && strncmp2(name, "operator", 8);
    bool has_mark = has_head && name[8] && !isalnum((unsigned char)name[8]);
    return has_mark;
}

Node *parse_struct(Node *node) {
    Token *token = node->token;
    parse_scope(node, "struct");
    assert_attrs(node);
    for (int i = 0; i < node->children_count; i++) {
        Node *method = node->children[i];
        bool is_op = method->token->type == FN_DEC && is_operator(method->token);
        if (!is_op)
            continue;
        char *name = token->name;
        char *msg = "'operator' must be declared outside the struct";
        char *fix = "move it out, like: operator + (left &%s, right &%s) %s:";
        assert_error(method->token, msg, fmt(fix, name, name, name));
    }
    return node;
}

void drop_overridden(Node *node) {
    bool is_struct = node->token->type == STRUCT;
    if (is_struct) {
        int count = 0;
        for (int i = 0; i < node->children_count; i++) {
            if (!is_overridden(node, i))
                node->children[count++] = node->children[i];
        }
        node->children_count = count;
    }
    for (int i = 0; i < node->children_count; i++)
        drop_overridden(node->children[i]);
}

//     struct Point:                       fn move(self &Point, dx i32)
//         fn move(dx i32): ...      ->
//     pub fn new()                        no self, Point::new()
void add_self(Node *node) {
    bool is_struct = node->token->type == STRUCT;
    bool is_enum = node->token->type == ENUM;
    if (is_struct || is_enum) {
        for (int i = 0; i < node->children_count; i++) {
            Node *method = node->children[i];
            bool is_fn = method->token->type == FN_DEC;
            bool is_op = is_fn && is_operator(method->token);
            bool is_pub = is_fn && (method->token->flags & TOKEN_PUB);
            bool skip = !is_fn || is_op || is_pub;
            if (skip)
                continue;
            Token *name = copy_token(method->token, PARAM);
            name->name = "self";
            //     Flag     parse as STRUCT, analyze_type turns ENUM
            Node *type = new_type(STRUCT, 0, false);
            type->token->name = node->token->name;
            Node *self = new_node(name);
            //     Flag::TOKEN_TYPE.has(bits)     self is the number
            if (is_enum)
                self->data_type = type;
            if (is_struct) {
                self->data_type = new_type(REF, 0, false);
                self->data_type->data_type = type;
            }
            append(method->params, self);
            for (int j = method->params_count - 1; j > 0; j--)
                method->params[j] = method->params[j - 1];
            method->params[0] = self;
        }
    }
    for (int i = 0; i < node->children_count; i++)
        add_self(node->children[i]);
}

//     p.move(1)     ->  move(&p, 1)
Node *add_receiver(Node *node) {
    if (node == NULL)
        return NULL;
    bool is_dot = node->token->type == DOT;
    bool is_call = is_dot && node->right && node->right->token->type == FN_CALL;
    if (is_call) {
        Node *call = node->right;
        call->token->flags |= TOKEN_METHOD;
        Node *receiver = new_node(copy_token(node->token, ADDR));
        receiver->left = add_receiver(node->left);
        receiver->token->flags |= TOKEN_METHOD;
        append(call->children, receiver);
        for (int i = call->children_count - 1; i > 0; i--)
            call->children[i] = call->children[i - 1];
        call->children[0] = receiver;
        node = call;
    }
    if (!is_call)
        node->left = add_receiver(node->left);
    node->right = add_receiver(node->right);
    for (int i = 0; i < node->children_count; i++)
        node->children[i] = add_receiver(node->children[i]);
    for (int i = 0; i < node->params_count; i++)
        node->params[i] = add_receiver(node->params[i]);
    return node;
}

//     if x > 1: y = 2              body is the rest of the line
//
//     if x > 1:                    body is the deeper lines
//         y = 2
//     elif x < 0:
//         y = 3                    if -> elif -> else   (node->next)
Node *parse_branch(Node *node) {
    Token *token = node->token;
    bool is_case = token->type == CASE;
    bool has_cond = !includes(token->type, ELSE, DEFAULT, CASE, NULL);
    //     if:     body is the deeper lines
    bool is_empty = has_cond && peek(0)->type == DOTS;
    if (is_empty) {
        char *word = fmt("%.*s", token->e - token->s, token->file->buff + token->s);
        char *fix = fmt("write it, like: %s x > 0:", word);
        assert_error(token, fmt("expected a condition after '%s'", word), fix);
    }
    if (has_cond && !is_empty)
        node->cond = parse_expr(0);
    bool cond0 = is_case && peek(0)->type == DOTS;
    if (cond0) {
        char *fix = "write the value, like: case 1:";
        assert_error(token, "expected a value after 'case'", fix);
    }
    while (true) {
        bool cond1 = is_case && peek(0)->type != DOTS;
        if (!cond1) break;
        append(node->params, parse_expr(0));
        if (peek(0)->type != COMA)
            break;
        next();
    }
    expect(DOTS, "expected ':' after the condition", ":");
    Token *dots = ura.tokens[ura.exe_pos - 1];
    while (true) {
        bool cond2 = peek(0)->line == dots->line;
        bool cond3 = !includes(peek(0)->type, ELIF, ELSE, CASE, DEFAULT, NULL);
        bool cond4 = !cond2 || !cond3;
        if (cond4)
            break;
        append(node->children, parse_expr(0));
    }
    bool is_inline = node->children_count > 0;
    while (true) {
        bool cond5 = !is_inline && inside(token->space);
        if (!cond5) break;
        append(node->children, parse_expr(0));
    }
    Token *head = peek(0);
    bool is_aligned = head->space == token->space || head->line == token->line;
    bool cond6 = includes(head->type, ELIF, ELSE, NULL) && is_aligned;
    bool cond7 = cond6 && includes(token->type, IF, ELIF, NULL);
    if (cond7)
        node->next = parse_branch(new_node(next()));
    return node;
}

//     i32 x = 1     read as  x i32 = 1     error shows the right order
Node *parse_type_first(void) {
    int at = ura.exe_pos;
    ura.exe_pos--;
    Token *first = peek(0);
    Node *type = parse_type();
    Token *name = peek(0);
    bool is_name = type && name->type == ID && name->line == first->line;
    if (!is_name) {
        ura.exe_pos = at;
        return NULL;
    }
    char *buff = first->file->buff;
    Token *last = ura.tokens[ura.exe_pos - 1];
    char *kind = fmt("%.*s", last->e - first->s, buff + first->s);
    int end = name->e + strcspn(buff + name->e, "\n");
    char *fix = fmt("%s %s%.*s", name->name, kind, end - name->e, buff + name->e);
    assert_error(first, "the type goes after the name", fix);
    next();
    name->type = DECLARE;
    Node *declare = new_node(name);
    declare->data_type = type;
    return declare;
}

//     1   x   add()   x i32 = 1   if ...   {x: 1}
//     + * ==          parse_expr
Node *parse_prime(void) {
    Token *token = next();
    Node *node = new_node(token);
    //     type Name = T     param may still be named type
    bool is_alias = token->type == ID && strcmp2(token->name, "type");
    is_alias = is_alias && peek(0)->type == ID && peek(1)->type == ASSIGN;
    if (is_alias) {
        token->type = TYPE_ALIAS;
        return parse_type_alias(node);
    }
    if ((token->flags & TOKEN_TYPE)) {
        Node *declare = parse_type_first();
        if (declare)
            return declare;
    }
    // clang-format off
    switch (token->type) {
    case INT: case FLOAT: case STRING_VALUE: case BRK: case CNT: break;
    case FN_DEC: case PROTO: return parse_fn(node);
    case OPERATOR: return parse_operator(node);
    case PUB: {
        //     pub fn new():      File::new()
        //     pub mode i32 = 1   one value for the struct
        node = parse_prime();
        Node *decl = node;
        if (node->token->type == ASSIGN)
            decl = node->left;
        bool is_fn = decl->token->type == FN_DEC;
        bool is_var = decl->token->type == DECLARE;
        if (!is_fn && !is_var) {
            char *fix = "write it like: pub fn name():   or   pub name i32";
            assert_error(token, "expected 'fn' or a variable after 'pub'", fix);
            return node;
        }
        decl->token->flags |= TOKEN_PUB;
        return node;
    }
    case STRUCT: return parse_struct(node);
    case ENUM: return parse_enum(node);
    case SPEC: return parse_spec(node);
    case TYPE_ALIAS: return parse_type_alias(node);
    case MODULE: return parse_scope(node, "mod");
    case LINK: {
        if (peek(0)->type == STRING_VALUE)
            node->token->name = next()->string;
        else
            expect(STRING_VALUE, "expected a library name after 'link'", " \"name\"");
        break;
    }
    case IF: {
        //     x = if a: 1 else: 2     if in the middle is a value
        Token *prev = ura.tokens[ura.exe_pos - 2];
        bool sameFile = prev->file == token->file;
        FLAG_PUT(node->token->flags, TOKEN_VALUE, sameFile && prev->line == token->line && prev->type != DOTS);
        return parse_branch(node);
    }
    case LOOP: case CASE: case DEFAULT: return parse_branch(node);
    case FOR: return parse_for(node);
    case MATCH: {
        Token *prev = ura.tokens[ura.exe_pos - 2];
        bool sameFile = prev->file == token->file;
        FLAG_PUT(node->token->flags, TOKEN_VALUE, sameFile && prev->line == token->line && prev->type != DOTS);
        node->left = parse_expr(0);
        expect(DOTS, "expected ':' after the value to match", ":");
        Token *dots = ura.tokens[ura.exe_pos - 1];
        while (true) {
            Token *head = peek(0);
            bool indented = inside(token->space);
            bool same = head->line == dots->line;
            bool is_branch = includes(head->type, CASE, DEFAULT, NULL);
            bool inline_case = same && is_branch;
            bool cond0 = !indented && !inline_case;
            if (cond0)
                break;
            append(node->children, parse_expr(0));
        }
        break;
    }
    case SIZEOF: case TYPEOF: {
        char *word = "sizeof";
        if (token->type == TYPEOF)
            word = "typeof";
        expect(LPARENT, fmt("expected '(' after '%s'", word), "(");
        node->right = parse_type();
        if (node->right == NULL)
            node->left = parse_expr(0);
        expect(RPARENT, "expected ')' after the type or value", ")");
        break;
    }
    case ASSERT: {
        expect(LPARENT, "expected '(' after 'assert'", "(");
        parse_items(node, RPARENT, "expected ')' after the arguments", ")");
        break;
    }
    case NOT: {
        node->left = parse_expr(precedence[AND]);
        break;
    }
    case BNOT: {
        node->left = parse_expr(precedence[MUL]);
        break;
    }
    case FORMAT: {
        if (peek(0)->type != LPARENT) {
            append(node->children, parse_expr(precedence[MUL]));
            break;
        }
        parse_call(node);
        node->token->type = FORMAT;
        break;
    }
    case REF: {
        //     &c.x          (&c).x
        //     &c as i8[]    (&c) as i8[]
        token->type = ADDR;
        node->left = parse_expr(precedence[CAST]);
        break;
    }
    case ADD: return parse_expr(precedence[MUL]);
    case SUB: {
        //     -5              one number
        //     2147483648      too big for i32
        //     -2147483648     ok
        Token *number = peek(0);
        bool cond0 = number->type == INT && !(number->flags & TOKEN_TYPE);
        bool cond1 = cond0 && number->line == token->line;
        if (!cond1) {
            token->type = NEG;
            node->left = parse_expr(precedence[MUL]);
            break;
        }
        next();
        Token *negative = copy_token(number, INT);
        negative->s = token->s;
        negative->bits = number->bits;
        FLAG_PUT(negative->flags, TOKEN_UINT, (number->flags & TOKEN_UINT));
        negative->num = fmt("-%s", number->num);
        return new_node(negative);
    }
    case LBRACK: {
        token->type = ARRAY_VALUE;
        return parse_items(node, RBRACK, "expected ']' after the items", "]");
    }
    case LCBRACK: return parse_struct_value(node);
    case LPARENT: {
        Node *group = parse_expr(0);
        expect(RPARENT, "expected ')' to close the group", ")");
        return group;
    }
    case ID: {
        //     ura::line     ura::filename     ura::argc     public
        bool is_source = peek(0)->type == DOUBLE_DOTS && peek(1)->type == ID;
        bool cond2 = is_source && strcmp2(token->name, "ura");
        if (cond2) {
            next();
            Token *member = next();
            Type kind = ERR;
            for (int i = 0; sources[i].value; i++) {
                if (strcmp2(sources[i].value, member->name))
                    kind = sources[i].token.type;
            }
            if (kind == ERR) {
                char *fix = "use ura::line, ura::filename, ura::function, ura::argc or ura::argv";
                assert_error(member, fmt("unknown 'ura::%s'", member->name), fix);
                token->num = "0";
                token->bits = 32;
                kind = INT;
            }
            token->type = kind;
            return node;
        }
        bool is_call = peek(0)->type == LPARENT && peek(0)->line == token->line;
        //     data (&Node)[]     type, not a call
        int look = 0;
        int depth = 0;
        if (is_call) {
            while (true) {
                Type kind = peek(look)->type;
                bool is_open = kind == LPARENT;
                bool is_close = kind == RPARENT;
                bool is_end = includes(kind, LAST, NULL);
                if (is_open) depth += 1;
                if (is_close) depth -= 1;
                bool done = depth == 0 || is_end;
                if (done) break;
                look += 1;
            }
            bool after = peek(look)->type == RPARENT && peek(look + 1)->type == LBRACK;
            if (after)
                is_call = false;
        }
        Type before = NONE;
        if (ura.exe_pos > 1)
            before = ura.tokens[ura.exe_pos - 2]->type;
        bool is_member = includes(before, DOT, DOUBLE_DOTS, NULL);
        bool is_clean = is_call && !is_member && strcmp2(token->name, "clean");
        if (is_clean) {
            parse_call(node);
            node->token->type = CLEAN;
            return node;
        }
        if (is_call)
            return parse_call(node);
        //     x i32     p &Point     declaration
        bool next_is_type = find_type_from(1) >= 0;
        bool is_one = peek(0)->type == REF && next_is_type;
        bool is_two = peek(0)->type == REF && peek(1)->type == REF;
        bool is_and = peek(0)->type == AND && next_is_type;
        bool is_ref = is_one || is_two || is_and;
        //     fn(i32) i32     type here, not a nested fn
        bool is_fn_type = peek(0)->type == FN_DEC && peek(1)->type == LPARENT;
        //     x Foo     unknown type 'Foo'
        bool is_paren = peek(0)->type == LPARENT;
        bool is_unnamed = peek(0)->type == LCBRACK;
        bool is_type = find_type_at() >= 0 || peek(0)->type == ID || is_fn_type || is_paren || is_unnamed;
        bool cond3 = (is_type || is_ref) && peek(0)->line == token->line;
        if (cond3) {
            token->type = DECLARE;
            node->data_type = parse_decl_type();
        }
        break;
    }
    case RETURN: {
        if (peek(0)->line == token->line)
            node->left = parse_expr(0);
        break;
    }
    case ALLOCATOR: case RUN: {
        //     @heap a:     @run p:
        //     ...
        //     @end          indent ignored, @end closes
        char *word = token->type == RUN ? "@run" : "@heap";
        node->left = parse_expr(0);
        expect(DOTS, fmt("expected ':' after %s", word), ":");
        while (true) {
            Type next = peek(0)->type;
            if (includes(next, MACRO_END, LAST, NULL))
                break;
            append(node->children, parse_expr(0));
        }
        expect(MACRO_END, fmt("expected @end after %s", word), "@end");
        break;
    }
    case MACRO_END: {
        assert_error(token, "orphan @end", "remove it, or open with @if / @heap / @run");
        break;
    }
    default: {
        assert_unexpected(token);
        break;
    }
    }
    // clang-format on
    return node;
}

//     1 + 2 * 3      ->   1 + (2 * 3)
//     1 * 2 + 3      ->   (1 * 2) + 3
//     a[i]   x as i32   p.move(1)     postfix, same loop
Node *parse_expr(int min_op) {
    Node *left = parse_prime();
    while (true) {
        Token *prev = ura.tokens[ura.exe_pos - 1];
        bool cond0 = peek(0)->type == REF && peek(0)->line == prev->line;
        //     a & b     bit and
        //     &x        address
        if (cond0)
            peek(0)->type = BAND;
        if (precedence[peek(0)->type] <= min_op)
            break;
        Node *node = new_node(next());
        node->left = left;
        bool is_index = node->token->type == LBRACK;
        bool is_cast = node->token->type == CAST;
        if (is_index) {
            node->token->type = ACCESS;
            node->right = parse_expr(0);
            expect(RBRACK, "expected ']' after the index", "]");
        }
        if (is_cast)
            node->right = parse_type();
        bool is_missing = is_cast && node->right == NULL;
        if (is_missing)
            assert_error(node->token, "expected a type after 'as'", "x as i32");
        bool is_value = !is_index && !is_cast;
        if (is_value)
            node->right = parse_expr(precedence[node->token->type]);
        left = node;
    }
    return left;
}

//     mod config:                 mod config:
//         width i32 = 80    ->        width i32
//                                 fn main(): config.width = 80 ...
//
//     struct: pub mode i32 = 384     one global, set at start of main
void move_static_inits(Node *owner, Node *init) {
    int count = 0;
    for (int i = 0; i < owner->children_count; i++) {
        Node *child = owner->children[i];
        if (child->token->type == STRUCT)
            move_static_inits(child, init);
        bool is_static = child->token->type == ASSIGN && child->left;
        is_static = is_static && child->left->token->type == DECLARE;
        is_static = is_static && (child->left->token->flags & TOKEN_PUB);
        //     pub mode in struct File     owner File: File.mode, not a bare mode
        if (is_static) {
            child->left->token->parent = owner->token->name;
            append(init->children, child);
            child = child->left;
        } else {
            bool is_pub = child->token->type == DECLARE && (child->token->flags & TOKEN_PUB);
            if (is_pub) {
                child->token->parent = owner->token->name;
                append(init->cleans, child);
            }
        }
        owner->children[count++] = child;
    }
    owner->children_count = count;
}

void move_inits(Node *module, Node *init) {
    int count = 0;
    for (int i = 0; i < module->children_count; i++) {
        Node *child = module->children[i];
        if (child->token->type == MODULE)
            move_inits(child, init);
        if (child->token->type == STRUCT)
            move_static_inits(child, init);
        //     ASSIGN in main     CLEAN once, not also on init->cleans
        if (child->token->type == ASSIGN) {
            append(init->children, child);
            child = child->left;
            child->token->flags |= TOKEN_MOD;
            module->children[count++] = child;
            continue;
        }
        if (child->token->type == DECLARE) {
            child->token->flags |= TOKEN_MOD;
            append(init->cleans, child);
        }
        module->children[count++] = child;
    }
    module->children_count = count;
}

//     @if
//
//     @if os("linux")            os
//     @if arch("x86_64")         arch
//     @if lib("SDL2")            is a C library there
//     @if bin("clang")           is a program on PATH
//     @if 1                      a number
//     @if os("macos") and not lib("SDL2")
bool macro_cond(Node *cond) {
    Token *token = cond->token;
    switch (token->type) { // clang-format off
    case AND: return macro_cond(cond->left) && macro_cond(cond->right);
    case OR: return macro_cond(cond->left) || macro_cond(cond->right);
    case NOT: return !macro_cond(cond->left);
    case INT: return !strcmp2(token->num, "0");
    case FN_CALL: {
        bool has_name = cond->children_count == 1;
        if (has_name)
            has_name = cond->children[0]->token->type == STRING_VALUE;
        if (!has_name)
            break;

        char *name = cond->children[0]->token->string;
        if (strcmp2(token->name, "os"))
            return strcmp2(name, OS_NAME);
        if (strcmp2(token->name, "arch"))
            return strcmp2(name, ARCH_NAME);
        if (strcmp2(token->name, "lib"))
            return ucg_find_lib(name, token->file) != NULL;
        if (strcmp2(token->name, "bin"))
            return find_binary(name) != NULL;
        break;
    }
    default: break;
    } // clang-format on
    char *fix = "use @if os(\"linux\") and lib(\"SDL2\"):";
    return assert_error(token, "@if checks os(\"name\"), arch(\"name\"), lib(\"name\") and bin(\"name\")", fix);
}

//     tokens:   a b [c d e] f g          replace_tokens(2, 5, {x, y}, 2)
//     after:    a b  x y    f g
void replace_tokens(int at, int end, Token **items, int count) {
    int removed = end - at;
    int next_count = ura.tokens_count - removed + count;
    //     items points into ura.tokens     copy, then the list can move
    bool overlap = count > 0 && items && ura.tokens;
    if (overlap)
        overlap = items < ura.tokens + ura.tokens_size && items + count > ura.tokens;
    if (overlap) {
        Token **copy = arena_alloc(count, sizeof(Token *));
        memcpy(copy, items, count * sizeof(Token *));
        items = copy;
    }
    if (ura.tokens_size == 0)
        ura.tokens = arena_alloc((ura.tokens_size = 10), sizeof(Token *));
    while (next_count + 2 >= ura.tokens_size) {
        long size = ura.tokens_size * 2;
        Token **tmp = arena_alloc(size, sizeof(Token *));
        memcpy(tmp, ura.tokens, ura.tokens_count * sizeof(Token *));
        ura.tokens = tmp;
        ura.tokens_size = size;
    }
    int tail = ura.tokens_count - end;
    bool moved = count != removed && tail > 0;
    if (moved)
        memmove(ura.tokens + at + count, ura.tokens + end, tail * sizeof(Token *));
    for (int i = 0; i < count; i++)
        ura.tokens[at + i] = items[i];
    ura.tokens_count = next_count;
}

//     parse eats the token     next one sits at the same index
void find_tokens(Type type, void (*parse)(int)) {
    int i = 0;
    while (i < ura.tokens_count) {
        if (ura.tokens[i]->type == type)
            parse(i);
        else
            i++;
    }
    ura.exe_pos = 0;
}

//     @if os("linux"):
//         @if lib("SDL2"):
//         @end
//     @else:          <- stop here, depth 0
//     @end
int region_body_end(int s) {
    Token **tokens = ura.tokens;
    int e = s;
    int depth = 0;
    while (tokens[e]->type != LAST) {
        Type t = tokens[e]->type;
        if (depth == 0 && includes(t, MACRO_ELIF, MACRO_ELSE, MACRO_END, NULL))
            break;
        if (t == MACRO_IF)
            depth++;
        else if (t == MACRO_END)
            depth--;
        e++;
    }
    return e;
}

//     @if os("linux"):
//     print("a")
//     @else:
//     print("b")
//     @end                 one branch kept, indent ignored
void parse_macro(int at) {
    Token **tokens = ura.tokens;
    int head_space = tokens[at]->space;
    int body_s = 0;
    int body_e = 0;
    bool is_done = false;
    int i = at;
    while (true) {
        Token *branch = tokens[i];
        bool is_chosen = !is_done;
        ura.exe_pos = i + 1;
        if (branch->type != MACRO_ELSE)
            is_chosen = macro_cond(parse_expr(0)) && !is_done;
        expect(DOTS, "expected ':' after the macro condition", ":");
        int s = ura.exe_pos;
        int e = region_body_end(s);
        if (is_chosen) {
            body_s = s;
            body_e = e;
        }
        is_done = is_done || is_chosen;
        i = e;
        if (tokens[i]->type == MACRO_END) {
            i++;
            break;
        }
        if (includes(tokens[i]->type, MACRO_ELIF, MACRO_ELSE, NULL))
            continue;
        assert_error(branch, "expected @end after @if", "close with @end");
        break;
    }
    int size = body_e - body_s;
    //     @if ...
    //         proto foo()      demote to @if space
    //                          else the previous struct eats it
    if (size > 0) {
        int min_space = tokens[body_s]->space;
        for (int k = 1; k < size; k++) {
            if (tokens[body_s + k]->space < min_space)
                min_space = tokens[body_s + k]->space;
        }
        int delta = min_space - head_space;
        if (delta > 0) {
            for (int k = 0; k < size; k++)
                tokens[body_s + k]->space -= delta;
        }
    }
    replace_tokens(at, i, tokens + body_s, size);
}

int find_struct(char *name) {
    for (int i = 0; i + 1 < ura.tokens_count; i++) {
        Token *next = ura.tokens[i + 1];
        bool is_head = ura.tokens[i]->type == STRUCT && next->type == ID;
        bool cond0 = is_head && strcmp2(next->name, name);
        if (cond0)
            return i;
    }
    return -1;
}

int find_dots(int at) {
    while (!includes(ura.tokens[at]->type, DOTS, LAST, NULL))
        at++;
    return at;
}

//     struct Animal:                  struct Dog:
//         age i32                         age i32             <- from Animal
//         fn grow(): ...          ->      fn grow(): ...      <- from Animal
//     struct Dog from Animal:             fn bark(): ...
//         fn bark(): ...
//     struct Note from Orm::DTO:          parent is DTO
//
//     &Animal in the copy     ->  &Dog
//     child writes speak()    wins over inherited speak()
//     Animal from X           X pasted into Animal first
void parse_from(int at) {
    //     fn slide(from i32)     'from' is the keyword, not a name: error, go on
    bool after_struct = at >= 2 && ura.tokens[at - 1]->type == ID;
    after_struct = after_struct && ura.tokens[at - 2]->type == STRUCT;
    if (!after_struct) {
        Token *word = ura.tokens[at];
        char *fix = "rename it, like: start   'from' only goes in: struct Dog from Animal:";
        assert_error(word, "'from' is a keyword, not a name", fix);
        word->type = ID;
        word->name = "from";
        return;
    }
    Token *child = ura.tokens[at - 1];
    int end = find_dots(at);
    expand(Token *, parents);
    zero_init(parents);
    int i = at + 1;
    while (i < end) {
        if (ura.tokens[i]->type != ID) {
            i++;
            continue;
        }
        Token *name = ura.tokens[i];
        i++;
        while (i + 1 < end && ura.tokens[i]->type == DOUBLE_DOTS && ura.tokens[i + 1]->type == ID) {
            name = ura.tokens[i + 1];
            i += 2;
        }
        append(parents, name);
    }
    replace_tokens(at, end, NULL, 0);

    int taken = 0;
    Token *child_head = ura.tokens[find_struct(child->name)];
    for (int i = 0; i < parents_count; i++) {
        char *name = parents[i]->name;
        int head = find_struct(name);
        if (!assert_parent(parents[i], child, head))
            continue;
        //     struct Dog from Animal:     Dog can go where &Animal is wanted
        if (i == 0)
            child_head->parent = name;
        if (ura.tokens[head + 2]->type == FROM) {
            parse_from(head + 2);
            head = find_struct(name);
        }
        int space = ura.tokens[head]->space;
        expand(Token *, items);
        zero_init(items);
        for (int j = find_dots(head) + 1; j < ura.tokens_count; j++) {
            Token *src = ura.tokens[j];
            bool cond0 = src->type == LAST || src->space <= space;
            if (cond0)
                break;
            Token *copy = copy_token(src, src->type);
            copy->space = src->space - space + child->space;
            copy->flags |= TOKEN_INHERITED;
            bool is_name = src->type == ID && strcmp2(src->name, name);
            //     args Array<char>     pack of items, keep Array<char>
            //     fn clone() Array<char>     parent type becomes String
            Token *prev = j > 0 ? ura.tokens[j - 1] : NULL;
            bool is_param = prev && prev->type == ID;
            bool rename = is_name && !is_param;
            if (rename)
                copy->name = child->name;
            append(items, copy);
        }
        //     struct Dog from A and B:     paste A, then B, then Dog
        int body = find_dots(find_struct(child->name)) + 1 + taken;
        replace_tokens(body, body, items, items_count);
        taken += items_count;
    }
}

//     struct Dog:
//         fn speak(): ...      <- inherited, skipped
//         fn bark(): ...
//         fn speak(): ...      <- Dog's own
bool is_overridden(Node *scope, int at) {
    Node *method = scope->children[at];
    bool cond0 = method->token->type != FN_DEC || !(method->token->flags & TOKEN_INHERITED);
    if (cond0)
        return false;
    for (int i = at + 1; i < scope->children_count; i++) {
        Node *other = scope->children[i];
        bool is_same = other->token->type == FN_DEC;
        is_same = is_same && strcmp2(other->token->name, method->token->name);
        bool cond1 = is_same && same_params(other, method);
        if (cond1)
            return true;
    }
    return false;
}

//     struct Text:              template_host -> struct Text
//         template<T>:
//             fn to() T:
//
//     template<T>:              host NULL
//     fn f(): template<T>:      host NULL
//     mod m: template<T>:       host NULL
Token *template_host(int at) {
    int space = ura.tokens[at]->space;
    for (int i = at - 1; i >= 0; i--) {
        Token *token = ura.tokens[i];
        bool left = token->space < space;
        if (!left)
            continue;
        if (token->type == STRUCT)
            return token;
        bool is_scope = includes(token->type, FN_DEC, PROTO, OPERATOR, MODULE, NULL);
        is_scope = is_scope || includes(token->type, ENUM, SPEC, IF, MATCH, NULL);
        is_scope = is_scope || includes(token->type, FOR, LOOP, ELSE, NULL);
        if (is_scope)
            return NULL;
    }
    return NULL;
}

//     template<T>:              ura.templates += { params: [T],
//         struct Box: ...                          tokens: struct Box: ... }
//
//     Box<i32>                  copy, then parse
void parse_template(int at) {
    ura.exe_pos = at;
    Token *token = next();
    Node *template = new_node(token);
    template->host = template_host(at);
    expect(LT, "expected '<' after 'template'", "<T>");
    while (!includes(peek(0)->type, GT, DOTS, LAST, NULL)) {
        Token *param = next();
        if (param->type != ID) {
            assert_error(param, "expected names after template", "use template<T, V>");
        }
        append(template->params, new_node(param));
        if (peek(0)->type != COMA)
            break;
        next();
    }
    expect(GT, "expected '>' after the template names", ">");
    expect(DOTS, "expected ':' after 'template'", ":");
    int space = peek(0)->space;
    while (inside(token->space)) {
        Token *prev = ura.tokens[ura.exe_pos - 1];
        Token *curr = next();
        bool is_head = curr->space == space && curr->line != prev->line;
        Type type = curr->type;
        bool is_decl = includes(type, STRUCT, SPEC, FN_DEC, PROTO, PUB, OPERATOR, MODULE, NULL);
        bool cond0 = is_head && !is_decl;
        if (cond0)
            assert_error(curr, "expected struct, mod or fn after template", NULL);
        append(template->children, new_node(curr));
    }
    append(ura.templates, template);
    if (template->children_count) {
        int decl_space = template->children[0]->token->space;
        for (int j = 0; j + 1 < template->children_count; j++) {
            Token *head = template->children[j]->token;
            Token *declared = template->children[j + 1]->token;
            bool is_decl = includes(head->type, STRUCT, SPEC, FN_DEC, MODULE, NULL);
            bool named = is_decl && head->space == decl_space && declared->type == ID;
            if (!named)
                continue;
            append(ura.template_names, declared->name);
            append(ura.template_nodes, template);
        }
    }
    replace_tokens(at, ura.exe_pos, NULL, 0);
}

Node *find_template(char *name) {
    for (int i = 0; i < ura.template_names_count; i++) {
        if (strcmp2(ura.template_names[i], name))
            return ura.template_nodes[i];
    }
    return NULL;
}

//     template<T>:                       struct Box<i32>:
//         struct Box:              ->        value i32
//             value T                        fn get() i32: ...
//             fn get() T: ...
//
//     copy at end of tokens      parsed like user code
//     template in a struct       plant_instances moves it back
//     bare Box in the template   Box<i32>
void new_instance(Node *template, Node *args, char *suffix) {
    expand(Token *, items);
    zero_init(items);
    int space = template->children[0]->token->space;
    for (int i = 0; i < template->children_count; i++) {
        Token *src = template->children[i]->token;
        //     &T     T = &Node     pastes as &Node
        bool is_amp = src->type == REF && i + 1 < template->children_count;
        if (is_amp) {
            Token *nxt = template->children[i + 1]->token;
            int nk = -1;
            for (int j = 0; ; j++) {
                bool cond4 = nxt->type == ID && j < template->params_count;
                if (!cond4) break;
                if (strcmp2(template->params[j]->token->name, nxt->name))
                    nk = j;
            }
            bool has_arg = nk >= 0 && args->children[nk]->children_count > 0;
            bool arg_ref = has_arg && args->children[nk]->children[0]->token->type == REF;
            if (arg_ref)
                continue;
        }
        int k = -1;
        for (int j = 0; ; j++) {
            bool cond0 = src->type == ID && j < template->params_count;
            if (!cond0) break;
            if (strcmp2(template->params[j]->token->name, src->name))
                k = j;
        }
        //     T = &Node     T[]  ->  (&Node)[]
        bool has_sub = k >= 0 && args->children[k]->children_count > 0;
        bool sub_ref = has_sub && args->children[k]->children[0]->token->type == REF;
        bool next_arr = i + 1 < template->children_count;
        next_arr = next_arr && template->children[i + 1]->token->type == LBRACK;
        bool wrap = sub_ref && next_arr;
        if (wrap) {
            Token *open = copy_token(src, LPARENT);
            open->space = src->space - space;
            append(items, open);
        }
        for (int j = 0; ; j++) {
            bool cond1 = k >= 0 && j < args->children[k]->children_count;
            if (!cond1) break;
            Token *arg = args->children[k]->children[j]->token;
            Token *copy = copy_token(arg, arg->type);
            copy->line = src->line;
            copy->space = src->space - space;
            append(items, copy);
        }
        if (wrap) {
            Token *close = copy_token(src, RPARENT);
            close->space = src->space - space;
            append(items, close);
        }
        if (k >= 0)
            continue;
        Token *copy = copy_token(src, src->type);
        copy->space = src->space - space;
        bool is_bare = i + 1 == template->children_count;
        is_bare = is_bare || template->children[i + 1]->token->type != LT;
        bool cond2 = src->type == ID && is_bare;
        bool cond3 = cond2 && find_template(src->name) == template;
        if (cond3)
            copy->name = fmt("%s%s", src->name, suffix);
        append(items, copy);
    }
    int last = ura.tokens_count - 1;
    while (ura.tokens[last]->type != LAST)
        last--;
    replace_tokens(last, last, items, items_count);
}

//     Box<i32>  ->  one name "Box<i32>"
//
//     x Box<Array<char>> = ...
//            ^^^^^^^^^^^ inner first
//
//     >>     split into > >     each call takes one
//     first Box<i32>            new_instance
//     next Box<i32>             same name
void parse_instance(int at) {
    Token *name = ura.tokens[at];
    Node *template = find_template(name->name);
    Node *args = new_node(name);
    Node *arg = new_node(name);
    ura.exe_pos = at + 1;
    expect(LT, fmt("expected '<' after '%s'", name->name), "<T>");
    while (!includes(peek(0)->type, GT, RSHIFT, LAST, NULL)) {
        int pos = ura.exe_pos;
        bool is_use = peek(0)->type == ID && peek(1)->type == LT;
        bool cond0 = is_use && find_template(peek(0)->name);
        if (cond0)
            parse_instance(pos);
        ura.exe_pos = pos;
        if (peek(0)->type == COMA) {
            append(args->children, arg);
            arg = new_node(name);
            next();
            continue;
        }
        append(arg->children, new_node(next()));
    }
    if (arg->children_count)
        append(args->children, arg);
    bool is_shift = peek(0)->type == RSHIFT;
    if (is_shift) {
        Token *shift = peek(0);
        Token *second = copy_token(shift, GT);
        second->s = shift->s + 1;
        shift->type = GT;
        shift->e = shift->s + 1;
        Token *halves[] = { shift, second };
        replace_tokens(ura.exe_pos, ura.exe_pos + 1, halves, 2);
    }
    expect(GT, fmt("expected '>' after the types of '%s'", name->name), ">");
    int end = ura.exe_pos;
    assert_targs(template, args);
    char *suffix = "<";
    for (int i = 0; ; i++) {
        bool cond1 = i < template->params_count && i < args->children_count;
        if (!cond1) break;
        char *text = "";
        for (int j = 0; j < args->children[i]->children_count; j++) {
            Token *part = args->children[i]->children[j]->token;
            char *word = part->name;
            if (part->type != ID)
                word = fmt("%.*s", part->e - part->s, part->file->buff + part->s);
            text = fmt("%s%s", text, word);
        }
        suffix = fmt("%s%s%s", suffix, i ? "," : "", text);
    }
    suffix = fmt("%s>", suffix);
    Token *use = copy_token(name, ID);
    use->name = fmt("%s%s", name->name, suffix);
    use->e = ura.tokens[end - 1]->e;
    //     Heap<i32>     also builds Mem<i32>     later Mem<i32> reuses it
    int space = template->children[0]->token->space;
    bool is_new = true;
    for (int j = 0; j + 1 < template->children_count; j++) {
        Token *head = template->children[j]->token;
        Token *declared = template->children[j + 1]->token;
        bool is_decl = includes(head->type, STRUCT, SPEC, FN_DEC, MODULE, NULL);
        bool cond3 = is_decl && head->space == space && declared->type == ID;
        if (!cond3)
            continue;
        char *full = fmt("%s%s", declared->name, suffix);
        for (int i = 0; i < ura.instances_count; i++)
            is_new = is_new && !strcmp2(ura.instances[i], full);
    }
    replace_tokens(at, end, &use, 1);
    bool cond2 = !is_new || args->children_count < template->params_count;
    if (cond2)
        return;
    for (int j = 0; j + 1 < template->children_count; j++) {
        Token *head = template->children[j]->token;
        Token *declared = template->children[j + 1]->token;
        bool is_decl = includes(head->type, STRUCT, SPEC, FN_DEC, MODULE, NULL);
        bool cond4 = is_decl && head->space == space && declared->type == ID;
        if (cond4)
            append(ura.instances, fmt("%s%s", declared->name, suffix));
    }
    new_instance(template, args, suffix);
}

void find_instances(void) {
    int i = 0;
    while (i < ura.tokens_count) {
        Token *token = ura.tokens[i];
        Node *template = NULL;
        if (token->type == ID)
            template = find_template(token->name);
        Token *next = NULL;
        if (i + 1 < ura.tokens_count)
            next = ura.tokens[i + 1];
        bool is_use = template && next && next->type == LT;
        if (is_use)
            parse_instance(i);
        //     Maybe::some(5)     instance comes from the place later
        bool is_path = next && next->type == DOUBLE_DOTS;
        //     a Maybe = ...     instance comes from the right side
        Token *prev = NULL;
        if (i > 0)
            prev = ura.tokens[i - 1];
        bool is_decl = prev && prev->type == ID && next && next->type == ASSIGN;
        bool cond0 = template && !is_use && !is_path && !is_decl;
        if (cond0) {
            char *fix = fmt("use %s<T>, with the types it needs", token->name);
            assert_error(token, fmt("expected '<' after '%s'", token->name), fix);
        }
        i++;
    }
    ura.exe_pos = 0;
}

bool hosted_instance(Node *template, char *name) {
    bool has_body = template->host && template->children_count;
    if (!has_body)
        return false;
    int space = template->children[0]->token->space;
    for (int j = 0; j + 1 < template->children_count; j++) {
        Token *head = template->children[j]->token;
        Token *declared = template->children[j + 1]->token;
        bool is_decl = includes(head->type, STRUCT, SPEC, FN_DEC, MODULE, NULL);
        bool cond0 = is_decl && head->space == space && declared->type == ID;
        if (!cond0)
            continue;
        int n = (int)strlen(declared->name);
        bool same = strncmp(name, declared->name, n) == 0 && name[n] == '<';
        if (same)
            return true;
    }
    return false;
}

Token *instance_host(char *name) {
    for (int i = 0; i < ura.templates_count; i++) {
        Node *template = ura.templates[i];
        if (hosted_instance(template, name))
            return template->host;
    }
    return NULL;
}

char *decl_name(int at) {
    Token *head = ura.tokens[at];
    int name_at = at + 1;
    Type kind = head->type;
    bool is_pub = head->type == PUB && at + 2 < ura.tokens_count;
    if (is_pub) {
        kind = ura.tokens[at + 1]->type;
        name_at = at + 2;
    }
    bool is_decl = includes(kind, STRUCT, SPEC, FN_DEC, PROTO, MODULE, NULL);
    bool has_name = is_decl && name_at < ura.tokens_count;
    has_name = has_name && ura.tokens[name_at]->type == ID;
    if (!has_name)
        return NULL;
    return ura.tokens[name_at]->name;
}

int host_index(Token *host) {
    for (int i = 0; i < ura.tokens_count; i++) {
        if (ura.tokens[i] == host)
            return i;
    }
    return -1;
}

int host_end(int at) {
    Token *host = ura.tokens[at];
    int end = find_dots(at) + 1;
    while (end < ura.tokens_count) {
        Token *token = ura.tokens[end];
        bool done = token->type == LAST || token->space <= host->space;
        if (done)
            break;
        end++;
    }
    return end;
}

int instance_end(int start) {
    Token *head = ura.tokens[start];
    int end = start + 1;
    bool seen_body = false;
    while (end < ura.tokens_count) {
        Token *token = ura.tokens[end];
        bool is_last = token->type == LAST;
        if (is_last)
            break;
        bool deeper = token->space > head->space;
        if (deeper) {
            seen_body = true;
            end++;
            continue;
        }
        bool next_decl = seen_body || decl_name(end) || token->type == OPERATOR;
        if (next_decl)
            break;
        end++;
    }
    return end;
}

//     struct Text:                 struct Text:
//         size i32          ->         size i32
//     fn to<i32>() i32: ...            fn to<i32>() i32: ...
//
//     add_self     to<i32> gets self
void plant_instances(void) {
    int i = 0;
    while (i < ura.tokens_count) {
        Token *token = ura.tokens[i];
        char *name = NULL;
        bool top = token->space == 0;
        if (top)
            name = decl_name(i);
        Token *host = NULL;
        if (name)
            host = instance_host(name);
        if (host == NULL) {
            i++;
            continue;
        }
        int start = i;
        int end = instance_end(start);
        int count = end - start;
        Token **items = arena_alloc(count, sizeof(Token *));
        int add = host->space + 1;
        for (int k = 0; k < count; k++) {
            items[k] = ura.tokens[start + k];
            items[k]->space += add;
        }
        int at = host_index(host);
        replace_tokens(start, end, NULL, 0);
        bool found = at >= 0;
        if (found) {
            int insert = host_end(at);
            replace_tokens(insert, insert, items, count);
        }
        i = 0;
    }
    ura.exe_pos = 0;
}

//     @if        keep one branch             parse_macro
//     template   cut out, kept aside         parse_template
//     Box<i32>   copy of the template        find_instances
//     methods    put copies back in struct   plant_instances
//     names      mark struct / enum names    find_types
//     from       paste the parent body       parse_from
//
//     struct, fn, enum, mod, decls   ->  ura.tree
//     other lines                    ->  start of main
//     no main                        script: top-level code is main
Token *owner_fn(int at) {
    for (int i = at; i >= 0; i--) {
        Type kind = ura.tokens[i]->type;
        bool is_fn = includes(kind, FN_DEC, PROTO, OPERATOR, NULL);
        if (is_fn)
            return ura.tokens[i];
    }
    return NULL;
}

void inject_text(char *path, char *buff) {
    int last_at = ura.tokens_count;
    for (int i = 0; i < ura.tokens_count; i++) {
        if (ura.tokens[i]->type == LAST)
            last_at = i;
    }
    Token *last = NULL;
    bool has_last = last_at < ura.tokens_count;
    if (has_last)
        last = ura.tokens[last_at];
    ucgFile *prev = ura.file;
    int line = ura.line;
    int space = ura.space;
    ucgFile *file = arena_alloc(1, sizeof(ucgFile));
    file->path = path;
    file->buff = buff;
    file->len = strlen(file->buff);
    append(ucg.files, file);
    ura.file = file;
    ura.line = 1;
    ura.space = 0;
    int first = ura.tokens_count;
    tokenize_range(0, file->len);
    int added = ura.tokens_count - first;
    Token **items = arena_alloc(added, sizeof(Token *));
    for (int i = 0; i < added; i++)
        items[i] = ura.tokens[first + i];
    ura.tokens_count = first;
    if (has_last)
        ura.tokens_count = last_at;
    replace_tokens(has_last ? last_at : 0, has_last ? last_at : 0, items, added);
    if (has_last)
        append(ura.tokens, last);
    ura.file = prev;
    ura.line = line;
    ura.space = space;
}

void inject_any_struct(void) {
    inject_text("<any>", "struct Any:\n    type String\n    size u64\n    data i8[]\n");
}

void inject_any(void) {
    bool need_any = false;
    for (int i = 0; i < ura.tokens_count; i++) {
        bool is_dots = ura.tokens[i]->type == VARIADIC;
        bool has_name = is_dots && i + 1 < ura.tokens_count && ura.tokens[i + 1]->type == ID;
        if (!has_name)
            continue;
        Token *fn = owner_fn(i);
        bool is_proto = fn && fn->type == PROTO;
        if (is_proto) {
            assert_error(ura.tokens[i], "a proto keeps C '...'", "drop the pack name");
            continue;
        }
        bool is_fn = fn && includes(fn->type, FN_DEC, OPERATOR, NULL);
        if (!is_fn)
            continue;
        fn->flags |= TOKEN_PACK;
        Token *name = ura.tokens[i + 1];
        //     ...args          Array<Any>
        //     ...args i32      Array<i32>
        //     ...args char[]   Array<char[]>
        int type_at = i + 2;
        int type_end = type_at;
        while (type_end < ura.tokens_count) {
            Type kind = ura.tokens[type_end]->type;
            bool stop = includes(kind, RPARENT, COMA, DOTS, LAST, NULL);
            if (stop)
                break;
            type_end++;
        }
        int type_len = type_end - type_at;
        bool typed = type_len > 0;
        if (!typed)
            need_any = true;
        for (int t = 0; typed && t < type_len; t++) {
            Token *tok = ura.tokens[type_at + t];
            bool is_any_name = tok->type == ID && tok->name && strcmp2(tok->name, "Any");
            if (is_any_name)
                need_any = true;
        }
        Token *array = copy_token(name, ID);
        array->name = "Array";
        Token *lt = copy_token(name, LT);
        Token *gt = copy_token(name, GT);
        int count = 4 + (typed ? type_len : 1);
        Token **items = arena_alloc(count, sizeof(Token *));
        items[0] = name;
        items[1] = array;
        items[2] = lt;
        if (typed) {
            for (int t = 0; t < type_len; t++)
                items[3 + t] = ura.tokens[type_at + t];
        } else {
            Token *any = copy_token(name, ID);
            any->name = "Any";
            items[3] = any;
        }
        items[count - 1] = gt;
        replace_tokens(i, type_end, items, count);
        i += count - 1;
    }
    if (need_any)
        inject_any_struct();
}

void ura_parse(void) {
    Token *root = new_token(SCOPE, 0, 0);
    root->name = "ura-scope";
    ura.tree = new_node(root);
    find_tokens(MACRO_IF, parse_macro);
    //     packs rewrite before instances, so Array<T> packs get instantiated
    inject_any();
    find_tokens(TEMPLATE, parse_template);
    find_instances();
    plant_instances();
    find_types();
    find_tokens(FROM, parse_from);
    Token *main_token = copy_token(NULL, FN_DEC);
    main_token->name = "main";
    main_token->file = ura.file;
    main_token->line = 1;
    Node *init = new_node(main_token);
    init->ret_type = new_type(INT, 32, false);
    expand(Token *, tops);
    zero_init(tops);
    while (peek(0)->type != LAST) {
        int first = ura.exe_pos;
        Node *child = parse_expr(0);
        Type type = child->token->type;
        bool is_def = includes(type, FN_DEC, PROTO, STRUCT, ENUM, SPEC, TYPE_ALIAS, MODULE, LINK, NULL);
        Node *decl = child;
        if (type == ASSIGN)
            decl = child->left;
        Node *target = init;
        if (is_def)
            target = ura.tree;
        append(target->children, child);
        bool is_mod = type == MODULE;
        if (is_mod)
            append(init->children, child);
        bool cond0 = !is_def && decl->token->type == DECLARE;
        if (cond0)
            append(ura.tree->children, decl);
        for (int i = first; ; i++) {
            bool cond1 = !is_def && i < ura.exe_pos;
            if (!cond1) break;
            if (ura.tokens[i]->type == RETURN)
                append(tops, ura.tokens[i]);
        }
    }

    //     mod config: width i32 = 80
    //     init holds the mod, then the ASSIGN to config.width
    Node **marks = init->children;
    long mark_count = init->children_count;
    zero_init(init->children);
    for (long i = 0; i < mark_count; i++) {
        bool is_mod = marks[i]->token->type == MODULE;
        if (is_mod)
            move_inits(marks[i], init);
        if (!is_mod)
            append(init->children, marks[i]);
    }
    long before = init->children_count;
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *child = ura.tree->children[i];
        if (child->token->type == STRUCT)
            move_static_inits(child, init);
    }
    //     struct: pub mode i32 = 384     set before top-level code reads it
    //     mod values, struct statics, then top-level code
    long added = init->children_count - before;
    long at = 0;
    while (at < before) {
        Node *head = init->children[at];
        bool is_mod_init = head->token->type == ASSIGN && head->left;
        is_mod_init = is_mod_init && (head->left->token->flags & TOKEN_MOD);
        if (!is_mod_init)
            break;
        at++;
    }
    if (added > 0 && at < before) {
        Node **statics = arena_alloc(added, sizeof(Node *));
        for (long i = 0; i < added; i++)
            statics[i] = init->children[before + i];
        for (long i = before - 1; i >= at; i--)
            init->children[i + added] = init->children[i];
        for (long i = 0; i < added; i++)
            init->children[at + i] = statics[i];
    }

    Node *entry = find_child(ura.tree, FN_DEC, "main");
    FLAG_PUT(ura.flags, URA_MAIN, entry != NULL);
    bool has_return = tops_count > 0;
    bool is_clean = ucg.errors_count == 0;
    bool is_error = (ura.flags & URA_MAIN) && has_return && is_clean;
    if (is_error) {
        char *fix = "top-level code returns only in a file without main";
        for (int i = 0; i < tops_count; i++)
            assert_error(tops[i], "'return' outside of a function", fix);
    }
    bool cond2 = entry == NULL && init->children_count;
    if (cond2) {
        append(ura.tree->children, init);
        return;
    }
    if (entry == NULL)
        return;
    //     width i32 = 80          first
    //     fn main(): print(width) second
    for (int i = 0; i < entry->children_count; i++)
        append(init->children, entry->children[i]);
    for (int i = 0; i < init->cleans_count; i++)
        append(entry->cleans, init->cleans[i]);
    entry->children = init->children;
    entry->children_count = init->children_count;
    entry->children_size = init->children_size;
}

// ANALYZE
Node *new_type(Type type, int bits, bool is_uint) {
    Token *token = copy_token(NULL, type);
    token->bits = bits;
    token->flags |= TOKEN_TYPE;
    FLAG_PUT(token->flags, TOKEN_UINT, is_uint);
    return new_node(token);
}

Node *bool_type(void) {
    return new_type(INT, 1, true);
}

bool is_any(Node *type) {
    bool cond0 = type && ura.pack_type;
    if (!cond0)
        return false;
    bool cond1 = type->token->type == STRUCT;
    if (!cond1)
        return false;
    bool cond2 = type->declared && type->declared == ura.pack_type;
    if (cond2)
        return true;
    bool cond3 = type->token->name && ura.pack_type->token->name;
    bool cond4 = cond3 && strcmp2(type->token->name, ura.pack_type->token->name);
    return cond4;
}

Node *any_type(void) {
    Node *type = new_type(STRUCT, 0, false);
    if (ura.pack_type) {
        type->token->name = ura.pack_type->token->name;
        type->declared = ura.pack_type;
    }
    return type;
}

Ucg *pack_ucg(void) {
    if (ura.pack_type == NULL)
        return NULL;
    return ura.pack_type->token->ucg;
}

bool assign_on(Node *at, Node *to, Node *from) {
    bool cond0 = at == NULL;
    if (cond0)
        return false;
    for (int i = 0; i < at->children_count; i++) {
        Node *fn = at->children[i];
        bool cond1 = fn->token->type == FN_DEC;
        bool cond2 = cond1 && fn->token->name;
        bool cond3 = cond2 && strcmp2(fn->token->name, "operator=");
        bool cond4 = cond3 && fn->params_count == 2;
        if (cond4) {
            Node *left = fn->params[0]->data_type;
            Node *right = fn->params[1]->data_type;
            bool cond5 = left && left->token->type == REF;
            if (cond5)
                left = left->data_type;
            bool cond6 = right && right->token->type == REF;
            if (cond6)
                right = right->data_type;
            bool cond7 = left && right;
            bool cond8 = cond7 && same_type(left, to);
            bool cond9 = cond8 && same_type(right, from);
            if (cond9)
                return true;
        }
        if (assign_on(fn, to, from))
            return true;
    }
    return false;
}

bool has_assign(Node *to, Node *from) {
    bool cond0 = to == NULL;
    bool cond1 = from == NULL;
    bool cond2 = cond0 || cond1;
    if (cond2)
        return false;
    return assign_on(ura.tree, to, from);
}

bool same_type(Node *left, Node *right) {
    bool cond0 = left == NULL || right == NULL;
    if (cond0)
        return true;
    Token *first = left->token;
    Token *second = right->token;
    bool is_array = first->type == ARRAY && second->type == ARRAY;
    bool is_ref = first->type == REF && second->type == REF;
    bool is_decl = includes(first->type, STRUCT, ENUM, SPEC, NULL);
    bool is_named = is_decl && first->type == second->type;
    bool cond1 = is_array || is_ref;
    if (cond1)
        return same_type(left->data_type, right->data_type);
    if (first->type == FN_TYPE && second->type == FN_TYPE) {
        if (left->children_count != right->children_count)
            return false;
        for (int i = 0; i < left->children_count; i++) {
            if (!same_type(left->children[i], right->children[i]))
                return false;
        }
        return same_type(left->data_type, right->data_type);
    }
    if (is_named) {
        bool same_node = left->declared == right->declared;
        bool same_name = strcmp2(first->name, second->name);
        return same_node && same_name;
    }
    bool is_same = first->type == second->type;
    bool is_bits = first->bits == second->bits;
    bool is_sign = (first->flags & TOKEN_UINT) == (second->flags & TOKEN_UINT);
    return is_same && is_bits && is_sign;
}

//     fn square(n i32) i32:     fn_type_of  ->  fn(i32) i32
Node *fn_type_of(Node *fn) {
    Node *type = new_type(FN_TYPE, 0, false);
    type->token->name = "fn";
    type->token->flags |= TOKEN_TYPE;
    type->data_type = fn->ret_type;
    if (type->data_type == NULL)
        type->data_type = new_type(VOID, 0, false);
    for (int i = 0; i < fn->params_count; i++)
        append(type->children, fn->params[i]->data_type);
    return type;
}

bool same_params(Node *left, Node *right) {
    bool ok = left->params_count == right->params_count;
    for (int i = 0; ; i++) {
        bool cond0 = ok && i < left->params_count;
        if (!cond0) break;
        Node *first = left->params[i]->data_type;
        Node *second = right->params[i]->data_type;
        ok = same_type(first, second);
    }
    return ok;
}

void enter_scope(Node *node) {
    append(ura.scopes, node);
    ura.scope = node;
}

void exit_scope(void) {
    ura.scopes_count--;
    ura.scope = NULL;
    if (ura.scopes_count > 0)
        ura.scope = ura.scopes[ura.scopes_count - 1];
}

Node *find_scope(Type type) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        if (ura.scopes[i]->token->type == type)
            return ura.scopes[i];
    }
    return NULL;
}

//     fn main() i32:
//         count i32 = 0
//         fn bump():
//             count += 1
//
//     ura.captures     (bump, count)
//     normalize        bump(&count)     bump() -> bump(&count)
//
//     main --&count--> outer --&count--> bump
Node *capture(int at, Node *found) {
    //     width i32 = 80     globals, nothing to pass
    Type home = ura.scopes[at]->token->type;
    bool is_global = home == MODULE || home == STRUCT;
    if (is_global)
        return found;
    for (int i = ura.scopes_count - 1; i > at; i--) {
        Node *fn = ura.scopes[i];
        if (fn->token->type != FN_DEC)
            continue;
        bool is_new = true;
        for (int j = 0; j < ura.captures_count; j++) {
            Node *seen = ura.captures[j];
            is_new = is_new && !(seen->left == fn && seen->declared == found);
        }
        if (!is_new)
            continue;
        Node *saved = new_node(copy_token(NULL, CAPTURE));
        saved->left = fn;
        saved->declared = found;
        append(ura.captures, saved);
    }
    return found;
}

//     outer vars, in find order
int capture_from(Node **list, Node *fn) {
    int count = 0;
    for (int i = 0; i < ura.captures_count; i++) {
        if (ura.captures[i]->left == fn)
            list[count++] = ura.captures[i]->declared;
    }
    return count;
}

//     x i32 = 1
//     if a > 0:
//         io::out($"{x}")       outer x
//         x i32 = 2             inner x starts here
//
//     no outer x     use before declare     assert_name
Node *find_declare(char *name) {
    Node *below = NULL;
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        if (scope->token->type == FN_DEC) {
            for (int j = 0; j < scope->params_count; j++) {
                Node *param = scope->params[j];
                if (strcmp2(param->token->name, name))
                    return capture(i, param);
            }
        }
        for (int j = 0; j < scope->children_count; j++) {
            Node *child = scope->children[j];
            if (child->token->type == ASSIGN)
                child = child->left;
            bool is_same = child->token->type == DECLARE;
            //     struct File: pub mode     File's own code says mode
            //     main only sets it         anyone else says File::mode
            bool is_member = (child->token->flags & TOKEN_PUB) && child->token->parent;
            if (is_same && is_member && scope->token->type != STRUCT)
                continue;
            //     struct: pub x     visible by name     x     not
            bool is_static = scope->token->type != STRUCT || (child->token->flags & TOKEN_PUB);
            bool cond0 = is_same && is_static && strcmp2(child->token->name, name);
            bool cond1 = cond0 && child->value_type == NULL;
            if (cond1) {
                if (below == NULL)
                    below = child;
                continue;
            }
            if (cond0)
                return capture(i, child);
        }
    }
    Node *global = find_child(ura.tree, DECLARE, name);
    if (global)
        return global;
    return below;
}

Node *find_child(Node *scope, Type type, char *name) {
    for (int i = 0; i < scope->children_count; i++) {
        Node *child = scope->children[i];
        bool is_same = child->token->type == type;
        bool cond0 = is_same && strcmp2(child->token->name, name);
        if (cond0)
            return child;
    }
    return NULL;
}

//     Array<i32>     data i32[]     item is i32
//     i32[]          item is i32
Node *list_item(Node *type) {
    bool is_ref = type && type->token->type == REF;
    if (is_ref)
        type = type->data_type;
    bool is_arr = type && type->token->type == ARRAY;
    if (is_arr)
        return type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_struct)
        return NULL;
    Node *data = find_child(type->declared, DECLARE, "data");
    bool has = data && data->data_type && data->data_type->token->type == ARRAY;
    if (!has)
        return NULL;
    return data->data_type->data_type;
}

//     fn push(value T)         item is T
//     fn push(...args T)       item is T, pack is Array<T>
Node *push_item(Node *push) {
    bool has = push && push->params_count >= 2 && push->params[1]->data_type;
    if (!has)
        return NULL;
    Node *type = push->params[1]->data_type;
    bool pack = (push->token->flags & TOKEN_PACK);
    if (!pack)
        return type;
    Node *item = list_item(type);
    if (item)
        return item;
    return type;
}

Node *find_parent(Node *owner) {
    Node *parent = NULL;
    if (owner->token->parent)
        parent = find_named(STRUCT, owner->token->parent);
    return parent;
}

bool is_parent(Node *type, Node *found) {
    bool is_none = type == NULL || found == NULL;
    bool is_struct = !is_none && type->token->type == STRUCT;
    is_struct = is_struct && found->token->type == STRUCT;
    bool cond0 = !is_struct || found->declared == NULL;
    if (cond0)
        return false;
    Node *owner = found->declared;
    while (true) {
        owner = find_parent(owner);
        bool cond1 = owner && owner != type->declared;
        if (!cond1) break;
    }
    return owner != NULL;
}

//     fn feed(a &Animal)
//     feed(&dog)       ok, first parent only
//     feed(dog)        ok when takes_value (operators)
bool fits_child(Node *type, Node *found, bool takes_value) {
    bool is_none = type == NULL || found == NULL;
    bool cond0 = is_none || type->token->type != REF;
    if (cond0)
        return false;
    bool is_ref = found->token->type == REF;
    if (is_ref)
        found = found->data_type;
    bool is_fit = is_ref || takes_value;
    return is_fit && is_parent(type->data_type, found);
}

//     f(5)          literal fits     5 into i64
//     f(a)          same type
//     f(&dog)       &Dog where &Animal
//     f(small)      i8 into i32
//
//     [1, 2]     fits Array<i32> the same way a declare does
bool fits_array_value(Node *value, Node *type) {
    bool is_list = value && value->token->type == ARRAY_VALUE;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_list || !is_struct)
        return false;
    Node *push = find_fn(type->declared, NONE, "push", NULL, 0);
    Node *item = push_item(push);
    bool has_item = item != NULL;
    if (!has_item)
        return false;
    for (int i = 0; i < value->children_count; i++) {
        if (!fits_field(value->children[i], item))
            return false;
    }
    return true;
}

//     {y: 26}     field value fits the struct field
bool fits_field(Node *value, Node *type) {
    bool is_none = value == NULL || type == NULL;
    if (is_none)
        return true;
    bool nested = value->token->type == STRUCT_VALUE && value->value_type == NULL;
    if (nested)
        return fits_struct_value(value, type) || fits_named_value(value, type);
    if (fits_array_value(value, type))
        return true;
    Node *found = value->value_type;
    if (found == NULL)
        return true;
    bool cond0 = fits_literal(value, type) || same_type(found, type);
    bool is_bytes = is_byte_array(found);
    bool is_text = is_bytes && has_assign(type, found);
    bool wide = can_widen(found, type);
    bool cond1 = cond0 || wide;
    bool cond2 = cond1 || is_text;
    return cond2;
}

//     {host: 1}     named struct, every given name is a field
bool fits_named_value(Node *value, Node *type) {
    if (type && type->token->type == REF)
        type = type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_struct)
        return false;
    Node *decl = type->declared;
    bool is_unnamed = decl->token->name && strncmp(decl->token->name, "unnamed", 7) == 0;
    if (is_unnamed)
        return false;
    for (int i = 0; i < value->children_count; i++) {
        Node *attr = value->children[i];
        Node *found = find_child(decl, DECLARE, attr->token->name);
        if (found == NULL)
            return false;
        if (attr->left && !fits_field(attr->left, found->data_type))
            return false;
    }
    return true;
}

//     {y: 26, m: 1}     every name is a field of the param struct
bool fits_struct_value(Node *value, Node *type) {
    if (type && type->token->type == REF)
        type = type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_struct)
        return false;
    Node *decl = type->declared;
    //     Point     named structs keep the first fitting overload
    bool is_unnamed = decl->token->name && strncmp(decl->token->name, "unnamed", 7) == 0;
    if (!is_unnamed)
        return false;
    for (int i = 0; i < value->children_count; i++) {
        Node *attr = value->children[i];
        Node *found = find_child(decl, DECLARE, attr->token->name);
        if (found == NULL)
            return false;
        if (attr->left && !fits_field(attr->left, found->data_type))
            return false;
    }
    return true;
}

//     a + b         +(&a, &b)
bool fits_types(Node *fn, Node **args, int count, bool is_op, bool text) {
    int expected = fn->params_count;
    int fixed = expected;
    if ((fn->token->flags & TOKEN_PACK) && fixed > 0)
        fixed -= 1;
    bool cond0 = (fn->token->flags & TOKEN_VARG) && count >= expected;
    bool is_pack = (fn->token->flags & TOKEN_PACK) && count >= fixed;
    bool ok = is_op || cond0 || is_pack || expected == count;
    int last = fixed;
    if (is_pack)
        last = count;
    Node *pack = NULL;
    if (is_pack && fn->params_count > 0)
        pack = list_item(fn->params[fn->params_count - 1]->data_type);
    for (int j = 0; ; j++) {
        bool cond1 = ok && j < last && j < count;
        if (!cond1) break;
        Node *found = args[j]->value_type;
        Node *type = NULL;
        bool in_params = j < fn->params_count;
        if (in_params)
            type = fn->params[j]->data_type;
        bool extra = is_pack && j >= fixed;
        if (extra)
            type = pack;
        bool missing = extra && type == NULL;
        if (missing) {
            ok = false;
            break;
        }
        //     take(x Any)     any value packs
        bool want_any = is_any(type);
        if (want_any)
            continue;
        //     {year: 26}     no type yet     match the param fields
        bool is_value = args[j]->token->type == STRUCT_VALUE && found == NULL;
        if (is_value) {
            //     {year: 26}     unnamed param     {value: 1, next: 2}     named Node
            bool unnamed_fit = fits_struct_value(args[j], type);
            bool named_fit = fits_named_value(args[j], type);
            ok = unnamed_fit || named_fit;
            continue;
        }
        bool is_ref = type && type->token->type == REF;
        bool takes_ref = is_op && is_ref && found && found->token->type != REF;
        bool is_child = fits_child(type, found, is_op);
        if (takes_ref)
            type = type->data_type;
        bool cond2 = fits_literal(args[j], type) || same_type(found, type);
        //     take([1, 2])     Array param     not operator =
        cond2 = cond2 || (!is_op && fits_array_value(args[j], type));
        //     T = &Node     name of that ref reads as Node, still fits &Node
        bool is_name = args[j]->token->type == ID && args[j]->declared;
        bool same_ref = is_ref && is_name && has_ref_type(args[j]);
        same_ref = same_ref && same_type(args[j]->declared->value_type, type);
        //     first()     returns &Node, also reads as Node
        bool is_call = returns_ref(args[j]);
        bool call_ref = is_ref && is_call && same_type(args[j]->declared->ret_type, type);
        same_ref = same_ref || call_ref;
        //     "hi"     i8[]     String param via operator =
        //     ages["ada"]     operator, only when no i8[] overload fits
        bool is_bytes = is_byte_array(found);
        bool is_assign = is_bytes && has_assign(type, found);
        bool is_text = text && is_assign;
        bool cond3 = cond2 || same_ref;
        bool cond4 = cond3 || is_child;
        bool cond5 = cond4 || can_widen(found, type);
        bool cond6 = cond5 || is_text;
        ok = cond6;
    }
    return ok;
}

//     +     operator+        in     operator.in
//     []    operator[]       clean  operator.clean
//     inner scope first, then out
char *op_name(Type type) {
    char *word = NULL;
    if (type == BAND)
        word = "&";
    if (type == LBRACK)
        word = "[]";
    if (type == CLEAN)
        word = "clean";
    for (int i = 0; word == NULL && specials[i].value; i++) {
        if (specials[i].token.type == type)
            word = specials[i].value;
    }
    for (int i = 0; word == NULL && keywords[i].value; i++) {
        if (keywords[i].token.type == type)
            word = keywords[i].value;
    }
    if (word == NULL)
        return NULL;
    char *dot = "";
    if (type == IN || type == CLEAN)
        dot = ".";
    return fmt("operator%s%s", dot, word);
}

//     find_fn(NULL, 0, "add", args, 2)       add(1, 2)
//     find_fn(NULL, ADD, NULL, args, 2)      a + b  ->  "operator+"
//     find_fn(point, 0, "make", ...)         one struct / mod
//
//     overloads     first whose params fit
//     named, none fit     first with that name     error can show it
//     operator in         3 params
Node *find_fn(Node *scope, Type symbol, char *name, Node **args, int count) {
    bool is_op = name == NULL;
    if (is_op)
        name = op_name(symbol);
    int size = count;
    if (symbol == IN)
        size = 3;
    int top = ura.scopes_count - 1;
    if (scope)
        top = -1;
    Node *named = NULL;
    for (int i = top; i >= -1; i--) {
        Node *at = ura.tree;
        if (i >= 0)
            at = ura.scopes[i];
        if (scope)
            at = scope;
        for (int j = 0; j < at->children_count; j++) {
            Node *fn = at->children[j];
            Type kind = fn->token->type;
            bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
            bool has_name = is_fn && fn->token->name && name;
            bool same = has_name && strcmp2(fn->token->name, name);
            bool is_body = kind == FN_DEC;
            bool right_size = is_body && fn->params_count == size;
            bool cond4 = same && (!is_op || right_size);
            if (!cond4)
                continue;
            if (named == NULL)
                named = fn;
            bool is_in = symbol == IN;
            bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
            bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
            bool has_refs = !is_in || (is_ref1 && is_ref2);
            bool cond5 = has_refs && fits_types(fn, args, count, is_op, !is_op);
            if (cond5)
                return fn;
        }
    }
    //     ages["ada"]     i8[] fits a String key when no exact overload exists
    if (is_op) {
        for (int i = top; i >= -1; i--) {
            Node *at = ura.tree;
            if (i >= 0)
                at = ura.scopes[i];
            if (scope)
                at = scope;
            for (int j = 0; j < at->children_count; j++) {
                Node *fn = at->children[j];
                Type kind = fn->token->type;
                bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
                bool has_name = is_fn && fn->token->name && name;
                bool same = has_name && strcmp2(fn->token->name, name);
                bool is_body = kind == FN_DEC;
                bool right_size = is_body && fn->params_count == size;
                bool cond4 = same && right_size;
                if (!cond4)
                    continue;
                bool is_in = symbol == IN;
                bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
                bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
                bool has_refs = !is_in || (is_ref1 && is_ref2);
                bool cond5 = has_refs && fits_types(fn, args, count, is_op, true);
                if (cond5)
                    return fn;
            }
        }
        return NULL;
    }
    return named;
}

//     date({year: 26})     how many overloads fit this call
int count_fits(Node *scope, Type symbol, char *name, Node **args, int count) {
    bool is_op = name == NULL;
    if (is_op)
        name = op_name(symbol);
    int size = count;
    if (symbol == IN)
        size = 3;
    if (scope == NULL)
        scope = ura.tree;
    int fits = 0;
    for (int j = 0; j < scope->children_count; j++) {
        Node *fn = scope->children[j];
        Type kind = fn->token->type;
        bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
        bool has_name = is_fn && fn->token->name && name;
        bool same = has_name && strcmp2(fn->token->name, name);
        bool is_body = kind == FN_DEC;
        bool right_size = is_body && fn->params_count == size;
        bool cond4 = same && (!is_op || right_size);
        if (!cond4)
            continue;
        bool is_in = symbol == IN;
        bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
        bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
        bool has_refs = !is_in || (is_ref1 && is_ref2);
        bool cond5 = has_refs && fits_types(fn, args, count, is_op, !is_op);
        if (cond5)
            fits++;
    }
    return fits;
}

Node *find_owner(Node *call) {
    Token *token = call->token;
    for (int i = ura.scopes_count - 1; ; i--) {
        bool cond0 = i >= 0 && !(token->flags & TOKEN_METHOD);
        if (!cond0) break;
        Node *scope = ura.scopes[i];
        bool is_local = scope->token->type != STRUCT;
        Node **args = call->children;
        int count = call->children_count;
        bool cond1 = is_local && find_fn(scope, NONE, token->name, args, count);
        if (cond1)
            return scope;
    }
    if (!(token->flags & TOKEN_METHOD))
        return ura.tree;
    if (!assert_receiver(call))
        return NULL;
    Node *type = call->children[0]->value_type;
    if (type && type->token->type == REF)
        type = type->data_type;
    if (type == NULL)
        return NULL;
    return type->declared;
}

Node *find_named(Type type, char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *found = find_child(ura.scopes[i], type, name);
        if (found)
            return found;
    }
    return find_child(ura.tree, type, name);
}

//     /tmp/app/@/orm/_.ura     orm
//     ~/.ura/deps/orm@0.0.1/_.ura     orm
char *pkg_of_path(char *path) {
    if (path == NULL)
        return NULL;
    char *at = strstr(path, "/@/");
    if (at) {
        char *name = at + 3;
        return fmt("%.*s", (int)strcspn(name, "/"), name);
    }
    char *deps = strstr(path, "/.ura/deps/");
    if (deps) {
        char *name = deps + strlen("/.ura/deps/");
        return fmt("%.*s", (int)strcspn(name, "/@"), name);
    }
    return NULL;
}

bool file_uses(ucgFile *file, char *pkg) {
    bool none = file == NULL || pkg == NULL;
    if (none)
        return false;
    for (int i = 0; i < ura.use_files_count; i++) {
        bool same_file = ura.use_files[i] == file;
        bool same_pkg = ura.use_pkgs[i] && strcmp2(ura.use_pkgs[i], pkg);
        if (same_file && same_pkg)
            return true;
    }
    return false;
}

//     type Table = Orm::Table     Orm::Table
char *alias_target(Node *alias) {
    Node *type = alias ? alias->data_type : NULL;
    if (type == NULL)
        return "T";
    char *text = "";
    for (int i = 0; i < type->children_count; i++) {
        if (type->children[i]->token->name)
            text = fmt("%s%s::", text, type->children[i]->token->name);
    }
    if (type->token->name)
        text = fmt("%s%s", text, type->token->name);
    if (text[0] == 0)
        return "T";
    return text;
}

bool alias_visible(Node *alias, ucgFile *file) {
    bool none = alias == NULL || alias->token->file == NULL || file == NULL;
    if (none)
        return false;
    if (alias->token->file == file)
        return true;
    char *pkg = pkg_of_path(alias->token->file->path);
    char *here = pkg_of_path(file->path);
    bool same_pkg = pkg && here && strcmp2(pkg, here);
    if (same_pkg)
        return true;
    if (file_uses(file, pkg))
        return true;
    char *path = alias->token->file->path;
    for (int i = 0; i < ura.use_files_count; i++) {
        bool same_file = ura.use_files[i] == file && ura.use_paths[i] && path;
        if (!same_file)
            continue;
        if (strcmp2(ura.use_paths[i], path))
            return true;
        char *dir = dirname2(ura.use_paths[i]);
        bool under = dir && strncmp2(path, dir, strlen(dir));
        if (under)
            return true;
    }
    return false;
}

//     Table     local type Table wins
//     two packages     clash when the name is used
Node *find_alias(Token *at, char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *found = find_child(ura.scopes[i], TYPE_ALIAS, name);
        if (found)
            return found;
    }
    if (ura.tree == NULL || at == NULL)
        return find_named(TYPE_ALIAS, name);
    Node *local = NULL;
    int locals = 0;
    Node *seen = NULL;
    Node *other = NULL;
    int visibles = 0;
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *child = ura.tree->children[i];
        bool is_alias = child->token->type == TYPE_ALIAS && child->token->name;
        bool same = is_alias && strcmp2(child->token->name, name);
        if (!same)
            continue;
        bool mine = child->token->file && at->file && child->token->file == at->file;
        if (mine) {
            locals++;
            local = child;
            continue;
        }
        if (!alias_visible(child, at->file))
            continue;
        visibles++;
        if (seen == NULL)
            seen = child;
        else if (other == NULL)
            other = child;
    }
    bool pick = locals == 1;
    if (pick)
        return local;
    bool clash = locals > 1 || (locals == 0 && visibles > 1);
    if (clash) {
        char *left = "one";
        char *right = "another";
        Node *first = local ? local : seen;
        Node *second = locals > 1 ? local : other;
        if (locals > 1) {
            first = NULL;
            for (int i = 0; i < ura.tree->children_count; i++) {
                Node *child = ura.tree->children[i];
                bool is_alias = child->token->type == TYPE_ALIAS && child->token->name;
                bool same = is_alias && strcmp2(child->token->name, name);
                bool mine = same && child->token->file && at->file && child->token->file == at->file;
                if (!mine)
                    continue;
                if (first == NULL)
                    first = child;
                else {
                    second = child;
                    break;
                }
            }
        }
        char *pkg1 = first && first->token->file ? pkg_of_path(first->token->file->path) : NULL;
        char *pkg2 = second && second->token->file ? pkg_of_path(second->token->file->path) : NULL;
        if (pkg1)
            left = pkg1;
        else if (first)
            left = alias_target(first);
        if (pkg2)
            right = pkg2;
        else if (second)
            right = alias_target(second);
        char *msg = fmt("'%s' comes from both %s and %s", name, left, right);
        char *fix = fmt("pick one, like: type %s = %s", name, alias_target(first));
        assert_error(at, msg, fix);
        return first;
    }
    if (locals == 0 && visibles == 1)
        return seen;
    return NULL;
}

Node *find_module(Node *path) {
    Token *at = path->token;
    Node *module = NULL;
    if (at->type == ID)
        module = find_named(MODULE, at->name);
    if (at->type == DOUBLE_DOTS) {
        Node *outer = find_module(path->left);
        if (outer == NULL)
            return NULL;
        at = path->right->token;
        module = find_child(outer, MODULE, at->name);
    }
    assert_found(at, module, "unknown module or type", fmt("mod %s:", at->name));
    return module;
}

void analyze_type(Node *type) {
    if (type == NULL)
        return;
    Token *token = type->token;
    if (includes(token->type, ARRAY, REF, NULL))
        analyze_type(type->data_type);
    if (token->type == FN_TYPE) {
        for (int i = 0; i < type->children_count; i++)
            analyze_type(type->children[i]);
        analyze_type(type->data_type);
        return;
    }
    if (token->type != STRUCT)
        return;
    //     {x: 1, y: 2}     unnamed struct, declared already set
    bool is_unnamed = type->declared && token->name && strncmp(token->name, "unnamed", 7) == 0;
    if (is_unnamed)
        return;
    //     type Opt = Maybe<i32>     Opt is the target
    bool is_bare = type->children_count == 0 && token->name;
    Node *alias = NULL;
    if (is_bare)
        alias = find_alias(token, token->name);
    if (alias && alias->data_type) {
        analyze_type(alias->data_type);
        type[0] = alias->data_type[0];
        return;
    }
    type->declared = find_named(STRUCT, token->name);
    //     Flag     not a struct, maybe enum or spec
    Node *named = NULL;
    bool cond0 = type->declared == NULL && type->children_count == 0;
    if (cond0)
        named = find_named(ENUM, token->name);
    //     Status          core spec
    //     Http::Status    nested enum
    bool nested_enum = named && find_child(ura.tree, ENUM, token->name) == NULL;
    nested_enum = nested_enum && find_child(ura.tree, SPEC, token->name);
    if (nested_enum)
        named = NULL;
    bool cond1 = cond0 && named == NULL;
    if (cond1)
        named = find_named(SPEC, token->name);
    if (named) {
        token->type = named->token->type;
        if (token->type == ENUM)
            token->bits = 32;
        type->declared = named;
        return;
    }
    if (type->children_count) {
        Node *module = find_named(MODULE, type->children[0]->token->name);
        for (int i = 1; ; i++) {
            bool cond1 = module && i < type->children_count;
            if (!cond1) break;
            module = find_child(module, MODULE, type->children[i]->token->name);
        }
        type->declared = NULL;
        Node *named = NULL;
        if (module) {
            named = find_child(module, STRUCT, token->name);
            if (named == NULL)
                named = find_child(module, ENUM, token->name);
            if (named == NULL)
                named = find_child(module, SPEC, token->name);
            if (named == NULL)
                named = find_child(module, TYPE_ALIAS, token->name);
        }
        if (named && named->token->type == TYPE_ALIAS && named->data_type) {
            analyze_type(named->data_type);
            type[0] = named->data_type[0];
            return;
        }
        if (named) {
            token->type = named->token->type;
            if (token->type == ENUM)
                token->bits = 32;
            type->declared = named;
            return;
        }
    }
    //     a Maybe = Maybe<i32>::some(5)     leave open, ASSIGN fills
    bool is_open = type->declared == NULL && token->name;
    is_open = is_open && strchr(token->name, '<') == NULL;
    is_open = is_open && find_template(token->name);
    if (is_open)
        return;
    char *fix = fmt("struct %s:", token->name);
    assert_found(token, type->declared, "unknown type", fix);
}

void analyze_fn(Node *fn) {
    for (int i = 0; i < fn->params_count; i++)
        analyze_type(fn->params[i]->data_type);
    analyze_type(fn->ret_type);
}

void analyze_scope(Node *node) {
    int count = 0;
    enter_scope(node);
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        // clang-format off
        switch (child->token->type) {
        case DECLARE: {
            //     pub mode i32 = 1     one global, not a field
            if (!(child->token->flags & TOKEN_PUB))
                child->token->index = count++;
            ura_analyze(child);
            break;
        }
        case STRUCT: case MODULE: case ENUM: analyze_scope(child); break;
        case SPEC: ura_analyze(child); break;
        case FN_DEC: case PROTO: analyze_fn(child); break;
        default: break;
        }
        // clang-format on
    }
    exit_scope();
}

bool fits_literal(Node *value, Node *type) {
    Node *found = value->value_type;
    Type kind = value->token->type;
    bool is_number = includes(kind, INT, FLOAT, NULL);
    bool is_literal = is_number && !(value->token->flags & TOKEN_TYPE);
    bool cond0 = !is_literal || !found || !type;
    if (cond0)
        return false;
    bool cond1 = found->token->type != kind || type->token->type != kind;
    if (cond1)
        return false;
    bool is_float = kind == FLOAT;
    bool is_same_bit = (value->token->bits == 1) == (type->token->bits == 1);
    return is_float || is_same_bit;
}

//     $"..." as i8[]     freed at end of line, not returned
bool is_byte_array(Node *type) {
    if (type == NULL || type->token->type != ARRAY)
        return false;
    Node *item = type->data_type;
    return item && item->token->type == INT && item->token->bits == 8;
}

//     a Maybe = ...     Maybe has no <i32> yet
bool is_open_template(Node *type) {
    while (type && includes(type->token->type, REF, ARRAY, NULL))
        type = type->data_type;
    if (type == NULL || type->token->name == NULL)
        return false;
    if (type->declared || strchr(type->token->name, '<'))
        return false;
    return find_template(type->token->name) != NULL;
}

//     a Maybe = Maybe<i32>::some(5)     declare becomes Maybe<i32>
bool fill_template_decl(Node *decl, Node *got) {
    Node *leaf = decl->data_type;
    while (leaf && includes(leaf->token->type, REF, ARRAY, NULL))
        leaf = leaf->data_type;
    Node *have = got;
    if (have && have->token->type == REF)
        have = have->data_type;
    char *prefix = fmt("%s<", leaf->token->name);
    int n = strlen(prefix);
    bool ok = have && have->token->name && strncmp2(have->token->name, prefix, n);
    ok = ok && have->declared;
    if (!ok) {
        char *msg = fmt("expected %s<...>", leaf->token->name);
        if (got && got->token->name)
            msg = fmt("expected %s<...>, found '%T'", leaf->token->name, got);
        assert_error(decl->token, msg, fmt("write it: %s %s<T> = ...", decl->token->name,
            leaf->token->name));
        return false;
    }
    leaf->token->name = have->token->name;
    leaf->token->type = have->token->type;
    if (have->token->type == ENUM)
        leaf->token->bits = 32;
    leaf->declared = have->declared;
    decl->value_type = decl->data_type;
    return true;
}

//     a Maybe<i32> = Maybe::some(5)     rewrite Maybe to Maybe<i32>
void inject_instance(Node *expr, Node *want) {
    if (expr == NULL || want == NULL)
        return;
    if (want->token->type == REF)
        want = want->data_type;
    if (want == NULL || want->token->name == NULL)
        return;
    if (strchr(want->token->name, '<') == NULL)
        return;
    Node *at = expr;
    while (at->token->type == DOUBLE_DOTS && at->left &&
           at->left->token->type == DOUBLE_DOTS)
        at = at->left;
    bool cond0 = at->token->type == DOUBLE_DOTS && at->left;
    if (!cond0)
        return;
    Node *id = at->left;
    if (id->token->type != ID || id->token->name == NULL)
        return;
    if (strchr(id->token->name, '<'))
        return;
    if (find_template(id->token->name) == NULL)
        return;
    char *prefix = fmt("%s<", id->token->name);
    int n = strlen(prefix);
    if (!strncmp2(want->token->name, prefix, n))
        return;
    id->token->name = want->token->name;
}

//     Map::new()     needs Map<K, V> from the place
bool is_open_instance(Node *expr) {
    if (expr == NULL || expr->token->type != DOUBLE_DOTS)
        return false;
    Node *id = expr->left;
    while (id && id->token->type == DOUBLE_DOTS)
        id = id->left;
    bool named = id && id->token->type == ID && id->token->name;
    if (!named)
        return false;
    if (strchr(id->token->name, '<'))
        return false;
    return find_template(id->token->name) != NULL;
}

void fill_place(Node *value, Node *want) {
    if (value == NULL)
        return;
    bool open = is_open_instance(value);
    inject_instance(value, want);
    if (open)
        ura_analyze(value);
}

bool slot_owner(Node *fn, Node *type) {
    bool has = fn && fn->params_count >= 3 && fn->params[0]->data_type;
    if (!has)
        return false;
    Node *owner = fn->params[0]->data_type;
    if (owner->token->type == REF)
        owner = owner->data_type;
    return same_type(owner, type);
}

Node *slot_index(Node *index, Node *want) {
    bool is_enum = index->value_type && index->value_type->token->type == ENUM;
    bool want_int = want && want->token->type == INT && want->token->bits == 32;
    want_int = want_int && !(want->token->flags & TOKEN_UINT);
    if (is_enum && want_int)
        return new_cast(index, want);
    set_literal_type(index, want);
    index = widen(index, want);
    return analyze_copy(index, want, false);
}

Node *find_slot_set(Node *type, Node **index, Node **value) {
    for (int i = ura.scopes_count - 1; i >= -1; i--) {
        Node *at = ura.tree;
        if (i >= 0)
            at = ura.scopes[i];
        for (int j = 0; j < at->children_count; j++) {
            Node *fn = at->children[j];
            bool named = fn->token->type == FN_DEC && fn->token->name;
            named = named && strcmp2(fn->token->name, "operator[]=");
            if (!named || !slot_owner(fn, type))
                continue;
            Node *want_index = fn->params[1]->data_type;
            Node *want_value = fn->params[2]->data_type;
            if (want_index->token->type == REF)
                want_index = want_index->data_type;
            if (want_value->token->type == REF)
                want_value = want_value->data_type;
            Node *try_index = slot_index(*index, want_index);
            Node *try_value = *value;
            set_literal_type(try_value, want_value);
            try_value = widen(try_value, want_value);
            try_value = analyze_copy(try_value, want_value, false);
            bool index_ok = try_index->value_type && same_type(try_index->value_type, want_index);
            bool value_ok = try_value->value_type && same_type(try_value->value_type, want_value);
            if (index_ok && value_ok) {
                *index = try_index;
                *value = try_value;
                return fn;
            }
        }
    }
    return NULL;
}

void set_literal_type(Node *literal, Node *type) {
    //     p Point = if ok: {x: 1} else: {x: 2}
    //     if a: if b: {x: 1} else: {x: 2} else: {x: 3}
    //     inner if after ':'     is_value still false
    bool is_if = literal->token->type == IF;
    if (is_if) {
        literal->token->flags |= TOKEN_VALUE;
        for (Node *branch = literal; branch; branch = branch->next) {
            Node *value = branch_value(branch);
            if (value)
                set_literal_type(value, type);
        }
        literal->value_type = type;
        return;
    }
    bool is_match = literal->token->type == MATCH;
    if (is_match) {
        literal->token->flags |= TOKEN_VALUE;
        for (int i = 0; i < literal->children_count; i++) {
            Node *value = branch_value(literal->children[i]);
            bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
            gone = gone || leaves(value);
            if (value && !gone)
                set_literal_type(value, type);
        }
        literal->value_type = type;
        return;
    }
    bool is_array = literal->token->type == ARRAY_VALUE;
    //     [ [1] = 10 ]     operator []=     Array / Map
    //     before raw T[] fill     else [1] = 10 is a value
    bool is_slot = is_array && literal->children_count > 0;
    bool any_slot = false;
    bool all_slot = is_slot;
    for (int i = 0; is_slot && i < literal->children_count; i++) {
        Node *child = literal->children[i];
        bool one = child->token->type == ASSIGN && child->left;
        one = one && child->left->token->type == ARRAY_VALUE;
        one = one && child->left->children_count == 1;
        if (one)
            any_slot = true;
        else
            all_slot = false;
    }
    bool want_struct = takes_operator(type) && type->declared;
    if (any_slot && !all_slot) {
        assert_error(literal->token, "indexed and plain items can't mix in one literal", "[ [1] = 10 ]");
        return;
    }
    if (all_slot && want_struct) {
        bool ok = true;
        Node *chosen = NULL;
        for (int i = 0; i < literal->children_count; i++) {
            Node *child = literal->children[i];
            Node *fn = find_slot_set(type, &child->left->children[0], &child->right);
            if (fn == NULL) {
                char *msg = fmt("'%T' has no operator '[]=' for this index and value", type);
                assert_error(child->token, msg, "operator []= (list &T, index i32, value V):");
                ok = false;
                break;
            }
            chosen = fn;
        }
        if (ok && chosen) {
            literal->declared = chosen;
            literal->value_type = type;
        }
        return;
    }
    if (all_slot) {
        assert_error(literal->token, "indexed items need a type with operator '[]='", "[ [1] = 10 ]");
        return;
    }
    bool cond0 = is_array && type && type->token->type == ARRAY;
    if (cond0) {
        for (int i = 0; i < literal->children_count; i++) {
            fill_place(literal->children[i], type->data_type);
            set_literal_type(literal->children[i], type->data_type);
        }
        literal->value_type = type;
        return;
    }
    //     nums Array<i32> = [10, 20, 30]
    //     [10, 20, 30]     i32[], no length
    //     push(T)          fill one by one     clean frees that buffer
    bool is_struct = is_array && type && type->token->type == STRUCT;
    bool has_decl = is_struct && type->declared;
    Node *push = NULL;
    if (has_decl)
        push = find_fn(type->declared, NONE, "push", NULL, 0);
    Node *item = push_item(push);
    bool has_item = item != NULL;
    bool takes_value = item && item->token->type != REF;
    bool fits = takes_value;
    for (int i = 0; fits && i < literal->children_count; i++) {
        Node *child = literal->children[i];
        fill_place(child, item);
        set_literal_type(child, item);
        child = widen(child, item);
        //     ["NONE"]     i8[]     push wants String     same as a call arg
        child = analyze_copy(child, item, false);
        literal->children[i] = child;
        bool has_type = child->value_type != NULL;
        fits = has_type && same_type(child->value_type, item);
    }
    if (fits) {
        literal->declared = push;
        literal->value_type = type;
        return;
    }
    //     p Point = {x: 1}     x takes Point.x's type
    //     n i32 = {x: 1}       data_type keeps i32 for the error
    bool is_value = literal->token->type == STRUCT_VALUE;
    if (is_value)
        literal->data_type = type;
    bool cond1 = is_value && type && type->token->type == STRUCT;
    bool cond2 = cond1 && type->declared;
    if (cond2) {
        Node *decl = type->declared;
        for (int i = 0; i < literal->children_count; i++) {
            Node *attr = literal->children[i];
            Token *name = attr->token;
            Node *found = find_child(decl, DECLARE, name->name);
            if (!assert_attr(decl, name, found))
                continue;
            Node *want = found->data_type;
            attr->declared = found;
            name->index = found->token->index;
            if (attr->left == NULL) {
                char *msg = fmt("'{%s}' unpacks only on the left of '='", name->name);
                assert_error(name, msg, "write it like: {name, age} = value");
                continue;
            }
            fill_place(attr->left, want);
            attr->left = analyze_copy(attr->left, want, false);
            set_literal_type(attr->left, want);
            attr->left = widen(attr->left, want);
        }
        literal->value_type = type;
    }
    //     t f32 = 0.8 - 0.28     literals take f32 too
    bool is_math = includes(literal->token->type, ADD, SUB, MUL, DIV, MOD, NEG, NULL);
    bool cond3 = is_math && type && literal->left;
    if (cond3) {
        set_literal_type(literal->left, type);
        if (literal->right)
            set_literal_type(literal->right, type);
        bool is_left = same_type(literal->left->value_type, type);
        bool is_right = !literal->right || same_type(literal->right->value_type, type);
        bool cond4 = is_left && is_right && literal->left->value_type;
        if (cond4)
            literal->value_type = type;
    }
    if (fits_literal(literal, type))
        literal->value_type = type;
}

Node *type_of_decl(Node *decl) {
    Node *type = new_node(copy_token(decl->token, STRUCT));
    type->token->flags |= TOKEN_TYPE;
    type->declared = decl;
    return type;
}

//     {Image: "x", n: 1}     no place type     name the fields from the values
void infer_struct_value(Node *literal) {
    if (literal == NULL || literal->token->type != STRUCT_VALUE)
        return;
    if (literal->value_type)
        return;
    Node *decl = new_node(copy_token(literal->token, STRUCT));
    for (int i = 0; i < literal->children_count; i++) {
        Node *attr = literal->children[i];
        Node *value = attr->left;
        if (value == NULL)
            return;
        if (value->token->type == STRUCT_VALUE)
            infer_struct_value(value);
        if (value->value_type == NULL)
            return;
        Token *name = copy_token(attr->token, DECLARE);
        Node *field = new_node(name);
        field->data_type = value->value_type;
        append(decl->children, field);
    }
    Node *found = intern_unnamed(decl);
    analyze_scope(found);
    Node *type = type_of_decl(found);
    set_literal_type(literal, type);
}

bool can_widen(Node *from, Node *to) {
    bool is_int = from->token->type == INT && to->token->type == INT;
    bool is_bool = from->token->bits == 1;
    bool is_wider = !is_bool && to->token->bits > from->token->bits;
    bool is_safe = (from->token->flags & TOKEN_UINT) == (to->token->flags & TOKEN_UINT) || (from->token->flags & TOKEN_UINT);
    return is_int && is_wider && is_safe;
}

Node *new_cast(Node *value, Node *type) {
    Node *cast = new_node(copy_token(value->token, CAST));
    cast->left = value;
    cast->value_type = type;
    return cast;
}

Node *cast_vararg(Node *value) {
    Node *type = value->value_type;
    if (type == NULL)
        return value;
    bool is_small_int = type->token->type == INT && type->token->bits < 32;
    bool is_small_float = type->token->type == FLOAT && type->token->bits < 64;
    if (is_small_int)
        return new_cast(value, new_type(INT, 32, false));
    if (type->token->type == INT && type->token->bits > 32 && type->token->bits < 64)
        return new_cast(value, new_type(INT, 64, (type->token->flags & TOKEN_UINT) != 0));
    bool lacks_f80 = !X86_MACHINE || WINDOWS_MACHINE;
    if (lacks_f80 && type->token->type == FLOAT && type->token->bits > 64)
        return new_cast(value, new_type(FLOAT, 64, false));
    if (is_small_float)
        return new_cast(value, new_type(FLOAT, 64, false));
    return value;
}

Node *widen(Node *value, Node *type) {
    bool cond0 = value->value_type == NULL || type == NULL;
    bool cond1 = cond0 || !can_widen(value->value_type, type);
    if (cond1)
        return value;
    return new_cast(value, type);
}

//     Vec + Vec     Pair == Pair     both look up a user operator
bool takes_operator(Node *type) {
    return type && includes(type->token->type, STRUCT, SPEC, NULL);
}

bool analyze_operands(Node *node) {
    ura_analyze(node->left);
    ura_analyze(node->right);
    if (!assert_value(node->right, node->token))
        return false;
    Node *type = node->left->value_type;
    if (takes_operator(type)) {
        analyze_operator(node);
        return false;
    }
    //     1 + 9000000000     both literals, wider type wins
    Node *ltype = node->left->value_type;
    Node *rtype = node->right->value_type;
    bool is_pair = fits_literal(node->left, rtype) && fits_literal(node->right, ltype);
    bool cond1 = is_pair && ltype->token->bits < rtype->token->bits;
    if (cond1)
        set_literal_type(node->left, rtype);
    set_literal_type(node->right, node->left->value_type);
    set_literal_type(node->left, node->right->value_type);
    node->left = widen(node->left, node->right->value_type);
    node->right = widen(node->right, node->left->value_type);
    return true;
}

//     fn f(p Point, n i64, a &Animal)
//     f(q, 5, &dog)    ->    f(copy of q, 5 as i64, &dog as &Animal)
Node *new_any(Node *value) {
    Node *node = new_node(copy_token(value->token, ANY));
    node->left = value;
    node->value_type = any_type();
    return node;
}

void pack_args(Node *node, int fixed) {
    Node *list = new_node(copy_token(node->token, ARRAY_VALUE));
    Node *want = node->declared->params[node->declared->params_count - 1]->data_type;
    Node *item = list_item(want);
    bool any_pack = is_any(item);
    for (int i = fixed; i < node->children_count; i++) {
        Node *extra = node->children[i];
        if (any_pack)
            extra = new_any(extra);
        append(list->children, extra);
    }
    set_literal_type(list, want);
    node->children_count = fixed;
    append(node->children, list);
}

//     print(n i8)     n goes through cast_vararg
void convert_args(Node *node) {
    Node *fn = node->declared;
    int fixed = fn->params_count;
    if ((fn->token->flags & TOKEN_PACK) && fixed > 0)
        fixed -= 1;
    for (int i = 0; i < node->children_count; i++) {
        Node *arg = node->children[i];
        bool is_extra = i >= fn->params_count;
        bool is_c = (fn->token->flags & TOKEN_VARG) && is_extra;
        if (is_c) {
            node->children[i] = cast_vararg(arg);
            continue;
        }
        if (i >= fixed)
            break;
        Node *type = fn->params[i]->data_type;
        bool want_any = is_any(type);
        if (want_any) {
            infer_struct_value(arg);
            if (!is_any(arg->value_type))
                arg = new_any(arg);
            node->children[i] = arg;
            continue;
        }
        arg = analyze_copy(arg, type, false);
        //     T = &Node     name of that ref keeps the ref
        bool want_ref = type && type->token->type == REF;
        bool is_name = arg->token->type == ID && arg->declared;
        bool cond0 = want_ref && is_name && has_ref_type(arg);
        bool same_ref = cond0 && same_type(arg->declared->value_type, type);
        if (same_ref)
            arg->value_type = arg->declared->value_type;
        bool is_call = want_ref && returns_ref(arg);
        bool call_ref = is_call && same_type(arg->declared->ret_type, type);
        if (call_ref)
            arg->value_type = arg->declared->ret_type;
        set_literal_type(arg, type);
        arg = widen(arg, type);
        if (fits_child(type, arg->value_type, false))
            arg = new_cast(arg, type);
        node->children[i] = arg;
    }
    if ((fn->token->flags & TOKEN_PACK))
        pack_args(node, fixed);
}

//     b Point = make()     move
//     b Point = a          copy, operator =
//     return a             move
//
//     clean, no operator =     can't copy     double free
Node *analyze_copy(Node *value, Node *type, bool is_return) {
    //     [1, 2]     set_literal_type fills Array     the list is a temp
    bool is_list = value && value->token->type == ARRAY_VALUE;
    if (is_list)
        return value;
    Node *from = value->value_type;
    bool is_named = type && includes(type->token->type, STRUCT, SPEC, NULL);
    bool is_struct = is_named && from;
    if (!is_struct)
        return value;
    if (is_any(type) && same_type(type, from)) {
        bool is_local = value->token->type == ID && !has_ref_type(value);
        bool is_variable = includes(value->token->type, ID, DOT, ACCESS, NULL);
        is_variable = is_variable || returns_ref(value);
        bool is_move = !is_variable || (is_return && is_local);
        if (is_move)
            return value;
        Node *copy = new_node(copy_token(value->token, COPY));
        copy->value_type = type;
        append(copy->children, value);
        return copy;
    }
    bool is_same = same_type(type, from);
    bool is_local = value->token->type == ID && !has_ref_type(value);
    bool is_variable = includes(value->token->type, ID, DOT, ACCESS, NULL);
    //     a.first()     item still lives in a, copy like a[0]
    is_variable = is_variable || returns_ref(value);
    bool is_move = is_same && (!is_variable || (is_return && is_local));
    if (is_move)
        return value;
    Node *dest = new_node(copy_token(value->token, ID));
    dest->value_type = type;
    Node *args[] = { dest, value };
    Node *fn = find_fn(NULL, ASSIGN, NULL, args, 2);
    if (fn == NULL) {
        bool cond0 = is_same && needs_clean(type);
        if (cond0)
            assert_copy(value, type);
        return value;
    }
    Node *other = value;
    if (fn->params[1]->data_type->token->type == REF)
        other = new_addr(value);
    Node *copy = new_node(copy_token(value->token, COPY));
    copy->declared = fn;
    copy->value_type = type;
    append(copy->children, other);
    return copy;
}

Node *new_addr(Node *arg) {
    Node *addr = new_node(copy_token(arg->token, ADDR));
    addr->left = arg;
    addr->value_type = new_type(REF, 0, false);
    addr->value_type->data_type = arg->value_type;
    return addr;
}

//     operator + (a &Vec, b &Vec) Vec:
//     c = a + b      ->      c = +(&a, &b)
void analyze_operator(Node *node) {
    Node *args[] = { node->left, node->right };
    if (node->right->value_type == NULL)
        return;
    Node *fn = find_fn(NULL, node->token->type, NULL, args, 2);
    if (!assert_operator(node, fn))
        return;
    node->token->type = FN_CALL;
    node->token->name = fn->token->name;
    node->right = NULL;
    node->declared = fn;
    for (int i = 0; i < 2; i++) {
        Node *arg = args[i];
        Node *type = fn->params[i]->data_type;
        bool is_ref = type->token->type == REF;
        bool takes_ref = is_ref && arg->value_type->token->type != REF;
        if (takes_ref)
            arg = new_addr(arg);
        append(node->children, arg);
    }
    convert_args(node);
    node->value_type = fn->ret_type;
}

Node *branch_value(Node *branch) {
    int last = branch->children_count - 1;
    while (true) {
        bool cond0 = last >= 0 && branch->children[last]->token->type == CLEAN;
        bool cond1 = cond0 && branch->children[last]->declared;
        if (!cond1) break;
        last--;
    }
    if (last < 0)
        return NULL;
    return branch->children[last];
}

bool leaves(Node *node) {
    bool is_call = node && node->token->type == FN_CALL && node->declared;
    if (!is_call)
        return false;
    Node *fn = node->declared;
    bool is_fn = fn->token->type == FN_DEC;
    if (!is_fn)
        return false;
    return leaves(branch_value(fn));
}

char *format_of(Node *type) {
    Token *token = type->token;
    if (token->type == ENUM)
        return "%d";
    if (token->type == ARRAY) {
        Token *item = type->data_type->token;
        bool is_text = item->type == INT && item->bits == 8;
        if (is_text)
            return "%s";
        return NULL;
    }
    if (token->type == FLOAT) {
        if (token->bits <= 64)
            return "%f";
        if (X86_MACHINE && !WINDOWS_MACHINE && token->bits == 80)
            return "%Lf";
        return NULL;
    }
    bool cond0 = token->type != INT || token->bits > 64;
    if (cond0)
        return NULL;
    if (token->bits == 1)
        return "%s";
    if ((token->flags & TOKEN_CHAR))
        return "%c";
    //     print('é')     $"..." builds the letter, arg is text
    if (token->bits == 21)
        return "%s";
    if (token->bits > 32)
        return (token->flags & TOKEN_UINT) ? "%llu" : "%lld";
    return (token->flags & TOKEN_UINT) ? "%u" : "%d";
}

Node *new_call(Token *token, Node *fn) {
    Node *call = new_node(copy_token(token, FN_CALL));
    call->token->name = fn->token->name;
    call->declared = fn;
    call->value_type = fn->ret_type;
    return call;
}

Node *analyze_operator_text(Token *token, Node *first) {
    Node *value = first;
    while (true) {
        bool is_enum = value->value_type && value->value_type->token->type == ENUM;
        bool cond0 = value->value_type && (format_of(value->value_type) == NULL || is_enum);
        if (!cond0) break;
        Node *type = value->value_type;
        Node *fn = find_fn(NULL, FORMAT, NULL, &value, 1);
        bool is_again = false;
        for (Node *at = value; at != first; at = at->children[0]->left)
            is_again = is_again || at->declared == fn;
        bool is_ref = fn && fn->params[0]->data_type->token->type == REF;
        bool ok = is_ref && fn->ret_type && !is_again;
        //     Flag.TOKEN_TYPE     no $     print 0
        if (is_enum && !ok)
            break;
        char *msg = fmt("'%T' has no operator '$'", type);
        char *fix = fmt("add it, like: operator $ (value &%T) i8[]:", type);
        if (is_again) {
            msg = fmt("operator $ of '%T' comes back to itself", type);
            fix = "make one of them return something else";
        }
        if (!assert_true(ok, token, msg, fix))
            break;
        Node *call = new_call(token, fn);
        append(call->children, new_addr(value));
        value = call;
    }
    return value;
}

Node *new_text(Token *token, char *text) {
    Node *node = new_node(copy_token(token, STRING_VALUE));
    node->token->string = text;
    ura_analyze(node);
    return node;
}

//     $"{line}"    ->    Line{a: Point{x: 1, y: 2}, b: Point{x: 3, y: 4}}
//
//     struct inside itself     {..}
//     array, no format         [..]
//     & attribute              &Point
void analyze_format_value(Node *node, Node *value) {
    Node *type = value->value_type;
    bool is_struct = type && type->token->type == STRUCT;
    bool is_plain = is_struct && find_fn(NULL, FORMAT, NULL, &value, 1) == NULL;
    if (!is_plain) {
        append(node->children, analyze_operator_text(node->token, value));
        return;
    }
    Node *decl = type->declared;
    bool is_again = false;
    for (Node *at = value; at->token->type == DOT; at = at->left)
        is_again = is_again || at->left->value_type->declared == decl;
    if (is_again) {
        append(node->children, new_text(node->token, "{..}"));
        return;
    }

    append(node->children, new_text(node->token, fmt("%s{", decl->token->name)));
    char *comma = "";
    for (int i = 0; i < decl->children_count; i++) {
        Node *attr = decl->children[i];
        if (attr->token->type != DECLARE || (attr->token->flags & TOKEN_PUB))
            continue;
        char *label = fmt("%s%s: ", comma, attr->token->name);
        append(node->children, new_text(node->token, label));
        comma = ", ";

        Node *dot = new_node(copy_token(node->token, DOT));
        dot->token->index = attr->token->index;
        dot->left = value;
        dot->right = new_node(attr->token);
        dot->value_type = attr->data_type;
        Type kind = attr->data_type->token->type;
        bool is_list = kind == ARRAY && format_of(attr->data_type) == NULL;
        bool is_hidden = is_list && find_fn(NULL, FORMAT, NULL, &dot, 1) == NULL;
        if (kind == REF) {
            char *name = fmt("%T", attr->data_type);
            append(node->children, new_text(node->token, name));
        } else if (is_hidden) {
            append(node->children, new_text(node->token, "[..]"));
        } else {
            analyze_format_value(node, dot);
        }
    }
    append(node->children, new_text(node->token, "}"));
}

void analyze_format(Node *node) {
    Node **values = node->children;
    int count = node->children_count;
    zero_init(node->children);
    for (int i = 0; i < count; i++) {
        ura_analyze(values[i]);
        analyze_format_value(node, values[i]);
    }

    char *format = "";
    for (int i = 0; i < node->children_count; i++) {
        Node *value = node->children[i];
        char *conv = NULL;
        if (value->value_type)
            conv = format_of(value->value_type);
        if (conv == NULL)
            return;
        format = fmt("%s%s", format, conv);
        //     'é'     unic stays i21, letter from the code point
        bool is_letter = value->value_type->token->bits == 21;
        if (value->value_type->token->bits != 1 && !is_letter)
            node->children[i] = cast_vararg(value);
    }
    Node *only = node->children_count == 1 ? node->children[0] : NULL;
    bool cond0 = only && only->value_type->token->type == ARRAY;
    if (cond0) {
        node[0] = only[0];
        return;
    }
    node->token->string = format;
    node->value_type = new_type(ARRAY, 0, false);
    node->value_type->data_type = new_type(INT, 8, false);
}

//     DOUBLE_DOTS                 SPEC_VALUE circle   declared: CASE circle
//     ├── ID Shape          ->    └── ATTR 0          declared: PARAM radius
//     └── FN_CALL circle              └── FLOAT 2.0
void analyze_spec_value(Node *node, Node *spec) {
    Node *member = node->right;
    for (int i = 0; i < member->children_count; i++)
        ura_analyze(member->children[i]);
    member->declared = find_child(spec, CASE, member->token->name);
    if (!assert_case(member, spec, false))
        return;
    convert_args(member);
    Node *found = member->declared;
    for (int i = 0; i < member->children_count; i++) {
        Node *value = member->children[i];
        Node *attr = new_node(copy_token(value->token, ATTR));
        attr->token->index = i;
        attr->left = value;
        attr->declared = found->params[i];
        member->children[i] = attr;
    }
    member->token->type = SPEC_VALUE;
    member->value_type = new_type(SPEC, 0, false);
    member->value_type->token->name = spec->token->name;
    member->value_type->declared = spec;
    node[0] = member[0];
}

//     CASE                         CASE
//     └── FN_CALL rect       ->    ├── DECLARE w &f32
//         ├── ID w                 ├── DECLARE h &f32
//         └── ID h                 └── ...the body
void analyze_match_spec(Node *branch, Node *spec) {
    int at = 0;
    for (int i = 0; i < branch->params_count; i++) {
        Node *value = branch->params[i];
        value->declared = find_child(spec, CASE, value->token->name);
        if (!assert_case(value, spec, true))
            continue;
        Node *found = value->declared;
        //     case a(x), b(y):     one stored     names must match that case
        bool is_alone = branch->params_count == 1 || value->children_count == 0;
        char *split = fmt("give it its own branch: case %s(...):", value->token->name);
        char *many = "a case with names must be alone in its branch";
        if (!assert_true(is_alone, value->token, many, split))
            continue;
        for (int j = 0; j < value->children_count; j++) {
            if (value->children[j]->token->type == DECLARE) {
                at++;
                continue;
            }
            Token *name = value->children[j]->token;
            char *fix = fmt("like: case %s(x):", value->token->name);
            bool ok = name->type == ID;
            if (!assert_true(ok, name, "expected a name for the value", fix))
                continue;
            Node *decl = new_node(copy_token(name, DECLARE));
            decl->data_type = new_type(REF, 0, false);
            decl->data_type->data_type = found->params[j]->data_type;
            decl->value_type = decl->data_type;
            value->children[j] = decl;
            //     fn f():
            //         x i32 = 1
            //         t = hold make()     hold sits after x
            append(branch->children, decl);
            for (int k = branch->children_count - 1; k > at; k--)
                branch->children[k] = branch->children[k - 1];
            branch->children[at++] = decl;
        }
    }
}

void analyze_call(Node *node, Node *scope) {
    //     a.next.show()     show(&a.next)     next is already &T
    //     env::get() ? x     the match re-reads a call that already resolved
    if (node->declared && node->value_type)
        return;
    bool is_method = (node->token->flags & TOKEN_METHOD) && node->children_count > 0;
    int start = 0;
    if (is_method) {
        start = 1;
        Node *recv = node->children[0];
        bool is_addr = recv->token->type == ADDR && recv->left;
        if (is_addr)
            ura_analyze(recv->left);
        //     a.next.show()     ->  show(&a.next)     next is already &T
        bool cond_ref = is_addr && recv->left->value_type;
        cond_ref = cond_ref && recv->left->value_type->token->type == REF;
        if (cond_ref)
            node->children[0] = recv->left;
        //     Flag::TOKEN_TYPE.has(bits)     enum methods take the value
        bool is_enum = is_addr && !cond_ref && recv->left->value_type;
        is_enum = is_enum && recv->left->value_type->token->type == ENUM;
        if (is_enum)
            node->children[0] = recv->left;
        //     p.move(1)     left already analyzed, finish &p
        bool keep_addr = is_addr && !cond_ref && !is_enum;
        if (keep_addr && assert_address(recv)) {
            Node *held = recv->left->value_type;
            bool is_ref = held && held->token->type == REF;
            if (is_ref)
                recv->value_type = held;
            if (!is_ref) {
                Node *ref = new_type(REF, 0, false);
                ref->data_type = held;
                recv->value_type = ref;
            }
        }
        if (!is_addr)
            ura_analyze(recv);
    }
    Node *owner = scope;
    if (owner == NULL)
        owner = find_owner(node);
    char *name = node->token->name;
    Node **args = node->children;
    Node *fn = NULL;
    //     app.get("/x", req Req) Res: body     analyze the handler first
    for (int i = start; i < node->children_count; i++) {
        Node *arg = node->children[i];
        if (arg->token->type != FN_DEC)
            continue;
        analyze_fn(arg);
        ura_analyze(arg);
        arg->value_type = fn_type_of(arg);
    }
    //     date({year: 26})     type the field values before overload pick
    for (int i = start; i < node->children_count; i++) {
        if (node->children[i]->token->type == STRUCT_VALUE)
            ura_analyze(node->children[i]);
    }
    //     f fn(i32) i32 = square
    //     f(1)     use the variable, not a fn named f
    Node *fn_var = NULL;
    if (!is_method) {
        Node *var = find_declare(name);
        Node *vt = var ? var->value_type : NULL;
        if (vt && vt->token->type == REF)
            vt = vt->data_type;
        if (var && vt && vt->token->type == FN_TYPE)
            fn_var = var;
    }
    if (fn_var) {
        Node *vt = fn_var->value_type;
        if (vt->token->type == REF)
            vt = vt->data_type;
        Node *sig = new_node(copy_token(fn_var->token, FN_DEC));
        sig->ret_type = vt->data_type;
        for (int i = 0; i < vt->children_count; i++) {
            Node *param = new_node(copy_token(fn_var->token, PARAM));
            param->token->name = fmt("arg%d", i);
            param->data_type = vt->children[i];
            param->value_type = param->data_type;
            append(sig->params, param);
        }
        node->left = fn_var;
        node->declared = sig;
        fn = sig;
    }
    if (owner && !fn)
        fn = find_fn(owner, NONE, name, args, node->children_count);
    //     take(Maybe::some(5))     fill Maybe from the param first
    for (int i = start; fn && i < node->children_count; i++) {
        if (node->children[i]->token->type == FN_DEC)
            continue;
        bool is_slot = i < fn->params_count;
        bool is_pack = (fn->token->flags & TOKEN_PACK) && fn->params_count > 0;
        bool pack_extra = is_pack && i >= fn->params_count - 1;
        if (pack_extra) {
            Node *item = list_item(fn->params[fn->params_count - 1]->data_type);
            inject_instance(node->children[i], item);
        }
        if (is_slot && !pack_extra)
            inject_instance(node->children[i], fn->params[i]->data_type);
        ura_analyze(node->children[i]);
    }
    for (int i = start; !fn && i < node->children_count; i++) {
        if (node->children[i]->token->type == FN_DEC)
            continue;
        ura_analyze(node->children[i]);
    }
    if (owner && !fn_var)
        node->declared = find_fn(owner, NONE, name, args, node->children_count);
    //     date({y: 1})     two overloads both have y
    bool has_value = false;
    for (int i = start; i < node->children_count; i++) {
        if (node->children[i]->token->type == STRUCT_VALUE)
            has_value = true;
    }
    bool many = has_value && owner && !fn_var;
    many = many && count_fits(owner, NONE, name, args, node->children_count) > 1;
    if (many)
        assert_error(node->token, fmt("'%s' is ambiguous", name),
            "use fields that fit only one form");
    //     nope()     undeclared     still report
    bool ok = owner && assert_call(node, scope);
    if (ok)
        convert_args(node);
    if (ok)
        node->value_type = node->declared->ret_type;
    //     a.last()     &i32, used as i32     like list[i]
    //     Array<&Node>.last()     stays &Node
    bool cond0 = ok && node->value_type;
    bool is_ref = cond0 && returns_ref(node);
    if (is_ref)
        node->value_type = node->value_type->data_type;
    if (ok && is_method && node->children_count > 0) {
        Node *recv = node->children[0]->value_type;
        if (recv && recv->token->type == REF)
            recv = recv->data_type;
        bool has_decl = recv && recv->declared;
        Node *push = NULL;
        if (has_decl)
            push = find_fn(recv->declared, NONE, "push", NULL, 0);
        Node *item = push_item(push);
        bool has_item = item != NULL;
        bool keep = item && item->token->type == REF;
        if (keep)
            node->value_type = item;
    }
}

bool is_unpack(Node *node) {
    if (node == NULL || node->token->type != STRUCT_VALUE)
        return false;
    if (node->children_count == 0)
        return false;
    for (int i = 0; i < node->children_count; i++) {
        if (node->children[i]->left)
            return false;
    }
    return true;
}

//     {name, age} = foo()
//     got0 unnamed = foo()
//     name = got0.name
//     age = got0.age
void analyze_unpack(Node *node) {
    Node *pat = node->left;
    ura_analyze(node->right);
    Node *from = node->right->value_type;
    bool is_ref = from && from->token->type == REF;
    if (is_ref)
        from = from->data_type;
    bool is_struct = from && from->token->type == STRUCT && from->declared;
    if (!is_struct) {
        char *msg = "unpack wants a struct";
        if (from)
            msg = fmt("can't unpack '%T'", from);
        assert_error(pat->token, msg, "use {name, age} = value");
        return;
    }
    Node *decl = from->declared;
    Token *tok = copy_token(pat->token, DECLARE);
    tok->name = fmt("got%d", pat->token->line);
    Node *got = new_node(tok);
    got->data_type = from;
    got->value_type = from;
    node->left = got;
    node->token->flags |= TOKEN_UNPACK;
    int insert_at = -1;
    if (ura.scope) {
        for (int j = 0; j < ura.scope->children_count; j++) {
            if (ura.scope->children[j] == node)
                insert_at = j;
        }
    }
    for (int i = 0; i < pat->children_count; i++) {
        Node *attr = pat->children[i];
        Token *name = attr->token;
        Node *field = find_child(decl, DECLARE, name->name);
        if (!assert_attr(decl, name, field))
            continue;
        Node *found = find_declare(name->name);
        Node *dest = NULL;
        bool known = found && found->value_type;
        if (known) {
            dest = new_node(copy_token(name, ID));
            dest->declared = found;
            dest->value_type = found->value_type;
            if (found->value_type->token->type == REF)
                dest->value_type = found->value_type->data_type;
            assert_type(dest, field->data_type);
        } else if (found) {
            Node *id = new_node(copy_token(name, ID));
            id->declared = found;
            assert_name(id);
            continue;
        } else {
            dest = new_node(copy_token(name, DECLARE));
            dest->data_type = field->data_type;
            dest->value_type = field->data_type;
            if (ura.scope) {
                append(ura.scope->children, dest);
                bool can_insert = insert_at >= 0;
                if (can_insert) {
                    insert_at++;
                    Node *last = ura.scope->children[ura.scope->children_count - 1];
                    int tail = ura.scope->children_count - 1 - insert_at;
                    Node **from = ura.scope->children + insert_at;
                    memmove(from + 1, from, tail * sizeof(Node *));
                    ura.scope->children[insert_at] = last;
                }
            }
        }
        Node *base = new_node(copy_token(got->token, ID));
        base->token->name = got->token->name;
        base->declared = got;
        base->value_type = from;
        Node *dot = new_node(copy_token(name, DOT));
        dot->left = base;
        dot->right = new_node(copy_token(name, ID));
        dot->token->index = field->token->index;
        dot->value_type = field->data_type;
        Token *asg_tok = copy_token(node->token, ASSIGN);
        asg_tok->flags &= ~TOKEN_UNPACK;
        Node *asg = new_node(asg_tok);
        asg->left = dest;
        asg->right = analyze_copy(dot, field->data_type, false);
        append(node->children, asg);
    }
    node->right = analyze_copy(node->right, from, false);
    set_literal_type(node->right, from);
    node->value_type = from;
}

//     x i32 = 1 + y        ASSIGN       value_type i32
//                          /    \
//                    DECLARE x   ADD    value_type i32
//                               /   \
//                          INT 1     ID y   declared -> the DECLARE of y
//
//     Color::red      ->  INT 0
//     math::add(1)    ->  add(1)
//     list[i]         ->  [](&list, i)
//     a + b           ->  +(&a, &b)
Node *spec_decl(Node *type) {
    if (type == NULL || type->token->type != SPEC || type->declared == NULL)
        return NULL;
    if (type->declared->token->type != SPEC)
        return NULL;
    return type->declared;
}

Node *spec_case_at(Node *spec, int want) {
    int seen = 0;
    for (int i = 0; spec && i < spec->children_count; i++) {
        Node *one = spec->children[i];
        if (one->token->type != CASE)
            continue;
        if (seen == want)
            return one;
        seen++;
    }
    return NULL;
}

int spec_case_count(Node *spec) {
    int count = 0;
    for (int i = 0; spec && i < spec->children_count; i++) {
        if (spec->children[i]->token->type == CASE)
            count++;
    }
    return count;
}

Node *coalesce_id(Token *from, char *name) {
    Token *token = copy_token(from, ID);
    token->name = name;
    return new_node(token);
}

Node *coalesce_case(Token *from, Node *one, bool named) {
    Node *branch = new_node(copy_token(from, CASE));
    Node *pattern = new_node(copy_token(from, FN_CALL));
    pattern->token->name = one->token->name;
    if (named) {
        for (int i = 0; i < one->params_count; i++)
            append(pattern->children, coalesce_id(from, fmt("__coalesce%d", i)));
    }
    append(branch->params, pattern);
    return branch;
}

Node *coalesce_keep(Token *from, char *spec_name, Node *one) {
    Node *call = new_node(copy_token(from, FN_CALL));
    call->token->name = one->token->name;
    for (int i = 0; i < one->params_count; i++)
        append(call->children, coalesce_id(from, fmt("__coalesce%d", i)));
    Node *path = new_node(copy_token(from, DOUBLE_DOTS));
    path->left = coalesce_id(from, spec_name);
    path->right = call;
    return path;
}

//     got ? fallback
//     the first case is the miss, and a later case keeps its value
//     got ? other
//     the same spec on the right keeps the spec
void analyze_coalesce(Node *node) {
    if (node->left == NULL || node->right == NULL) {
        if (node->left)
            ura_analyze(node->left);
        if (node->right)
            ura_analyze(node->right);
        if (node->left == NULL || !assert_value(node->left, node->token))
            return;
        if (node->right == NULL)
            assert_error(node->token, "expected a value after '?'", NULL);
        return;
    }
    ura_analyze(node->left);
    ura_analyze(node->right);
    if (!assert_value(node->left, node->token) || !assert_value(node->right, node->token))
        return;
    Node *left_type = node->left->value_type;
    Node *right_type = node->right->value_type;
    if (left_type == NULL)
        return;
    Node *spec = spec_decl(left_type);
    Node *miss = spec_case_at(spec, 0);
    if (spec == NULL || miss == NULL) {
        char *msg = fmt("'?' needs a spec on the left, found '%T'", left_type);
        assert_error(node->token, msg, "write it like: got ? fallback");
        return;
    }
    //     got ? {}     the literal has no type until the payload is known
    if (right_type == NULL) {
        int cases = spec_case_count(spec);
        Node *payload = NULL;
        bool same = cases >= 2;
        for (int i = 1; same && i < cases; i++) {
            Node *one = spec_case_at(spec, i);
            if (one == NULL || one->params_count != 1 || one->params[0]->data_type == NULL)
                same = false;
            else if (payload == NULL)
                payload = one->params[0]->data_type;
            else if (!same_type(payload, one->params[0]->data_type))
                same = false;
        }
        if (same && payload) {
            set_literal_type(node->right, payload);
            right_type = node->right->value_type;
        }
    }
    if (right_type == NULL)
        return;
    bool keep = right_type->token->type == SPEC && same_type(left_type, right_type);
    Node *payload = NULL;
    if (!keep) {
        int cases = spec_case_count(spec);
        if (cases < 2) {
            assert_error(node->token, "'?' needs a later case that holds one value", "keep the same spec on the right, or add a case with one value");
            return;
        }
        for (int i = 1; i < cases; i++) {
            Node *one = spec_case_at(spec, i);
            if (one == NULL || one->params_count != 1 || one->params[0]->data_type == NULL) {
                assert_error(node->token, "'?' needs each later case to hold one value", "keep the same spec on the right");
                return;
            }
            if (payload == NULL)
                payload = one->params[0]->data_type;
            else if (!same_type(payload, one->params[0]->data_type)) {
                assert_error(node->token, "'?' needs each later case to hold the same type", "keep the same spec on the right");
                return;
            }
        }
        set_literal_type(node->right, payload);
        node->right = widen(node->right, payload);
        node->right = analyze_copy(node->right, payload, false);
        right_type = node->right->value_type;
        bool fits = right_type && same_type(payload, right_type);
        if (!fits && right_type && right_type->token->type == REF)
            fits = same_type(payload, right_type->data_type);
        if (!fits) {
            char *msg = fmt("can't apply '?' to '%T' and '%T'", left_type, right_type);
            assert_error(node->token, msg, "the fallback must be the later case value, or the same spec");
            return;
        }
    }

    Node *left = node->left;
    Node *right = node->right;
    Token *at = node->token;
    char *spec_name = left_type->token->name;
    node->token = copy_token(at, MATCH);
    node->token->flags |= TOKEN_VALUE;
    node->left = left;
    node->right = NULL;

    Node *missed = coalesce_case(at, miss, false);
    append(missed->children, right);
    append(node->children, missed);
    int cases = spec_case_count(spec);
    for (int i = 1; i < cases; i++) {
        Node *one = spec_case_at(spec, i);
        Node *hit = coalesce_case(at, one, true);
        if (keep) {
            append(hit->children, coalesce_keep(at, spec_name, one));
        } else {
            append(hit->children, coalesce_id(at, "__coalesce0"));
        }
        append(node->children, hit);
    }
    ura_analyze(node);
}

void ura_analyze(Node *node) {
    // clang-format off
    switch (node->token->type) {
    case SCOPE: {
        //     fn main(): add(1, 2)
        //     fn add(a i32, b i32) i32:     header first, call works
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type == DECLARE)
                ura_analyze(child);
            //     type Opt = Maybe<i32>
            //     struct Box: x Opt     alias first
            if (includes(child->token->type, SPEC, TYPE_ALIAS, NULL))
                ura_analyze(child);
            if (includes(child->token->type, STRUCT, MODULE, ENUM, NULL))
                analyze_scope(child);
            if (includes(child->token->type, FN_DEC, PROTO, NULL))
                analyze_fn(child);
        }
        for (int i = 0; i < node->children_count; i++) {
            Type kind = node->children[i]->token->type;
            if (!includes(kind, DECLARE, SPEC, TYPE_ALIAS, NULL))
                ura_analyze(node->children[i]);
        }
        break;
    }
    case STRUCT: case MODULE: case ENUM: {
        analyze_scope(node);
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (includes(child->token->type, FN_DEC, STRUCT, MODULE, SPEC, ENUM, TYPE_ALIAS, NULL))
                ura_analyze(child);
        }
        exit_scope();
        break;
    }
    case FN_DEC: case PROTO: {
        enter_scope(node);
        for (int i = 0; i < node->params_count; i++)
            node->params[i]->value_type = node->params[i]->data_type;
        //     fn outer():
        //         bump()
        //         fn bump():     header first
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (includes(child->token->type, FN_DEC, PROTO, NULL))
                analyze_fn(child);
        }
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        break;
    }
    case FN_CALL: analyze_call(node, NULL); break;
    case ALLOCATOR: {
        ura_analyze(node->left);
        if (!assert_allocator(node->left))
            break;
        Node *type = node->left->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        ura.alloc_type = type;
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        break;
    }
    case RUN: {
        //     @run pool:     local void fn job();  call job
        ura_analyze(node->left);
        if (!assert_pool(node->left))
            break;
        Node *type = node->left->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        ura.thread_type = type;
        Token *tok = copy_token(node->token, FN_DEC);
        tok->name = "job";
        Node *job = new_node(tok);
        for (int i = 0; i < node->children_count; i++)
            append(job->children, node->children[i]);
        zero_init(node->children);
        append(node->children, job);
        enter_scope(node);
        analyze_fn(job);
        ura_analyze(job);
        exit_scope();
        break;
    }
    case LINK: {
        Token *token = node->token;
        if (token->name == NULL)
            break;
        token->string = ucg_find_lib(token->name, token->file);
        if (token->string == NULL) {
            char *msg = fmt("library '%s' not found", token->name);
            char *fix = "install it, or put it in the package's native/ folder";
            assert_error(token, msg, fix);
        }
        break;
    }
    case RETURN: {
        Node *fn = find_scope(FN_DEC);
        if (node->left) {
            inject_instance(node->left, fn->ret_type);
            ura_analyze(node->left);
            //     return $"..."     as i8[]     temp dies on return
            bool is_fmt = node->left->token->type == FORMAT;
            bool ret_bytes = is_byte_array(fn->ret_type);
            if (is_fmt && ret_bytes) {
                char *msg = "returning $\"...\" as i8[] frees the text";
                assert_error(node->left->token, msg, "return a String instead");
            }
            node->left = analyze_copy(node->left, fn->ret_type, true);
            //     fn f() &Node:     return keeps the ref
            Node *ret = fn->ret_type;
            bool ret_ref = ret && ret->token->type == REF;
            bool is_name = node->left->token->type == ID && node->left->declared;
            bool cond14 = ret_ref && is_name && has_ref_type(node->left);
            bool same_ref = cond14 && same_type(node->left->declared->value_type, ret);
            if (same_ref)
                node->left->value_type = node->left->declared->value_type;
            bool is_call = ret_ref && returns_ref(node->left);
            bool call_ref = is_call && same_type(node->left->declared->ret_type, ret);
            if (call_ref)
                node->left->value_type = node->left->declared->ret_type;
            set_literal_type(node->left, fn->ret_type);
            node->left = widen(node->left, fn->ret_type);
        }
        break;
    }
    case DECLARE: {
        analyze_type(node->data_type);
        node->value_type = node->data_type;
        break;
    }
    case ID: {
        //     x &i32                    x reads as i32
        //     f fn(i32) i32 = square    bare f is a fn value
        node->declared = find_declare(node->token->name);
        if (node->declared == NULL) {
            Node *found = find_named(FN_DEC, node->token->name);
            if (found == NULL)
                found = find_named(PROTO, node->token->name);
            if (found) {
                node->declared = found;
                node->value_type = fn_type_of(found);
                break;
            }
        }
        if (!assert_name(node))
            break;
        Node *type = node->declared->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        node->value_type = type;
        break;
    }
    case DOT: {
        //     b.at.x     b may be &T, read through the ref
        ura_analyze(node->left);
        bool cond0 = !assert_struct(node) || !assert_member(node);
        if (cond0)
            break;
        Node *type = node->left->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        Node *decl = type->declared;
        Node *attr = find_child(decl, DECLARE, node->right->token->name);
        if (!assert_attr(decl, node->right->token, attr))
            break;
        node->token->index = attr->token->index;
        node->value_type = attr->data_type;
        break;
    }
    case DOUBLE_DOTS: {
        //     Color::red           enum variant  ->  its number
        //     Point::new()         pub fn
        //     math::add()          mod fn
        //     col::Color::RED      Color is an enum in mod col
        //     g::Point::new()      Point is a struct in mod g
        Token *left = node->left->token;
        bool is_path = left->type == DOUBLE_DOTS;
        Node *module = NULL;
        if (is_path)
            module = find_module(node->left->left);
        Token *step = NULL;
        if (is_path && node->left->right)
            step = node->left->right->token;
        Node *inside = NULL;
        if (module && step)
            inside = find_child(module, ENUM, step->name);
        bool missed = module && step && inside == NULL;
        if (missed)
            inside = find_child(module, SPEC, step->name);
        missed = module && step && inside == NULL;
        if (missed)
            inside = find_child(module, STRUCT, step->name);
        Node *en = NULL;
        if (left->type == ID)
            en = find_named(ENUM, left->name);
        bool is_enum = inside && inside->token->type == ENUM;
        if (en == NULL && is_enum)
            en = inside;
        //     spec Status: ok()     Status::ok()
        bool is_call = node->right->token->type == FN_CALL;
        Node *same_spec = NULL;
        if (left->type == ID)
            same_spec = find_named(SPEC, left->name);
        bool spec_call = is_call && same_spec;
        if (en && !spec_call) {
            Token *name = node->right->token;
            Node *variant = find_child(en, ID, name->name);
            if (variant) {
                Token *value = copy_token(name, INT);
                value->name = NULL;
                value->flags &= ~TOKEN_TYPE;
                value->bits = 32;
                value->num = fmt("%d", variant->token->index);
                Node *type = new_type(ENUM, 32, false);
                type->token->name = en->token->name;
                type->declared = en;
                Node *literal = new_node(value);
                literal->value_type = type;
                node[0] = literal[0];
                break;
            }
            if (same_spec == NULL) {
                char *kind = fmt("enum '%s' has no variant", en->token->name);
                char *fix = fmt("enum %s: %s", en->token->name, name->name);
                assert_found(name, variant, kind, fix);
                break;
            }
        }
        Node *spec = NULL;
        if (left->type == ID)
            spec = find_named(SPEC, left->name);
        bool is_spec = inside && inside->token->type == SPEC;
        if (spec == NULL && is_spec)
            spec = inside;
        //     type Opt = Maybe<i32>     Opt::none()
        if (spec == NULL && left->type == ID) {
            Node *alias = find_alias(left, left->name);
            if (alias && alias->data_type) {
                analyze_type(alias->data_type);
                Node *target = alias->data_type;
                if (target->token->type == SPEC && target->declared)
                    spec = target->declared;
            }
        }
        if (spec) {
            analyze_spec_value(node, spec);
            break;
        }
        Node *member = node->right;
        Node *owner = NULL;
        if (left->type == ID)
            owner = find_named(STRUCT, left->name);
        bool is_struct = inside && inside->token->type == STRUCT;
        if (owner == NULL && is_struct)
            owner = inside;
        if (owner == NULL && left->type == ID) {
            Node *alias = find_alias(left, left->name);
            if (alias && alias->data_type) {
                analyze_type(alias->data_type);
                Node *target = alias->data_type;
                if (target->token->type == STRUCT && target->declared)
                    owner = target->declared;
            }
        }
        bool cond1 = owner && member->token->type != FN_CALL;
        if (cond1) {
            Node *attr = NULL;
            if (member->token->name)
                attr = find_child(owner, DECLARE, member->token->name);
            bool is_static = attr && (attr->token->flags & TOKEN_PUB);
            if (is_static) {
                member->declared = attr;
                if (assert_name(member))
                    member->value_type = attr->value_type;
                node[0] = member[0];
                break;
            }
            assert_pub(member->token, owner->token->name);
            break;
        }
        Node *scope = owner;
        bool prefix_missing = is_path && module == NULL;
        if (owner == NULL && !prefix_missing)
            scope = find_module(node->left);
        bool cond2 = scope && member->token->type == FN_CALL;
        if (cond2)
            analyze_call(member, scope);
        bool cond3 = scope && member->token->type == ID;
        if (cond3) {
            member->declared = find_child(scope, DECLARE, member->token->name);
            if (assert_name(member))
                member->value_type = member->declared->value_type;
        }
        if (scope)
            node[0] = member[0];
        break;
    }
    case ACCESS: {
        //     list[i] ? fallback     the match reads the index again
        bool ready = node->right == NULL && node->value_type;
        if (ready)
            break;
        ura_analyze(node->left);
        ura_analyze(node->right);
        Node *type = node->left->value_type;
        Node *index = node->right->value_type;
        bool is_struct = takes_operator(type);
        bool cond4 = !is_struct || index == NULL;
        if (cond4) {
            if (assert_access(node))
                node->value_type = node->left->value_type->data_type;
            break;
        }
        //     list[i]     [](&list, i)     returns &T
        Node *args[] = { node->left, node->right };
        Node *fn = find_fn(NULL, LBRACK, NULL, args, 2);
        bool ok = fn && fn->ret_type && fn->ret_type->token->type == REF;
        ok = ok && fn->params[0]->data_type->token->type == REF;
        char *msg = fmt("'%T' has no operator '[]' that takes '%T'", type, index);
        if (fn)
            msg = fmt("operator [] of '%T' must take &%T and return '&'", type, type);
        char *fix = fmt("write it like: operator [] (list &%T, i i32) &i32:", type);
        if (!assert_true(ok, node->token, msg, fix))
            break;
        Node *call = new_call(node->token, fn);
        append(call->children, new_addr(node->left));
        append(call->children, node->right);
        convert_args(call);
        node->left = call;
        node->right = NULL;
        node->value_type = fn->ret_type->data_type;
        Node *arr = type;
        if (arr && arr->token->type == REF)
            arr = arr->data_type;
        bool has_decl = arr && arr->declared;
        Node *push = NULL;
        if (has_decl)
            push = find_fn(arr->declared, NONE, "push", NULL, 0);
        Node *item = push_item(push);
        bool has_item = item != NULL;
        if (has_item)
            node->value_type = item;
        call->value_type = node->value_type;
        break;
    }
    case ADDR: {
        ura_analyze(node->left);
        if (!assert_address(node))
            break;
        //     slot &Node     &slot stays &Node
        Node *held = node->left->value_type;
        bool is_ref = held && held->token->type == REF;
        if (is_ref)
            node->value_type = held;
        if (!is_ref) {
            Node *ref = new_type(REF, 0, false);
            ref->data_type = held;
            node->value_type = ref;
        }
        break;
    }
    case LINE_NUMBER: case FILE_NAME: case FN_NAME: {
        //     ura::line 12     ura::filename "src/main.ura"     ura::function "main"
        Token *token = node->token;
        Node *fn = find_scope(FN_DEC);
        Type type = STRING_VALUE;
        if (token->type == LINE_NUMBER) {
            token->num = fmt("%d", token->line);
            token->bits = 32;
            type = INT;
        }
        if (token->type == FILE_NAME)
            token->string = relative_path(token->file);
        if (token->type == FN_NAME) {
            token->string = "";
            if (fn)
                token->string = fn->token->name;
        }
        token->type = type;
        ura_analyze(node);
        break;
    }
    case ARGC: {
        //     ura::argc     main's first C argument
        ura.flags |= URA_ARGS;
        node->value_type = new_type(INT, 32, false);
        break;
    }
    case ARGV: {
        //     ura::argv i8[][]     main's second C argument
        ura.flags |= URA_ARGS;
        Node *item = new_type(ARRAY, 0, false);
        item->data_type = new_type(INT, 8, false);
        Node *list = new_type(ARRAY, 0, false);
        list->data_type = item;
        node->value_type = list;
        break;
    }
    case INT: {
        Token *token = node->token;
        node->value_type = new_type(INT, token->bits, (token->flags & TOKEN_UINT));
        FLAG_PUT(node->value_type->token->flags, TOKEN_CHAR, (token->flags & TOKEN_CHAR));
        break;
    }
    case FLOAT: node->value_type = new_type(FLOAT, node->token->bits, false); break;
    case STRING_VALUE: {
        //     "hi"     i8[]
        Node *array = new_type(ARRAY, 0, false);
        array->data_type = new_type(INT, 8, false);
        node->value_type = array;
        break;
    }
    case ARRAY_VALUE: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool slot = child->token->type == ASSIGN && child->left;
            slot = slot && child->left->token->type == ARRAY_VALUE;
            slot = slot && child->left->children_count == 1;
            if (slot) {
                ura_analyze(child->left->children[0]);
                ura_analyze(child->right);
                child->value_type = child->right->value_type;
                continue;
            }
            if (!is_open_instance(child))
                ura_analyze(child);
        }
        Node *array = new_type(ARRAY, 0, false);
        if (node->children_count)
            array->data_type = node->children[0]->value_type;
        node->value_type = array;
        break;
    }
    case SPEC: {
        for (int i = 0; i < node->children_count; i++)
            analyze_fn(node->children[i]);
        break;
    }
    case TYPE_ALIAS: {
        analyze_type(node->data_type);
        break;
    }
    case STRUCT_VALUE: {
        //     {x: 1, y: 2}     type comes from the place
        for (int i = 0; i < node->children_count; i++) {
            Node *value = node->children[i]->left;
            if (value && !is_open_instance(value))
                ura_analyze(value);
        }
        break;
    }
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT: {
        if (analyze_operands(node))
            node->value_type = node->left->value_type;
        break;
    }
    case EQ: case NQ: case GT: case LT: case GE: case LE: {
        if (analyze_operands(node))
            node->value_type = bool_type();
        break;
    }
    case AND: case OR: {
        ura_analyze(node->left);
        ura_analyze(node->right);
        node->value_type = bool_type();
        break;
    }
    case COALESCE: {
        analyze_coalesce(node);
        break;
    }
    case NEG: case BNOT: {
        ura_analyze(node->left);
        if (assert_unary(node))
            node->value_type = node->left->value_type;
        break;
    }
    case NOT: {
        ura_analyze(node->left);
        node->value_type = bool_type();
        break;
    }
    case FORMAT: analyze_format(node); break;
    case CLEAN: {
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        bool ok = node->children_count == 1;
        ok = ok && includes(node->children[0]->token->type, ID, DOT, ACCESS, NULL);
        char *msg = "clean takes a variable, an attribute or an item";
        assert_true(ok, node->token, msg, "write it like: clean(list.data[i])");
        break;
    }
    case ASSERT: {
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        break;
    }
    case CAST: {
        ura_analyze(node->left);
        analyze_type(node->right);
        node->value_type = node->right;
        break;
    }
    case ANY: {
        ura_analyze(node->left);
        node->value_type = any_type();
        break;
    }
    case SIZEOF: case TYPEOF: {
        if (node->left) {
            ura_analyze(node->left);
            node->right = node->left->value_type;
        }
        analyze_type(node->right);
        if (node->token->type == TYPEOF) {
            node->token->type = STRING_VALUE;
            node->token->string = fmt("%T", node->right);
            ura_analyze(node);
            break;
        }
        node->value_type = new_type(INT, 64, true);
        break;
    }
    case ASSIGN: case ADD_ASSIGN: case SUB_ASSIGN:
    case MUL_ASSIGN: case DIV_ASSIGN: case MOD_ASSIGN:
    case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN: {
        bool unpack = node->token->type == ASSIGN && is_unpack(node->left);
        if (unpack) {
            analyze_unpack(node);
            break;
        }
        ura_analyze(node->left);
        bool open = node->left->token->type == DECLARE;
        open = open && is_open_template(node->left->data_type);
        if (open) {
            //     a Maybe = Maybe<i32>::some(5)     RHS first, then fill declare
            ura_analyze(node->right);
            if (!fill_template_decl(node->left, node->right->value_type))
                break;
        } else {
            inject_instance(node->right, node->left->value_type);
            ura_analyze(node->right);
        }
        bool cond5 = !assert_target(node) || !assert_value(node->right, node->token);
        if (cond5)
            break;
        Node *want = node->left->value_type;
        //     s i8[] = $"..."     format buffer dies at end of line
        bool is_fmt = node->right->token->type == FORMAT;
        if (is_fmt && is_byte_array(want)) {
            char *msg = "storing $\"...\" in i8[] frees the text";
            assert_error(node->right->token, msg, "store it in a String");
        }
        //     T = &Node     name of that ref keeps the ref
        bool want_ref = want && want->token->type == REF;
        bool is_name = node->right->token->type == ID && node->right->declared;
        bool cond11 = want_ref && is_name && has_ref_type(node->right);
        Node *held = NULL;
        if (cond11)
            held = node->right->declared->value_type;
        bool same_ref = cond11 && same_type(held, want);
        if (same_ref)
            node->right->value_type = held;
        bool is_call = want_ref && returns_ref(node->right);
        bool call_ref = is_call && same_type(node->right->declared->ret_type, want);
        if (call_ref)
            node->right->value_type = node->right->declared->ret_type;
        //     q &i32 = same(&a)     call reads as i32, q binds to its address
        bool is_ref = want && want->token->type == REF;
        bool already = node->right->value_type != NULL;
        already = already && node->right->value_type->token->type == REF;
        bool cond6 = is_ref && returns_ref(node->right);
        cond6 = cond6 && !already;
        if (cond6)
            node->right = new_addr(node->right);
        bool is_struct = takes_operator(want);
        //     a += b     structs and specs     a = +(&a, &b)
        bool cond7 = is_struct && base_op[node->token->type];
        if (cond7) {
            analyze_operator(node);
            break;
        }
        bool is_id = node->left->token->type == ID && node->left->declared;
        bool left_ref = is_id && has_ref_type(node->left);
        bool right_ref = node->right->token->type == ADDR;
        right_ref = right_ref || (node->right->value_type && node->right->value_type->token->type == REF);
        right_ref = right_ref || returns_ref(node->right);
        bool rebind = node->token->type == ASSIGN && left_ref && right_ref;
        //     r = &y      rebind, r now points to y
        //     p1 = p2     copy the pointed value
        if (rebind) {
            node->token->flags |= TOKEN_REBIND;
            want = node->left->declared->value_type;
            node->right->value_type = want;
        }
        if (node->token->type == ASSIGN && !rebind)
            node->right = analyze_copy(node->right, want, false);
        set_literal_type(node->right, want);
        node->right = widen(node->right, want);
        node->value_type = node->left->value_type;
        break;
    }
    case IF: case ELIF: case ELSE: case LOOP: {
        if (node->cond) {
            ura_analyze(node->cond);
        }
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        if (node->next)
            ura_analyze(node->next);
        bool cond11 = (node->token->flags & TOKEN_VALUE) && assert_value_if(node);
        if (cond11) {
            node->value_type = branch_value(node)->value_type;
            for (Node *branch = node; branch; branch = branch->next) {
                Node *value = branch_value(branch);
                bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
                gone = gone || leaves(value);
                bool take = value && value->value_type && !gone;
                if (!take)
                    continue;
                Node *copied = analyze_copy(value, node->value_type, false);
                for (int j = 0; copied != value && j < branch->children_count; j++) {
                    if (branch->children[j] == value)
                        branch->children[j] = copied;
                }
            }
        }
        break;
    }
    case FOR: {
        //     for x in list     operator in of list's type
        //
        //     operator in (list &Array<T>, i &i32, item &T) bool
        //
        //     i = 0
        //     while in(&list, &i, &x): body      (in moves i, fills x)
        ura_analyze(node->left);
        Node *iter = node->left;
        Node *item = node->children[0];
        Node *in = NULL;
        if (iter->value_type)
            in = find_fn(NULL, IN, NULL, &iter, 1);
        item->data_type = new_type(INT, 32, false);
        if (assert_loop(node, in)) {
            node->left = new_addr(iter);
            node->declared = in;
            item->data_type = in->params[2]->data_type->data_type;
        }
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        break;
    }
    case MATCH: {
        ura_analyze(node->left);
        Node *subject = node->left->value_type;
        bool ok = assert_match(node);
        bool is_spec = ok && subject && subject->token->type == SPEC;
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *branch = node->children[i];
            if (is_spec)
                analyze_match_spec(branch, subject->declared);
            for (int j = 0; !is_spec && j < branch->params_count; j++) {
                Node *value = branch->params[j];
                ura_analyze(value);
                if (!ok)
                    continue;
                set_literal_type(value, subject);
                branch->params[j] = widen(value, subject);
                //     case "serial":     same as kind == "serial"
                bool is_struct = subject && subject->token->type == STRUCT;
                if (is_struct) {
                    Node *eq = new_node(copy_token(branch->params[j]->token, EQ));
                    eq->left = node->left;
                    eq->right = branch->params[j];
                    ura_analyze(eq);
                    branch->params[j] = eq;
                }
            }
            enter_scope(branch);
            for (int j = 0; j < branch->children_count; j++)
                ura_analyze(branch->children[j]);
            exit_scope();
        }
        exit_scope();
        bool typed = (node->token->flags & TOKEN_VALUE) && assert_value_match(node);
        for (int i = 0; typed && i < node->children_count; i++) {
            Node *value = branch_value(node->children[i]);
            bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
            gone = gone || leaves(value);
            bool has_type = value && value->value_type;
            bool take = has_type && !gone;
            if (take) {
                node->value_type = value->value_type;
                break;
            }
        }
        bool ready = typed && node->value_type;
        for (int i = 0; ready && i < node->children_count; i++) {
            Node *branch = node->children[i];
            Node *value = branch_value(branch);
            bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
            gone = gone || leaves(value);
            bool take = value && value->value_type && !gone;
            if (!take)
                continue;
            Node *copied = analyze_copy(value, node->value_type, false);
            for (int j = 0; copied != value && j < branch->children_count; j++) {
                if (branch->children[j] == value)
                    branch->children[j] = copied;
            }
        }
        break;
    }
    case BRK: case CNT: {
        //     while:          break / continue -> this loop
        //     match x:        break            -> this match
        for (int i = ura.scopes_count - 1; ; i--) {
            bool cond12 = i >= 0 && !node->declared;
            if (!cond12) break;
            Type type = ura.scopes[i]->token->type;
            bool is_match = type == MATCH && node->token->type == BRK;
            bool cond13 = includes(type, LOOP, FOR, NULL) || is_match;
            if (cond13)
                node->declared = ura.scopes[i];
        }
        break;
    }
    default: break;
    }
    // clang-format on
}

// NORMALIZE
Node *new_clean(Node *target) {
    bool is_format = target->token->type == FORMAT;
    bool cond0 = is_format || needs_clean(target->value_type);
    if (!cond0)
        return NULL;
    Node *clean = new_node(copy_token(NULL, CLEAN));
    clean->declared = target;
    return clean;
}

Node *new_hold(Node *value) {
    Node *hold = new_node(copy_token(NULL, HOLD));
    append(hold->children, value);
    hold->value_type = value->value_type;
    append(ura.holds, hold);
    return hold;
}

//     fn f():                             fn f():
//         a String = "hi"                     a String = "hi"
//         a = "bye"                           a = "bye"         <- CLEAN(a)
//         if x:                               if x:
//             return 1          ->                clean(a)
//         print(make().id)                        return 1
//                                             t = hold make()
//                                             print(t.id)
//                                             clean(t)
//                                             clean(a)
//
//     mod m: fn g()           ->   "m.g"
//     fn outer: fn inner()    ->   "outer.inner"  + hidden & params
void ura_normalize(Node *node) {
    Type kind = node->token->type;
    Node *until = NULL;
    Node *moved = NULL;
    bool is_exit = false;
    bool is_body = includes(kind, FN_DEC, IF, ELIF, ELSE, LOOP, NULL);
    is_body = is_body || includes(kind, FOR, CASE, DEFAULT, NULL);
    // clang-format off
    switch (kind) {
    case SCOPE: {
        Node **old = node->children;
        long count = node->children_count;
        zero_init(node->children);
        for (long i = 0; i < count; i++) {
            if (old[i]->token->type == MODULE)
                ura_normalize(old[i]);
            else
                append(node->children, old[i]);
        }
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        break;
    }
    case MODULE: {
        //     mod math: fn add()     ->  "math.add"
        char *path = fmt("%s.", node->token->name);
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            Type type = child->token->type;
            bool is_named = includes(type, FN_DEC, DECLARE, MODULE, TYPE_ALIAS, NULL);
            if (is_named)
                child->token->name = fmt("%s%s", path, child->token->name);
            if (type == MODULE)
                ura_normalize(child);
            else
                append(ura.tree->children, child);
        }
        break;
    }
    case STRUCT: case ENUM: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool is_static = child->token->type == DECLARE && (child->token->flags & TOKEN_PUB);
            if (!is_static)
                ura_normalize(child);
        }
        break;
    }
    case ASSIGN: {
        //     a = make()     CLEAN old a after RHS, before store
        //     first write    skip
        //     Array[i]       operator []     CLEAN child
        bool unpack = (node->token->flags & TOKEN_UNPACK);
        if (unpack) {
            ura_normalize(node->right);
            for (int i = 0; i < node->children_count; i++)
                ura_normalize(node->children[i]);
            break;
        }
        ura_normalize(node->left);
        ura_normalize(node->right);
        bool is_first = node->left->token->type == DECLARE || (node->token->flags & TOKEN_REBIND);
        bool is_raw = node->left->token->type == ACCESS && node->left->left;
        Node *base = is_raw ? node->left->left->value_type : NULL;
        is_raw = is_raw && base && base->token->type == ARRAY;
        bool cond8 = !is_first && !is_raw;
        if (cond8) {
            Node *clean = new_clean(node->left);
            if (clean)
                append(node->children, clean);
        }
        break;
    }
    case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN: case DIV_ASSIGN:
    case MOD_ASSIGN: case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN:
    case ADD: case SUB: case MUL: case DIV: case MOD: case BAND: case BOR: case BXOR:
    case LSHIFT: case RSHIFT: case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND: case OR: {
        ura_normalize(node->left);
        ura_normalize(node->right);
        break;
    }
    case NOT: case NEG: case BNOT: case CAST: case ATTR: case ANY: {
        if (node->left)
            ura_normalize(node->left);
        break;
    }
    case ALLOCATOR: {
        ura_normalize(node->left);
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        break;
    }
    case RUN: {
        //     job     lift to outer.N.job, body becomes a call
        ura_normalize(node->left);
        Node *job = NULL;
        if (node->children_count == 1)
            job = node->children[0];
        bool is_job = job && job->token->type == FN_DEC;
        if (!is_job)
            break;
        Node *outer = find_scope(FN_DEC);
        char *base = outer ? outer->token->name : "job";
        job->token->name = fmt("%s.%d.job", base, node->token->line);
        append(ura.tree->children, job);
        Node *call = new_node(copy_token(job->token, FN_CALL));
        call->token->name = job->token->name;
        call->declared = job;
        zero_init(node->children);
        append(node->children, call);
        ura_normalize(call);
        Node *pool = node->left;
        bool is_call = pool && pool->token->type == FN_CALL && pool->value_type;
        bool cond0 = is_call && !returns_ref(pool);
        bool cond1 = cond0 && needs_clean(pool->value_type);
        if (cond1)
            node->left = new_hold(pool);
        break;
    }
    case ACCESS: {
        ura_normalize(node->left);
        if (node->right)
            ura_normalize(node->right);
        break;
    }
    case ADDR: case DOT: {
        //     &make()     make().id     hold, clean after the line
        for (int i = ura.holds_count - 1; i >= 0; i--) {
            bool cond0 = ura.holds[i]->token->type == HOLD;
            bool cond1 = cond0 && ura.holds[i]->children[0] == node->left;
            if (cond1)
                node->left = ura.holds[i];
        }
        ura_normalize(node->left);
        Type left = node->left->token->type;
        bool is_addr = includes(left, ID, DOT, ACCESS, HOLD, NULL);
        is_addr = is_addr || returns_ref(node->left);
        if (!is_addr)
            node->left = new_hold(node->left);
        break;
    }
    case ID: {
        //     inside bump     count means the hidden param &count
        Node *fn = find_scope(FN_DEC);
        if (fn == NULL)
            break;
        Node **list = arena_alloc(ura.captures_count, sizeof(Node *));
        int captured = capture_from(list, fn);
        int hidden = fn->params_count - captured;
        for (int i = 0; i < captured; i++) {
            if (list[i] == node->declared)
                node->declared = fn->params[hidden + i];
        }
        break;
    }
    case FN_CALL: case FORMAT: case ARRAY_VALUE: case STRUCT_VALUE:
    case SPEC_VALUE: case COPY: case CLEAN: case ASSERT: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            //     get("/x") Res: body     lift handler, pass the name
            if (kind == FN_CALL && child->token->type == FN_DEC) {
                Node *outer = find_scope(FN_DEC);
                char *base = outer ? outer->token->name : "main";
                child->token->name = fmt("%s.%d.handler", base, child->token->line);
                append(ura.tree->children, child);
                Node *id = new_node(copy_token(child->token, ID));
                id->token->name = child->token->name;
                id->declared = child;
                id->value_type = child->value_type;
                node->children[i] = id;
                continue;
            }
            bool slot = kind == ARRAY_VALUE && child->token->type == ASSIGN && child->left;
            slot = slot && child->left->token->type == ARRAY_VALUE;
            slot = slot && child->left->children_count == 1;
            if (slot) {
                ura_normalize(child->left->children[0]);
                ura_normalize(child->right);
                continue;
            }
            ura_normalize(child);
        }
        if (kind == FORMAT)
            append(ura.holds, node);
        Node *callee = NULL;
        if (kind == FN_CALL)
            callee = node->declared;
        Node **list = arena_alloc(ura.captures_count, sizeof(Node *));
        int captured = 0;
        //     bump()     ->  bump(&count)
        if (callee)
            captured = capture_from(list, callee);
        for (int i = 0; i < captured; i++) {
            Node *decl = list[i];
            Node *id = new_node(copy_token(decl->token, ID));
            id->declared = decl;
            id->value_type = decl->value_type;
            if (decl->value_type->token->type == REF)
                id->value_type = decl->value_type->data_type;
            ura_normalize(id);
            append(node->children, new_addr(id));
        }
        break;
    }
    case MATCH: {
        ura_normalize(node->left);
        //     match make():     value needs memory, case names point into it
        Node *subject = node->left->value_type;
        bool is_spec = subject && subject->token->type == SPEC;
        Type left = node->left->token->type;
        bool cond0 = is_spec && !includes(left, ID, DOT, ACCESS, HOLD, NULL);
        if (cond0)
            node->left = new_hold(node->left);
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        exit_scope();
        break;
    }
    case RETURN: case BRK: case CNT: {
        //     return / break     clean scopes up to the jump
        is_exit = true;
        until = node->declared;
        if (kind == RETURN) {
            until = find_scope(FN_DEC);
            if (node->left)
                ura_normalize(node->left);
            //     return make().id     temps die before the return
            for (int i = ura.holds_count - 1; i >= 0; i--) {
                Node *clean = new_clean(ura.holds[i]);
                if (clean == NULL)
					continue;
				append(node->children, clean);
            }
        }
        bool cond2 = kind == RETURN && node->left && node->left->token->type == ID;
        //     return a     moved out, no clean here
        if (cond2)
            moved = node->left->declared;
        break;
    }
    case FN_DEC: case IF: case ELIF: case ELSE: case LOOP: case FOR: case CASE:
    case DEFAULT: {
        bool is_test = includes(kind, IF, ELIF, LOOP, NULL);
        bool cond3 = is_test && node->cond;
        if (cond3)
            ura_normalize(node->cond);
        if (kind == FOR)
            ura_normalize(node->left);
        if (kind == CASE) {
            for (int i = 0; i < node->params_count; i++)
                ura_normalize(node->params[i]);
        }
        enter_scope(node);
        Node **list = arena_alloc(ura.captures_count, sizeof(Node *));
        int captured = 0;
        if (kind == FN_DEC)
            captured = capture_from(list, node);
        //     fn bump()  captures [count]     ->  fn bump(count &i32)
        for (int i = 0; i < captured; i++) {
            Node *decl = list[i];
            Node *type = decl->value_type;
            if (type->token->type != REF) {
                type = new_type(REF, 0, false);
                type->data_type = decl->value_type;
            }
            Node *param = new_node(copy_token(decl->token, PARAM));
            param->data_type = type;
            param->value_type = type;
            append(node->params, param);
        }
        for (int i = 0; ; i++) {
            bool cond4 = kind == FN_DEC && i < node->params_count;
            if (!cond4) break;
            append(node->cleans, node->params[i]);
        }
        int start = 0;
        if (kind == FOR)
            start = 1;
        bool is_done = false;
        for (int i = start; ; i++) {
            bool cond5 = i < node->children_count && !is_done;
            if (!cond5) break;
            int before = ura.holds_count;
            Node *child = node->children[i];
            //     fn outer: fn inner()     inner goes to the top as "outer.inner"
            if (includes(child->token->type, FN_DEC, PROTO, NULL)) {
                Node *outer = find_scope(FN_DEC);
                char *name = fmt("%s.%s", outer->token->name, child->token->name);
                if (child->token->type == FN_DEC)
                    child->token->name = name;
                append(ura.tree->children, child);
                Node **at = node->children + i;
                int tail = node->children_count - i - 1;
                memmove(at, at + 1, tail * sizeof(Node *));
                node->children_count--;
                i--;
                continue;
            }
            ura_normalize(child);
            bool is_call = child->token->type == FN_CALL && child->value_type;
            is_call = is_call && !returns_ref(child);
            bool cond6 = is_call && needs_clean(child->value_type);
            //     make()     result held, cleaned below
            if (cond6)
                node->children[i] = child = new_hold(child);
            Node *decl = child;
            if (child->token->type == ASSIGN)
                decl = child->left;
            if (child->token->type == FOR)
                decl = child->children[0];
            if (decl->token->type == DECLARE)
                append(node->cleans, decl);
            is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
            //     line i    clean(t2)  clean(t1)    line i+1
            Node **made = arena_alloc(ura.holds_count - before + 1, sizeof(Node *));
            int count = 0;
            for (int k = ura.holds_count - 1; k >= before; k--) {
                Node *clean = new_clean(ura.holds[k]);
                if (clean)
                    made[count++] = clean;
            }
            for (int k = 0; k < count; k++)
                append(node->children, NULL);
            int tail = node->children_count - count - i - 1;
            Node **from = node->children + i + 1;
            memmove(from + count, from, tail * sizeof(Node *));
            memcpy(from, made, count * sizeof(Node *));
            i += count;
            ura.holds_count = before;
        }
        is_exit = !is_done;
        until = node;
        break;
    }
    default: break;
    }
    // clang-format on
    //     end / return / break / continue
    //     scopes inside out, newest first, until `until`
    //     return a     skip a
    int top = ura.scopes_count - 1;
    if (!is_exit)
        top = -1;
    for (int i = top; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        for (int j = scope->cleans_count - 1; j >= 0; j--) {
            Node *item = scope->cleans[j];
            Node *clean = new_clean(item);
            bool cond7 = item == moved || clean == NULL;
            if (cond7)
                continue;
            append(node->children, clean);
        }
        if (scope == until)
            break;
    }
    if (is_body)
        exit_scope();
    bool is_branch = includes(kind, IF, ELIF, NULL);
    if (is_branch && node->next)
        ura_normalize(node->next);
}

// CODEGEN
Ucg *ucg_new(Type type) {
    Ucg *new = arena_alloc(1, sizeof(Ucg));
    new->type = type;
    new->file = ucg.file;
    new->line = ucg.line;
    return new;
}

Ucg *ucg_inst(Type type, char *name, Ucg *left, Ucg *right) {
    Ucg *new = ucg_new(type);
    new->name = name;
    new->left = left;
    new->right = right;
    bool is_call = type == FN_CALL && left && left->ret && left->ret->type != VOID;
    bool has_word = ucg_words[type] != NULL;
    bool is_other = includes(type, ARRAY_VALUE, FORMAT, CAST, ANY, NULL);
    bool cond0 = is_call || has_word || is_other;
    if (cond0)
        new->inst_index = ucg.numbers++;
    append(ucg.insts, new);
    return new;
}

//     a + b      ->   t2 = add t0, t1
//     a += b     ->   t1 = load a;  t2 = add t1, b;  assign a, t2
Ucg *ucg_op(Type type, Ucg *left, Ucg *right, bool is_uint) {
    if (base_op[type]) {
        Ucg *value = ucg_inst(DREF, NULL, left, NULL);
        right = ucg_op(base_op[type], value, right, is_uint);
        type = ASSIGN;
    }
    Ucg *new = ucg_inst(type, NULL, left, right);
    FLAG_PUT(new->flags, UCG_UINT, is_uint);
    return new;
}

Ucg *codegen_type_of(Node *type) {
    if (type == NULL)
        return ucg_new(VOID);
    if (type->token->type == VOID)
        return ucg_new(VOID);
    if (type->token->type == STRUCT) {
        Node *decl = type->declared;
        if (decl == NULL)
            return ucg_new(VOID);
        if (decl->token->ucg == NULL)
            codegen_struct(decl);
        return decl->token->ucg;
    }
    if (type->token->type == SPEC) {
        Node *decl = type->declared;
        if (decl == NULL)
            return ucg_new(VOID);
        if (decl->token->ucg == NULL)
            codegen_spec(decl);
        return decl->token->ucg;
    }
    if (type->token->type == ARRAY) {
        Ucg *array = ucg_new(ARRAY);
        array->item_type = codegen_type_of(type->data_type);
        return array;
    }
    if (type->token->type == REF) {
        Ucg *ref = ucg_new(REF);
        ref->to_ref = codegen_type_of(type->data_type);
        return ref;
    }
    if (type->token->type == FN_TYPE) {
        Ucg *fn = ucg_new(FN_TYPE);
        fn->ret = codegen_type_of(type->data_type);
        for (int i = 0; i < type->children_count; i++) {
            Ucg *param = ucg_new(PARAM);
            param->data_type = codegen_type_of(type->children[i]);
            append(fn->params, param);
        }
        return fn;
    }
    Type kind = INT;
    if (type->token->type == FLOAT)
        kind = FLOAT;
    Ucg *new = ucg_new(kind);
    new->bits = type->token->bits;
    FLAG_PUT(new->flags, UCG_UINT, (type->token->flags & TOKEN_UINT));
    return new;
}

Ucg *codegen_value(Node *type, char *text) {
    Ucg *new = ucg_new(VAL_CREATE);
    new->value = text;
    new->data_type = codegen_type_of(type);
    return new;
}

Ucg *codegen_struct(Node *node) {
    Ucg *new = ucg_new(STRUCT);
    new->name = node->token->name;
    node->token->ucg = new;
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (child->token->type == DECLARE && (child->token->flags & TOKEN_PUB)) {
            child->token->name = fmt("%s.%s", new->name, child->token->name);
            Ucg *type = codegen_type_of(child->data_type);
            child->token->ucg = ucg_inst(GLOBAL, child->token->name, type, NULL);
        }
        if (child->token->type == DECLARE && !(child->token->flags & TOKEN_PUB)) {
            Ucg *attr = ucg_new(VAR);
            attr->name = child->token->name;
            attr->data_type = codegen_type_of(child->data_type);
            append(new->attrs, attr);
        }
        if (child->token->type == FN_DEC) {
            child->token->ucg = codegen_decl(child);
            child->token->ucg->name = fmt("%s.%s", new->name, child->token->name);
        }
    }
    append(ucg.insts, new);
    return new;
}

//     spec Shape:                    struct Shape.circle(radius f32)
//         circle(radius f32)   ->    struct Shape.rect(w f32, h f32)
//         rect(w f32, h f32)         struct Shape.empty()
//         empty                      spec Shape(Shape.circle, Shape.rect, Shape.empty)
//
//     LLVM     Shape { tag, room }     room = biggest case
Ucg *codegen_spec(Node *node) {
    Ucg *new = ucg_new(SPEC);
    new->name = node->token->name;
    node->token->ucg = new;
    for (int i = 0; i < node->children_count; i++) {
        Node *one = node->children[i];
        Ucg *data = ucg_new(STRUCT);
        data->name = fmt("%s.%s", new->name, one->token->name);
        for (int j = 0; j < one->params_count; j++) {
            Ucg *attr = ucg_new(VAR);
            attr->name = one->params[j]->token->name;
            attr->data_type = codegen_type_of(one->params[j]->data_type);
            append(data->attrs, attr);
        }
        one->token->ucg = data;
        append(ucg.insts, data);
        append(new->attrs, data);
    }
    append(ucg.insts, new);
    return new;
}

Ucg *ucg_fn(char *name, Ucg *ret) {
    Ucg *new = ucg_new(FN_DEC);
    new->name = name;
    new->ret = ret;
    return new;
}

Ucg *ucg_param(Ucg *fn, char *name, Ucg *type) {
    Ucg *new = ucg_new(PARAM);
    new->name = name;
    new->data_type = type;
    append(fn->params, new);
    return new;
}

Ucg *codegen_decl(Node *node) {
    Ucg *fn = ucg_fn(node->token->name, codegen_type_of(node->ret_type));
    for (int i = 0; i < node->params_count; i++) {
        Node *param = node->params[i];
        Ucg *type = codegen_type_of(param->data_type);
        param->token->ucg = ucg_param(fn, param->token->name, type);
    }
    fn->type = node->token->type;
    if (fn->type == PROTO) {
        set_c_widths(fn);
        fn->name = c_symbol(fn->name);
    }
    FLAG_PUT(fn->flags, UCG_VARG, (node->token->flags & TOKEN_VARG));
    return fn;
}

void ucg_end(Ucg *fn) {
    Ucg *last = ucg.insts[ucg.insts_count - 1];
    if (last->type != RETURN) {
        Ucg *zero = NULL;
        if (fn->ret->type != VOID) {
            zero = ucg_new(VAL_CREATE);
            zero->value = "0";
            zero->data_type = fn->ret;
        }
        ucg_inst(RETURN, NULL, zero, NULL);
    }
    append(ucg.insts, ucg_new(END));
}

bool has_ref_type(Node *id) {
    bool ok = id && id->declared && id->declared->value_type;
    return ok && id->declared->value_type->token->type == REF;
}

//     same(&a)      declared is the fn, look at ret_type
//     r             declared is a DECLARE
bool returns_ref(Node *call) {
    Node *fn = call->declared;
    bool cond0 = call->token->type == FN_CALL && fn && fn->ret_type;
    return cond0 && fn->ret_type->token->type == REF;
}

Ucg *codegen_dest(Node *left) {
    // clang-format off
    switch (left->token->type) {
    case ID: {
        Ucg *declared = left->declared->token->ucg;
        if (has_ref_type(left))
            return ucg_inst(DREF, NULL, declared, NULL);
        return declared;
    }
    case DOT: {
        //     a.next.value     next is &Node, load before the next gep
        Ucg *base = codegen_dest(left->left);
        Node *base_type = left->left->value_type;
        bool is_ref = base_type && base_type->token->type == REF;
        //     list[i]     T=&Node     [] already yields the pointer
        bool kept = left->left->token->type == ACCESS && is_ref;
        if (is_ref && !kept)
            base = ucg_inst(DREF, NULL, base, NULL);
        Node *i32 = new_type(INT, 32, false);
        Ucg *index = codegen_value(i32, fmt("%d", left->token->index));
        return ucg_inst(DOT, "attr", base, index);
    }
    case ACCESS: {
        //     list[i]     left is the call to operator []
        if (left->right == NULL)
            return codegen_dest(left->left);
        ura_codegen(left->left);
        ura_codegen(left->right);
        Ucg *array = left->left->token->ucg;
        return ucg_inst(ACCESS, "access", array, left->right->token->ucg);
    }
    case FN_CALL: {
        //     a.last() = 9     take the address, not the loaded value
        ura_codegen(left);
        if (left->token->ucg->type == DREF)
            return left->token->ucg->left;
        return left->token->ucg;
    }
    default: {
        ura_codegen(left);
        return left->token->ucg;
    }
    }
    // clang-format on
}

Node *find_clean(Node *owner) {
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *fn = ura.tree->children[i];
        bool is_fn = fn->token->type == FN_DEC && fn->token->name;
        bool is_clean = is_fn && strcmp2(fn->token->name, "operator.clean");
        bool cond0 = !is_clean || fn->params_count != 1;
        if (cond0)
            continue;
        if (fn->params[0]->data_type->data_type->declared == owner)
            return fn;
    }
    return NULL;
}

//     struct Text: data String     Text needs clean     String has one
//     parent has clean             child needs clean
bool needs_clean(Node *type) {
    if (is_any(type))
        return true;
    //     spec Maybe: some(String)     Maybe needs clean
    bool is_spec = type->token->type == SPEC && type->declared;
    for (int i = 0; is_spec && i < type->declared->children_count; i++) {
        Node *one = type->declared->children[i];
        for (int j = 0; j < one->params_count; j++) {
            if (needs_clean(one->params[j]->data_type))
                return true;
        }
    }
    if (type->token->type != STRUCT)
        return false;
    //     x Foo     unknown type     error already listed
    if (type->declared == NULL)
        return false;
    for (Node *up = type->declared; up; up = find_parent(up)) {
        if (find_clean(up))
            return true;
    }
    for (int i = 0; i < type->declared->children_count; i++) {
        Node *attr = type->declared->children[i];
        bool cond0 = attr->token->type == DECLARE && !(attr->token->flags & TOKEN_PUB);
        cond0 = cond0 && needs_clean(attr->data_type);
        if (cond0)
            return true;
    }
    return false;
}

//     dog: Dog from Animal, attrs a b
//
//     clean(&dog)                    Dog
//     clean(&dog as &Animal)         parents, child first
//     clean(dog.b)  clean(dog.a)     attrs, last first
//     i8[]                           free
void codegen_clean(Ucg *target, Node *type) {
    if (type->token->type == ARRAY) {
        ucg_inst(FREE, NULL, target, NULL);
        return;
    }
    if (is_any(type)) {
        Node *decl = type->declared;
        Node *text = find_child(decl, DECLARE, "type");
        Node *data = find_child(decl, DECLARE, "data");
        Node *i32 = new_type(INT, 32, false);
        Ucg *name = ucg_inst(DOT, "attr", target, codegen_value(i32, fmt("%d", text->token->index)));
        codegen_clean(name, text->data_type);
        Ucg *buff = ucg_inst(DOT, "attr", target, codegen_value(i32, fmt("%d", data->token->index)));
        Ucg *ptr = ucg_inst(DREF, NULL, buff, NULL);
        ucg_inst(FREE, NULL, ptr, NULL);
        return;
    }
    if (type->token->type == SPEC) {
        codegen_clean_spec(target, type->declared);
        return;
    }
    for (Node *up = type->declared; up; up = find_parent(up)) {
        Node *clean = find_clean(up);
        if (clean == NULL)
            continue;
        Ucg *self = ucg_inst(ADDR, NULL, target, NULL);
        if (up != type->declared) {
            Ucg *to = codegen_type_of(clean->params[0]->data_type);
            self = ucg_inst(CAST, NULL, self, to);
        }
        Ucg *call = ucg_inst(FN_CALL, NULL, clean->token->ucg, NULL);
        append(call->args, self);
        //     Status from operator clean is dropped, then cleaned
        if (clean->ret_type && needs_clean(clean->ret_type)) {
            Ucg *held = ucg_inst(VAR, "clean.ret", codegen_type_of(clean->ret_type), NULL);
            ucg_inst(ASSIGN, NULL, held, call);
            codegen_clean(held, clean->ret_type);
        }
    }
    Node *owner = type->declared;
    for (int i = owner->children_count - 1; i >= 0; i--) {
        Node *attr = owner->children[i];
        bool cond0 = attr->token->type != DECLARE || (attr->token->flags & TOKEN_PUB);
        cond0 = cond0 || !needs_clean(attr->data_type);
        if (cond0)
            continue;
        Node *i32 = new_type(INT, 32, false);
        Ucg *index = codegen_value(i32, fmt("%d", attr->token->index));
        codegen_clean(ucg_inst(DOT, "attr", target, index), attr->data_type);
    }
}

//     t1 = load (attr e, 0)               tag
//     if:
//     then t1 == 1:
//         t3 = cast (attr e, 1) to &Age.error
//         clean attrs of t3, last first
//     end
void codegen_clean_spec(Ucg *target, Node *spec) {
    Node *i32 = new_type(INT, 32, false);
    Ucg *tag = ucg_inst(DOT, "attr", target, codegen_value(i32, "0"));
    Ucg *stored = ucg_inst(DREF, NULL, tag, NULL);
    Ucg *head = NULL;
    Ucg *then = NULL;
    for (int i = 0; i < spec->children_count; i++) {
        Node *one = spec->children[i];
        bool has_clean = false;
        for (int j = 0; j < one->params_count; j++)
            has_clean = has_clean || needs_clean(one->params[j]->data_type);
        if (!has_clean)
            continue;
        if (head == NULL)
            head = ucg_bloc(IF, NULL);
        else
            then->next = ucg_bloc(ELIF, head);
        //     if:     test first, then then
        char *number = fmt("%d", one->token->index);
        Ucg *same = ucg_inst(EQ, NULL, stored, codegen_value(i32, number));
        then = ucg_bloc(THEN, head);
        then->cond = same;
        Ucg *room = ucg_inst(DOT, "attr", target, codegen_value(i32, "1"));
        Ucg *ref = ucg_new(REF);
        ref->to_ref = one->token->ucg;
        Ucg *data = ucg_inst(CAST, NULL, room, ref);
        for (int j = one->params_count - 1; j >= 0; j--) {
            Node *type = one->params[j]->data_type;
            if (!needs_clean(type))
                continue;
            Ucg *at = ucg_inst(DOT, "attr", data, codegen_value(i32, fmt("%d", j)));
            codegen_clean(at, type);
        }
    }
    if (head)
        ucg_bloc(ENDIF, head);
}

//     @heap a:     save alloc.current     push     pop restores
void codegen_current_push(Ucg *gb, Node *node, Ucg *addr, char *save_name) {
    Ucg *save = ucg_inst(VAR, save_name, gb->data_type, NULL);
    save->flags |= UCG_SET;
    Ucg *old = ucg_inst(DREF, NULL, gb, NULL);
    ucg_inst(ASSIGN, NULL, save, old);
    ucg_inst(ASSIGN, NULL, gb, addr);
    node->token->ucg = save;
}

void codegen_current_pop(Ucg *gb, Node *node) {
    if (node == NULL || node->token->ucg == NULL || gb == NULL)
        return;
    Ucg *prev = ucg_inst(DREF, NULL, node->token->ucg, NULL);
    ucg_inst(ASSIGN, NULL, gb, prev);
}

void codegen_current_unwind(Node *exit_node) {
    Type leave = exit_node->token->type;
    for (int s = ura.scopes_count - 1; s >= 0; s--) {
        Node *scope = ura.scopes[s];
        int end = scope->children_count;
        for (int j = 0; j < scope->children_count; j++) {
            if (scope->children[j] == exit_node) {
                end = j;
                break;
            }
        }
        for (int j = end - 1; j >= 0; j--) {
            Type t = scope->children[j]->token->type;
            if (t == ALLOCATOR)
                codegen_current_pop(ucg.alloc_gb, scope->children[j]);
            if (t == RUN)
                codegen_current_pop(ucg.thread_gb, scope->children[j]);
        }
        bool stop_ret = leave == RETURN && scope->token->type == FN_DEC;
        bool stop_brk = leave != RETURN && scope == exit_node->declared;
        if (stop_ret || stop_brk)
            break;
    }
}

void codegen_body(Node *node, int start) {
    enter_scope(node);
    bool is_done = false;
    for (int i = start; ; i++) {
        bool cond0 = i < node->children_count && !is_done;
        if (!cond0) break;
        Node *child = node->children[i];
        ura_codegen(child);
        is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
        is_done = is_done || leaves(child);
    }
    for (int i = node->children_count - 1; !is_done && i >= start; i--) {
        Type t = node->children[i]->token->type;
        if (t == ALLOCATOR)
            codegen_current_pop(ucg.alloc_gb, node->children[i]);
        if (t == RUN)
            codegen_current_pop(ucg.thread_gb, node->children[i]);
    }
    exit_scope();
}

Ucg *ucg_bloc(Type type, Ucg *base) {
    Ucg *new = ucg_new(type);
    new->base = base ? base : new;
    append(ucg.insts, new);
    return new;
}

//     code < 128      'a'   [97]
//     code < 2048     'é'   [195, 169]
//     code < 65536    '浦'  3 bytes
//     code < 1114112  '🌊'  4 bytes
//     buff[5] = {0}         byte after the letter is 0
Ucg *codegen_unic(Ucg *code) {
    Node *i32 = new_type(INT, 32, false);
    Node *i8 = new_type(INT, 8, false);
    Ucg *wide = codegen_type_of(i32);
    Ucg *n = ucg_inst(CAST, NULL, code, wide);
    Ucg *item = codegen_type_of(i8);
    Ucg *text = ucg_inst(ARRAY_VALUE, NULL, item, NULL);
    Ucg *zero = codegen_value(i8, "0");
    for (int i = 0; i < 5; i++)
        append(text->items, zero);
    int below[] = { 128, 2048, 65536, 1114112 };
    int marker[] = { 0, 192, 224, 240 };
    Ucg *head = ucg_bloc(IF, NULL);
    Ucg *then = NULL;
    for (int count = 1; count <= 4; count++) {
        if (count > 1)
            then->next = ucg_bloc(ELIF, head);
        Ucg *limit = codegen_value(i32, fmt("%d", below[count - 1]));
        Ucg *cond = ucg_op(LT, n, limit, false);
        then = ucg_bloc(THEN, head);
        then->cond = cond;
        int place = 1;
        for (int i = count - 1; i >= 0; i--) {
            Ucg *digit = ucg_op(DIV, n, codegen_value(i32, fmt("%d", place)), false);
            Ucg *byte = digit;
            if (i == 0)
                byte = ucg_op(ADD, digit, codegen_value(i32, fmt("%d", marker[count - 1])), false);
            if (i != 0) {
                byte = ucg_op(MOD, digit, codegen_value(i32, "64"), false);
                byte = ucg_op(ADD, byte, codegen_value(i32, "128"), false);
            }
            Ucg *at = ucg_inst(ACCESS, "letter", text, codegen_value(i32, fmt("%d", i)));
            Ucg *narrow = ucg_inst(CAST, NULL, byte, item);
            ucg_inst(ASSIGN, NULL, at, narrow);
            place *= 64;
        }
    }
    ucg_bloc(ENDIF, head);
    return text;
}

//     data T[] + size     borrow alloc.current
//     Maybe zero          none()     Heap.chunks stays on Raw
bool type_is_array(Node *type) {
    bool cond0 = type == NULL || type->token->type != STRUCT;
    if (cond0)
        return false;
    for (Node *up = type->declared; up; up = find_parent(up)) {
        Node *data = find_child(up, DECLARE, "data");
        Node *size = find_child(up, DECLARE, "size");
        bool cond1 = data && data->data_type && data->data_type->token->type == ARRAY;
        bool cond2 = size && size->data_type && size->data_type->token->type == INT;
        bool cond3 = cond1 && cond2;
        if (cond3)
            return true;
    }
    return false;
}

Node *type_owner(Node *type) {
    if (type == NULL)
        return NULL;
    if (type->declared)
        return type->declared;
    return type;
}

bool type_has_heap(Node *type) {
    Node *owner = type_owner(type);
    if (owner == NULL)
        return false;
    Node *heap = find_child(owner, DECLARE, "heap");
    return heap && heap->data_type && heap->data_type->token->type == SPEC;
}

void stamp_heap_slot(Ucg *base, Node *type) {
    Node *owner = type_owner(type);
    if (base == NULL || owner == NULL)
        return;
    Node *heap = find_child(owner, DECLARE, "heap");
    bool is_spec = heap && heap->data_type && heap->data_type->token->type == SPEC;
    if (!is_spec)
        return;
    codegen_type_of(heap->data_type);
    Node *some = find_child(heap->data_type->declared, CASE, "some");
    if (some == NULL || some->token->ucg == NULL)
        return;
    Node *i32 = new_type(INT, 32, false);
    Ucg *cur = ucg_inst(DREF, NULL, ucg.alloc_gb, NULL);
    Ucg *nullp = ucg_inst(ARRAY_VALUE, NULL, codegen_type_of(ura.alloc_type), NULL);
    Ucg *live = ucg_inst(NQ, NULL, cur, nullp);
    Ucg *head = ucg_bloc(IF, NULL);
    Ucg *then = ucg_bloc(THEN, head);
    then->cond = live;
    Ucg *at = codegen_value(i32, fmt("%d", heap->token->index));
    Ucg *slot = ucg_inst(DOT, "heap", base, at);
    Ucg *tag = ucg_inst(DOT, "attr", slot, codegen_value(i32, "0"));
    char *number = fmt("%d", some->token->index);
    ucg_inst(ASSIGN, NULL, tag, codegen_value(i32, number));
    Ucg *room = ucg_inst(DOT, "attr", slot, codegen_value(i32, "1"));
    Ucg *ref = ucg_new(REF);
    ref->to_ref = some->token->ucg;
    Ucg *data = ucg_inst(CAST, NULL, room, ref);
    Ucg *value = ucg_inst(DOT, "attr", data, codegen_value(i32, "0"));
    ucg_inst(ASSIGN, NULL, value, cur);
    ucg_bloc(ENDIF, head);
}

void stamp_value(Ucg *base, Node *type, int depth) {
    if (!ura.alloc_type || ucg.alloc_gb == NULL || base == NULL || type == NULL)
        return;
    if (depth > 6)
        return;
    if (type_is_array(type) || type_has_heap(type))
        stamp_heap_slot(base, type);
    if (type_is_array(type))
        return;
    Node *owner = type_owner(type);
    if (owner == NULL || owner->token->type != STRUCT)
        return;
    Node *i32 = new_type(INT, 32, false);
    for (int i = 0; i < owner->children_count; i++) {
        Node *field = owner->children[i];
        if (field->token->type != DECLARE || (field->token->flags & TOKEN_PUB))
            continue;
        if (field->data_type == NULL)
            continue;
        Ucg *at = codegen_value(i32, fmt("%d", field->token->index));
        Ucg *slot = ucg_inst(DOT, field->token->name, base, at);
        stamp_value(slot, field->data_type, depth + 1);
    }
}

void stamp_array(Node *decl) {
    stamp_value(decl->token->ucg, decl->data_type, 0);
}

//     [10, 20]     pack list     fill through operator[]=
Node *list_set(Node *type) {
    bool has_tree = ura.tree != NULL;
    if (!has_tree)
        return NULL;
    for (int j = 0; j < ura.tree->children_count; j++) {
        Node *fn = ura.tree->children[j];
        bool named = fn->token->type == FN_DEC && fn->token->name;
        named = named && strcmp2(fn->token->name, "operator[]=");
        bool owns = named && slot_owner(fn, type);
        if (!owns)
            continue;
        Node *want = fn->params[1]->data_type;
        bool is_ref = want && want->token->type == REF;
        if (is_ref)
            want = want->data_type;
        bool is_i32 = want && want->token->type == INT && want->token->bits == 32;
        is_i32 = is_i32 && !(want->token->flags & TOKEN_UINT);
        if (is_i32)
            return fn;
    }
    return NULL;
}

void fill_pack_list(Ucg *list, Node *node) {
    Node *set = list_set(node->value_type);
    bool has_set = set && set->token->ucg;
    if (!has_set)
        return;
    Node *i32 = new_type(INT, 32, false);
    for (int i = 0; i < node->children_count; i++) {
        ura_codegen(node->children[i]);
        Ucg *self = ucg_inst(ADDR, NULL, list, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, set->token->ucg, NULL);
        append(call->args, self);
        append(call->args, codegen_value(i32, fmt("%d", i)));
        append(call->args, node->children[i]->token->ucg);
    }
}

//     x = a + 1          t0 = load a
//                        t1 = add t0, 1
//                        assign x, t1
//     result             node->token->ucg
void ura_codegen(Node *node) {
    if (node->token && node->token->file) {
        ucg.file = node->token->file;
        ucg.line = node->token->line;
    }
    // clang-format off
    switch (node->token->type) {
    case SCOPE: {
        //     1 structs     2 fn / global headers     3 bodies
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool cond0 = child->token->type == STRUCT && child->token->ucg == NULL;
            if (cond0) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                codegen_struct(child);
            }
            if (child->token->type == ENUM) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                for (int j = 0; j < child->children_count; j++) {
                    Node *method = child->children[j];
                    if (method->token->type != FN_DEC)
                        continue;
                    method->token->ucg = codegen_decl(method);
                    method->token->ucg->name = fmt("%s.%s", child->token->name, method->token->name);
                }
            }
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool is_fn = includes(child->token->type, FN_DEC, PROTO, NULL);
            if (is_fn) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                child->token->ucg = codegen_decl(child);
            }
            if (child->token->type == DECLARE) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                Ucg *type = codegen_type_of(child->data_type);
                child->token->ucg = ucg_inst(GLOBAL, child->token->name, type, NULL);
            }
        }
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        break;
    }
    case STRUCT: {
        if (node->token->ucg == NULL)
            codegen_struct(node);
        for (int i = 0; i < node->children_count; i++) {
            if (node->children[i]->token->type == STRUCT)
                ura_codegen(node->children[i]);
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type != FN_DEC)
                continue;
            //     struct inside fn     methods wait until the fn ends
            if (ucg.fn_depth) {
                append(ucg.pending, child);
            } else {
                ura_codegen(child);
            }
        }
        break;
    }
    case ENUM: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type != FN_DEC)
                continue;
            if (ucg.fn_depth) {
                append(ucg.pending, child);
            } else {
                ura_codegen(child);
            }
        }
        break;
    }
    case PROTO: append(ucg.insts, node->token->ucg); break;
    case LINK: {
        if (node->token->string)
            ucg_link(node->token->string);
        break;
    }
    case FN_DEC: {
        append(ucg.insts, node->token->ucg);
        ucg.numbers = 0;
        ucg.fn_depth++;
        codegen_body(node, 0);
        ucg.fn_depth--;
        ucg_end(node->token->ucg);
        if (ucg.fn_depth == 0) {
            Node **todo = ucg.pending;
            long count = ucg.pending_count;
            zero_init(ucg.pending);
            for (long i = 0; i < count; i++)
                ura_codegen(todo[i]);
        }
        break;
    }
    case FN_CALL: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg *call = NULL;
        //     f(x)     f is a fn value     load, then indirect call
        Node *fn_var = node->left;
        bool is_val = fn_var && includes(fn_var->token->type, DECLARE, PARAM, NULL);
        is_val = is_val && fn_var->data_type && fn_var->data_type->token->type == FN_TYPE;
        if (is_val) {
            Ucg *sig = codegen_type_of(fn_var->data_type);
            Ucg *ptr = ucg_inst(DREF, NULL, fn_var->token->ucg, NULL);
            call = ucg_inst(FN_CALL, NULL, sig, NULL);
            call->fn_val = ptr;
        } else {
            call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        }
        for (int i = 0; i < node->children_count; i++)
            append(call->args, node->children[i]->token->ucg);
        node->token->ucg = call;
        //     [] / last()     return &T, read as T
        //     T = &Node       stays the pointer
        bool load_ref = returns_ref(node);
        bool kept = node->value_type && node->value_type->token->type == REF;
        if (load_ref && !kept)
            node->token->ucg = ucg_inst(DREF, NULL, call, NULL);
        break;
    }
    case RETURN: {
        Ucg *value = NULL;
        if (node->left) {
            ura_codegen(node->left);
            value = node->left->token->ucg;
        }
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        codegen_current_unwind(node);
        ucg_inst(RETURN, NULL, value, NULL);
        break;
    }
    case DECLARE: {
        if (node->token->ucg)
            break;
        Ucg *type = codegen_type_of(node->data_type);
        node->token->ucg = ucg_inst(VAR, node->token->name, type, NULL);
        stamp_array(node);
        break;
    }
    case ID: {
        //     square     bare fn name is the function as a value
        if (includes(node->declared->token->type, FN_DEC, PROTO, NULL)) {
            node->token->ucg = node->declared->token->ucg;
            break;
        }
        //     x &i32        load address, load i32
        //     T=&Node       one load, the pointer
        Ucg *value = ucg_inst(DREF, NULL, node->declared->token->ucg, NULL);
        bool kept = has_ref_type(node) && node->value_type;
        kept = kept && same_type(node->value_type, node->declared->value_type);
        bool peel = has_ref_type(node) && !kept;
        if (peel)
            value = ucg_inst(DREF, NULL, value, NULL);
        node->token->ucg = value;
        break;
    }
    case ACCESS: case DOT: {
        //     list[i]     T=&Node     [] already yields the pointer
        bool kept = node->token->type == ACCESS && node->right == NULL;
        kept = kept && node->value_type && node->value_type->token->type == REF;
        Ucg *dest = codegen_dest(node);
        if (kept)
            node->token->ucg = dest;
        if (!kept)
            node->token->ucg = ucg_inst(DREF, NULL, dest, NULL);
        break;
    }
    case ADDR: {
        //     data[i]     slot is &Node     &data[i] loads the pointer
        Node *held = node->left->value_type;
        bool kept = held && held->token->type == REF;
        if (kept) {
            ura_codegen(node->left);
            node->token->ucg = node->left->token->ucg;
            break;
        }
        Ucg *dest = codegen_dest(node->left);
        node->token->ucg = ucg_inst(ADDR, NULL, dest, NULL);
        break;
    }
    case INT: case FLOAT: {
        node->token->ucg = codegen_value(node->value_type, node->token->num);
        break;
    }
    case STRING_VALUE: {
        //     "hi"     [104, 105, 0]
        Node *item = node->value_type->data_type;
        Ucg *array = ucg_inst(ARRAY_VALUE, NULL, codegen_type_of(item), NULL);
        char *text = node->token->string;
        for (int i = 0; i <= (int)strlen(text); i++)
            append(array->items, codegen_value(item, fmt("%d", text[i])));
        array->value = text;
        node->token->ucg = array;
        break;
    }
    case ARRAY_VALUE: {
        //     list Array<i32> = [10, 20, 30]
        //         ->  list; list[i] = item     pack push
        //         ->  list; list.push(10); ...     one-arg push
        bool is_list = node->declared && node->value_type;
        is_list = is_list && takes_operator(node->value_type);
        if (is_list) {
            bool is_slot = node->declared->token->name != NULL;
            is_slot = is_slot && strcmp2(node->declared->token->name, "operator[]=");
            Ucg *type = codegen_type_of(node->value_type);
            Ucg *var = ucg_inst(VAR, "list", type, NULL);
            bool is_pack = (node->declared->token->flags & TOKEN_PACK) && !is_slot;
            Node *want = NULL;
            if (is_pack)
                want = list_item(node->value_type);
            bool pack_list = is_pack && want;
            if (pack_list)
                fill_pack_list(var, node);
            if (!pack_list) {
                for (int i = 0; i < node->children_count; i++) {
                    Node *child = node->children[i];
                    if (is_slot) {
                        ura_codegen(child->left->children[0]);
                        ura_codegen(child->right);
                    } else {
                        ura_codegen(child);
                    }
                    Ucg *self = ucg_inst(ADDR, NULL, var, NULL);
                    Ucg *fn = node->declared->token->ucg;
                    Ucg *call = ucg_inst(FN_CALL, NULL, fn, NULL);
                    append(call->args, self);
                    if (is_slot) {
                        append(call->args, child->left->children[0]->token->ucg);
                        append(call->args, child->right->token->ucg);
                    } else {
                        append(call->args, child->token->ucg);
                    }
                }
            }
            node->token->ucg = ucg_inst(DREF, NULL, var, NULL);
            break;
        }
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg *item = codegen_type_of(node->value_type->data_type);
        Ucg *array = ucg_inst(ARRAY_VALUE, NULL, item, NULL);
        for (int i = 0; i < node->children_count; i++)
            append(array->items, node->children[i]->token->ucg);
        node->token->ucg = array;
        break;
    }
    case STRUCT_VALUE: case SPEC_VALUE: {
        //     declare attr Point       starts at 0
        //     attr.x = 10
        //     attr.y = 11
        //     load attr
        //
        //     Shape::rect(3.0, 4.0)
        //         attr.tag = 1
        //         t0 = cast attr.room to &Shape.rect
        Ucg *var = ucg_inst(VAR, "attr", codegen_type_of(node->value_type), NULL);
        Node *i32 = new_type(INT, 32, false);
        Ucg *base = var;
        if (node->token->type == SPEC_VALUE) {
            Ucg *tag = ucg_inst(DOT, "attr", var, codegen_value(i32, "0"));
            char *number = fmt("%d", node->declared->token->index);
            ucg_inst(ASSIGN, NULL, tag, codegen_value(i32, number));
            Ucg *room = ucg_inst(DOT, "attr", var, codegen_value(i32, "1"));
            Ucg *ref = ucg_new(REF);
            ref->to_ref = node->declared->token->ucg;
            base = ucg_inst(CAST, NULL, room, ref);
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *attr = node->children[i];
            if (attr->left == NULL)
                continue;
            ura_codegen(attr->left);
            Ucg *index = codegen_value(i32, fmt("%d", attr->token->index));
            Ucg *dest = ucg_inst(DOT, "attr", base, index);
            ucg_inst(ASSIGN, NULL, dest, attr->left->token->ucg);
        }
        node->token->ucg = ucg_inst(DREF, NULL, var, NULL);
        break;
    }
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT:
    case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND: case OR: {
        ura_codegen(node->left);
        ura_codegen(node->right);
        Ucg *left = node->left->token->ucg;
        Ucg *right = node->right->token->ucg;
        bool is_uint = (node->left->value_type->token->flags & TOKEN_UINT);
        node->token->ucg = ucg_op(node->token->type, left, right, is_uint);
        break;
    }
    case NOT: case NEG: case BNOT: {
        ura_codegen(node->left);
        Ucg *value = node->left->token->ucg;
        node->token->ucg = ucg_inst(node->token->type, NULL, value, NULL);
        break;
    }
    case SIZEOF: {
        Ucg *type = codegen_type_of(node->right);
        node->token->ucg = ucg_inst(SIZEOF, NULL, type, NULL);
        break;
    }
    case ASSERT: {
        ura_codegen(node->children[0]);
        Ucg *cond = node->children[0]->token->ucg;
        Ucg *check = ucg_inst(ASSERT, NULL, cond, NULL);
        bool has_msg = node->children_count > 1;
        if (has_msg)
            check->value = node->children[1]->token->string;
        node->token->ucg = check;
        break;
    }
    case ARGC: {
        node->token->ucg = ucg_inst(DREF, NULL, ucg.argc_gb, NULL);
        break;
    }
    case ARGV: {
        node->token->ucg = ucg_inst(DREF, NULL, ucg.argv_gb, NULL);
        break;
    }
    case FORMAT: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg **args = arena_alloc(node->children_count, sizeof(Ucg *));
        for (int i = 0; i < node->children_count; i++) {
            Node *value = node->children[i];
            Ucg *arg = value->token->ucg;
            bool is_letter = value->value_type && value->value_type->token->bits == 21;
            if (is_letter)
                arg = codegen_unic(arg);
            args[i] = arg;
        }
        Ucg *text = ucg_inst(FORMAT, NULL, NULL, NULL);
        text->value = node->token->string;
        for (int i = 0; i < node->children_count; i++)
            append(text->args, args[i]);
        node->token->ucg = text;
        break;
    }
    case CAST: {
        ura_codegen(node->left);
        Ucg *to = codegen_type_of(node->value_type);
        Ucg *cast = ucg_inst(CAST, NULL, node->left->token->ucg, to);
        bool from_uint = node->left->value_type && (node->left->value_type->token->flags & TOKEN_UINT);
        FLAG_PUT(cast->flags, UCG_UINT, from_uint);
        if (is_any(node->left->value_type)) {
            FLAG_PUT(cast->flags, UCG_PACK, true);
            cast->name = fmt("%T", node->value_type);
        }
        node->token->ucg = cast;
        break;
    }
    case ANY: {
        ura_codegen(node->left);
        Ucg *pack = ucg_inst(ANY, NULL, node->left->token->ucg, codegen_type_of(node->left->value_type));
        pack->value = fmt("%T", node->left->value_type);
        node->token->ucg = pack;
        break;
    }
    case ALLOCATOR: {
        //     @heap a:     push     body     pop
        //     return / break also pops
        Node *expr = node->left;
        bool is_ref = expr->value_type->token->type == REF;
        Ucg *addr = NULL;
        if (is_ref) {
            ura_codegen(expr);
            addr = expr->token->ucg;
        } else {
            bool place = includes(expr->token->type, ID, DOT, ACCESS, NULL);
            if (place) {
                addr = ucg_inst(ADDR, NULL, codegen_dest(expr), NULL);
            } else {
                ura_codegen(expr);
                Ucg *type = codegen_type_of(expr->value_type);
                Ucg *slot = ucg_inst(VAR, "alloc", type, NULL);
                ucg_inst(ASSIGN, NULL, slot, expr->token->ucg);
                addr = ucg_inst(ADDR, NULL, slot, NULL);
            }
        }
        codegen_current_push(ucg.alloc_gb, node, addr, "alloc_save");
        enter_scope(node);
        bool left = false;
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            ura_codegen(child);
            left = includes(child->token->type, RETURN, BRK, CNT, NULL);
            if (left)
                break;
        }
        exit_scope();
        if (!left)
            codegen_current_pop(ucg.alloc_gb, node);
        node->token->ucg = NULL;
        break;
    }
    case RUN: {
        //     @run p:     push     submit job
        //     captures     call the job here
        Node *expr = node->left;
        bool is_ref = expr->value_type->token->type == REF;
        Ucg *addr = NULL;
        if (is_ref) {
            ura_codegen(expr);
            addr = expr->token->ucg;
        } else {
            bool place = includes(expr->token->type, ID, DOT, ACCESS, HOLD, NULL);
            if (place) {
                addr = ucg_inst(ADDR, NULL, codegen_dest(expr), NULL);
            } else {
                ura_codegen(expr);
                Ucg *type = codegen_type_of(expr->value_type);
                Ucg *slot = ucg_inst(VAR, "thread", type, NULL);
                ucg_inst(ASSIGN, NULL, slot, expr->token->ucg);
                addr = ucg_inst(ADDR, NULL, slot, NULL);
            }
        }
        codegen_current_push(ucg.thread_gb, node, addr, "thread_save");
        enter_scope(node);
        Node *call = NULL;
        Node *job = NULL;
        if (node->children_count == 1)
            call = node->children[0];
        if (call && call->token->type == FN_CALL)
            job = call->declared;
        //     pool.submit(job fn() void)     job takes no captures
        Node *pool_ty = expr->value_type;
        if (pool_ty && pool_ty->token->type == REF)
            pool_ty = pool_ty->data_type;
        Node *sub = NULL;
        if (pool_ty && pool_ty->declared)
            sub = find_child(pool_ty->declared, FN_DEC, "submit");
        bool can_submit = job && sub && job->params_count == 0;
        can_submit = can_submit && job->token->ucg && sub->token->ucg;
        if (can_submit) {
            Ucg *run = ucg_inst(FN_CALL, NULL, sub->token->ucg, NULL);
            append(run->args, addr);
            append(run->args, job->token->ucg);
        } else {
            for (int i = 0; i < node->children_count; i++)
                ura_codegen(node->children[i]);
        }
        exit_scope();
        codegen_current_pop(ucg.thread_gb, node);
        node->token->ucg = NULL;
        break;
    }
    case ASSIGN: {
        bool unpack = (node->token->flags & TOKEN_UNPACK);
        if (unpack) {
            ura_codegen(node->left);
            ura_codegen(node->right);
            Ucg *dest = node->left->token->ucg;
            dest->flags |= UCG_SET;
            ucg_inst(ASSIGN, NULL, dest, node->right->token->ucg);
            for (int i = 0; i < node->children_count; i++)
                ura_codegen(node->children[i]);
            break;
        }
        Ucg *dest = NULL;
        if ((node->token->flags & TOKEN_REBIND))
            dest = node->left->declared->token->ucg;
        else
            dest = codegen_dest(node->left);
        if (node->left->token->type == DECLARE)
            dest->flags |= UCG_SET;
        ura_codegen(node->right);
        //     a = "bye"     CLEAN(a) after the new value
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        ucg_inst(ASSIGN, NULL, dest, node->right->token->ucg);
        break;
    }
    case ADD_ASSIGN: case SUB_ASSIGN:
    case MUL_ASSIGN: case DIV_ASSIGN: case MOD_ASSIGN:
    case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN: {
        Ucg *dest = codegen_dest(node->left);
        ura_codegen(node->right);
        bool is_uint = (node->left->value_type->token->flags & TOKEN_UINT);
        ucg_op(node->token->type, dest, node->right->token->ucg, is_uint);
        break;
    }
    case IF: {
        //     if a: x           IF
        //     elif b: y           THEN a     x
        //     else: z             ELIF
        //                         THEN b     y
        //                         ELSE       z
        //                       ENDIF
        //
        //     if as a value     write "if.N"     read if.N
        Ucg *result = NULL;
        if ((node->token->flags & TOKEN_VALUE)) {
            char *name = fmt("if.%zu", ucg.insts_count);
            result = ucg_inst(VAR, name, codegen_type_of(node->value_type), NULL);
        }
        Ucg *head = ucg_bloc(IF, NULL);
        Ucg *then = NULL;
        for (Node *branch = node; branch; branch = branch->next) {
            Type type = branch->token->type;
            if (type != IF)
                then->next = ucg_bloc(type, head);
            if (type != ELSE) {
                ura_codegen(branch->cond);
                then = ucg_bloc(THEN, head);
                then->cond = branch->cond->token->ucg;
            }
            if (!result)
                codegen_body(branch, 0);
            else {
                enter_scope(branch);
                int last = branch->children_count - 1;
                while (true) {
                    bool cond1 = last >= 0 && branch->children[last]->token->type == CLEAN;
                    bool cond2 = cond1 && branch->children[last]->declared;
                    if (!cond2) break;
                    last--;
                }
                bool is_done = false;
                for (int j = 0; ; j++) {
                    bool cond3 = j <= last && !is_done;
                    if (!cond3) break;
                    Node *child = branch->children[j];
                    ura_codegen(child);
                    is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
                    is_done = is_done || leaves(child);
                }
                Node *got = NULL;
                if (last >= 0)
                    got = branch->children[last];
                bool give = got && got->token->ucg && !is_done;
                if (give) {
                    Ucg *src = got->token->ucg;
                    if (got->token->type == HOLD)
                        src = ucg_inst(DREF, NULL, src, NULL);
                    ucg_inst(ASSIGN, NULL, result, src);
                }
                Node *moved = NULL;
                if (got && got->token->type == HOLD)
                    moved = got;
                for (int j = last + 1; !is_done && j < branch->children_count; j++) {
                    Node *child = branch->children[j];
                    bool skip = child->token->type == CLEAN && child->declared == moved;
                    if (!skip)
                        ura_codegen(child);
                }
                for (int j = branch->children_count - 1; !is_done && j >= 0; j--) {
                    Type t = branch->children[j]->token->type;
                    if (t == ALLOCATOR)
                        codegen_current_pop(ucg.alloc_gb, branch->children[j]);
                    if (t == RUN)
                        codegen_current_pop(ucg.thread_gb, branch->children[j]);
                }
                exit_scope();
            }
        }
        ucg_bloc(ENDIF, head);
        if (result)
            node->token->ucg = ucg_inst(DREF, NULL, result, NULL);
        break;
    }
    case CLEAN: {
        //     CLEAN from normalize     declared = the variable
        //     clean(x) from user       also zeros x
        //     token->ucg first         FORMAT held raw
        //     ID / DOT assign          no ucg yet     codegen_dest
        Node *var = node->declared;
        if (var) {
            Ucg *dest = var->token->ucg;
            if (dest == NULL)
                dest = codegen_dest(var);
            codegen_clean(dest, var->value_type);
            break;
        }
        Node *value = node->children[0];
        if (!needs_clean(value->value_type))
            break;
        Ucg *dest = codegen_dest(value);
        codegen_clean(dest, value->value_type);
        ucg_inst(ASSIGN, NULL, dest, codegen_value(value->value_type, "0"));
        break;
    }
    case HOLD: {
        //     hold t     read twice     clean at end of line
        if (node->token->ucg)
            break;
        Node *value = node->children[0];
        ura_codegen(value);
        char *name = "value";
        if (value->token->name)
            name = fmt("%s.value", value->token->name);
        Ucg *held = ucg_inst(VAR, name, codegen_type_of(value->value_type), NULL);
        ucg_inst(ASSIGN, NULL, held, value->token->ucg);
        node->token->ucg = held;
        break;
    }
    case MATCH: {
        //     case 1, 2:         if x == 1 or x == 2
        //     default:           else
        //     case rect(w, h):   if s.tag == 1:  w = &(s.room as Shape.rect).w
        //     match as a value   write "match.N"
        Ucg *result = NULL;
        bool as_value = (node->token->flags & TOKEN_VALUE) && node->value_type;
        if (as_value) {
            char *name = fmt("match.%zu", ucg.insts_count);
            result = ucg_inst(VAR, name, codegen_type_of(node->value_type), NULL);
        }
        Node *type = node->left->value_type;
        bool is_spec = type && type->token->type == SPEC;
        Node *i32 = new_type(INT, 32, false);
        Ucg *base = NULL;
        Ucg *subject = NULL;
        if (is_spec) {
            base = codegen_dest(node->left);
            Ucg *tag = ucg_inst(DOT, "attr", base, codegen_value(i32, "0"));
            subject = ucg_inst(DREF, NULL, tag, NULL);
        } else {
            ura_codegen(node->left);
            subject = node->left->token->ucg;
        }
        enter_scope(node);
        Ucg *head = ucg_bloc(IF, NULL);
        node->token->ucg = head;
        Ucg *then = NULL;
        for (int i = 0; i < node->children_count; i++) {
            Node *branch = node->children[i];
            bool is_case = branch->token->type == CASE;
            if (i > 0) {
                Type kind = ELIF;
                if (!is_case)
                    kind = ELSE;
                then->next = ucg_bloc(kind, head);
            }
            Ucg *cond = NULL;
            for (int j = 0; j < branch->params_count; j++) {
                Node *param = branch->params[j];
                Ucg *value = NULL;
                if (is_spec) {
                    char *number = fmt("%d", param->declared->token->index);
                    value = codegen_value(i32, number);
                } else {
                    ura_codegen(param);
                    value = param->token->ucg;
                }
                Ucg *same = value;
                bool raw_eq = type && includes(type->token->type, INT, ENUM, NULL);
                if (is_spec || raw_eq)
                    same = ucg_inst(EQ, NULL, subject, value);
                if (cond == NULL)
                    cond = same;
                else
                    cond = ucg_inst(OR, NULL, cond, same);
            }
            if (is_case) {
                then = ucg_bloc(THEN, head);
                then->cond = cond;
            }
            for (int j = 0; is_spec && j < branch->params_count; j++) {
                Node *param = branch->params[j];
                if (param->children_count == 0)
                    continue;
                Ucg *room = ucg_inst(DOT, "attr", base, codegen_value(i32, "1"));
                Ucg *ref = ucg_new(REF);
                ref->to_ref = param->declared->token->ucg;
                Ucg *data = ucg_inst(CAST, NULL, room, ref);
                for (int k = 0; k < param->children_count; k++) {
                    Node *decl = param->children[k];
                    ura_codegen(decl);
                    Ucg *index = codegen_value(i32, fmt("%d", k));
                    Ucg *at = ucg_inst(DOT, "attr", data, index);
                    ucg_inst(ASSIGN, NULL, decl->token->ucg, at);
                }
            }
            if (!result)
                codegen_body(branch, 0);
            else {
                enter_scope(branch);
                int last = branch->children_count - 1;
                while (true) {
                    bool cond4 = last >= 0 && branch->children[last]->token->type == CLEAN;
                    bool cond5 = cond4 && branch->children[last]->declared;
                    if (!cond5) break;
                    last--;
                }
                bool is_done = false;
                for (int j = 0; ; j++) {
                    bool cond6 = j <= last && !is_done;
                    if (!cond6) break;
                    Node *child = branch->children[j];
                    ura_codegen(child);
                    is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
                    is_done = is_done || leaves(child);
                }
                Node *got = NULL;
                if (last >= 0)
                    got = branch->children[last];
                bool gone = got && includes(got->token->type, RETURN, BRK, CNT, DECLARE, NULL);
                gone = gone || leaves(got);
                bool give = got && got->value_type && got->token->ucg && !gone && !is_done;
                if (give) {
                    Ucg *src = got->token->ucg;
                    if (got->token->type == HOLD)
                        src = ucg_inst(DREF, NULL, src, NULL);
                    ucg_inst(ASSIGN, NULL, result, src);
                }
                Node *moved = NULL;
                if (got && got->token->type == HOLD)
                    moved = got;
                for (int j = last + 1; !is_done && j < branch->children_count; j++) {
                    Node *child = branch->children[j];
                    bool skip = child->token->type == CLEAN && child->declared == moved;
                    if (!skip)
                        ura_codegen(child);
                }
                for (int j = branch->children_count - 1; !is_done && j >= 0; j--) {
                    Type t = branch->children[j]->token->type;
                    if (t == ALLOCATOR)
                        codegen_current_pop(ucg.alloc_gb, branch->children[j]);
                    if (t == RUN)
                        codegen_current_pop(ucg.thread_gb, branch->children[j]);
                }
                exit_scope();
            }
        }
        exit_scope();
        ucg_bloc(ENDIF, head);
        if (result)
            node->token->ucg = ucg_inst(DREF, NULL, result, NULL);
        break;
    }
    case LOOP: {
        Ucg *head = ucg_bloc(LOOP, NULL);
        node->token->ucg = head;
        ura_codegen(node->cond);
        Ucg *then = ucg_bloc(THEN, head);
        then->cond = node->cond->token->ucg;
        codegen_body(node, 0);
        ucg_bloc(ENDLOOP, head);
        break;
    }
    case COPY: {
        //     b = a     operator =     copy T; =(&copy, a); b takes copy
        ura_codegen(node->children[0]);
        if (is_any(node->value_type)) {
            Ucg *pack = ucg_inst(ANY, "copy", node->children[0]->token->ucg, NULL);
            FLAG_PUT(pack->flags, UCG_PACK, true);
            node->token->ucg = pack;
            break;
        }
        Ucg *copied = ucg_inst(VAR, "copy", codegen_type_of(node->value_type), NULL);
        Ucg *self = ucg_inst(ADDR, NULL, copied, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        append(call->args, self);
        append(call->args, node->children[0]->token->ucg);
        node->token->ucg = ucg_inst(DREF, NULL, copied, NULL);
        break;
    }
    case FOR: {
        //     for x in list:              x.index = 0
        //         body           ->       while in(&list, &x.index, &x):
        //                                     body
        ura_codegen(node->left);
        Node *i32 = new_type(INT, 32, false);
        Node *item = node->children[0];
        char *name = fmt("%s.index", item->token->name);
        Ucg *counter = ucg_inst(VAR, name, codegen_type_of(i32), NULL);
        ucg_inst(ASSIGN, NULL, counter, codegen_value(i32, "0"));
        ura_codegen(item);
        Ucg *head = ucg_bloc(LOOP, NULL);
        node->token->ucg = head;
        Ucg *index = ucg_inst(ADDR, NULL, counter, NULL);
        Ucg *value = ucg_inst(ADDR, NULL, item->token->ucg, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        append(call->args, node->left->token->ucg);
        append(call->args, index);
        append(call->args, value);
        Ucg *then = ucg_bloc(THEN, head);
        then->cond = call;
        codegen_body(node, 1);
        ucg_bloc(ENDLOOP, head);
        break;
    }
    case BRK: case CNT: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        codegen_current_unwind(node);
        ucg_bloc(node->token->type, node->declared->token->ucg);
        break;
    }
    default: break;
    }
    // clang-format on
}

// LLVM
//     f fn(i32) i32 = square
//     f(1)                 llvm_fn_type  ->  i32 (i32)
//     the pointer itself is i32 (i32)*
TypeRef llvm_fn_type(Ucg *ir) {
    int count = ir->params_count;
    TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
    for (int i = 0; i < count; i++)
        types[i] = llvm_type(ir->params[i]->data_type);
    return LLVMFunctionType(llvm_type(ir->ret), types, count, 0);
}

TypeRef llvm_type(Ucg *type) {
    Context ctx = ucg.ctx;
    // clang-format off
    switch (type->type) {
    case VOID:  return LLVMVoidTypeInContext(ctx);
    case ARRAY: return LLVMPointerType(llvm_type(type->item_type), 0);
    case REF:   return LLVMPointerType(llvm_type(type->to_ref), 0);
    case FN_TYPE: return LLVMPointerType(llvm_fn_type(type), 0);
    case STRUCT: case SPEC: {
        if (type->lltype == NULL)
            type->lltype = LLVMStructCreateNamed(ctx, type->name);
        return type->lltype;
    }
    case FLOAT: {
        if (type->bits == 16) return LLVMHalfTypeInContext(ctx);
        if (type->bits == 32) return LLVMFloatTypeInContext(ctx);
        if (type->bits == 64) return LLVMDoubleTypeInContext(ctx);
        if (X86_MACHINE && type->bits == 80) return LLVMX86FP80TypeInContext(ctx);
        return LLVMFP128TypeInContext(ctx);
    }
    default: return LLVMIntTypeInContext(ctx, type->bits);
    }
    // clang-format on
}

Value llvm_value(Ucg *value) {
    if (value->type != VAL_CREATE)
        return value->elem;
    TypeRef type = llvm_type(value->data_type);
    bool cond0 = value->data_type->type != INT && value->data_type->type != FLOAT;
    if (cond0)
        return LLVMConstNull(type);
    if (value->data_type->type == FLOAT)
        return LLVMConstReal(type, strtod(value->value, NULL));
    return LLVMConstIntOfString(type, value->value, 10);
}

bool llvm_is_float(Value value) {
    TypeKind kind = LLVMGetTypeKind(LLVMTypeOf(value));
    bool is_min = kind >= LLVMHalfTypeKind;
    bool is_max = kind <= LLVMFP128TypeKind;
    return is_min && is_max;
}

//     a i32 + b      add          a f32 + b      fadd
//     a i32 < b      icmp slt     a f32 < b      fcmp olt
//     a u32 / b      udiv         a u32 >> n     lshr
//     a = b          store b into a
void llvm_op(Ucg *inst) {
    // clang-format off
    OpCode opcodes[LAST + 1] = {
        [ADD] = LLVMAdd,     [SUB] = LLVMSub,    [MUL] = LLVMMul,
        [DIV] = LLVMSDiv,    [MOD] = LLVMSRem,
        [AND] = LLVMAnd, [OR] = LLVMOr,
        [BAND] = LLVMAnd,    [BOR] = LLVMOr,     [BXOR] = LLVMXor,
        [LSHIFT] = LLVMShl,  [RSHIFT] = LLVMAShr,
    };
    IntPredicate predicates[LAST + 1] = {
        [GT] = LLVMIntSGT, [LT] = LLVMIntSLT, [GE] = LLVMIntSGE,
        [LE] = LLVMIntSLE, [EQ] = LLVMIntEQ,  [NQ] = LLVMIntNE,
    };
    OpCode float_opcodes[LAST + 1] = {
        [ADD] = LLVMFAdd, [SUB] = LLVMFSub, [MUL] = LLVMFMul,
        [DIV] = LLVMFDiv, [MOD] = LLVMFRem,
    };
    RealPredicate float_predicates[LAST + 1] = {
        [GT] = LLVMRealOGT, [LT] = LLVMRealOLT, [GE] = LLVMRealOGE,
        [LE] = LLVMRealOLE, [EQ] = LLVMRealOEQ, [NQ] = LLVMRealUNE,
    };
    // clang-format on
    if ((inst->flags & UCG_UINT)) {
        opcodes[DIV] = LLVMUDiv;
        opcodes[MOD] = LLVMURem;
        opcodes[RSHIFT] = LLVMLShr;
        predicates[GT] = LLVMIntUGT;
        predicates[LT] = LLVMIntULT;
        predicates[GE] = LLVMIntUGE;
        predicates[LE] = LLVMIntULE;
    }
    Builder lmb = ucg.builder;
    Type type = inst->type;
    Value left = llvm_value(inst->left);
    Value right = llvm_value(inst->right);
    //     x = 1.5     left is the slot, right is the f32
    bool is_float = llvm_is_float(right);

    bool cond0 = is_float && float_opcodes[type];
    if (cond0)
        inst->elem = LLVMBuildBinOp(lmb, float_opcodes[type], left, right, "");
    else if (is_float && float_predicates[type])
        inst->elem = LLVMBuildFCmp(lmb, float_predicates[type], left, right, "");
    else if (!is_float && opcodes[type])
        inst->elem = LLVMBuildBinOp(lmb, opcodes[type], left, right, "");
    else if (!is_float && predicates[type])
        inst->elem = LLVMBuildICmp(lmb, predicates[type], left, right, "");
    else if (type == ASSIGN)
        inst->elem = LLVMBuildStore(lmb, right, left);
}

//     x as T
//
//     from \ to   bool        int              float
//     ---------   ---------   --------------   ----------------
//     int         x != 0      trunc / ext      sitofp / uitofp
//     float       x != 0.0    fptosi / fptoui  fpext / fptrunc
//     pointer     bitcast to the new pointer type
//
//     true as i32     1, not -1
bool same_ucg(Ucg *left, Ucg *right) {
    bool none = left == NULL || right == NULL;
    if (none)
        return left == right;
    if (left->type != right->type)
        return false;
    if (left->type == STRUCT || left->type == SPEC)
        return strcmp2(left->name, right->name);
    if (left->type == ARRAY)
        return same_ucg(left->item_type, right->item_type);
    if (left->type == REF)
        return same_ucg(left->to_ref, right->to_ref);
    bool is_num = left->type == INT || left->type == FLOAT;
    if (is_num)
        return left->bits == right->bits && (left->flags & UCG_UINT) == (right->flags & UCG_UINT);
    return true;
}

Ucg *find_assign(Ucg *right) {
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *fn = ucg.insts[i];
        bool is_fn = fn->type == FN_DEC && fn->name && strcmp2(fn->name, "operator=");
        bool has_two = is_fn && fn->params_count == 2;
        if (!has_two)
            continue;
        Ucg *want = fn->params[1]->data_type;
        if (same_ucg(want, right))
            return fn;
        bool is_ref = want && want->type == REF && same_ucg(want->to_ref, right);
        if (is_ref)
            return fn;
    }
    return NULL;
}

Ucg *find_struct_ucg(char *name) {
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_one = inst->type == STRUCT && inst->name && strcmp2(inst->name, name);
        if (is_one)
            return inst;
    }
    return NULL;
}

Ucg *ucg_deref_type(Ucg *type) {
    if (type == NULL)
        return NULL;
    if (type->type == REF)
        return type->to_ref;
    if (type->type == ARRAY)
        return type->item_type;
    return type;
}

Ucg *ucg_loaded_type(Ucg *at) {
    if (at == NULL)
        return NULL;
    if (includes(at->type, VAR, PARAM, GLOBAL, NULL))
        return at->data_type;
    if (at->type == DREF)
        return ucg_pointed(at->to_dref);
    if (at->type == FN_CALL && at->to_call)
        return at->to_call->ret;
    if (at->type == VAL_CREATE)
        return at->data_type;
    if (at->type == CAST)
        return at->to_type;
    if (at->type == ADDR)
        return ucg_loaded_type(at->left);
    if (at->type == DOT || at->type == ACCESS)
        return ucg_pointed(at);
    if (at->type == ARRAY_VALUE)
        return at->item_type;
    if (at->data_type)
        return at->data_type;
    if (at->left)
        return ucg_loaded_type(at->left);
    return NULL;
}

Ucg *ucg_pointed(Ucg *at) {
    if (at == NULL)
        return NULL;
    if (includes(at->type, VAR, PARAM, GLOBAL, NULL))
        return at->data_type;
    if (at->type == DREF || at->type == FN_CALL)
        return ucg_deref_type(ucg_loaded_type(at));
    if (at->type == ADDR) {
        Ucg *pointed = ucg_pointed(at->left);
        if (pointed)
            return pointed;
        return ucg_loaded_type(at->left);
    }
    if (at->type == DOT) {
        Ucg *base = ucg_pointed(at->left);
        if (base && base->type == REF)
            base = base->to_ref;
        int index = 0;
        if (at->right && at->right->value)
            index = atoi(at->right->value);
        //     spec Maybe     LLVM layout is { tag, room }, not the case list
        if (base && base->type == SPEC) {
            if (index == 0) {
                Ucg *tag = ucg_new(INT);
                tag->bits = 32;
                return tag;
            }
            return NULL;
        }
        if (base && index >= 0 && index < base->attrs_count)
            return base->attrs[index]->data_type;
        return NULL;
    }
    if (at->type == ACCESS) {
        Ucg *loaded = ucg_loaded_type(at->left);
        if (loaded && loaded->type == ARRAY)
            return loaded->item_type;
        Ucg *base = ucg_pointed(at->left);
        if (base == NULL)
            base = loaded;
        return ucg_deref_type(base);
    }
    if (at->type == CAST)
        return ucg_deref_type(at->to_type);
    if (at->type == ARRAY_VALUE)
        return at->item_type;
    if (at->type == VAL_CREATE)
        return ucg_deref_type(at->data_type);
    return ucg_deref_type(ucg_loaded_type(at));
}

TypeRef llvm_pointed_type(Ucg *at) {
    Ucg *pointed = ucg_pointed(at);
    if (pointed)
        return llvm_type(pointed);
    return LLVMInt32TypeInContext(ucg.ctx);
}

Value llvm_slot(Value value) {
    TypeRef type = LLVMTypeOf(value);
    Value slot = llvm_alloc(type, "");
    LLVMBuildStore(ucg.builder, value, slot);
    return slot;
}

Value llvm_slot_at(Ucg *at) {
    Value value = llvm_value(at);
    Ucg *pointed = ucg_pointed(at);
    bool is_struct = pointed && includes(pointed->type, STRUCT, SPEC, NULL);
    if (is_struct && LLVMGetTypeKind(LLVMTypeOf(value)) == LLVMPointerTypeKind)
        return value;
    return llvm_slot(value);
}

//     2     Windows needs the FILE * of stderr
Value llvm_stderr(void) {
    TypeRef i32 = LLVMInt32TypeInContext(ucg.ctx);
    Value two = LLVMConstInt(i32, 2, false);
    if (!WINDOWS_MACHINE)
        return two;
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef type = LLVMFunctionType(text, &i32, 1, false);
    return LLVMBuildCall2(ucg.builder, type, llvm_extern("__acrt_iob_func", type), &two, 1, "");
}

void llvm_fail(char *form, Value a, Value b) {
    Builder lmb = ucg.builder;
    Context ctx = ucg.ctx;
    TypeRef i32 = LLVMInt32TypeInContext(ctx);
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    TypeRef print_params[] = { WINDOWS_MACHINE ? text : i32, text };
    TypeRef print_type = LLVMFunctionType(i32, print_params, 2, true);
    Value print_fn = llvm_extern(WINDOWS_MACHINE ? "fprintf" : "dprintf", print_type);
    Value fmt_val = LLVMBuildGlobalStringPtr(lmb, form, "");
    Value args[] = { llvm_stderr(), fmt_val, a, b };
    LLVMBuildCall2(lmb, print_type, print_fn, args, 4, "");
    TypeRef abort_type = LLVMFunctionType(LLVMVoidTypeInContext(ctx), NULL, 0, false);
    Value abort_fn = llvm_extern("abort", abort_type);
    LLVMBuildCall2(lmb, abort_type, abort_fn, NULL, 0, "");
    LLVMBuildUnreachable(lmb);
}

//     size_t     i64 on x86_64, i32 on i686
TypeRef llvm_size_type(void) {
    return LLVMIntPtrTypeInContext(ucg.ctx, LLVMGetModuleDataLayout(ucg.module));
}

Value llvm_malloc(Value size) {
    TypeRef i64 = llvm_size_type();
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef alloc_type = LLVMFunctionType(text, &i64, 1, false);
    Value alloc_fn = llvm_extern("malloc", alloc_type);
    Value wide = size;
    if (LLVMGetTypeKind(LLVMTypeOf(size)) == LLVMIntegerTypeKind) {
        int bits = LLVMGetIntTypeWidth(LLVMTypeOf(size));
        int want = LLVMGetIntTypeWidth(i64);
        if (bits < want)
            wide = LLVMBuildZExt(ucg.builder, size, i64, "");
        else if (bits > want)
            wide = LLVMBuildTrunc(ucg.builder, size, i64, "");
    }
    return LLVMBuildCall2(ucg.builder, alloc_type, alloc_fn, &wide, 1, "");
}

void llvm_memcpy(Value dest, Value src, Value size) {
    LLVMBuildMemCpy(ucg.builder, dest, 1, src, 1, size);
}

Value llvm_string_text(Value str_ptr) {
    Ucg *pack = pack_ucg();
    bool cond0 = pack && pack->attrs_count;
    Ucg *found = NULL;
    if (cond0)
        found = pack->attrs[0]->data_type;
    TypeRef body = found ? llvm_type(found) : LLVMTypeOf(str_ptr);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 0, 0);
    Value path[2] = { zero, zero };
    Value data = LLVMBuildInBoundsGEP2(ucg.builder, body, str_ptr, path, 2, "");
    TypeRef arr = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    return LLVMBuildLoad2(ucg.builder, arr, data, "");
}

void llvm_set_string(Value str_ptr, Value text) {
    Ucg *bytes = ucg_new(ARRAY);
    bytes->item_type = ucg_new(INT);
    bytes->item_type->bits = 8;
    Ucg *fn = find_assign(bytes);
    if (fn == NULL)
        return;
    Value args[] = { str_ptr, text };
    LLVMBuildCall2(ucg.builder, fn->lltype, fn->elem, args, 2, "");
}

void llvm_copy_string(Value dest, Value src) {
    Ucg *pack = pack_ucg();
    bool cond0 = pack && pack->attrs_count;
    Ucg *str = NULL;
    if (cond0)
        str = pack->attrs[0]->data_type;
    if (str == NULL)
        return;
    llvm_copy_struct(dest, src, str);
}

void llvm_copy_struct(Value dest, Value src, Ucg *type) {
    Ucg *ref = ucg_new(REF);
    ref->to_ref = type;
    Ucg *fn = find_assign(ref);
    if (fn == NULL)
        fn = find_assign(type);
    if (fn) {
        Value args[] = { dest, src };
        LLVMBuildCall2(ucg.builder, fn->lltype, fn->elem, args, 2, "");
        return;
    }
    Value size = LLVMSizeOf(llvm_type(type));
    llvm_memcpy(dest, src, size);
}

void llvm_any_copy(Ucg *inst) {
    Builder lmb = ucg.builder;
    Ucg *any = pack_ucg();
    TypeRef type = llvm_type(any);
    Value src = llvm_slot_at(inst->left);
    Value dest = llvm_alloc(type, "any");
    LLVMBuildStore(lmb, LLVMConstNull(type), dest);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 0, 0);
    Value one = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 1, 0);
    Value two = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 2, 0);
    Value path0[2] = { zero, zero };
    Value path1[2] = { zero, one };
    Value path2[2] = { zero, two };
    Value dest_type = LLVMBuildInBoundsGEP2(lmb, type, dest, path0, 2, "");
    Value src_type = LLVMBuildInBoundsGEP2(lmb, type, src, path0, 2, "");
    llvm_copy_string(dest_type, src_type);
    Value dest_size = LLVMBuildInBoundsGEP2(lmb, type, dest, path1, 2, "");
    Value src_size = LLVMBuildInBoundsGEP2(lmb, type, src, path1, 2, "");
    TypeRef u64 = LLVMInt64TypeInContext(ucg.ctx);
    Value size = LLVMBuildLoad2(lmb, u64, src_size, "");
    LLVMBuildStore(lmb, size, dest_size);
    Value dest_data = LLVMBuildInBoundsGEP2(lmb, type, dest, path2, 2, "");
    Value src_data = LLVMBuildInBoundsGEP2(lmb, type, src, path2, 2, "");
    TypeRef ptr = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    Value from = LLVMBuildLoad2(lmb, ptr, src_data, "");
    Value buff = llvm_malloc(size);
    llvm_memcpy(buff, from, size);
    LLVMBuildStore(lmb, buff, dest_data);
    inst->elem = LLVMBuildLoad2(lmb, type, dest, "");
}

void llvm_any(Ucg *inst) {
    bool is_copy = inst->flags & UCG_PACK;
    if (is_copy) {
        llvm_any_copy(inst);
        return;
    }
    Builder lmb = ucg.builder;
    Ucg *any = pack_ucg();
    TypeRef type = llvm_type(any);
    Value dest = llvm_alloc(type, "any");
    LLVMBuildStore(lmb, LLVMConstNull(type), dest);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 0, 0);
    Value one = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 1, 0);
    Value two = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 2, 0);
    Value path0[2] = { zero, zero };
    Value path1[2] = { zero, one };
    Value path2[2] = { zero, two };
    Value name = LLVMBuildInBoundsGEP2(lmb, type, dest, path0, 2, "");
    Value text = LLVMBuildGlobalStringPtr(lmb, inst->value, "");
    llvm_set_string(name, text);
    TypeRef item = llvm_type(inst->right);
    Value size = LLVMSizeOf(item);
    Value wide = LLVMBuildZExtOrBitCast(lmb, size, LLVMInt64TypeInContext(ucg.ctx), "");
    Value at_size = LLVMBuildInBoundsGEP2(lmb, type, dest, path1, 2, "");
    LLVMBuildStore(lmb, wide, at_size);
    Value src = llvm_slot_at(inst->left);
    Value buff = llvm_malloc(wide);
    llvm_memcpy(buff, src, wide);
    Value at_data = LLVMBuildInBoundsGEP2(lmb, type, dest, path2, 2, "");
    LLVMBuildStore(lmb, buff, at_data);
    inst->elem = LLVMBuildLoad2(lmb, type, dest, "");
}

void llvm_any_cast(Ucg *inst) {
    Builder lmb = ucg.builder;
    Context ctx = ucg.ctx;
    Ucg *any = pack_ucg();
    TypeRef type = llvm_type(any);
    Value src = llvm_slot_at(inst->left);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0);
    Value two = LLVMConstInt(LLVMInt32TypeInContext(ctx), 2, 0);
    Value path0[2] = { zero, zero };
    Value path2[2] = { zero, two };
    Value name = LLVMBuildInBoundsGEP2(lmb, type, src, path0, 2, "");
    Value have = llvm_string_text(name);
    char *want_name = inst->name;
    if (want_name == NULL)
        want_name = "?";
    Value want = LLVMBuildGlobalStringPtr(lmb, want_name, "");
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    TypeRef cmp_args[] = { text, text };
    TypeRef cmp_type = LLVMFunctionType(LLVMInt32TypeInContext(ctx), cmp_args, 2, false);
    Value cmp_fn = llvm_extern("strcmp", cmp_type);
    Value args[] = { have, want };
    Value diff = LLVMBuildCall2(lmb, cmp_type, cmp_fn, args, 2, "");
    Value same = LLVMBuildICmp(lmb, LLVMIntEQ, diff, LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0), "");
    Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
    Bloc ok = LLVMAppendBasicBlockInContext(ctx, fn, "any.ok");
    Bloc bad = LLVMAppendBasicBlockInContext(ctx, fn, "any.bad");
    LLVMBuildCondBr(lmb, same, ok, bad);
    LLVMPositionBuilderAtEnd(lmb, bad);
    llvm_fail("%s as %s failed\n", have, want);
    LLVMPositionBuilderAtEnd(lmb, ok);
    Value data = LLVMBuildInBoundsGEP2(lmb, type, src, path2, 2, "");
    TypeRef ptr = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    Value buff = LLVMBuildLoad2(lmb, ptr, data, "");
    TypeRef to = llvm_type(inst->to_type);
    bool is_struct = inst->to_type->type == STRUCT || inst->to_type->type == SPEC;
    if (is_struct) {
        Value typed = LLVMBuildBitCast(lmb, buff, LLVMPointerType(to, 0), "");
        Value dest = llvm_alloc(to, "cast");
        LLVMBuildStore(lmb, LLVMConstNull(to), dest);
        llvm_copy_struct(dest, typed, inst->to_type);
        inst->elem = LLVMBuildLoad2(lmb, to, dest, "");
        return;
    }
    Value typed = LLVMBuildBitCast(lmb, buff, LLVMPointerType(to, 0), "");
    inst->elem = LLVMBuildLoad2(lmb, to, typed, "");
}

void llvm_cast(Ucg *inst) {
    bool from_any = inst->flags & UCG_PACK;
    if (from_any) {
        llvm_any_cast(inst);
        return;
    }
    Builder lmb = ucg.builder;
    Value value = llvm_value(inst->left);
    Ucg *to = inst->to_type;
    TypeRef type = llvm_type(to);
    if (LLVMGetTypeKind(LLVMTypeOf(value)) == LLVMPointerTypeKind) {
        inst->elem = LLVMBuildBitCast(lmb, value, type, "");
        return;
    }
    bool from_float = llvm_is_float(value);
    bool to_float = to->type == FLOAT;
    int bits = 0;
    if (!from_float)
        bits = LLVMGetIntTypeWidth(LLVMTypeOf(value));
    bool from_uint = bits == 1 || (inst->flags & UCG_UINT);
    bool to_bool = to->bits == 1 && bits != 1;

    bool cond0 = to_bool && from_float;
    bool cond1 = from_float && to_float;
    if (cond0) {
        Value zero = LLVMConstNull(LLVMTypeOf(value));
        inst->elem = LLVMBuildFCmp(lmb, LLVMRealUNE, value, zero, "");
    } else if (to_bool) {
        Value zero = LLVMConstNull(LLVMTypeOf(value));
        inst->elem = LLVMBuildICmp(lmb, LLVMIntNE, value, zero, "");
    } else if (cond1) {
        inst->elem = LLVMBuildFPCast(lmb, value, type, "");
    } else if (from_float) {
        OpCode op = (to->flags & UCG_UINT) ? LLVMFPToUI : LLVMFPToSI;
        inst->elem = LLVMBuildCast(lmb, op, value, type, "");
    } else if (to_float) {
        OpCode op = from_uint ? LLVMUIToFP : LLVMSIToFP;
        inst->elem = LLVMBuildCast(lmb, op, value, type, "");
    } else {
        inst->elem = LLVMBuildIntCast2(lmb, value, type, !from_uint, "");
    }
}

void llvm_start(void) {
    LLVMInitializeNativeTarget();
    LLVMInitializeNativeAsmPrinter();

    char *triple = target_triple();
    Target target;
    char *error = NULL;
    if (LLVMGetTargetFromTriple(triple, &target, &error)) {
        char *msg = fmt("no LLVM target for %s: %s", triple, error);
        assert_error_at(NULL, 0, 0, msg, NULL);
        LLVMDisposeMessage(triple);
        return;
    }

    ucg.ctx = LLVMContextCreate();
    ucg.module = LLVMModuleCreateWithNameInContext("ura", ucg.ctx);
    ucg.builder = LLVMCreateBuilderInContext(ucg.ctx);
    //     unset / -O0          None
    //     -O1                  Less
    //     -O3                  Aggressive
    //     -O / -O2 / -Os / -Oz Default
    CodeGenOptLevel level = LLVMCodeGenLevelNone;
    if (ura.opt == '1')
        level = LLVMCodeGenLevelLess;
    else if (ura.opt == '3')
        level = LLVMCodeGenLevelAggressive;
    else if (ura.opt && strchr2("2sz", ura.opt))
        level = LLVMCodeGenLevelDefault;
    ucg.machine = create_target_machine(target, triple, level);

    TargetData layout = LLVMCreateTargetDataLayout(ucg.machine);
    LLVMSetTarget(ucg.module, triple);
    LLVMSetModuleDataLayout(ucg.module, layout);
    LLVMDisposeTargetData(layout);
    LLVMDisposeMessage(triple);
    if ((ura.flags & URA_SAN))
        llvm_debug();
}

void llvm_finish(void) {
    if (ucg.ctx == NULL)
        return;
    if (ucg.debug)
        LLVMDisposeDIBuilder(ucg.debug);
    LLVMDisposeBuilder(ucg.builder);
    LLVMDisposeModule(ucg.module);
    LLVMDisposeTargetMachine(ucg.machine);
    LLVMContextDispose(ucg.ctx);
}

void llvm_debug(void) {
    Context ctx = ucg.ctx;
    Module mod = ucg.module;
    char *path = "ura";
    if (ura.paths_count > 0)
        path = ura.paths[0];
    char *slash = strrchr(path, '/');
    char *name = path;
    char *dir = ".";
    if (slash) {
        name = slash + 1;
        dir = fmt("%.*s", (int)(slash - path), path);
    }
    ucg.debug = LLVMCreateDIBuilder(mod);
    MetadataRef file = LLVMDIBuilderCreateFile(ucg.debug, name, strlen(name), dir, strlen(dir));
    ucg.unit = LLVMDIBuilderCreateCompileUnit(ucg.debug, LLVMDWARFSourceLanguageC99, file, "ura", 3, false, "", 0, 0, "", 0, LLVMDWARFEmissionFull, 0, false, false, "", 0, "", 0);
    MetadataRef dwarf = LLVMValueAsMetadata(LLVMConstInt(LLVMInt32TypeInContext(ctx), 4, false));
    MetadataRef version = LLVMValueAsMetadata(LLVMConstInt(LLVMInt32TypeInContext(ctx), LLVMDebugMetadataVersion(), false));
    LLVMAddModuleFlag(mod, LLVMModuleFlagBehaviorWarning, "Dwarf Version", 13, dwarf);
    LLVMAddModuleFlag(mod, LLVMModuleFlagBehaviorWarning, "Debug Info Version", 18, version);
}

void llvm_loc(Ucg *inst) {
    if (!(ura.flags & URA_SAN) || ucg.debug == NULL || inst->file == NULL || inst->line <= 0)
        return;
    ucgFile *file = inst->file;
    if (file->debug == NULL) {
        char *path = file->path ? file->path : "ura";
        char *slash = strrchr(path, '/');
        char *name = path;
        char *dir = ".";
        if (slash) {
            name = slash + 1;
            dir = fmt("%.*s", (int)(slash - path), path);
        }
        file->debug = LLVMDIBuilderCreateFile(ucg.debug, name, strlen(name), dir, strlen(dir));
    }
    if (inst->type == FN_DEC && inst->elem) {
        MetadataRef empty = LLVMDIBuilderCreateSubroutineType(ucg.debug, file->debug, NULL, 0, LLVMDIFlagZero);
        char *fn = inst->name ? inst->name : "fn";
        MetadataRef sub = LLVMDIBuilderCreateFunction(ucg.debug, file->debug, fn, strlen(fn), fn, strlen(fn), file->debug, inst->line, empty, false, true, inst->line, LLVMDIFlagZero, false);
        LLVMSetSubprogram(inst->elem, sub);
        ucg.scope = sub;
    }
    MetadataRef scope = ucg.scope ? ucg.scope : ucg.unit;
    MetadataRef loc = LLVMDIBuilderCreateDebugLocation(ucg.ctx, inst->line, 0, scope, NULL);
    LLVMSetCurrentDebugLocation2(ucg.builder, loc);
}



//     then:
//         return 1     block already ended
//     then:
//         x = 1        add "br to"
void llvm_leave(Bloc to) {
    Builder lmb = ucg.builder;
    Bloc at = LLVMGetInsertBlock(lmb);
    if (LLVMGetBasicBlockTerminator(at) == NULL)
        LLVMBuildBr(lmb, to);
}

//     entry:                     loop:
//         %x = alloca i32            store 0, %x
//         br loop                    ...
//
//     loop:
//         %x = alloca i32     stack grows each pass
Value llvm_alloc(TypeRef type, char *name) {
    Builder lmb = ucg.builder;
    Bloc at = LLVMGetInsertBlock(lmb);
    Bloc entry = LLVMGetEntryBasicBlock(LLVMGetBasicBlockParent(at));
    Value inst = LLVMGetFirstInstruction(entry);
    while (inst && LLVMIsAAllocaInst(inst))
        inst = LLVMGetNextInstruction(inst);
    if (inst)
        LLVMPositionBuilderBefore(lmb, inst);
    else
        LLVMPositionBuilderAtEnd(lmb, entry);
    Value slot = LLVMBuildAlloca(lmb, type, name);
    LLVMPositionBuilderAtEnd(lmb, at);
    return slot;
}

Value llvm_extern(char *name, TypeRef type) {
    Value fn = LLVMGetNamedFunction(ucg.module, name);
    if (fn == NULL)
        fn = LLVMAddFunction(ucg.module, name, type);
    return LLVMConstBitCast(fn, LLVMPointerType(type, 0));
}

//     $"x is {x}"
//
//     size = snprintf(NULL, 0, fmt, args...) + 1      how long will it be?
//     buff = malloc(size)
//     snprintf(buff, size, fmt, args...)              now write it
//
//     print(true)     True
void llvm_format(Ucg *inst) {
    Builder lmb = ucg.builder;
    TypeRef i32 = LLVMInt32TypeInContext(ucg.ctx);
    TypeRef i64 = llvm_size_type();
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef params[] = { text, i64, text };
    TypeRef print_type = LLVMFunctionType(i32, params, 3, true);
    TypeRef alloc_type = LLVMFunctionType(text, &i64, 1, false);
    Value print_fn = llvm_extern("snprintf", print_type);
    Value alloc_fn = llvm_extern("malloc", alloc_type);

    int count = inst->args_count + 3;
    Value *args = arena_alloc(count, sizeof(Value));
    args[0] = LLVMConstNull(text);
    args[1] = LLVMConstInt(i64, 0, 0);
    args[2] = LLVMBuildGlobalStringPtr(lmb, inst->value, "");
    for (int i = 0; i < inst->args_count; i++) {
        Value value = llvm_value(inst->args[i]);
        if (LLVMTypeOf(value) == LLVMInt1TypeInContext(ucg.ctx)) {
            Value yes = LLVMBuildGlobalStringPtr(lmb, "True", "");
            Value no = LLVMBuildGlobalStringPtr(lmb, "False", "");
            value = LLVMBuildSelect(lmb, value, yes, no, "");
        }
        args[i + 3] = value;
    }
    Value size = LLVMBuildCall2(lmb, print_type, print_fn, args, count, "");
    size = LLVMBuildAdd(lmb, size, LLVMConstInt(i32, 1, 0), "");
    args[1] = i64 == i32 ? size : LLVMBuildSExt(lmb, size, i64, "");
    args[0] = LLVMBuildCall2(lmb, alloc_type, alloc_fn, &args[1], 1, "");
    LLVMBuildCall2(lmb, print_type, print_fn, args, count, "");
    inst->elem = args[0];
}

void llvm_free(Ucg *inst) {
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef type = LLVMFunctionType(LLVMVoidTypeInContext(ucg.ctx), &text, 1, false);
    Value value = llvm_value(inst->left);
    LLVMBuildCall2(ucg.builder, type, llvm_extern("free", type), &value, 1, "");
}

//     assert(ok)
//     assert(ok, "why")
//
//     br ok, assert.ok, assert.bad
//     assert.bad:
//         dprintf(2, "%s:%d: assertion failed\n", file, line)
//         abort()
//     assert.ok:
void llvm_assert(Ucg *inst) {
    Builder lmb = ucg.builder;
    Context ctx = ucg.ctx;
    Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
    Bloc ok = LLVMAppendBasicBlockInContext(ctx, fn, "assert.ok");
    Bloc bad = LLVMAppendBasicBlockInContext(ctx, fn, "assert.bad");
    LLVMBuildCondBr(lmb, llvm_value(inst->left), ok, bad);

    LLVMPositionBuilderAtEnd(lmb, bad);
    TypeRef i32 = LLVMInt32TypeInContext(ctx);
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    TypeRef print_params[] = { WINDOWS_MACHINE ? text : i32, text };
    TypeRef print_type = LLVMFunctionType(i32, print_params, 2, true);
    Value print_fn = llvm_extern(WINDOWS_MACHINE ? "fprintf" : "dprintf", print_type);

    char *path = "ura";
    bool has_file = inst->file && inst->file->path;
    if (has_file)
        path = relative_path(inst->file);
    Value file = LLVMBuildGlobalStringPtr(lmb, path, "");
    Value line = LLVMConstInt(i32, inst->line, false);
    char *form = "%s:%d: assertion failed\n";
    if (inst->value)
        form = "%s:%d: assertion failed: %s\n";
    Value fmt_val = LLVMBuildGlobalStringPtr(lmb, form, "");

    int count = 4;
    if (inst->value)
        count = 5;
    Value *args = arena_alloc(count, sizeof(Value));
    args[0] = llvm_stderr();
    args[1] = fmt_val;
    args[2] = file;
    args[3] = line;
    if (inst->value)
        args[4] = LLVMBuildGlobalStringPtr(lmb, inst->value, "");
    LLVMBuildCall2(lmb, print_type, print_fn, args, count, "");

    TypeRef abort_type = LLVMFunctionType(LLVMVoidTypeInContext(ctx), NULL, 0, false);
    Value abort_fn = llvm_extern("abort", abort_type);
    LLVMBuildCall2(lmb, abort_type, abort_fn, NULL, 0, "");
    LLVMBuildUnreachable(lmb);
    LLVMPositionBuilderAtEnd(lmb, ok);
}

//     walk 1   add every fn and proto
//     walk 2   one ucg line at a time
//
//     t0 = load x      inst->elem = the load
//     t1 = add t0, 1   llvm_value(t0) gives that load
//
//     if:          make "end"
//     then t0:     br t0, then, next
//     else:        br end
//     end          br end
//
//     while:       br loop
//     break        br end
//     continue     br loop
//     end          br loop

void llvm_compile(void) {
    Module mod = ucg.module;
    Context ctx = ucg.ctx;
    Builder lmb = ucg.builder;
    bool main_returns_zero = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *fn = ucg.insts[i];
        bool cond0 = includes(fn->type, FN_DEC, PROTO, NULL);
        if (!cond0)
            continue;
        int count = fn->params_count;
        TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
        for (int j = 0; j < count; j++) {
            types[j] = llvm_type(fn->params[j]->data_type);
            if (fn->params[j]->flags & UCG_C_WIDTH)
                types[j] = c_width_type(fn->params[j]->data_type);
        }
        //     ura::argc     main becomes main(i32 argc, i8** argv)
        bool is_main = fn->name && strcmp2(fn->name, "main");
        bool wants_args = is_main && (ura.flags & URA_ARGS) && count == 0;
        if (wants_args) {
            TypeRef i8 = LLVMInt8TypeInContext(ctx);
            types = arena_alloc(3, sizeof(TypeRef));
            types[0] = LLVMInt32TypeInContext(ctx);
            types[1] = LLVMPointerType(LLVMPointerType(i8, 0), 0);
            count = 2;
        }
        //     fn main():     the process status is i32, so a void main returns 0
        TypeRef ret = llvm_type(fn->ret);
        if (is_main && fn->ret && fn->ret->type == VOID)
            ret = LLVMInt32TypeInContext(ctx);
        if (fn->flags & UCG_C_WIDTH)
            ret = c_width_type(fn->ret);
        fn->lltype = LLVMFunctionType(ret, types, count, (fn->flags & UCG_VARG));
        fn->elem = LLVMAddFunction(mod, fn->name, fn->lltype);
        if (fn->type == PROTO)
            set_c_convention(fn);
    }

    //     struct Window: ... 40 bytes     bodies first
    //     spec Promise: Window            room after Window has a size
    //         String 32     layout Window first, or the room is too small
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        if (inst->type != STRUCT)
            continue;
        int count = inst->attrs_count;
        TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
        for (int j = 0; j < count; j++)
            types[j] = llvm_type(inst->attrs[j]->data_type);
        LLVMStructSetBody(llvm_type(inst), types, count, 0);
    }
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        if (inst->type != SPEC)
            continue;
        //     spec Shape:
        //         circle(f32)            4
        //         rect(f32, f32)         8
        //     Shape  ->  { i32 tag, [2 x i32] room }
        TargetData data = LLVMGetModuleDataLayout(mod);
        unsigned long long size = 0;
        unsigned align = 1;
        for (int j = 0; j < inst->attrs_count; j++) {
            TypeRef one = llvm_type(inst->attrs[j]);
            unsigned long long bytes = LLVMABISizeOfType(data, one);
            unsigned need = LLVMABIAlignmentOfType(data, one);
            if (bytes > size)
                size = bytes;
            if (need > align)
                align = need;
        }
        TypeRef word = LLVMIntTypeInContext(ctx, align * 8);
        TypeRef room = LLVMArrayType(word, (size + align - 1) / align);
        TypeRef types[] = { LLVMInt32TypeInContext(ctx), room };
        LLVMStructSetBody(llvm_type(inst), types, 2, 0);
    }

    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        llvm_loc(inst);
        // clang-format off
        switch (inst->type) {
        case STRUCT: case SPEC:
            break;
        case FN_DEC: {
            Bloc entry = LLVMAppendBasicBlockInContext(ctx, inst->elem, "entry");
            LLVMPositionBuilderAtEnd(lmb, entry);
            //     fn add(n i32) i32:
            //         n = 5
            //     entry:
            //         %n = alloca i32
            //         store %0, %n
            //         store 5, %n
            for (int j = 0; j < inst->params_count; j++) {
                Ucg *param = inst->params[j];
                TypeRef type = llvm_type(param->data_type);
                param->elem = llvm_alloc(type, param->name);
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, j), param->elem);
            }
            //     store %argc, @ura.argc
            //     store %argv, @ura.argv
            bool is_main = inst->name && strcmp2(inst->name, "main");
            bool wants_args = is_main && (ura.flags & URA_ARGS) && inst->params_count == 0;
            main_returns_zero = is_main && inst->ret && inst->ret->type == VOID;
            if (wants_args) {
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, 0), ucg.argc_gb->elem);
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, 1), ucg.argv_gb->elem);
            }
            break;
        }
        case FN_CALL: {
            Ucg *fn = inst->to_call;
            int count = inst->args_count;
            Value *args = arena_alloc(count + 1, sizeof(Value));
            for (int j = 0; j < count; j++) {
                args[j] = llvm_value(inst->args[j]);
                bool cond1 = fn->type == PROTO && j < fn->params_count;
                bool cond2 = cond1 && (fn->params[j]->flags & UCG_C_WIDTH);
                if (cond2)
                    args[j] = LLVMBuildIntCast2(lmb, args[j], c_width_type(fn->params[j]->data_type), false, "");
            }
            TypeRef fty = fn->lltype;
            Value callee = fn->elem;
            //     f(1)     to_call is fn(i32) i32, fn_val is the pointer
            if (fn->type == FN_TYPE) {
                fty = llvm_fn_type(fn);
                callee = inst->fn_val->elem;
            }
            inst->elem = LLVMBuildCall2(lmb, fty, callee, args, count, "");
            if (fn->type == PROTO)
                LLVMSetInstructionCallConv(inst->elem, LLVMGetFunctionCallConv(callee));
            if (fn->type == PROTO && (fn->flags & UCG_C_WIDTH))
                inst->elem = LLVMBuildIntCast2(lmb, inst->elem, llvm_type(fn->ret), !(fn->ret->flags & UCG_UINT), "");
            break;
        }
        case RETURN: {
            if (inst->to_ret)
                LLVMBuildRet(lmb, llvm_value(inst->to_ret));
            else if (main_returns_zero)
                LLVMBuildRet(lmb, LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0));
            else
                LLVMBuildRetVoid(lmb);
            break;
        }
        case GLOBAL: {
            TypeRef type = llvm_type(inst->data_type);
            inst->elem = LLVMAddGlobal(mod, type, inst->name);
            LLVMSetInitializer(inst->elem, LLVMConstNull(type));
            if (inst->flags & UCG_TLS)
                LLVMSetThreadLocal(inst->elem, 1);
            break;
        }
        case VAR: {
            TypeRef type = llvm_type(inst->data_type);
            inst->elem = llvm_alloc(type, inst->name);
            //     x i32     starts at 0
            if (!(inst->flags & UCG_SET))
                LLVMBuildStore(lmb, LLVMConstNull(type), inst->elem);
            break;
        }
        case DREF: {
            Ucg *var = inst->to_dref;
            TypeRef type = llvm_pointed_type(var);
            inst->name = "";
            if (var->name)
                inst->name = var->name;
            inst->elem = LLVMBuildLoad2(lmb, type, var->elem, inst->name);
            break;
        }
        //     p.y     ->  gep p, 0, 1     address of attribute 1
        //     arr[i]  ->  gep arr, i      address of item i
        case DOT: {
            Value base = llvm_value(inst->left);
            TypeRef type = llvm_pointed_type(inst->left);
            Value zero = LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0);
            Value path[2] = { zero, llvm_value(inst->right) };
            inst->elem = LLVMBuildInBoundsGEP2(lmb, type, base, path, 2, inst->name);
            break;
        }
        case ACCESS: {
            Value base = llvm_value(inst->left);
            Value at = llvm_value(inst->right);
            Ucg *loaded = ucg_loaded_type(inst->left);
            Ucg *item_type = NULL;
            if (loaded && loaded->type == ARRAY)
                item_type = loaded->item_type;
            if (item_type == NULL)
                item_type = ucg_deref_type(ucg_pointed(inst->left));
            TypeRef item = item_type ? llvm_type(item_type) : LLVMInt32TypeInContext(ctx);
            inst->elem = LLVMBuildInBoundsGEP2(lmb, item, base, &at, 1, inst->name);
            break;
        }
        case ADDR: inst->elem = llvm_value(inst->left); break;
        case ARRAY_VALUE: {
            TypeRef item = llvm_type(inst->item_type);
            //     []     null pointer
            if (inst->items_count == 0) {
                inst->elem = LLVMConstNull(LLVMPointerType(item, 0));
                break;
            }
            if (inst->value) {
                int size = (int)strlen(inst->value);
                Value bytes = LLVMConstStringInContext(ctx, inst->value, size, 0);
                Value global = LLVMAddGlobal(mod, LLVMTypeOf(bytes), "str");
                LLVMSetInitializer(global, bytes);
                LLVMSetLinkage(global, LLVMPrivateLinkage);
                inst->elem = LLVMConstBitCast(global, LLVMPointerType(item, 0));
                break;
            }
            TypeRef type = LLVMArrayType(item, inst->items_count);
            Value slot = llvm_alloc(type, "");
            TypeRef int32 = LLVMInt32TypeInContext(ctx);
            Value zero = LLVMConstInt(int32, 0, 0);
            for (int j = 0; j < inst->items_count; j++) {
                Value path[2] = { zero, LLVMConstInt(int32, j, 0) };
                Value at = LLVMBuildInBoundsGEP2(lmb, type, slot, path, 2, "");
                LLVMBuildStore(lmb, llvm_value(inst->items[j]), at);
            }
            Value path[2] = { zero, zero };
            inst->elem = LLVMBuildInBoundsGEP2(lmb, type, slot, path, 2, "");
            break;
        }
        case ADD: case SUB: case MUL: case DIV: case MOD:
        case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT:
        case EQ: case NQ: case GT: case LT: case GE: case LE:
        case AND: case OR: case ASSIGN: llvm_op(inst); break;
        case NEG: {
            Value value = llvm_value(inst->left);
            if (llvm_is_float(value))
                inst->elem = LLVMBuildFNeg(lmb, value, "");
            else
                inst->elem = LLVMBuildNeg(lmb, value, "");
            break;
        }
        case NOT: case BNOT: {
            inst->elem = LLVMBuildNot(lmb, llvm_value(inst->left), "");
            break;
        }
        case SIZEOF: {
            inst->elem = LLVMSizeOf(llvm_type(inst->left));
            break;
        }
        case CAST: llvm_cast(inst); break;
        case ANY: llvm_any(inst); break;
        case FORMAT: llvm_format(inst); break;
        case FREE: llvm_free(inst); break;
        case ASSERT: llvm_assert(inst); break;
        case IF: {
            Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
            inst->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "end");
            break;
        }
        case THEN: {
            Ucg *head = inst->base;
            Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
            Bloc then = LLVMAppendBasicBlockInContext(ctx, fn, "then");
            Bloc other = head->bloc;
            Ucg *next = inst->next;
            if (next) {
                char *name = "else";
                if (next->type == ELIF)
                    name = "elif";
                next->bloc = LLVMAppendBasicBlockInContext(ctx, fn, name);
                other = next->bloc;
            }
            LLVMBuildCondBr(lmb, llvm_value(inst->cond), then, other);
            LLVMPositionBuilderAtEnd(lmb, then);
            break;
        }
        case ELIF: case ELSE: {
            llvm_leave(inst->base->bloc);
            LLVMPositionBuilderAtEnd(lmb, inst->bloc);
            break;
        }
        case ENDIF: {
            Bloc end = inst->base->bloc;
            llvm_leave(end);
            //     then / else     then end, top to bottom
            LLVMMoveBasicBlockAfter(end, LLVMGetInsertBlock(lmb));
            LLVMPositionBuilderAtEnd(lmb, end);
            break;
        }
        case LOOP: {
            Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
            Bloc loop = LLVMAppendBasicBlockInContext(ctx, fn, "loop");
            inst->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "end");
            inst->caller_bloc = loop;
            LLVMBuildBr(lmb, loop);
            LLVMPositionBuilderAtEnd(lmb, loop);
            break;
        }
        case ENDLOOP: {
            Ucg *head = inst->base;
            llvm_leave(head->caller_bloc);
            LLVMMoveBasicBlockAfter(head->bloc, LLVMGetInsertBlock(lmb));
            LLVMPositionBuilderAtEnd(lmb, head->bloc);
            break;
        }
        case BRK: LLVMBuildBr(lmb, inst->base->bloc); break;
        case CNT: LLVMBuildBr(lmb, inst->base->caller_bloc); break;
        default:     break;
        }
        // clang-format on
    }
    if (ucg.debug)
        LLVMDIBuilderFinalize(ucg.debug);
}

char *llvm_text(void) {
    char *ir = LLVMPrintModuleToString(ucg.module);
    char *text = fmt("%s", ir);
    LLVMDisposeMessage(ir);
    return text;
}

void llvm_verify(void) {
    char *err = NULL;
    bool bad = LLVMVerifyModule(ucg.module, LLVMReturnStatusAction, &err);
    if (bad) {
        char *msg = err ? err : "invalid LLVM module";
        assert_error_at(NULL, 0, 0, fmt("LLVM verify failed: %s", msg), NULL);
    }
    if (err)
        LLVMDisposeMessage(err);
}

bool ucg_lib_file(char *file, char *name) {
    char *prefix = fmt("lib%s", name);
    size_t len = strlen(prefix);
    size_t nlen = strlen(name);
    bool named = strncmp2(file, prefix, len) && (file[len] == '.' || file[len] == '-');
    bool bare = strncmp2(file, name, nlen) && (file[nlen] == '.' || file[nlen] == '-');
    if (!named && !bare)
        return false;
    return strstr(file, ".so") || strstr(file, ".dylib") || strstr(file, ".dll");
}

char *ucg_find_lib_in(char *dir, char *name) {
    DIR *d = dir ? opendir(dir) : NULL;
    if (d == NULL)
        return NULL;
    char *found = NULL;
    for (struct dirent *entry = readdir(d); entry && !found; entry = readdir(d)) {
        char *file = entry->d_name;
        if (!ucg_lib_file(file, name))
            continue;
        found = fmt("%s/%s", dir, file);
    }
    closedir(d);
    return found;
}

//     "12.0.1"     12
int llvm_major(char *text, int start) {
    int major = 0;
    bool started = false;
    for (int i = start; text[i]; i++) {
        bool is_digit = text[i] >= '0' && text[i] <= '9';
        if (is_digit) {
            started = true;
            major = major * 10 + (text[i] - '0');
        } else if (started) {
            break;
        }
    }
    return major;
}

bool ucg_llvm_name_ok(char *name) {
    char *want = getenv("LLVM_VERSION");
    if (want == NULL)
        return true;
    if (want[0] == 0)
        return true;
    if (!strncmp2(name, "LLVM", 4))
        return true;
    if (name[4] == 0)
        return true;
    if (name[4] != '-')
        return true;
    return llvm_major(name, 5) == llvm_major(want, 0);
}

//     /usr/bin     llvm-config-18
//     /usr/lib     llvm-18/bin/llvm-config     libLLVM.so.22.1
//     static LLVM  keeps its llvm-config path
void ucg_scan_llvm(char *dir) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        char *file = entry->d_name;
        char *config = fmt("%s/%s", dir, file);
        char *path = NULL;
        int major = 0;
        if (strncmp2(file, "libLLVM", 7) && ucg_lib_file(file, "LLVM")) {
            major = llvm_major(file, 7);
            path = config;
        } else {
            if (!strncmp2(file, "llvm-config", 11)) {
                bool is_home = strncmp2(file, "llvm-", 5) || strncmp2(file, "llvm@", 5);
                if (!is_home && !includes2(file, "llvm", "LLVM", NULL))
                    continue;
                config = fmt("%s/bin/llvm-config%s", config, EXE_EXTENSION);
            }
            if (access(config, F_OK) != 0)
                continue;
            major = llvm_major(shell_line(fmt("\"%s\" --version", config)), 0);
        }
        bool known = major <= 0;
        for (int i = 0; i < ucg.llvms_count && !known; i++)
            known = ucg.llvm_majors[i] == major;
        if (known)
            continue;
        if (path == NULL) {
            char *lib = shell_line(fmt("\"%s\" --libdir", config));
            path = ucg_find_lib_in(lib, fmt("LLVM-%d", major));
            if (path == NULL)
                path = ucg_find_lib_in(WINDOWS_MACHINE ? dirname2(config) : lib, "LLVM");
            int got = path ? llvm_major(folder_name(path), 0) : 0;
            if (got && got != major)
                path = NULL;
            char *core = fmt("%s/%s", lib, WINDOWS_MACHINE ? "LLVMCore.lib" : "libLLVMCore.a");
            if (path == NULL && access(core, F_OK) == 0)
                path = config;
        }
        if (path == NULL)
            continue;
        append(ucg.llvms, path);
        append(ucg.llvm_majors, major);
    }
    closedir(d);
}

char *ucg_find_lib(char *name, ucgFile *file) {
    if (!ucg_llvm_name_ok(name))
        return NULL;
    char **dirs = library_folders();
    bool is_llvm = strcmp2(name, "LLVM") || (strncmp2(name, "LLVM-", 5) && isdigit(name[5]));
    char *pinned = getenv("LLVM_VERSION");
    if (is_llvm && name[4] == 0 && pinned && pinned[0])
        name = fmt("LLVM-%d", llvm_major(pinned, 0));
    //     sqlite/bindings/_.ura     sqlite/native/libsqlite3.so
    char *from[] = {file ? file->path : "<none>", ura.paths_count ? realpath2(ura.paths[0]) : "<none>"};
    for (int i = 0; i < 2; i++) {
        if (from[i][0] == '<')
            continue;
        char *dir = dirname2(from[i]);
        while (!includes2(dir, home2(), dirname2(dir), NULL)) {
            char *path = ucg_find_lib_in(fmt("%s/native", dir), name);
            if (path)
                return path;
            bool is_root = access(fmt("%s/ura.lock", dir), F_OK) == 0 || access(fmt("%s/native.sh", dir), F_OK) == 0;
            if (is_root || access(fmt("%s/.git", dir), F_OK) == 0)
                break;
            dir = dirname2(dir);
        }
    }
    if (is_llvm && !ucg.llvms_read) {
        ucg.llvms_read = true;
        char *path = getenv("PATH");
        for (char *at = path ? fmt("%s", path) : ""; at[0];) {
            char *end = strchr(at, PATH_SEPARATOR);
            if (end)
                *end = 0;
            ucg_scan_llvm(at);
            if (end == NULL)
                break;
            at = end + 1;
        }
        char *homes[] = {fmt("%s/.local/opt", home2()), fmt("%s/.local/bin", home2()), "/usr/local",
                         "/usr/local/opt", "/opt/homebrew/opt", "/opt/local/libexec", "/opt",
                         "C:/Program Files"};
        for (size_t i = 0; i < sizeof(homes) / sizeof(*homes); i++)
            ucg_scan_llvm(homes[i]);
        for (int i = 0; dirs[i]; i++)
            ucg_scan_llvm(dirs[i]);
    }
    if (is_llvm) {
        int want = name[4] == '-' ? llvm_major(name, 5) : 0;
        int pick = -1;
        for (int i = 0; i < ucg.llvms_count; i++) {
            int major = ucg.llvm_majors[i];
            if (want && major != want)
                continue;
            if (pick < 0 || major > ucg.llvm_majors[pick])
                pick = i;
        }
        return pick < 0 ? NULL : ucg.llvms[pick];
    }
    return find_system_library(name);
}

void ucg_link(char *path) {
    append(ucg.libs, path);
}

void llvm_link(char *name) {
    char *object = fmt("%s.o", name);
    char *error = NULL;

    bool failed = LLVMTargetMachineEmitToFile(ucg.machine, ucg.module, object, LLVMObjectFile, &error);
    if (failed) {
        assert_error_at(NULL, 0, 0, fmt("can't write %s: %s", object, error), NULL);
        return;
    }

    char **argv = link_command(object, name);
    int status = argv ? run_cmd(argv, "-") : 0;
    remove(object);

    if (status != 0)
        assert_error_at(NULL, 0, 0, fmt("linking %s failed", name), NULL);
}
// ERRORS
//     error: 'operator clean' takes one &Struct and returns nothing or Status
//     at test.ura:7:1
//       |
//     7 | operator clean(value &Box) i32:
//       | ^^^^^^^^
//     help: write it like: operator clean (value &Vec):
//
//     buff   ...\n operator clean...\n ...
//                 ^s1    ^s        ^e   ^e1
//     7 | operator clean(value &Box) i32:
//       | ^^^^^^^^
void ucg_report_errors(void) {
    if (ucg.errors_count == 0)
        return;
    for (int i = 0; i < ucg.errors_count; i++) {
        UcgError *error = &ucg.errors[i];
        eprint("%s: %s\n", RED("error"), error->msg);
        if (error->file == NULL)
            goto show_help;

        char *path = relative_path(error->file);

        char *buff = error->file->buff;
        int s = error->s;
        int e = error->e;
        if (e <= s)
            e = s + 1;
        int line = 1;
        for (int j = 0; j < s; j++)
            line += buff[j] == '\n';
        int s1 = s;
        while (true) {
            bool cond0 = s1 > 0 && buff[s1 - 1] != '\n';
            if (!cond0) break;
            s1--;
        }
        int e1 = s;
        while (true) {
            bool cond1 = buff[e1] && buff[e1] != '\n';
            if (!cond1) break;
            e1++;
        }
        int col = s - s1;
        int width = snprintf(NULL, 0, "%d", line);

        eprint("at %s:%d:%d\n", path, line, col + 1);
        eprint("%*s |\n", width, "");
        eprint("%d | %.*s\n", line, e1 - s1, buff + s1);
        eprint("%*s | %*s", width, "", col, "");
        for (int j = s; j < e; j++)
            eprint(RED("^"));
        eprint("\n");

    show_help:
        if (error->help)
            eprint("%s: %s\n", CYAN("help"), error->help);
    }

    char *plural = "";
    if (ucg.errors_count > 1)
        plural = "s";
    eprint(RED("aborting") " due to %d error%s\n", (int)ucg.errors_count, plural);
    exit(1);
}

// MAIN
void ura_output(int flag, char *title, char *(*make)(void), bool is_code) {
    int stage = 0;
    while (flag >> (stage + 1))
        stage++;
    int count = sizeof(stages) / sizeof(stages[0]);
    if (ura.flags & flag) {
        ptitle(title);
        if (is_code)
            pcode(make());
        else
            print("%s", make());
        print("\n");
    }
    bool colors = (ura.flags & URA_COLORS);
    ura.flags &= ~URA_COLORS;
    if (ura.flags & (flag << count))
        save(stages[stage][2], make());
    if (colors)
        ura.flags |= URA_COLORS;
}

char *ast_text(void) {
    return fmt("%n\n", ura.tree);
}

//     live()   uses Point     Point stays
//     &Point                  Point stays
//     Point[]                 Point stays
void keep_type(Ucg *type) {
    if (type == NULL)
        return;
    Type kind = type->type;
    bool is_agg = includes(kind, STRUCT, SPEC, NULL);
    bool is_wrap = includes(kind, ARRAY, REF, NULL);
    if (!is_agg && !is_wrap)
        return;
    if (is_agg && type->used)
        return;
    if (is_agg)
        type->used = 1;
    if (kind == REF)
        keep_type(type->to_ref);
    if (kind == ARRAY)
        keep_type(type->item_type);
    for (int i = 0; i < type->attrs_count; i++) {
        Ucg *attr = type->attrs[i];
        if (attr->type == VAR)
            keep_type(attr->data_type);
        if (attr->type != VAR)
            keep_type(attr);
    }
}

//     fn unused():          gone, and the struct only it used
//     fn main():
//         live()            live stays
//     no main               keep every inst
void ucg_optimize(void) {
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_fn = includes(inst->type, FN_DEC, PROTO, NULL);
        if (is_fn)
            inst->used = 0;
    }
    Ucg *entry = NULL;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_main = inst->type == FN_DEC && inst->name;
        is_main = is_main && strcmp2(inst->name, "main");
        if (is_main)
            entry = inst;
    }
    if (entry == NULL)
        return;
    expand(Ucg *, seen);
    zero_init(seen);
    append(seen, entry);
    entry->used = 1;
    while (seen_count) {
        Ucg *fn = seen[--seen_count];
        bool is_proto = fn->type == PROTO;
        if (is_proto)
            continue;
        bool inside = false;
        for (int i = 0; i < ucg.insts_count; i++) {
            Ucg *inst = ucg.insts[i];
            if (inst == fn) {
                inside = true;
                continue;
            }
            if (!inside)
                continue;
            if (inst->type == END)
                break;
            bool is_call = inst->type == FN_CALL && inst->to_call;
            bool is_direct = is_call && includes(inst->to_call->type, FN_DEC, PROTO, NULL);
            bool is_new = is_direct && inst->to_call->used == 0;
            if (is_new) {
                inst->to_call->used = 1;
                append(seen, inst->to_call);
            }
            //     apply(square, 3)     square stays
            for (int j = 0; is_call && j < inst->args_count; j++) {
                Ucg *arg = inst->args[j];
                bool is_fn = arg && includes(arg->type, FN_DEC, PROTO, NULL);
                if (is_fn && arg->used == 0) {
                    arg->used = 1;
                    append(seen, arg);
                }
            }
            // g = square
            bool is_assign = inst->type == ASSIGN && inst->right;
            is_assign = is_assign && includes(inst->right->type, FN_DEC, PROTO, NULL);
            if (is_assign && inst->right->used == 0) {
                inst->right->used = 1;
                append(seen, inst->right);
            }
            //     job as i8[]     CAST keeps the fn alive
            bool is_cast = inst->type == CAST && inst->left;
            is_cast = is_cast && includes(inst->left->type, FN_DEC, PROTO, NULL);
            bool is_cast_new = is_cast && inst->left->used == 0;
            if (is_cast_new) {
                inst->left->used = 1;
                append(seen, inst->left);
            }
        }
    }
    int count = 0;
    bool skip = false;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_dead = inst->type == FN_DEC && inst->used == 0;
        if (is_dead)
            skip = true;
        bool is_end = skip && inst->type == END;
        if (is_end)
            skip = false;
        bool is_proto = inst->type == PROTO && inst->used == 0;
        bool drop = skip || is_dead || is_end || is_proto;
        if (!drop)
            ucg.insts[count++] = inst;
    }
    ucg.insts_count = count;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        if (inst->type == GLOBAL)
            inst->used = 0;
    }
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_decl = includes(inst->type, GLOBAL, FN_DEC, PROTO, STRUCT, SPEC, NULL);
        if (is_decl)
            continue;
        bool is_pack = includes(inst->type, FN_CALL, FORMAT, ARRAY_VALUE, NULL);
        bool is_store = inst->type == ASSIGN && inst->left;
        is_store = is_store && inst->left->type == GLOBAL;
        Ucg *left = NULL;
        if (!is_pack)
            left = inst->left;
        if (is_store)
            left = NULL;
        bool is_left = left && left->type == GLOBAL;
        if (is_left)
            left->used = 1;
        Ucg *right = NULL;
        if (!is_pack)
            right = inst->right;
        bool is_right = right && right->type == GLOBAL;
        if (is_right)
            right->used = 1;
        bool is_call = includes(inst->type, FN_CALL, FORMAT, NULL);
        for (int j = 0; is_call && j < inst->args_count; j++) {
            Ucg *arg = inst->args[j];
            bool is_arg = arg && arg->type == GLOBAL;
            if (is_arg)
                arg->used = 1;
        }
        bool is_array = inst->type == ARRAY_VALUE;
        for (int j = 0; is_array && j < inst->items_count; j++) {
            Ucg *item = inst->items[j];
            bool is_item = item && item->type == GLOBAL;
            if (is_item)
                item->used = 1;
        }
        bool is_branch = includes(inst->type, IF, THEN, ELIF, NULL);
        bool is_cond = is_branch && inst->cond && inst->cond->type == GLOBAL;
        if (is_cond)
            inst->cond->used = 1;
        bool is_ret = inst->type == RETURN && inst->to_ret;
        is_ret = is_ret && inst->to_ret->type == GLOBAL;
        if (is_ret)
            inst->to_ret->used = 1;
        bool is_fn_val = inst->fn_val && inst->fn_val->type == GLOBAL;
        if (is_fn_val)
            inst->fn_val->used = 1;
    }
    count = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool drop_gb = inst->type == GLOBAL && inst->used == 0;
        bool drop_store = inst->type == ASSIGN && inst->left;
        drop_store = drop_store && inst->left->type == GLOBAL;
        drop_store = drop_store && inst->left->used == 0;
        bool drop = drop_gb || drop_store;
        if (!drop)
            ucg.insts[count++] = inst;
    }
    ucg.insts_count = count;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_agg = includes(inst->type, STRUCT, SPEC, NULL);
        if (is_agg)
            inst->used = 0;
    }
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_fn = includes(inst->type, FN_DEC, PROTO, NULL);
        if (is_fn) {
            keep_type(inst->ret);
            for (int j = 0; j < inst->params_count; j++)
                keep_type(inst->params[j]->data_type);
        }
        bool is_value = includes(inst->type, GLOBAL, VAR, VAL_CREATE, NULL);
        if (is_value)
            keep_type(inst->data_type);
        if (inst->type == CAST)
            keep_type(inst->to_type);
        if (inst->type == ARRAY_VALUE)
            keep_type(inst->item_type);
        if (inst->type == SIZEOF)
            keep_type(inst->left);
    }
    count = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_agg = includes(inst->type, STRUCT, SPEC, NULL);
        bool drop = is_agg && inst->used == 0;
        if (!drop)
            ucg.insts[count++] = inst;
    }
    ucg.insts_count = count;
}

//     ura -complete bash             the hook a shell loads
//     ura -complete -- in            install init
//     ura -complete -- main.ura -s   -san
void ura_complete(char **words, int count) {
    if (count == 1 && strcmp2(words[0], "bash")) {
        fputs("_ura() {\n"
              "    local words=(\"${COMP_WORDS[@]:1:COMP_CWORD}\")\n"
              "    COMPREPLY=($(ura -complete -- \"${words[@]}\" 2>/dev/null))\n"
              "    if [ ${#COMPREPLY[@]} -eq 0 ]; then\n"
              "        compopt -o filenames\n"
              "        COMPREPLY=($(compgen -f -- \"${COMP_WORDS[COMP_CWORD]}\"))\n"
              "    fi\n"
              "}\n"
              "complete -F _ura ura\n", stdout);
        return;
    }
    if (count == 1 && strcmp2(words[0], "zsh")) {
        fputs("#compdef ura\n"
              "local -a found\n"
              "found=(${(f)\"$(ura -complete -- \"${(@)words[2,CURRENT]}\" 2>/dev/null)\"})\n"
              "if (( ${#found} )); then compadd -a found; else _files; fi\n", stdout);
        return;
    }
    if (count == 1 && strcmp2(words[0], "powershell")) {
        fputs("Register-ArgumentCompleter -Native -CommandName ura -ScriptBlock {\n"
              "    param($word, $command, $cursor)\n"
              "    $words = @($command.CommandElements | Select-Object -Skip 1 | ForEach-Object { $_.ToString() })\n"
              "    if ($word -eq '') { $words += '.' }\n"
              "    $mode = if ($word -eq '') { 'next' } else { '--' }\n"
              "    ura -complete $mode @words 2>$null | ForEach-Object {\n"
              "        [System.Management.Automation.CompletionResult]::new($_, $_, 'ParameterValue', $_)\n"
              "    }\n"
              "}\n", stdout);
        return;
    }

    //     PowerShell drops an empty argument, so it sends next and a placeholder
    bool cond0 = count < 2 || !includes2(words[0], "--", "next", NULL);
    if (cond0)
        return;
    if (strcmp2(words[0], "next"))
        words[count - 1] = "";
    words++;
    count--;

    char *first = words[0];
    char *current = words[count - 1];
    char *choices = "";

    bool cond1 = count > 1 && strcmp2(first, "init");
    bool cond2 = count == 2 && includes2(first, "install", "update", "remove", NULL);
    bool cond3 = includes2(first, "install", "update", "remove", "list", "upgrade", NULL);
    bool cond4 = count > 1 && (cond3 || flag_is(words[count - 2], "o"));

    if (cond1) {
        choices = "-dep -backend -agent";
    } else if (cond2) {
        read_lock("ura.lock");
        for (int i = 0; i < ura.locks_count; i++) {
            if (!strncmp2(ura.locks[i], "dep ", 4))
                continue;
            char *parts[4];
            lock_words(ura.locks[i] + 4, parts);
            choices = fmt("%s %s", choices, parts[0]);
        }
    } else if (cond4) {
        return;
    } else {
        for (int i = 0; i < count - 1; i++) {
            if (strcmp2(words[i], "--"))
                return;
        }
        if (count == 1)
            choices = "init install update upgrade remove list run";
        if (count > 1 || current[0] == '-') {
            for (size_t i = 0; i < sizeof(stages) / sizeof(*stages); i++) {
                choices = fmt("%s -%s", choices, stages[i][0]);
                if (stages[i][2])
                    choices = fmt("%s -o%s", choices, stages[i][0]);
            }
            choices = fmt("%s -san -O0 -O1 -O2 -O3 -Os -Oz -live -o -help -version", choices);
        }
    }

    bool double_dash = strncmp2(current, "--", 2);
    for (char *choice = strtok(fmt("%s", choices), " "); choice; choice = strtok(NULL, " ")) {
        if (double_dash && choice[0] == '-')
            choice = fmt("-%s", choice);
        if (strncmp2(choice, current, strlen(current)))
            help("%s\n", choice);
    }
}

int main(int ac, char **av) {
    atexit(arena_free);
    atexit(llvm_finish);
    if (isatty(STDOUT_FILENO))
        ura.flags |= URA_COLORS;
    arena_reserve(64 * 1024 * 1024);

    // PACKAGES
    char *cmd = "";
    if (ac > 1)
        cmd = av[1];
    if (flag_is(cmd, "complete")) {
        ura_complete(av + 2, ac - 2);
        return 0;
    }
    bool is_init = strcmp2(cmd, "init");
    if (is_init) {
        char *name = NULL;
        int flags = 0;
        for (int i = 2; i < ac; i++) {
            if (flag_is(av[i], "dep"))
                flags |= INIT_DEP;
            else if (flag_is(av[i], "agent"))
                flags |= INIT_AGENT;
            else if (flag_is(av[i], "backend"))
                flags |= INIT_BACKEND;
            else if (av[i][0] == '-') {
                assert_error_at(NULL, 0, 0, fmt("unknown flag %s", av[i]), "ura init -dep -backend -agent [name]");
                break;
            } else if (name == NULL)
                name = av[i];
            else {
                assert_error_at(NULL, 0, 0, fmt("unexpected '%s'", av[i]), "ura init [-dep] [-backend] [-agent] [name]");
                break;
            }
        }
        if (ucg.errors_count == 0)
            ura_init(name, flags);
        ucg_report_errors();
        return 0;
    }
    bool is_deps = includes2(cmd, "install", "update", "remove", "list", NULL);
    if (is_deps) {
        ura_deps(cmd, av + 2, ac - 2);
        ucg_report_errors();
        return 0;
    }
    if (strcmp2(cmd, "upgrade")) {
        if (ac > 2) {
            assert_error_at(NULL, 0, 0, "ura upgrade takes no arguments", "ura upgrade");
            ucg_report_errors();
            return 1;
        }
        ura_upgrade();
        ucg_report_errors();
        return ucg.errors_count ? 1 : 0;
    }
    //     ura run main.ura -- a b     run_args = a b
    //     -live     av still the original command line
    int arg0 = 1;
    if (strcmp2(cmd, "run")) {
        ura.flags |= URA_RUN;
        arg0 = 2;
    }

    // PARSE ARGS
    char *none[] = { av[0], "-help", NULL };
    if (ac <= arg0 && (ura.flags & URA_RUN)) {
        append(ura.paths, "main.ura");
    } else if (ac == 1) {
        av = none;
        ac = 2;
        arg0 = 1;
    }

    //     ura -nope     unknown flag, list built once
    char *flags = "";
    char *all = "";
    char *others = "";
    int last = -1;
    int stage_count = sizeof(stages) / sizeof(stages[0]);
    for (int j = 0; j < stage_count; j++) {
        char *print = fmt("-%s", stages[j][0]);
        char *line = fmt("  ura main.ura %-16s print %s\n", print, stages[j][1]);
        flags = fmt("%s%s", flags, line);
        all = fmt("%s %s", all, print);
        if (stages[j][2] == NULL)
            continue;
        all = fmt("%s -o%s", all, stages[j][0]);
        if (last >= 0)
            others = fmt("%s -o%s", others, stages[last][0]);
        last = j;
    }
    char *save = fmt("-o%s", stages[last][0]);
    char *to = fmt("save it to main.%s (same for%s)", stages[last][2], others);
    flags = fmt("%s  ura main.ura %-16s %s\n", flags, save, to);
    all = fmt("%s -san -O -O0 -O1 -O2 -O3 -Os -Oz -live -help -version -o", all);

    for (int i = arg0; i < ac; i++) {
        char *arg = av[i];
        if (strcmp2(arg, "--")) {
            for (int j = i + 1; j < ac; j++)
                append(ura.run_args, av[j]);
            break;
        }
        if (arg[0] != '-') {
            append(ura.paths, set_path_separator(arg, '/'));
            continue;
        }
        char *name = flag_name(arg);
        bool is_help = includes2(name, "help", "h", NULL);
        bool is_version = includes2(name, "version", "v", NULL);
        bool is_san = flag_is(arg, "san");
        bool is_live = flag_is(arg, "live");
        bool is_out = flag_is(arg, "o");
        bool is_opt = false;
        if (name[0] == 'O' && name[1] == 0) {
            is_opt = true;
            ura.opt = '2';
        } else if (name[0] == 'O' && name[2] == 0 && strchr2("0123sz", name[1])) {
            is_opt = true;
            ura.opt = name[1];
        }
        bool is_flag = is_help || is_version || is_san || is_opt || is_live || is_out;
        for (int j = 0; j < stage_count; j++) {
            char *osave = stages[j][2] ? fmt("o%s", stages[j][0]) : NULL;
            bool is_print = flag_is(arg, stages[j][0]);
            bool is_save = osave && flag_is(arg, osave);
            if (is_print)
                ura.flags |= 1 << j;
            if (is_save)
                ura.flags |= 1 << (j + stage_count);
            is_flag = is_flag || is_print || is_save;
        }
        if (is_out) {
            bool missing = i + 1 >= ac || av[i + 1][0] == '-';
            if (missing) {
                assert_error_at(NULL, 0, 0, fmt("expected a name after %s", arg), "ura main.ura -o hello");
                break;
            }
            ura.exe = set_path_separator(av[++i], '/');
        }
        if (is_san)
            ura.flags |= URA_SAN;
        if (is_live)
            ura.flags |= URA_LIVE;
        if (is_help) {
            phelp(fmt(
                "build a program\n"
                "  ura main.ura                  makes ./main from main.ura\n"
                "  ./main                        run it\n"
                "  ura main.ura math.ura         more files, one program\n"
                "  ura tests                     folder: compile tests/_.ura\n"
                "  flags take - or --            -san and --san are the same\n"
                "  ura main.ura -O2              optimize (also --O2, -O0..-O3 -Os -Oz)\n"
                "  ura main.ura -san             sanitizers, with file and line\n"
                "  ura main.ura -o hello         write ./hello (also --o hello)\n"
                "  ura run main.ura              compile then run ./main\n"
                "  ura run main.ura -- a b       pass a b to the program\n"
                "  ura run main.ura -live        restart when .ura files change\n"
                "\n"
                "look inside\n"
                "%s"
                "\n"
                "packages\n"
                "  ura init [name]               new project (hello from Amestris)\n"
                "  ura init --dep [name]         new library (also -dep)\n"
                "  ura init --backend [name]     new HTTP backend (also -backend)\n"
                "  ura init --agent              add AI guides here; refresh them (also -agent)\n"
                "  ura install                   get every package in ura.lock\n"
                "  ura install json              get github.com/uranest/json\n"
                "  ura install json ./my/json 1.2.0\n"
                "                                from another place, a given version\n"
                "  ura update                    newest safe version of each package\n"
                "  ura remove json               forget it\n"
                "  ura list                      show what you have\n"
                "  ura upgrade                   replace this ura with the latest release\n"
                "\n"
                "  your code:   use \"@/json\"\n"
                "  ura.lock:    written by ura, keep it in git\n"
                "  @/:          symlinks to ~/.ura/deps (gitignored)\n"
                "\n"
                "more\n"
                "  ura -version                  print the ura and LLVM versions\n"
                "  ura -help                     show this help (also --help)\n"
                "\n"
                "  ura -complete bash            shell completion (also zsh, powershell)\n",
                flags
            ));
        }
        if (is_version)
            help("ura %s (LLVM %s)\n", URA_VERSION, LLVM_VERSION_STRING);
        if (is_help || is_version)
            exit(0);
        if (is_flag)
            continue;
        char *fix = fmt("ura main.ura%s", all);
        if (flag_name(arg)[0] == 'O')
            fix = "use -O -O0 -O1 -O2 -O3 -Os -Oz";
        assert_error_at(NULL, 0, 0, fmt("unknown flag %s", arg), fix);
    }
    if (ura.paths_count == 0) {
        assert_error_at(NULL, 0, 0, "expected a .ura file", "ura main.ura");
    }
    ucg_report_errors();

    for (int i = 0; i < ura.paths_count; i++)
        ura.paths[i] = ura_compile_path(ura.paths[i]);
    ucg_report_errors();

    //     hello/@/core  ->  ~/.ura/deps/core@0.0.1
    ura_link_project_deps(ura_lock_root(dirname2(ura.paths[0])));

    // TOKENIZE
    for (int i = 0; i < ura.paths_count; i++) {
        char *path = ura.paths[i];
        if (!ura_use_file(path)) {
            assert_error_at(NULL, 0, 0, fmt("can't open %s", path), "check the path");
        }
    }
    // PASTE
    ucgFile *prev = ura.file;
    int line = ura.line;
    ura_paste();
    ura.file = prev;
    ura.line = line;
    ucg_report_errors();
    ura.space = -1;
    new_token(LAST, ura.file->len, ura.file->len);
    ura.line_width = line_width(ura.tokens[ura.tokens_count - 1]->line);

#if DEBUG
    bool is_tokens = ura.flags & PRINT_TOKENS;
    do {
        if (!is_tokens)
            break;
        ptitle("TOKENS");
        for (int i = 0; i < ura.tokens_count; i++) {
            Token *token = ura.tokens[i];
            bool is_new_line = i == 0 || token->line != ura.tokens[i - 1]->line;
            int shown = 0;
            if (is_new_line)
                shown = token->line;
            fnum(stdout, ura.line_width, shown);
            print("%k\n", token);
        }
        print("\n");
    } while (0);
#endif

    // PARSE
    ura_parse();
    ura.pack_type = NULL;
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *child = ura.tree->children[i];
        bool cond0 = child->token->type == STRUCT && child->token->file;
        bool cond1 = cond0 && child->token->file->path;
        bool cond2 = cond1 && strcmp2(child->token->file->path, "<any>");
        if (cond2)
            ura.pack_type = child;
    }
    ucg_report_errors();
    drop_overridden(ura.tree);
    add_self(ura.tree);
    ura.tree = add_receiver(ura.tree);

    // ANALYZE
    ura_analyze(ura.tree);
    ucg_report_errors();
    ura_output(PRINT_AST, "AST", ast_text, false);

    // ASSERT
    ura_assert(ura.tree);
    ucg_report_errors();

    // NORMALIZE
    ura_normalize(ura.tree);

    // CODEGEN
    if ((ura.flags & URA_ARGS)) {
        //     ura.argc     first in the ucg list
        //     walk 2       sees the global before main uses it
        Ucg *i32t = ucg_new(INT);
        i32t->bits = 32;
        ucg.argc_gb = ucg_new(GLOBAL);
        ucg.argc_gb->name = "ura.argc";
        ucg.argc_gb->data_type = i32t;
        append(ucg.insts, ucg.argc_gb);

        Ucg *i8t = ucg_new(INT);
        i8t->bits = 8;
        Ucg *one = ucg_new(ARRAY);
        one->item_type = i8t;
        Ucg *list = ucg_new(ARRAY);
        list->item_type = one;
        ucg.argv_gb = ucg_new(GLOBAL);
        ucg.argv_gb->name = "ura.argv";
        ucg.argv_gb->data_type = list;
        append(ucg.insts, ucg.argv_gb);
    }
    if (ura.alloc_type) {
        Ucg *ref = ucg_new(REF);
        ref->to_ref = codegen_type_of(ura.alloc_type);
        //     @heap a:     alloc.current     thread_local
        ucg.alloc_gb = ucg_new(GLOBAL);
        ucg.alloc_gb->name = "alloc.current";
        ucg.alloc_gb->data_type = ref;
        ucg.alloc_gb->flags |= UCG_TLS;
        append(ucg.insts, ucg.alloc_gb);
    }
    if (ura.thread_type) {
        Ucg *ref = ucg_new(REF);
        ref->to_ref = codegen_type_of(ura.thread_type);
        ucg.thread_gb = ucg_new(GLOBAL);
        ucg.thread_gb->name = "pool.current";
        ucg.thread_gb->data_type = ref;
        ucg.thread_gb->flags |= UCG_TLS;
        append(ucg.insts, ucg.thread_gb);
    }
    ura_codegen(ura.tree);
    ucg_optimize();
    ura_output(PRINT_UCG, "UCG", ucg_text, true);

    // LLVM
    llvm_start();
    llvm_compile();
    llvm_optimize();
    llvm_verify();
    ucg_report_errors();
    ura_output(PRINT_LL, "LLVM", llvm_text, true);
    char *exe = ura.exe ? ura.exe : ura_exe_name();
    llvm_link(exe);
    ucg_report_errors();
    int code = 0;
    if ((ura.flags & URA_RUN) && !(ura.flags & URA_LIVE))
        code = ura_run_program(exe);
    if ((ura.flags & URA_LIVE))
        ura_live_watch(av);
    return code;
}

//     ura run main.ura -- a b
//     exec ./main a b
int ura_run_program(char *name) {
    char **argv = arena_alloc(ura.run_args_count + 2, sizeof(char *));
    bool has_slash = strchr(name, '/') != NULL;
    argv[0] = has_slash ? name : fmt("./%s", name);
    for (int i = 0; i < ura.run_args_count; i++)
        argv[i + 1] = ura.run_args[i];
    argv[ura.run_args_count + 1] = NULL;
    return run_cmd(argv, "-");
}

//     project .ura files     open.ura may leave _.ura unused
void ura_live_scan(char *dir) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.' || strcmp2(entry->d_name, "@"))
            continue;
        char *path = fmt("%s/%s", dir, entry->d_name);
        struct stat st;
        if (lstat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode)) {
            ura_live_scan(path);
            continue;
        }
        if (ends_with(entry->d_name, ".ura"))
            open_file(path);
    }
    closedir(d);
}

//     -live     file changed     re-exec this ura, same argv
//     ura run main.ura -live     keep the program up, restart on change
void ura_live_watch(char **av) {
    ura_live_scan(getcwd2());
    pid_t pid = 0;
    if (ura.flags & URA_RUN) {
        char *name = ura.exe ? ura.exe : ura_exe_name();
        char **argv = arena_alloc(ura.run_args_count + 2, sizeof(char *));
        bool has_slash = strchr(name, '/') != NULL;
        argv[0] = has_slash ? name : fmt("./%s", name);
        for (int i = 0; i < ura.run_args_count; i++)
            argv[i + 1] = ura.run_args[i];
        argv[ura.run_args_count + 1] = NULL;
        pid = spawn_cmd(argv);
    }
    for (int i = 0; i < ucg.files_count; i++) {
        struct stat st;
        ucg.files[i]->mtime = 0;
        if (stat(ucg.files[i]->path, &st) == 0)
            ucg.files[i]->mtime = st.st_mtime;
    }
    fprint(stdout, "%s watching %d file(s) — edit a .ura to rebuild\n",
        (ura.flags & URA_COLORS) ? CYAN("live") : "live", ucg.files_count);
    while (true) {
        sleep(1);
        if (pid > 0 && wait_cmd(pid, true) >= 0)
            pid = 0;
        bool changed = false;
        for (int i = 0; i < ucg.files_count; i++) {
            struct stat st;
            if (stat(ucg.files[i]->path, &st) != 0)
                continue;
            if (st.st_mtime != ucg.files[i]->mtime) {
                changed = true;
                break;
            }
        }
        if (!changed)
            continue;
        if (pid > 0)
            kill_cmd(pid);
        fprint(stdout, "%s change — rebuilding\n",
            (ura.flags & URA_COLORS) ? CYAN("live") : "live");
        char *self = ura_self_path();
        if (self == NULL) {
            assert_error_at(NULL, 0, 0, "can't re-exec ura for -live", NULL);
            return;
        }

        av[0] = self;
        exec_cmd(av);

        assert_error_at(NULL, 0, 0, "re-exec for -live failed", NULL);
        return;
    }
}

/* ============================================================ */
/*  HELPERS                                                   */
/* ============================================================ */

// ARENA ALLOCATOR
Arena *arena_head;
Arena *arena_curr;
size_t heap_size;

void new_arena(size_t size) {
    Arena *new = calloc(1, sizeof(Arena));
    if (new == NULL) {
        eprint("%s:%d calloc failed\n", HERE, LINE);
        exit(1);
    }
    new->buff = malloc(size);
    if (new->buff == NULL) {
        eprint("%s:%d malloc failed\n", HERE, LINE);
        exit(1);
    }
    new->size = size;
    heap_size += (sizeof(Arena) + size);
    if (arena_head == NULL)
        arena_head = new;
    if (arena_curr != NULL)
        arena_curr->next = new;
    arena_curr = new;
}

void arena_reserve(size_t size) {
    bool has_arena = arena_curr != NULL;
    bool has_room = has_arena && arena_curr->size - arena_curr->used >= size;
    if (has_room)
        return;

    new_arena((size + 16 - 1) / 16 * 16);
}

void *arena_alloc(size_t asked_count, size_t asked_size) {
    size_t asked = asked_count * asked_size;
    asked = (asked + 16 - 1) / 16 * 16;

    bool is_empty = arena_head == NULL;
    bool is_full = is_empty || arena_curr->used + asked >= arena_curr->size;
    if (is_full) {
        size_t size = 1 << 8;
        if (arena_curr != NULL)
            size = arena_curr->size << 1;
        while (size < asked)
            size <<= 1;
        new_arena(size);
    }
    void *memory = arena_curr->buff + arena_curr->used;
    memset(memory, 0, asked);
    arena_curr->used += asked;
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

// STRING
bool strcmp2(char *left, char *right) {
    return strcmp(left, right) == 0;
}

//     -san / --san     san
//     --               run args start here
char *flag_name(char *arg) {
    if (arg[0] != '-')
        return arg;
    if (arg[1] == '-')
        return arg + 2;
    return arg + 1;
}

bool flag_is(char *arg, char *name) {
    if (arg[0] != '-')
        return false;
    return strcmp2(flag_name(arg), name);
}

bool strncmp2(char *left, char *right, size_t count) {
    return strncmp(left, right, count) == 0;
}

bool ends_with(char *str, char *suffix) {
    size_t size = strlen(str);
    size_t suffix_size = strlen(suffix);
    bool fits = size >= suffix_size;
    return fits && strcmp(str + size - suffix_size, suffix) == 0;
}

bool strchr2(char *str, int to_find) {
    return to_find != '\0' && strchr(str, to_find) != NULL;
}

// FILESYSTEM
char *file_stem(char *path) {
    char *slash = strrchr(path, '/');
    if (slash != NULL)
        path = slash + 1;
    char *dot = strrchr(path, '.');
    if (dot == NULL)
        return fmt("%s", path);
    return fmt("%.*s", (int)(dot - path), path);
}

bool is_dir(char *path) {
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

//     ura hello/          ->  hello/_.ura
//     use "./math"        ->  math.ura or math/_.ura
char *ura_compile_path(char *path) {
    if (!is_dir(path))
        return path;
    int size = strlen(path);
    while (size > 1 && (path[size - 1] == '/' || path[size - 1] == '\\'))
        size--;
    char *dir = fmt("%.*s", size, path);
    char *entry = fmt("%s/_.ura", dir);
    if (access(entry, F_OK) != 0) {
        assert_error_at(NULL, 0, 0, fmt("%s has no _.ura", dir), "put the program in _.ura");
        return path;
    }
    return entry;
}

char *ura_lock_root(char *from) {
    char *dir = from;
    while (true) {
        if (access(fmt("%s/ura.lock", dir), F_OK) == 0)
            return dir;
        char *up = dirname2(dir);
        if (strcmp2(up, dir))
            return from;
        dir = up;
    }
}

//     ura main.ura          main
//     ura hello/_.ura       hello
//     hello is a folder     check
char *ura_exe_name(void) {
    char *path = ura.paths[0];
    char *stem = file_stem(path);
    if (strcmp2(stem, "_"))
        stem = folder_name(dirname2(path));
    if (is_dir(stem))
        return "check";
    return stem;
}

void save(char *ext, char *text) {
    char *path = fmt("%s.%s", file_stem(ura.paths[0]), ext);
    ioFile out = fopen(path, "w");
    if (out == NULL) {
        char *msg = fmt("can't write %s", path);
        assert_error_at(NULL, 0, 0, msg, "check that the folder exists");
        return;
    }
    fputs(text, out);
    fclose(out);
}

char *relative_path(ucgFile *file) {
    char *path = file->path;
    char *cwd = getcwd2();
    size_t cwd_size = strlen(cwd);
    bool has_prefix = strncmp2(path, cwd, cwd_size);
    bool cond0 = has_prefix && path[cwd_size] == '/';
    if (cond0)
        path += cwd_size + 1;
    return path;
}

void write_file(char *path, char *text) {
    ioFile fp = fopen(path, "w");
    if (fp == NULL) {
        eprint("%s:%d can't write %s\n", HERE, LINE, path);
        exit(1);
    }
    fputs(text, fp);
    fclose(fp);
}

char **readdir2(char *path) {
    DIR *dir = opendir(path);
    expand(char *, names);
    zero_init(names);

    struct dirent *entry = readdir(dir);
    while (entry != NULL) {
        if (entry->d_name[0] != '.')
            append(names, fmt("%s", entry->d_name));
        entry = readdir(dir);
    }
    closedir(dir);
    return names;
}

// IO
//     "\tx = 1"      tab
//     "    x = 1"    4 spaces, columns match the error print
ucgFile *open_file(char *path) {
    char *real = realpath2(path);
    for (int i = 0; i < ucg.files_count; i++) {
        if (strcmp2(ucg.files[i]->path, real))
            return ucg.files[i];
    }
    if (is_dir(real))
        return NULL;

    ioFile fp = fopen(real, WINDOWS_MACHINE ? "rb" : "r");
    if (fp == NULL)
        return NULL;
    fseek(fp, 0, SEEK_END);
    size_t raw_size = ftell(fp);
    rewind(fp);
    char *raw = arena_alloc(raw_size + 1, sizeof(char));
    fread(raw, raw_size, sizeof(char), fp);
    fclose(fp);

    ucgFile *file = arena_alloc(1, sizeof(ucgFile));
    file->path = real;
    file->buff = arena_alloc(strlen(raw) * TAB + 1, sizeof(char));
    int size = 0;
    for (int i = 0; raw[i]; i++) {
        if (raw[i] == '\t') {
            memset(file->buff + size, ' ', TAB);
            size += TAB;
            continue;
        }
        file->buff[size++] = raw[i];
    }
    file->len = size;
    append(ucg.files, file);
    return file;
}

// UTILS
__attribute__((sentinel)) bool includes(Type to_find, ...) {
    va_list ap;
    va_start(ap, to_find);
    bool found = false;
    Type type = va_arg(ap, Type);
    while (true) {
        bool cond0 = type && !found;
        if (!cond0) break;
        found = type == to_find;
        type = va_arg(ap, Type);
    }
    va_end(ap);
    return found;
}

//     includes2("list", "install", "list", NULL)     true
__attribute__((sentinel)) bool includes2(char *to_find, ...) {
    va_list ap;
    va_start(ap, to_find);
    bool found = false;
    char *str = va_arg(ap, char *);
    while (str && !found) {
        found = strcmp2(str, to_find);
        str = va_arg(ap, char *);
    }
    va_end(ap);
    return found;
}

// PRINTING
int line_width(int last_line) {
    int width = 3;
    for (int n = last_line; n >= 1000; n /= 10)
        width++;
    return width;
}

void fnum(ioFile out, int width, int line) {
    if ((ura.flags & URA_COLORS))
        fputs("\033[2m", out);
    if (line == 0)
        fprintf(out, "%*s │ ", width, "");
    else
        fprintf(out, "%0*d │ ", width, line);
    if ((ura.flags & URA_COLORS))
        fputs(RESET, out);
}

//     look inside                         green
//       ura main.ura -ast   print ...     cyan
//       ura install <name> [url]          yellow
//       ./main              run it        plain
void phelp(char *text) {
    if (!(ura.flags & URA_COLORS)) {
        fputs(text, stdout);
        return;
    }
    char *line = text;
    while (line[0]) {
        int size = strcspn(line, "\n");
        int indent = strspn(line, " ");
        char *at = line + indent;
        bool is_title = size > 0 && indent == 0;
        bool is_cmd = at[0] == '-' || strncmp2(at, "ura ", 4);
        int end = 0;
        if (is_cmd)
            end = size - indent;
        char *gap = strstr(at, "  ");
        bool cond0 = is_cmd && gap && gap - at < end;
        if (cond0)
            end = gap - at;

        fwrite(line, 1, indent, stdout);
        int i = 0;
        while (i < end) {
            bool is_arg = at[i] == '<' || at[i] == '[';
            char *color = CYAN("%.*s");
            int step = strcspn(at + i, "<[");
            if (is_arg) {
                color = YELLOW("%.*s");
                step = strcspn(at + i, ">]") + 1;
            }
            if (i + step > end)
                step = end - i;
            fprint(stdout, color, step, at + i);
            i += step;
        }
        if (is_title)
            fprint(stdout, GREEN("%.*s"), size - indent, at);
        else
            fwrite(at + end, 1, size - indent - end, stdout);
        fputc('\n', stdout);
        line += size;
        if (line[0])
            line++;
    }
}

void ptitle(char *title) {
    char *file = file_stem(ura.paths[0]);
    char *head = fmt("%s   %s.ura", title, file);
    if ((ura.flags & URA_COLORS))
        print(CYAN("%s") DIM("   %s.ura\n"), title, file);
    else
        print("%s\n", head);
    for (int i = 0; head[i]; i++)
        print((ura.flags & URA_COLORS) ? DIM("─") : "─");
    print("\n");
}

//     -ucg
//     fn main() i32:
//         declare x i32
//         x = 5 i32
//         if:
//             t0 = load x
//             t1 = gt t0, 3 i32
//         then t1:
//             return 1 i32
//         end
//
//     if:      depth 0, then depth++
//         then     depth-- print, then depth++
//     end          depth-- print
char *ucg_text(void) {
    char *text = NULL;
    size_t size = 0;
    ioFile out = open_memstream(&text, &size);
    int depth = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        Type type = inst->type;
        bool cond0 = includes(type, THEN, ELIF, ELSE, ENDIF, ENDLOOP, END, NULL);
        if (cond0)
            depth--;
        fprintf(out, "%*s", depth * 4, "");
        // clang-format off
        switch (type) {
        case STRUCT: {
            char *attrs = "";
            for (int j = 0; j < inst->attrs_count; j++) {
                Ucg *attr = inst->attrs[j];
                char *sep = j ? ", " : "";
                attrs = fmt("%s%s%s %U", attrs, sep, attr->name, attr->data_type);
            }
            fprintf(out, "struct %s(%s)\n", inst->name, attrs);
            break;
        }
        case SPEC: {
            char *cases = "";
            for (int j = 0; j < inst->attrs_count; j++) {
                char *sep = j ? ", " : "";
                cases = fmt("%s%s%s", cases, sep, inst->attrs[j]->name);
            }
            fprintf(out, "spec %s(%s)\n", inst->name, cases);
            break;
        }
        case FN_DEC: case PROTO: {
            char *params = "";
            for (int j = 0; j < inst->params_count; j++) {
                Ucg *param = inst->params[j];
                char *sep = j ? ", " : "";
                params = fmt("%s%s%s %U", params, sep, param->name, param->data_type);
            }
            if ((inst->flags & UCG_VARG)) {
                char *sep = inst->params_count ? ", " : "";
                params = fmt("%s%s...", params, sep);
            }
            char *ret = fmt("%U", inst->ret);
            char *kind = "fn";
            char *tail = ":";
            if (type == PROTO) {
                kind = "proto";
                tail = "";
            }
            fprintf(out, "%s %s(%s) %s%s\n", kind, inst->name, params, ret, tail);
            break;
        }
        case FN_CALL: {
            char *args = "";
            for (int j = 0; j < inst->args_count; j++) {
                char *sep = j ? ", " : "";
                args = fmt("%s%s%U", args, sep, inst->args[j]);
            }
            char *dest = "";
            if (inst->to_call->ret->type != VOID)
                dest = fmt("t%lu = ", inst->inst_index);
            fprintf(out, "%scall %s(%s)\n", dest, inst->to_call->name, args);
            break;
        }
        case RETURN: {
            char *value = "";
            if (inst->to_ret)
                value = fmt(" %U", inst->to_ret);
            fprintf(out, "return%s\n", value);
            break;
        }
        case GLOBAL: {
            char *vtype = fmt("%U", inst->data_type);
            if (inst->flags & UCG_TLS)
                fprintf(out, "thread_local global %s %s\n", inst->name, vtype);
            else
                fprintf(out, "global %s %s\n", inst->name, vtype);
            break;
        }
        case VAR: {
            char *vtype = fmt("%U", inst->data_type);
            fprintf(out, "declare %s %s\n", inst->name, vtype);
            break;
        }
        case ARRAY_VALUE: {
            char *items = "";
            for (int j = 0; j < inst->items_count; j++) {
                char *sep = j ? ", " : "";
                items = fmt("%s%s%U", items, sep, inst->items[j]);
            }
            fprintf(out, "t%lu = array ", inst->inst_index);
            if (inst->value)
                fstring(out, inst->value);
            else
                fprintf(out, "[%s]", items);
            fputc('\n', out);
            break;
        }
        case FORMAT: {
            char *args = "";
            for (int j = 0; j < inst->args_count; j++)
                args = fmt("%s, %U", args, inst->args[j]);
            fprintf(out, "t%lu = format ", inst->inst_index);
            fstring(out, inst->value);
            fprintf(out, "%s\n", args);
            break;
        }
        case FREE: {
            char *value = fmt("%U", inst->left);
            fprintf(out, "free %s\n", value);
            break;
        }
        case ASSERT: {
            char *left = fmt("%U", inst->left);
            fprintf(out, "assert %s", left);
            if (inst->value) {
                fputc(' ', out);
                fstring(out, inst->value);
            }
            fputc('\n', out);
            break;
        }
        case CAST: {
            char *from = fmt("%U", inst->left);
            char *to = fmt("%U", inst->to_type);
            fprintf(out, "t%lu = cast %s to %s\n", inst->inst_index, from, to);
            break;
        }
        case ANY: {
            char *from = fmt("%U", inst->left);
            fprintf(out, "t%lu = any %s\n", inst->inst_index, from);
            break;
        }
        case ASSIGN: {
            char *src = fmt("%U", inst->right);
            char *dest = fmt("%U", inst->left);
            fprintf(out, "%s = %s\n", dest, src);
            break;
        }
        case IF:      fputs("if:\n", out); break;
        case THEN:    fprintf(out, "then %s:\n", fmt("%U", inst->cond)); break;
        case ELIF:    fputs("elif:\n", out); break;
        case ELSE:    fputs("else:\n", out); break;
        case ENDIF:   fputs("end\n", out); break;
        case LOOP:    fputs("while:\n", out); break;
        case ENDLOOP: fputs("end\n", out); break;
        case BRK:     fputs("break\n", out); break;
        case CNT:     fputs("continue\n", out); break;
        case END:     fputs("end\n", out); break;
        default: {
            char *word = ucg_words[type];
            if (word == NULL)
                break;
            char *left = fmt("%U", inst->left);
            char *right = "";
            if (inst->right)
                right = fmt(", %U", inst->right);
            fprintf(out, "t%lu = %s %s%s\n", inst->inst_index, word, left, right);
            break;
        }
        }
        // clang-format on
        bool cond1 = includes(type, FN_DEC, IF, LOOP, THEN, ELIF, ELSE, NULL);
        if (cond1)
            depth++;
    }
    fclose(out);
    char *copy = fmt("%s", text);
    free(text);
    return copy;
}

void pword(char *word, int size) {
    bool is_keyword = false;
    for (int i = 0; ; i++) {
        bool cond0 = code_words[i] && !is_keyword;
        if (!cond0) break;
        bool same_size = (int)strlen(code_words[i]) == size;
        is_keyword = same_size && strncmp2(word, code_words[i], size);
    }

    bool is_digits = size > 1 && strspn(word + 1, "0123456789") == (size_t)size - 1;
    bool is_number = strspn(word, "0123456789") == (size_t)size;
    bool is_type = is_digits && strchr2("iuf", word[0]);
    bool is_void = size == 4 && strncmp2(word, "void", 4);
    bool is_register = is_digits && word[0] == 't';

    if (is_keyword)
        print(MAGENTA("%.*s"), size, word);
    else if (is_type || is_void)
        print(GREEN("%.*s"), size, word);
    else if (is_number || is_register)
        print(YELLOW("%.*s"), size, word);
    else
        print("%.*s", size, word);
}

int pline(char *line, int width, int number) {
    fnum(stdout, width, number);

    int size = strcspn(line, "\n");
    if (!(ura.flags & URA_COLORS))
        fwrite(line, 1, size, stdout);

    char *names = "abcdefghijklmnopqrstuvwxyz"
                  "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                  "0123456789_.";
    int i = 0;
    while (true) {
        bool cond0 = (ura.flags & URA_COLORS) && i < size;
        if (!cond0) break;
        char *at = line + i;
        bool cond1 = at[0] == '@' || at[0] == '%';
        int step = 1;
        if (at[0] == ';') {
            step = size - i;
            print(DIM("%.*s"), step, at);
        } else if (cond1) {
            step = 1 + strspn(at + 1, names);
            print(CYAN("%.*s"), step, at);
        } else if (strchr2(names, at[0])) {
            step = strspn(at, names);
            pword(at, step);
        } else
            fputc(at[0], stdout);
        i += step;
    }
    fputc('\n', stdout);
    return size + (line[size] == '\n');
}

void pcode(char *text) {
    int lines = 0;
    for (int i = 0; text[i]; i++)
        lines += text[i] == '\n';
    int width = line_width(lines);

    int number = 1;
    while (text[0])
        text += pline(text, width, number++);
}

void fucg(ioFile out, Ucg *ucg) {
    if (ucg == NULL) {
        fputs("(null)", out);
        return;
    }
    switch (ucg->type) { // clang-format off
    case VOID:   fputs("void", out); return;
    case FLOAT:  fprintf(out, "f%d", ucg->bits); return;
    case STRUCT: case SPEC: fputs(ucg->name, out); return;
    case REF:    fputc('&', out); fucg(out, ucg->to_ref); return;
    case INT:    fprintf(out, "%c%d", (ucg->flags & UCG_UINT) ? 'u' : 'i', ucg->bits); return;
    // clang-format on
    case ARRAY: {
        fucg(out, ucg->item_type);
        fputc('[', out);
        if (ucg->items_count)
            fprintf(out, "%ld", ucg->items_count);
        fputc(']', out);
        return;
    } // clang-format off
    case VAR: case GLOBAL: case PARAM: case FN_DEC: fputs(ucg->name, out); return;
    case VAL_CREATE: { // clang-format on
        fprintf(out, "%s ", ucg->value);
        fucg(out, ucg->data_type);
        return;
    }
    default:
        break;
    }

number:
    fprintf(out, "t%lu", ucg->inst_index);
    return;
}

void fstring(ioFile out, char *text) {
    fputc('"', out);
    for (int i = 0; text[i]; i++) {
        char c = text[i];
        if (c == '\n')
            fputs("\\n", out);
        else if (c == '\t')
            fputs("\\t", out);
        else if (c == '"' || c == '\\')
            fprintf(out, "\\%c", c);
        else
            fputc(c, out);
    }
    fputc('"', out);
}

char type_char(Token *token) {
    char kind = 'i';
    // clang-format off
    if ((token->flags & TOKEN_UINT)) kind = 'u';
    if (token->type == FLOAT) kind = 'f';
    // clang-format on
    return kind;
}

void ftoken(ioFile out, Token *token, int pad) {
    if (token == NULL) {
        fputs("(null token)", out);
        return;
    }
    Type type = token->type;
    fprintf(out, "%-*s", pad, to_string(type));
    if (token->name) {
        fprintf(out, " %s", token->name);
        return;
    }
    bool is_number = includes(type, INT, FLOAT, NULL);
    bool cond0 = is_number && (token->flags & TOKEN_TYPE);
    if (cond0) {
        fprintf(out, " %c%d", type_char(token), token->bits);
        return;
    }
    if (is_number) {
        fprintf(out, " %s", token->num);
        return;
    }
    if (type == STRING_VALUE) {
        fputc(' ', out);
        fstring(out, token->string);
    }
}

void ftype(ioFile out, Node *type) {
    Token *token = type->token;
    if (token->type == REF) {
        fputc('&', out);
        ftype(out, type->data_type);
        return;
    }
    if (token->type == ARRAY) {
        ftype(out, type->data_type);
        fputs("[]", out);
        return;
    }
    if (token->type == FN_TYPE) {
        fputs("fn(", out);
        for (int i = 0; i < type->children_count; i++) {
            if (i)
                fputs(", ", out);
            ftype(out, type->children[i]);
        }
        fputc(')', out);
        if (type->data_type && type->data_type->token->type != VOID) {
            fputc(' ', out);
            ftype(out, type->data_type);
        }
        return;
    }
    bool cond1 = token->type == STRUCT && type->declared && token->name;
    bool cond2 = cond1 && strncmp2(token->name, "unnamed", 7);
    if (cond2) {
        Node *decl = type->declared;
        fputc('{', out);
        for (int i = 0; i < decl->children_count; i++) {
            Node *field = decl->children[i];
            if (i)
                fputs(", ", out);
            fprintf(out, "%s ", field->token->name);
            ftype(out, field->data_type);
        }
        fputc('}', out);
        return;
    }
    if (token->name) {
        fputs(token->name, out);
        return;
    }
    bool cond0 = token->type == INT && token->bits == 1 && (token->flags & TOKEN_UINT);
    if (cond0) {
        fputs("bool", out);
        return;
    }
    fprintf(out, "%c%d", type_char(token), token->bits);
}

void fnode(ioFile out, Node *node, char *indent, char *branch, int parent_line) {
    Token *token = node->token;
    bool has_parent = parent_line != -1;
    bool has_line = has_parent && token->line != parent_line;

    if (has_line)
        fnum(out, ura.line_width, token->line);
    else
        fnum(out, ura.line_width, 0);

    fprintf(out, "%s%s", indent, branch);

    ftoken(out, token, 0);

    if (node->value_type) {
        fputc(' ', out);
        ftype(out, node->value_type);
    }
    fputc('\n', out);

    expand(Node *, kids);
    zero_init(kids);
    bool is_fn = includes(token->type, FN_DEC, PROTO, CASE, NULL);
    if (node->left)
        append(kids, node->left);
    if (is_fn) {
        for (int i = 0; i < node->params_count; i++)
            append(kids, node->params[i]);
    }
    for (int i = 0; i < node->children_count; i++)
        append(kids, node->children[i]);
    bool is_link = includes(token->type, ID, FN_CALL, COPY, BRK, CNT, NULL);
    is_link = is_link || includes(token->type, CLEAN, FOR, NULL);
    bool cond0 = node->right && !is_fn && !is_link && !(token->flags & TOKEN_TYPE);
    if (cond0)
        append(kids, node->right);

    char *kids_indent = indent;
    // clang-format off
    if (strcmp2(branch, "├── ")) kids_indent = fmt("%s│   ", indent);
    if (strcmp2(branch, "└── ")) kids_indent = fmt("%s    ", indent);
    // clang-format on
    for (int i = 0; i < kids_count; i++) {
        char *kid_branch = "├── ";
        if (i == kids_count - 1)
            kid_branch = "└── ";
        fnode(out, kids[i], kids_indent, kid_branch, token->line);
    }
}

//     fmt("%n\n", ura.tree)
//
//     %t  Type     ADD           %k  Token    the token line
//     %U  Ucg *    t3, x, 5 i32  %n  Node *   the tree, drawn
//     %T  Node *   a type: &i32
//
//     "%5d"     spec "%5lld"     read as int, print as long long
//     "%ld"     length 'l'
//     "%lld"    length 'L'
//     "%zd"     length 'z'
char *fmt(char *pattern, ...) {
    char *text = NULL;
    size_t size = 0;
    ioFile out = open_memstream(&text, &size);
    if (out == NULL) {
        fputs("format failed\n", stderr);
        exit(1);
    }

    va_list ap;
    va_start(ap, pattern);
    int number = snprintf(NULL, 0, "%d", INT_MIN) + 1;
    char *spec = arena_alloc(strlen(pattern) + 2 * number + 2, sizeof(char));
    for (int i = 0; pattern[i]; i++) {
        if (pattern[i] != '%') {
            fputc(pattern[i], out);
            continue;
        }
        i++;
        if (pattern[i] == '%') {
            fputc('%', out);
            continue;
        }

        spec[0] = '%';
        size_t sp_size = 1;

        while (strchr2("-+ #0", pattern[i]))
            spec[sp_size++] = pattern[i++];

        //     "%*d", 4, x     spec "%4lld"
        if (pattern[i] == '*') {
            i++;
            int width = va_arg(ap, int);
            sp_size += snprintf(spec + sp_size, number, "%d", width);
        }
        while (isdigit(pattern[i]))
            spec[sp_size++] = pattern[i++];

        if (pattern[i] == '.')
            spec[sp_size++] = pattern[i++];
        if (pattern[i] == '*') {
            i++;
            int prec = va_arg(ap, int);
            sp_size += snprintf(spec + sp_size, number, "%d", prec);
        }
        while (isdigit(pattern[i]))
            spec[sp_size++] = pattern[i++];

        //     %ld   'l'     %lld   'L'     %zd   'z'
        char length = 0;
        while (strchr2("hlz", pattern[i])) {
            char mod = pattern[i++];
            if (mod == 'l' && length == 'l')
                mod = 'L';
            length = mod;
        }
        if (pattern[i] == '\0')
            break;

        char conv = pattern[i];
        bool is_int = strchr2("diuxXo", conv);
        if (is_int) {
            spec[sp_size++] = 'l';
            spec[sp_size++] = 'l';
        }
        spec[sp_size++] = conv;
        spec[sp_size] = '\0';

        // clang-format off
        switch (conv) {
        case 't': fputs(to_string(va_arg(ap, Type)), out); break;
        case 'U': fucg(out, va_arg(ap, Ucg *)); break;
        case 'T': ftype(out, va_arg(ap, Node *)); break;
        case 'k': ftoken(out, va_arg(ap, Token *), 9); break;
        case 'n': fnode(out, va_arg(ap, Node *), "", "", -1); break;
        case 'c': fprintf(out, spec, va_arg(ap, int)); break;
        case 'p': fprintf(out, spec, va_arg(ap, void *)); break;
        case 'f': case 'F': case 'e': case 'E':
        case 'g': case 'G': case 'a': case 'A': {
            fprintf(out, spec, va_arg(ap, double));
            break;
        }
        case 's': {
            char *string = va_arg(ap, char *);
            if (string == NULL)
                string = "(null)";
            fprintf(out, spec, string);
            break;
        }
        case 'd': case 'i': {
            long long number = 0;
            switch (length) {
            case 'L': number = va_arg(ap, long long); break;
            case 'l': number = va_arg(ap, long); break;
            case 'z': number = va_arg(ap, ssize_t); break;
            default:  number = va_arg(ap, int); break;
            }
            fprintf(out, spec, number);
            break;
        }
        case 'u': case 'x': case 'X': case 'o': {
            unsigned long long number = 0;
            switch (length) {
            case 'L': number = va_arg(ap, unsigned long long); break;
            case 'l': number = va_arg(ap, unsigned long); break;
            case 'z': number = va_arg(ap, size_t); break;
            default:  number = va_arg(ap, unsigned); break;
            }
            fprintf(out, spec, number);
            break;
        }
        default: fputs(spec, out); break;
        }
        // clang-format on
    }
    va_end(ap);

    fclose(out);
    char *copy = arena_alloc(size + 1, sizeof(char));
    memcpy(copy, text, size + 1);
    free(text);
    return copy;
}

char *to_string(Type type) {
#define NAME(type) [type] = #type,
    char *types[LAST + 1] = { TYPE_LIST(NAME) };
#undef NAME

    bool cond0 = (unsigned)type > LAST || types[type] == NULL;
    if (cond0)
        return fmt("UNKNOWN(%d)", type);
    return types[type];
}
