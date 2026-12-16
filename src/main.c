/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        main.c                          */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\                                    */
/*                                                             */
/* *********************************************************** */

#include "./header.h"

GlobalUra ura;
GlobalUcg ucg;

/* ============================================================ */
/*  COMPILER                                                  */
/* ============================================================ */

// TABLES
Keyword keywords[] = {
    // clang-format off
    { "void",     { .type = VOID,  .is_type = true } },

    // signed ints
    { "bool",     { .type = INT,   .is_type = true, .is_uint = true, .bits = 1 } },
    { "i1",       { .type = INT,   .is_type = true, .bits = 1 } },
    { "char",     { .type = INT,   .is_type = true, .bits = 8, .is_char = true } },
    { "i8",       { .type = INT,   .is_type = true, .bits = 8 } },
    { "i16",      { .type = INT,   .is_type = true, .bits = 16 } },
    { "i32",      { .type = INT,   .is_type = true, .bits = 32 } },
    { "i64",      { .type = INT,   .is_type = true, .bits = 64 } },
    { "i128",     { .type = INT,   .is_type = true, .bits = 128 } },
    { "i256",     { .type = INT,   .is_type = true, .bits = 256 } },

    // unsigned ints
    { "u8",       { .type = INT,   .is_type = true, .bits = 8,   .is_uint = true } },
    { "u16",      { .type = INT,   .is_type = true, .bits = 16,  .is_uint = true } },
    { "u32",      { .type = INT,   .is_type = true, .bits = 32,  .is_uint = true } },
    { "u64",      { .type = INT,   .is_type = true, .bits = 64,  .is_uint = true } },
    { "u128",     { .type = INT,   .is_type = true, .bits = 128, .is_uint = true } },
    { "u256",     { .type = INT,   .is_type = true, .bits = 256, .is_uint = true } },

    // unicode
    { "unic",     { .type = INT,   .is_type = true, .bits = 21 } },

    // floats
    { "f16",      { .type = FLOAT, .is_type = true, .bits = 16 } },
    { "f32",      { .type = FLOAT, .is_type = true, .bits = 32 } },
    { "f64",      { .type = FLOAT, .is_type = true, .bits = 64 } },
    { "f80",      { .type = FLOAT, .is_type = true, .bits = 80 } },
    { "f128",     { .type = FLOAT, .is_type = true, .bits = 128 } },

    // bool values
    { "True",     { .type = INT,   .is_uint = true, .bits = 1, .num = "1" } },
    { "False",    { .type = INT,   .is_uint = true, .bits = 1, .num = "0" } },

    // declarations
    { "struct",   { .type = STRUCT } }, { "enum",     { .type = ENUM } },
    { "fn",       { .type = FN_DEC } },
    { "proto",    { .type = PROTO } },
    { "operator", { .type = OPERATOR } },
    { "template", { .type = TEMPLATE } },
    { "pub",      { .type = PUB } },
    { "use",      { .type = USE } },
    { "link",     { .type = LINK } },
    { "mod",      { .type = MODULE } },

    // word operators
    { "and",      { .type = AND_LIT } }, { "or",       { .type = OR_LIT } },
    { "not",      { .type = NOT } },     { "is",       { .type = EQ } },
    { "as",       { .type = CAST } },
    { "sizeof",   { .type = SIZEOF } },
    { "typeof",   { .type = TYPEOF } },

    // control flow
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

    // other keywords
    { "null",     { .type = ZERO } },
    { "from",     { .type = FROM } },

    // macros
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

    // other
    { "$",   { .type = FORMAT } },

    { NULL },
    // clang-format on
};

Keyword sources[] = {
    { "line", { .type = LINE_NUMBER } },
    { "filename", { .type = FILE_NAME } },
    { "function", { .type = FN_NAME } },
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
    [OR] = 11,          [AND] = 12,
    [OR_LIT] = 11,      [AND_LIT] = 12,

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

Type base_op[LAST + 1] = {
    [ADD_ASSIGN] = ADD,       [SUB_ASSIGN] = SUB,   [MUL_ASSIGN] = MUL,
    [DIV_ASSIGN] = DIV,       [MOD_ASSIGN] = MOD,   [BAND_ASSIGN] = BAND,
    [BOR_ASSIGN] = BOR,       [BXOR_ASSIGN] = BXOR, [LSHIFT_ASSIGN] = LSHIFT,
    [RSHIFT_ASSIGN] = RSHIFT,
};

char *ucg_ops[LAST + 1] = {
    // clang-format off
    [ADD] = "add", [SUB] = "sub", [MUL] = "mul", [DIV] = "div", [MOD] = "mod",
    [EQ] = "eq",   [NQ] = "nq",   [GT] = "gt",   [LT] = "lt",   [GE] = "ge",
    [LE] = "le",
    [AND_LIT] = "and", [BAND] = "and", [OR_LIT] = "or", [BOR] = "or",
    [BXOR] = "xor", [LSHIFT] = "shl", [RSHIFT] = "shr",
    [NOT] = "not", [BNOT] = "not", [NEG] = "neg",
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
        if (escape == NULL) {
            char *msg = fmt("unknown escape '\\%c'", buff[i + 1]);
            assert_error_at(ura.file, i, i + 2, msg, NULL);
        } else {
            text[count++] = escape[0];
        }
        i += 2;
    }

    if (quote == '"') {
        new_token(STRING_VALUE, s, e1)->string = text;
        goto done;
    }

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
    token->is_char = length == 1;

done:
    for (int k = s; k < e1; k++)
        ura.line += buff[k] == '\n';
    return e1;
}

int tokenize_format(char *buff, int s, int e) {
    new_token(FORMAT, s, s + 1);
    new_token(LPARENT, s, s + 1);
    int e1 = tokenize_quoted(buff, s + 1, e);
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

int tokenize_number(char *buff, int s, int e) {
    int e1 = s;
    do {
        e1++;
    } while (e1 < e && isdigit((unsigned char)buff[e1]));

    bool has_dot = e1 + 1 < e && buff[e1] == '.';
    bool is_float = has_dot && isdigit((unsigned char)buff[e1 + 1]);
    if (is_float) {
        do {
            e1++;
        } while (e1 < e && isdigit((unsigned char)buff[e1]));
    }

    bool has_sign = e1 + 1 < e && strchr2("+-", buff[e1 + 1]);
    int digit_at = e1 + 1;
    if (has_sign)
        digit_at = e1 + 2;
    bool is_exponent = e1 < e && strchr2("eE", buff[e1]);
    bool has_digit = digit_at < e && isdigit((unsigned char)buff[digit_at]);
    bool cond0 = is_exponent && has_digit;
    if (cond0) {
        is_float = true;
        e1 = digit_at;
        do {
            e1++;
        } while (e1 < e && isdigit((unsigned char)buff[e1]));
    }
    int e2 = e1;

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
    token->num = fmt("%.*s", e2 - s, buff + s);
    token->is_uint = is_uint;

    if (is_float) {
        // a bare 'f' is f32, no suffix at all is f64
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
        return e1;
    }

    int max_bits = 0;
    for (int i = 0; keywords[i].value; i++) {
        Token kind = keywords[i].token;
        bool cond3 = kind.type == INT && kind.is_type && kind.bits > max_bits;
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
            return e1;
        }
    }
    char *fix = fmt("the biggest integer is %d bits", max_bits);
    assert_error_at(ura.file, s, e1, fmt("integer %s is too big", token->num), fix);
    return e1;
}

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
    if (keyword->type == LINK) {
        new_token(STRING_VALUE, s, close + 1)->string = text;
        return close + 1;
    }
    ura.tokens_count--;
    ura.file->tokens_count--;
    if (!ura_use_path(text)) {
        char *fix = NULL;
        if (strncmp2(text, "@/", 2))
            fix = fmt("install it first, like: ura install %s", text + 2);
        assert_error_at(ura.file, s, close + 1, fmt("can't find '%s'", text), fix);
    }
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
    if (file->parsed)
        return true;
    file->parsed = true;

    ura.file = file;
    ura.line = 1;
    ura.space = 0;
    tokenize_range(0, file->len);
    return true;
}

bool ura_use_path(char *name) {
    ucgFile *prev = ura.file;
    int line = ura.line;
    int space = ura.space;
    int first = ura.tokens_count;
    char *path = fmt("%s/%s.ura", dirname2(prev->path), name);
    if (strncmp2(name, "@/", 2))
        path = fmt("%s/.ura/deps/%s/%s.ura", home2(), name + 2, name + 2);
    bool ok = ura_use_file(path);
    for (int i = first; i < ura.tokens_count; i++)
        ura.tokens[i]->space += space;
    ura.file = prev;
    ura.line = line;
    ura.space = space;
    return ok;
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

void find_types(void) {
    Token **tokens = ura.tokens;
    for (int i = 0; i + 1 < ura.tokens_count; i++) {
        bool is_decl = includes(tokens[i]->type, STRUCT, ENUM, NULL);
        bool cond0 = is_decl && tokens[i + 1]->type == ID;
        if (!cond0)
            continue;
        char *name = tokens[i + 1]->name;
        for (int j = 0; j < ura.tokens_count; j++) {
            bool is_name = tokens[j]->type == ID && strcmp2(tokens[j]->name, name);
            if (is_name)
                tokens[j]->is_type = true;
        }
    }
}

int find_type_at(void) {
    int at = 0;
    while (true) {
        bool cond0 = peek(at)->type == ID && peek(at + 1)->type == DOUBLE_DOTS;
        if (!cond0) break;
        at += 2;
    }
    if (peek(at)->is_type)
        return at;
    return -1;
}

Node *parse_type(void) {
    bool is_ref = peek(0)->type == REF && peek(1)->is_type;
    if (is_ref) {
        Node *ref = new_type(REF, 0, false);
        ref->token->s = next()->s;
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
    if (type->token->type == ID)
        type->token->type = STRUCT;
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
        param->data_type = parse_type();
        if (param->data_type == NULL)
            assert_error(name, fmt("expected a type after '%s'", name->name), NULL);
        append(node->params, param);
        if (peek(0)->type != COMA)
            break;
        next();
    }
    if (peek(0)->type == VARIADIC) {
        next();
        node->token->is_varg = true;
    }
}

Node *parse_macro_error(Node *node) {
    Token *token = node->token;
    Token *at = token;
    char *msg = "@error reached";
    char *help = NULL;
    bool cond0 = peek(0)->type == STRING_VALUE && peek(0)->line == token->line;
    if (cond0) {
        at = next();
        msg = at->string;
    }
    bool cond1 = peek(0)->type == STRING_VALUE && peek(0)->line == token->line;
    if (cond1)
        help = next()->string;
    assert_error_at(token->file, token->s, at->e, msg, help);
    token->type = INT;
    token->num = "0";
    token->bits = 32;
    return node;
}

Node *parse_call(Node *node) {
    node->token->type = FN_CALL;
    next();
    while (!includes(peek(0)->type, RPARENT, LAST, NULL)) {
        append(node->children, parse_expr(0));
        if (peek(0)->type != COMA)
            break;
        Token *comma = next();
        if (peek(0)->type == RPARENT)
            assert_error(comma, "expected an argument after ','", "remove the ','");
    }
    expect(RPARENT, "expected ')' after the arguments", ")");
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
    node->ret_type = parse_type();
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
    if (peek(0)->type == ID) {
        name = next();
        name->type = DECLARE;
    } else {
        expect(ID, "expected a name after 'for'", " x");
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
    bool cond0 = type == ID && strcmp2(symbol->name, "clean");
    if (cond0)
        type = CLEAN;
    bool is_binary = precedence[type] > 1 && precedence[type] < precedence[CAST];
    bool is_logic = includes(type, AND_LIT, OR_LIT, NULL);
    bool is_word = includes(type, IN, CLEAN, NULL);
    bool is_op = (is_binary && !is_logic) || base_op[type] || is_word;
    is_op = is_op || type == ASSIGN;
    is_op = is_op || type == FORMAT;
    bool is_index = type == LBRACK && peek(1)->type == RBRACK;
    is_op = is_op || is_index;
    if (!is_op) {
        char *fix = "write one, like: operator + (left &Vec, right &Vec) Vec:";
        assert_error(token, "expected an operator after 'operator'", fix);
        return parse_fn(node);
    }
    Token *last = next();
    if (is_index)
        last = next();
    token->op = type;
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
    return node;
}

Node *parse_struct(Node *node) {
    Token *token = node->token;
    parse_scope(node, "struct");
    int count = 0;
    for (int i = 0; i < node->children_count; i++) {
        if (!is_overridden(node, i))
            node->children[count++] = node->children[i];
    }
    node->children_count = count;
    assert_attrs(node);
    for (int i = 0; i < node->children_count; i++) {
        Node *method = node->children[i];
        if (method->token->type != FN_DEC)
            continue;
        if (method->token->op) {
            char *self = token->name;
            char *msg = "'operator' must be declared outside the struct";
            char *fix = "move it out, like: operator + (left &%s, right &%s) %s:";
            assert_error(method->token, msg, fmt(fix, self, self, self));
            continue;
        }
        if (method->token->is_pub)
            continue;
        Token *name = copy_token(method->token, PARAM);
        name->name = "self";
        Node *type = new_type(STRUCT, 0, false);
        type->token->name = token->name;
        Node *self = new_node(name);
        self->data_type = new_type(REF, 0, false);
        self->data_type->data_type = type;
        append(method->params, self);
        for (int j = method->params_count - 1; j > 0; j--)
            method->params[j] = method->params[j - 1];
        method->params[0] = self;
    }
    return node;
}

Node *parse_branch(Node *node) {
    Token *token = node->token;
    bool is_case = token->type == CASE;
    bool has_cond = !includes(token->type, ELSE, DEFAULT, CASE, NULL);
    if (has_cond)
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
        bool cond3 = !includes(peek(0)->type, ELIF, ELSE, NULL);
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

Node *parse_prime(void) {
    Token *token = next();
    Node *node = new_node(token);
    // clang-format off
    switch (token->type) {
    case INT: case FLOAT: case STRING_VALUE: case BRK: case CNT: break;
    case FN_DEC: case PROTO: return parse_fn(node);
    case OPERATOR: return parse_operator(node);
    case PUB: {
        if (peek(0)->type != FN_DEC) {
            char *fix = "write it like: pub fn name():";
            assert_error(token, "expected 'fn' after 'pub'", fix);
            return node;
        }
        node = parse_prime();
        node->token->is_pub = true;
        return node;
    }
    case STRUCT: return parse_struct(node);
    case ENUM: return parse_enum(node);
    case MODULE: return parse_scope(node, "mod");
    case IF: {
        Token *prev = ura.tokens[ura.exe_pos - 2];
        node->token->is_value = prev->line == token->line && prev->type != DOTS;
        return parse_branch(node);
    }
    case LOOP: case CASE: case DEFAULT: return parse_branch(node);
    case FOR: return parse_for(node);
    case MATCH: {
        node->left = parse_expr(0);
        expect(DOTS, "expected ':' after the value to match", ":");
        while (inside(token->space))
            append(node->children, parse_expr(0));
        break;
    }
    case MACRO_ERROR: return parse_macro_error(node);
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
    case NOT: {
        node->left = parse_expr(precedence[AND_LIT]);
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
        token->type = ADDR;
        node->left = parse_expr(precedence[MUL]);
        break;
    }
    case SUB: {
        Token *number = peek(0);
        bool cond0 = number->type == INT && !number->is_type;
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
        negative->is_uint = number->is_uint;
        negative->num = fmt("-%s", number->num);
        return new_node(negative);
    }
    case LBRACK: {
        token->type = ARRAY_VALUE;
        while (!includes(peek(0)->type, RBRACK, LAST, NULL)) {
            append(node->children, parse_expr(0));
            if (peek(0)->type != COMA)
                break;
            next();
        }
        expect(RBRACK, "expected ']' after the items", "]");
        return node;
    }
    case LPARENT: {
        Node *group = parse_expr(0);
        expect(RPARENT, "expected ')' to close the group", ")");
        return group;
    }
    case ID: {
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
                char *fix = "use ura::line, ura::filename or ura::function";
                assert_error(member, fmt("unknown 'ura::%s'", member->name), fix);
                token->num = "0";
                token->bits = 32;
                kind = INT;
            }
            token->type = kind;
            return node;
        }
        bool is_call = peek(0)->type == LPARENT && peek(0)->line == token->line;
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
        bool is_ref = peek(0)->type == REF && peek(1)->is_type;
        bool is_type = find_type_at() >= 0;
        bool cond3 = (is_type || is_ref) && peek(0)->line == token->line;
        if (cond3) {
            token->type = DECLARE;
            node->data_type = parse_type();
        }
        break;
    }
    case RETURN: {
        if (peek(0)->line == token->line)
            node->left = parse_expr(0);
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

Node *parse_expr(int min_op) {
    Node *left = parse_prime();
    while (true) {
        Token *prev = ura.tokens[ura.exe_pos - 1];
        bool cond0 = peek(0)->type == REF && peek(0)->line == prev->line;
        if (cond0)
            peek(0)->type = BAND;
        if (precedence[peek(0)->type] <= min_op)
            break;
        Node *node = new_node(next());
        node->left = left;
        bool is_index = node->token->type == LBRACK;
        if (is_index) {
            node->token->type = ACCESS;
            node->right = parse_expr(0);
            expect(RBRACK, "expected ']' after the index", "]");
        } else if (node->token->type == CAST) {
            node->right = parse_type();
            if (node->right == NULL)
                assert_error(node->token, "expected a type after 'as'", "x as i32");
        } else {
            node->right = parse_expr(precedence[node->token->type]);
        }
        bool is_dot = node->token->type == DOT;
        bool is_method = is_dot && node->right->token->type == FN_CALL;
        left = node;
        if (is_method) {
            left = node->right;
            left->token->is_method = true;
            Node *receiver = new_node(copy_token(node->token, ADDR));
            receiver->left = node->left;
            receiver->token->is_method = true;
            append(left->children, receiver);
            for (int i = left->children_count - 1; i > 0; i--)
                left->children[i] = left->children[i - 1];
            left->children[0] = receiver;
        }
    }
    return left;
}

void move_inits(Node *module, Node *init) {
    int count = 0;
    for (int i = 0; i < module->children_count; i++) {
        Node *child = module->children[i];
        if (child->token->type == MODULE)
            move_inits(child, init);
        if (child->token->type == ASSIGN) {
            append(init->children, child);
            child = child->left;
        }
        if (child->token->type == DECLARE)
            append(init->cleans, child);
        module->children[count++] = child;
    }
    module->children_count = count;
}

char *macro_text(Node *node) {
    Token *token = node->token;
    if (token->type == STRING_VALUE)
        return token->string;
    bool is_id = token->type == ID;
    bool cond0 = is_id && strcmp2(token->name, "os");
    if (cond0) {
#if defined(_WIN32)
        return "windows";
#elif defined(__APPLE__)
        return "macos";
#else
        return "linux";
#endif
    }
    bool cond1 = is_id && strcmp2(token->name, "arch");
    if (cond1) {
#if defined(__aarch64__) || defined(__arm64__)
        return "arm64";
#else
        return "x86_64";
#endif
    }
    return NULL;
}

bool macro_cond(Node *cond) {
    Token *token = cond->token;
    switch (token->type) { // clang-format off
    case AND_LIT: return macro_cond(cond->left) && macro_cond(cond->right);
    case OR_LIT: return macro_cond(cond->left) || macro_cond(cond->right);
    case NOT: return !macro_cond(cond->left);
    case INT: return !strcmp2(token->num, "0");
    case EQ: case NQ: {
        char *left = macro_text(cond->left);
        char *right = macro_text(cond->right);
        bool cond0 = left && right;
        if (cond0)
            return strcmp2(left, right) == (token->type == EQ);
        break;
    }
    case FN_CALL: {
        bool is_has = strcmp2(token->name, "has");
        bool has_name = cond->children_count == 1;
        if (has_name)
            has_name = cond->children[0]->token->type == STRING_VALUE;
        bool cond1 = is_has && has_name;
        if (cond1)
            return false;
        break;
    }
    default: break;
    } // clang-format on
    char *fix = "use @if os == \"linux\" and has(\"SDL2\"):";
    return assert_error(token, "@if checks os, arch and has(\"lib\")", fix);
}

void replace_tokens(int at, int end, Token **items, int count) {
    expand(Token *, tokens);
    zero_init(tokens);
    for (int i = 0; i < at; i++)
        append(tokens, ura.tokens[i]);
    for (int i = 0; i < count; i++)
        append(tokens, items[i]);
    for (int i = end; i < ura.tokens_count; i++)
        append(tokens, ura.tokens[i]);
    ura.tokens = tokens;
    ura.tokens_count = tokens_count;
    ura.tokens_size = tokens_size;
}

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

void parse_macro(int at) {
    Token **tokens = ura.tokens;
    Token *head = tokens[at];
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
        int e = s;
        while (true) {
            bool cond0 = tokens[e]->type != LAST && tokens[e]->space > head->space;
            if (!cond0) break;
            e++;
        }
        if (is_chosen) {
            body_s = s;
            body_e = e;
        }
        is_done = is_done || is_chosen;
        i = e;
        bool is_branch = includes(tokens[i]->type, MACRO_ELIF, MACRO_ELSE, NULL);
        bool cond1 = !is_branch || tokens[i]->space != head->space;
        if (cond1)
            break;
    }
    int size = body_e - body_s;
    for (int k = 0; k < size; k++)
        tokens[body_s + k]->space--;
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

void parse_from(int at) {
    Token *child = ura.tokens[at - 1];
    int end = find_dots(at);
    expand(Token *, parents);
    zero_init(parents);
    for (int i = at + 1; i < end; i++) {
        if (ura.tokens[i]->type == ID)
            append(parents, ura.tokens[i]);
    }
    replace_tokens(at, end, NULL, 0);

    int taken = 0;
    Token *child_head = ura.tokens[find_struct(child->name)];
    for (int i = 0; i < parents_count; i++) {
        char *name = parents[i]->name;
        int head = find_struct(name);
        if (!assert_parent(parents[i], child, head))
            continue;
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
            copy->is_inherited = true;
            bool is_name = src->type == ID && strcmp2(src->name, name);
            if (is_name)
                copy->name = child->name;
            append(items, copy);
        }
        int body = find_dots(find_struct(child->name)) + 1 + taken;
        replace_tokens(body, body, items, items_count);
        taken += items_count;
    }
}

bool is_overridden(Node *scope, int at) {
    Node *method = scope->children[at];
    bool cond0 = method->token->type != FN_DEC || !method->token->is_inherited;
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

void parse_template(int at) {
    ura.exe_pos = at;
    Token *token = next();
    Node *template = new_node(token);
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
        bool is_decl = includes(type, STRUCT, FN_DEC, PROTO, PUB, OPERATOR, NULL);
        bool cond0 = is_head && !is_decl;
        if (cond0)
            assert_error(curr, "expected struct or fn after template", NULL);
        append(template->children, new_node(curr));
    }
    append(ura.templates, template);
    replace_tokens(at, ura.exe_pos, NULL, 0);
}

Node *find_template(char *name) {
    for (int i = 0; i < ura.templates_count; i++) {
        Node *template = ura.templates[i];
        if (template->children_count == 0)
            continue;
        int space = template->children[0]->token->space;
        for (int j = 0; j + 1 < template->children_count; j++) {
            Token *head = template->children[j]->token;
            Token *declared = template->children[j + 1]->token;
            bool is_decl = includes(head->type, STRUCT, FN_DEC, NULL);
            bool cond0 = is_decl && head->space == space && declared->type == ID;
            bool cond1 = cond0 && strcmp2(declared->name, name);
            if (cond1)
                return template;
        }
    }
    return NULL;
}

void new_instance(Node *template, Node *args, char *suffix) {
    expand(Token *, items);
    zero_init(items);
    int space = template->children[0]->token->space;
    for (int i = 0; i < template->children_count; i++) {
        Token *src = template->children[i]->token;
        int k = -1;
        for (int j = 0; ; j++) {
            bool cond0 = src->type == ID && j < template->params_count;
            if (!cond0) break;
            if (strcmp2(template->params[j]->token->name, src->name))
                k = j;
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

void parse_instance(int at) {
    Token *name = ura.tokens[at];
    Node *template = find_template(name->name);
    Node *args = new_node(name);
    Node *arg = new_node(name);
    ura.exe_pos = at + 2;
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
    if (peek(0)->type == RSHIFT) {
        peek(0)->type = GT;
        peek(0)->s++;
    } else {
        expect(GT, fmt("expected '>' after the types of '%s'", name->name), ">");
    }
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
    bool is_new = true;
    for (int i = 0; i < ura.instances_count; i++)
        is_new = is_new && !strcmp2(ura.instances[i], use->name);
    replace_tokens(at, end, &use, 1);
    bool cond2 = !is_new || args->children_count < template->params_count;
    if (cond2)
        return;
    append(ura.instances, use->name);
    new_instance(template, args, suffix);
}

void find_instances(void) {
    int i = 0;
    while (i < ura.tokens_count) {
        Token *token = ura.tokens[i];
        Node *template = NULL;
        if (token->type == ID)
            template = find_template(token->name);
        bool is_use = template && ura.tokens[i + 1]->type == LT;
        if (is_use)
            parse_instance(i);
        bool cond0 = template && !is_use;
        if (cond0) {
            char *fix = fmt("use %s<T>, with the types it needs", token->name);
            assert_error(token, fmt("expected '<' after '%s'", token->name), fix);
        }
        i++;
    }
    ura.exe_pos = 0;
}

void ura_parse(void) {
    Token *root = new_token(SCOPE, 0, 0);
    root->name = "ura-scope";
    ura.tree = new_node(root);
    find_tokens(MACRO_IF, parse_macro);
    find_tokens(TEMPLATE, parse_template);
    find_instances();
    find_types();
    find_tokens(FROM, parse_from);
    Token *top_return = NULL;
    while (peek(0)->type != LAST) {
        if (peek(0)->type == LINK) {
            next();
            next();
            continue;
        }
        int first = ura.exe_pos;
        Node *child = parse_expr(0);
        append(ura.tree->children, child);
        Type type = child->token->type;
        bool is_def = includes(type, FN_DEC, PROTO, STRUCT, ENUM, MODULE, NULL);
        for (int i = first; ; i++) {
            bool cond0 = !is_def && i < ura.exe_pos;
            if (!cond0) break;
            if (ura.tokens[i]->type == RETURN)
                top_return = ura.tokens[i];
        }
    }

    Node *entry = find_child(ura.tree, FN_DEC, "main");
    bool ok = entry == NULL || top_return == NULL || ucg.errors_count;
    char *fix = "top-level code returns only in a file without main";
    assert_true(ok, top_return, "'return' outside of a function", fix);
    Token *main_token = copy_token(NULL, FN_DEC);
    main_token->name = "main";
    main_token->file = ura.file;
    main_token->line = 1;
    Node *init = new_node(main_token);
    init->ret_type = new_type(INT, 32, false);
    int count = 0;
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *child = ura.tree->children[i];
        Node *decl = child;
        if (child->token->type == ASSIGN)
            decl = child->left;
        Type type = child->token->type;
        bool is_def = includes(type, FN_DEC, PROTO, STRUCT, ENUM, MODULE, NULL);
        if (is_def)
            ura.tree->children[count++] = child;
        else
            append(init->children, child);
        if (type == MODULE)
            move_inits(child, init);
        bool cond1 = !is_def && decl->token->type == DECLARE;
        if (cond1)
            ura.tree->children[count++] = decl;
    }
    ura.tree->children_count = count;
    bool cond2 = entry == NULL && init->children_count;
    if (cond2) {
        append(ura.tree->children, init);
        return;
    }
    if (entry == NULL)
        return;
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
    token->is_type = true;
    token->is_uint = is_uint;
    return new_node(token);
}

Node *bool_type(void) {
    return new_type(INT, 1, true);
}

bool same_type(Node *left, Node *right) {
    bool cond0 = left == NULL || right == NULL;
    if (cond0)
        return true;
    Token *first = left->token;
    Token *second = right->token;
    bool is_array = first->type == ARRAY && second->type == ARRAY;
    bool is_ref = first->type == REF && second->type == REF;
    bool is_decl = includes(first->type, STRUCT, ENUM, NULL);
    bool is_named = is_decl && first->type == second->type;
    bool cond1 = is_array || is_ref;
    if (cond1)
        return same_type(left->data_type, right->data_type);
    if (is_named) {
        bool same_node = left->declared == right->declared;
        bool same_name = strcmp2(first->name, second->name);
        return same_node && same_name;
    }
    bool is_same = first->type == second->type;
    bool is_bits = first->bits == second->bits;
    bool is_sign = first->is_uint == second->is_uint;
    return is_same && is_bits && is_sign;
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

Node *capture(int at, Node *found) {
    bool is_global = ura.scopes[at]->token->type == MODULE;
    if (is_global)
        return found;
    for (int i = ura.scopes_count - 1; i > at; i--) {
        Node *fn = ura.scopes[i];
        if (fn->token->type != FN_DEC)
            continue;
        bool is_new = true;
        for (int j = 0; j < fn->captures_count; j++)
            is_new = is_new && fn->captures[j] != found;
        if (is_new)
            append(fn->captures, found);
    }
    return found;
}

Node *find_declare(char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        if (scope->token->type == STRUCT)
            continue;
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
            bool cond0 = is_same && strcmp2(child->token->name, name);
            if (cond0)
                return capture(i, child);
        }
    }
    return find_child(ura.tree, DECLARE, name);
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

bool fits_types(Node *fn, Node **args, int count, bool is_op) {
    int expected = fn->params_count;
    bool cond0 = fn->token->is_varg && count >= expected;
    bool ok = is_op || cond0 || expected == count;
    for (int j = 0; ; j++) {
        bool cond1 = ok && j < expected && j < count;
        if (!cond1) break;
        Node *found = args[j]->value_type;
        Node *type = fn->params[j]->data_type;
        bool is_ref = type && type->token->type == REF;
        bool takes_ref = is_op && is_ref && found && found->token->type != REF;
        bool is_child = fits_child(type, found, is_op);
        if (takes_ref)
            type = type->data_type;
        bool cond2 = fits_literal(args[j], type) || same_type(found, type);
        ok = cond2 || is_child || can_widen(found, type);
    }
    return ok;
}

Node *find_fn(Node *scope, Type symbol, char *name, Node **args, int count) {
    bool is_op = name == NULL;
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
            bool cond0 = is_fn && !is_op;
            bool cond1 = cond0 && strcmp2(fn->token->name, name);
            bool cond2 = kind == FN_DEC && fn->token->op == symbol;
            bool cond3 = cond2 && fn->params_count == size;
            bool cond4 = cond1 || (is_op && cond3);
            if (!cond4)
                continue;
            if (named == NULL)
                named = fn;
            bool is_in = symbol == IN;
            bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
            bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
            bool has_refs = !is_in || (is_ref1 && is_ref2);
            bool cond5 = has_refs && fits_types(fn, args, count, is_op);
            if (cond5)
                return fn;
        }
    }
    if (is_op)
        return NULL;
    return named;
}

Node *find_owner(Node *call) {
    Token *token = call->token;
    for (int i = ura.scopes_count - 1; ; i--) {
        bool cond0 = i >= 0 && !token->is_method;
        if (!cond0) break;
        Node *scope = ura.scopes[i];
        bool is_local = scope->token->type != STRUCT;
        Node **args = call->children;
        int count = call->children_count;
        bool cond1 = is_local && find_fn(scope, NONE, token->name, args, count);
        if (cond1)
            return scope;
    }
    if (!token->is_method)
        return ura.tree;
    if (!assert_receiver(call))
        return NULL;
    return call->children[0]->value_type->data_type->declared;
}

Node *find_named(Type type, char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *found = find_child(ura.scopes[i], type, name);
        if (found)
            return found;
    }
    return find_child(ura.tree, type, name);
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
    if (token->type != STRUCT)
        return;
    type->declared = find_named(STRUCT, token->name);
    Node *en = NULL;
    bool cond0 = type->declared == NULL && type->children_count == 0;
    if (cond0)
        en = find_named(ENUM, token->name);
    if (en) {
        token->type = ENUM;
        token->bits = 32;
        type->declared = en;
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
        if (module)
            type->declared = find_child(module, STRUCT, token->name);
    }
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
            child->token->index = count++;
            ura_analyze(child);
            break;
        }
        case STRUCT: case MODULE: analyze_scope(child); break;
        case FN_DEC: analyze_fn(child); break;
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
    bool is_literal = is_number && !value->token->is_type;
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

void set_literal_type(Node *literal, Node *type) {
    bool is_array = literal->token->type == ARRAY_VALUE;
    bool cond0 = is_array && type && type->token->type == ARRAY;
    if (cond0) {
        for (int i = 0; i < literal->children_count; i++)
            set_literal_type(literal->children[i], type->data_type);
        literal->value_type = type;
        return;
    }
    if (fits_literal(literal, type))
        literal->value_type = type;
}

bool can_widen(Node *from, Node *to) {
    bool is_int = from->token->type == INT && to->token->type == INT;
    bool is_bool = from->token->bits == 1;
    bool is_wider = !is_bool && to->token->bits > from->token->bits;
    bool is_safe = from->token->is_uint == to->token->is_uint || from->token->is_uint;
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

bool analyze_operands(Node *node) {
    ura_analyze(node->left);
    ura_analyze(node->right);
    if (!assert_value(node->right, node->token))
        return false;
    Node *type = node->left->value_type;
    bool cond0 = type && type->token->type == STRUCT;
    if (cond0) {
        analyze_operator(node);
        return false;
    }
    set_literal_type(node->right, node->left->value_type);
    set_literal_type(node->left, node->right->value_type);
    node->left = widen(node->left, node->right->value_type);
    node->right = widen(node->right, node->left->value_type);
    return true;
}

void convert_args(Node *node) {
    for (int i = 0; i < node->children_count; i++) {
        Node *arg = node->children[i];
        if (i >= node->declared->params_count) {
            node->children[i] = cast_vararg(arg);
            continue;
        }
        Node *type = node->declared->params[i]->data_type;
        arg = analyze_copy(arg, type, false);
        set_literal_type(arg, type);
        arg = widen(arg, type);
        if (fits_child(type, arg->value_type, false))
            arg = new_cast(arg, type);
        node->children[i] = arg;
    }
}

Node *analyze_copy(Node *value, Node *type, bool is_return) {
    Node *from = value->value_type;
    bool is_struct = type && from && type->token->type == STRUCT;
    if (!is_struct)
        return value;
    bool is_same = same_type(type, from);
    bool is_local = value->token->type == ID && !has_ref_type(value);
    bool is_variable = includes(value->token->type, ID, DOT, ACCESS, NULL);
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
        if (token->bits == 80)
            return "%Lf";
        return NULL;
    }
    bool cond0 = token->type != INT || token->bits > 64;
    if (cond0)
        return NULL;
    if (token->bits == 1)
        return "%s";
    if (token->is_char)
        return "%c";
    if (token->bits > 32)
        return token->is_uint ? "%llu" : "%lld";
    return token->is_uint ? "%u" : "%d";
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
        bool cond0 = value->value_type && format_of(value->value_type) == NULL;
        if (!cond0) break;
        Node *type = value->value_type;
        Node *fn = find_fn(NULL, FORMAT, NULL, &value, 1);
        bool is_again = false;
        for (Node *at = value; at != first; at = at->children[0]->left)
            is_again = is_again || at->declared == fn;
        bool is_ref = fn && fn->params[0]->data_type->token->type == REF;
        char *msg = fmt("'%T' has no operator '$'", type);
        char *fix = fmt("add it, like: operator $ (value &%T) i8[]:", type);
        if (is_again) {
            msg = fmt("operator $ of '%T' comes back to itself", type);
            fix = "make one of them return something else";
        }
        bool ok = is_ref && fn->ret_type && !is_again;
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
        if (attr->token->type != DECLARE)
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
        if (value->value_type->token->bits != 1)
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

void analyze_call(Node *node, Node *scope) {
    for (int i = 0; i < node->children_count; i++)
        ura_analyze(node->children[i]);
    Node *owner = scope;
    if (owner == NULL)
        owner = find_owner(node);
    char *name = node->token->name;
    Node **args = node->children;
    if (owner)
        node->declared = find_fn(owner, NONE, name, args, node->children_count);
    bool ok = owner && assert_call(node, scope);
    if (ok)
        convert_args(node);
    if (ok)
        node->value_type = node->declared->ret_type;
}

void ura_analyze(Node *node) {
    // clang-format off
    switch (node->token->type) {
    case SCOPE: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type == DECLARE)
                ura_analyze(child);
            if (includes(child->token->type, STRUCT, MODULE, NULL))
                analyze_scope(child);
            if (includes(child->token->type, FN_DEC, PROTO, NULL))
                analyze_fn(child);
        }
        for (int i = 0; i < node->children_count; i++) {
            if (node->children[i]->token->type != DECLARE)
                ura_analyze(node->children[i]);
        }
        break;
    }
    case STRUCT: case MODULE: {
        analyze_scope(node);
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (includes(child->token->type, FN_DEC, STRUCT, MODULE, NULL))
                ura_analyze(child);
        }
        exit_scope();
        break;
    }
    case FN_DEC: case PROTO: {
        enter_scope(node);
        for (int i = 0; i < node->params_count; i++)
            node->params[i]->value_type = node->params[i]->data_type;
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
    case RETURN: {
        Node *fn = find_scope(FN_DEC);
        if (node->left) {
            ura_analyze(node->left);
            node->left = analyze_copy(node->left, fn->ret_type, true);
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
        node->declared = find_declare(node->token->name);
        if (!assert_name(node))
            break;
        Node *type = node->declared->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        node->value_type = type;
        break;
    }
    case DOT: {
        ura_analyze(node->left);
        bool cond0 = !assert_struct(node) || !assert_member(node);
        if (cond0)
            break;
        Node *decl = node->left->value_type->declared;
        Node *attr = find_child(decl, DECLARE, node->right->token->name);
        if (!assert_attr(node, attr))
            break;
        node->token->index = attr->token->index;
        node->value_type = attr->data_type;
        break;
    }
    case DOUBLE_DOTS: {
        Token *left = node->left->token;
        Node *en = NULL;
        if (left->type == ID)
            en = find_named(ENUM, left->name);
        if (en) {
            Token *name = node->right->token;
            Node *variant = find_child(en, ID, name->name);
            char *kind = fmt("enum '%s' has no variant", left->name);
            char *fix = fmt("enum %s: %s", left->name, name->name);
            if (assert_found(name, variant, kind, fix)) {
                Token *value = copy_token(name, INT);
                value->name = NULL;
                value->is_type = false;
                value->bits = 32;
                value->num = fmt("%d", variant->token->index);
                Node *type = new_type(ENUM, 32, false);
                type->token->name = left->name;
                type->declared = en;
                Node *literal = new_node(value);
                literal->value_type = type;
                node[0] = literal[0];
            }
            break;
        }
        Node *member = node->right;
        Node *owner = NULL;
        if (left->type == ID)
            owner = find_named(STRUCT, left->name);
        bool cond1 = owner && member->token->type != FN_CALL;
        if (cond1) {
            char *fix = fmt("call a pub fn, like: %s::create()", left->name);
            char *msg = fmt("expected a call after '%s::'", left->name);
            assert_error(member->token, msg, fix);
            break;
        }
        Node *scope = owner;
        if (owner == NULL)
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
        ura_analyze(node->left);
        ura_analyze(node->right);
        Node *type = node->left->value_type;
        Node *index = node->right->value_type;
        bool is_struct = type && type->token->type == STRUCT;
        bool cond4 = !is_struct || index == NULL;
        if (cond4) {
            if (assert_access(node))
                node->value_type = node->left->value_type->data_type;
            break;
        }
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
        break;
    }
    case ADDR: {
        ura_analyze(node->left);
        if (!assert_address(node))
            break;
        Node *ref = new_type(REF, 0, false);
        ref->data_type = node->left->value_type;
        node->value_type = ref;
        break;
    }
    case LINE_NUMBER: case FILE_NAME: case FN_NAME: {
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
    case INT: {
        Token *token = node->token;
        node->value_type = new_type(INT, token->bits, token->is_uint);
        node->value_type->token->is_char = token->is_char;
        break;
    }
    case FLOAT: node->value_type = new_type(FLOAT, node->token->bits, false); break;
    case STRING_VALUE: {
        Node *array = new_type(ARRAY, 0, false);
        array->data_type = new_type(INT, 8, false);
        node->value_type = array;
        break;
    }
    case ARRAY_VALUE: {
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        Node *array = new_type(ARRAY, 0, false);
        if (node->children_count)
            array->data_type = node->children[0]->value_type;
        node->value_type = array;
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
    case AND_LIT: case OR_LIT: {
        ura_analyze(node->left);
        ura_analyze(node->right);
        node->value_type = bool_type();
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
        if (same_type(node->left->value_type, bool_type()))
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
    case CAST: {
        ura_analyze(node->left);
        analyze_type(node->right);
        node->value_type = node->right;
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
        ura_analyze(node->left);
        ura_analyze(node->right);
        bool cond5 = !assert_target(node) || !assert_value(node->right, node->token);
        if (cond5)
            break;
        Node *want = node->left->value_type;
        bool is_struct = want && want->token->type == STRUCT;
        bool cond6 = is_struct && base_op[node->token->type];
        if (cond6) {
            analyze_operator(node);
            break;
        }
        if (node->token->type == ASSIGN)
            node->right = analyze_copy(node->right, want, false);
        bool is_id = node->left->token->type == ID && node->left->declared;
        bool cond7 = is_id && node->token->type == ASSIGN && node->right->value_type;
        bool cond8 = cond7 && node->right->value_type->token->type == REF;
        bool cond9 = cond8 && node->left->declared->value_type->token->type == REF;
        if (cond9) {
            node->token->is_rebind = true;
            want = node->left->declared->value_type;
        }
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
        bool cond10 = node->token->is_value && assert_value_if(node);
        if (cond10)
            node->value_type = branch_value(node)->value_type;
        break;
    }
    case FOR: {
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
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *branch = node->children[i];
            for (int j = 0; j < branch->params_count; j++) {
                Node *value = branch->params[j];
                ura_analyze(value);
                if (!ok)
                    continue;
                set_literal_type(value, subject);
                branch->params[j] = widen(value, subject);
            }
            enter_scope(branch);
            for (int j = 0; j < branch->children_count; j++)
                ura_analyze(branch->children[j]);
            exit_scope();
        }
        exit_scope();
        break;
    }
    case CASE: case DEFAULT: {
        Token *token = node->token;
        char *word = "case";
        if (token->type == DEFAULT)
            word = "default";
        char *fix = "put it inside a match, like: match a:";
        assert_error(token, fmt("'%s' without a matching 'match'", word), fix);
        break;
    }
    case BRK: case CNT: {
        for (int i = ura.scopes_count - 1; ; i--) {
            bool cond11 = i >= 0 && !node->declared;
            if (!cond11) break;
            Type type = ura.scopes[i]->token->type;
            bool is_match = type == MATCH && node->token->type == BRK;
            bool cond12 = includes(type, LOOP, FOR, NULL) || is_match;
            if (cond12)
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
        char *path = fmt("%s.", node->token->name);
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            Type type = child->token->type;
            bool is_named = includes(type, FN_DEC, DECLARE, MODULE, NULL);
            if (is_named)
                child->token->name = fmt("%s%s", path, child->token->name);
            if (type == MODULE)
                ura_normalize(child);
            else
                append(ura.tree->children, child);
        }
        break;
    }
    case STRUCT: {
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        break;
    }
    case ASSIGN: case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN: case DIV_ASSIGN:
    case MOD_ASSIGN: case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN:
    case ADD: case SUB: case MUL: case DIV: case MOD: case BAND: case BOR: case BXOR:
    case LSHIFT: case RSHIFT: case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND_LIT: case OR_LIT: {
        ura_normalize(node->left);
        ura_normalize(node->right);
        break;
    }
    case NOT: case NEG: case BNOT: case CAST: ura_normalize(node->left); break;
    case ACCESS: {
        ura_normalize(node->left);
        if (node->right)
            ura_normalize(node->right);
        break;
    }
    case ADDR: case DOT: {
        for (int i = ura.holds_count - 1; i >= 0; i--) {
            bool cond0 = ura.holds[i]->token->type == HOLD;
            bool cond1 = cond0 && ura.holds[i]->children[0] == node->left;
            if (cond1)
                node->left = ura.holds[i];
        }
        ura_normalize(node->left);
        Type left = node->left->token->type;
        bool is_addr = includes(left, ID, DOT, ACCESS, HOLD, NULL);
        if (!is_addr)
            node->left = new_hold(node->left);
        break;
    }
    case ID: {
        Node *fn = find_scope(FN_DEC);
        if (fn == NULL)
            break;
        int hidden = fn->params_count - fn->captures_count;
        for (int i = 0; i < fn->captures_count; i++) {
            if (fn->captures[i] == node->declared)
                node->declared = fn->params[hidden + i];
        }
        break;
    }
    case FN_CALL: case FORMAT: case ARRAY_VALUE: case COPY: case CLEAN: {
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        if (kind == FORMAT)
            append(ura.holds, node);
        Node *callee = NULL;
        if (kind == FN_CALL)
            callee = node->declared;
        int captured = 0;
        if (callee)
            captured = callee->captures_count;
        for (int i = 0; i < captured; i++) {
            Node *decl = callee->captures[i];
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
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        exit_scope();
        break;
    }
    case RETURN: case BRK: case CNT: {
        is_exit = true;
        until = node->declared;
        if (kind == RETURN) {
            until = find_scope(FN_DEC);
            if (node->left)
                ura_normalize(node->left);
            for (int i = ura.holds_count - 1; i >= 0; i--) {
                Node *clean = new_clean(ura.holds[i]);
                if (clean == NULL)
					continue;
				append(node->children, clean);
            }
        }
        bool cond2 = kind == RETURN && node->left && node->left->token->type == ID;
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
        int captured = 0;
        if (kind == FN_DEC)
            captured = node->captures_count;
        for (int i = 0; i < captured; i++) {
            Node *decl = node->captures[i];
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
            if (includes(child->token->type, FN_DEC, PROTO, NULL)) {
                Node *outer = find_scope(FN_DEC);
                char *name = fmt("%s.%s", outer->token->name, child->token->name);
                if (child->token->type == FN_DEC)
                    child->token->name = name;
                append(ura.tree->children, child);
                for (int k = i; k + 1 < node->children_count; k++)
                    node->children[k] = node->children[k + 1];
                node->children_count--;
                i--;
                continue;
            }
            ura_normalize(child);
            bool is_call = child->token->type == FN_CALL && child->value_type;
            bool cond6 = is_call && needs_clean(child->value_type);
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
    return new;
}

Ucg *ucg_inst(Type type, char *name, Ucg *left, Ucg *right) {
    Ucg *new = ucg_new(type);
    new->name = name;
    new->left = left;
    new->right = right;
    bool is_call = type == FN_CALL && left->ret->type != VOID;
    bool is_math = ucg_ops[type] != NULL;
    bool cond0 = is_call || is_math;
    bool cond1 = includes(type, DREF, DOT, ACCESS, ADDR, ARRAY_VALUE, FORMAT, NULL);
    bool cond2 = includes(type, SIZEOF, CAST, NULL);
    bool cond3 = cond0 || cond1 || cond2;
    if (cond3)
        new->inst_index = ucg.numbers++;
    append(ucg.insts, new);
    return new;
}

// one builder for a op b and a op= b
Ucg *ucg_op(Type type, Ucg *left, Ucg *right, bool is_uint) {
    if (base_op[type]) {
        Ucg *value = ucg_inst(DREF, NULL, left, NULL);
        right = ucg_op(base_op[type], value, right, is_uint);
        type = ASSIGN;
    }
    Ucg *new = ucg_inst(type, NULL, left, right);
    new->is_uint = is_uint;
    return new;
}

Ucg *codegen_type_of(Node *type) {
    if (type == NULL)
        return ucg_new(VOID);
    if (type->token->type == STRUCT) {
        Node *decl = type->declared;
        if (decl->token->ucg == NULL)
            codegen_struct(decl);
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
    Type kind = INT;
    if (type->token->type == FLOAT)
        kind = FLOAT;
    Ucg *new = ucg_new(kind);
    new->bits = type->token->bits;
    new->is_uint = type->token->is_uint;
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
        if (child->token->type == DECLARE) {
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
    fn->is_varg = node->token->is_varg;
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
    return id->declared->value_type->token->type == REF;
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
        Ucg *base = codegen_dest(left->left);
        Node *i32 = new_type(INT, 32, false);
        Ucg *index = codegen_value(i32, fmt("%d", left->token->index));
        return ucg_inst(DOT, "attr", base, index);
    }
    case ACCESS: {
        ura_codegen(left->left);
        if (left->right == NULL)
            return left->left->token->ucg;
        ura_codegen(left->right);
        Ucg *array = left->left->token->ucg;
        return ucg_inst(ACCESS, "access", array, left->right->token->ucg);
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
        bool is_clean = fn->token->type == FN_DEC && fn->token->op == CLEAN;
        bool cond0 = !is_clean || fn->params_count != 1;
        if (cond0)
            continue;
        if (fn->params[0]->data_type->data_type->declared == owner)
            return fn;
    }
    return NULL;
}

bool needs_clean(Node *type) {
    if (type->token->type != STRUCT)
        return false;
    for (Node *up = type->declared; up; up = find_parent(up)) {
        if (find_clean(up))
            return true;
    }
    for (int i = 0; i < type->declared->children_count; i++) {
        Node *attr = type->declared->children[i];
        bool cond0 = attr->token->type == DECLARE && needs_clean(attr->data_type);
        if (cond0)
            return true;
    }
    return false;
}

void codegen_clean(Ucg *target, Node *type) {
    if (type->token->type == ARRAY) {
        ucg_inst(FREE, NULL, target, NULL);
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
    }
    Node *owner = type->declared;
    for (int i = owner->children_count - 1; i >= 0; i--) {
        Node *attr = owner->children[i];
        bool cond0 = attr->token->type != DECLARE || !needs_clean(attr->data_type);
        if (cond0)
            continue;
        Node *i32 = new_type(INT, 32, false);
        Ucg *index = codegen_value(i32, fmt("%d", attr->token->index));
        codegen_clean(ucg_inst(DOT, "attr", target, index), attr->data_type);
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
    }
    exit_scope();
}

Ucg *ucg_bloc(Type type, Ucg *base) {
    Ucg *new = ucg_new(type);
    new->base = base ? base : new;
    append(ucg.insts, new);
    return new;
}

void ura_codegen(Node *node) {
    // clang-format off
    switch (node->token->type) {
    case SCOPE: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool cond0 = child->token->type == STRUCT && child->token->ucg == NULL;
            if (cond0)
                codegen_struct(child);
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool is_fn = includes(child->token->type, FN_DEC, PROTO, NULL);
            if (is_fn)
                child->token->ucg = codegen_decl(child);
            if (child->token->type == DECLARE) {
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
            if (ucg.fn_depth) {
                append(ucg.pending, child);
            } else {
                ura_codegen(child);
            }
        }
        break;
    }
    case PROTO: append(ucg.insts, node->token->ucg); break;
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
        Ucg *call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        for (int i = 0; i < node->children_count; i++)
            append(call->args, node->children[i]->token->ucg);
        node->token->ucg = call;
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
        ucg_inst(RETURN, NULL, value, NULL);
        break;
    }
    case DECLARE: {
        if (node->token->ucg)
            break;
        Ucg *type = codegen_type_of(node->data_type);
        node->token->ucg = ucg_inst(VAR, node->token->name, type, NULL);
        break;
    }
    case ID: {
        Ucg *value = ucg_inst(DREF, NULL, node->declared->token->ucg, NULL);
        if (has_ref_type(node))
            value = ucg_inst(DREF, NULL, value, NULL);
        node->token->ucg = value;
        break;
    }
    case ACCESS: case DOT: {
        node->token->ucg = ucg_inst(DREF, NULL, codegen_dest(node), NULL);
        break;
    }
    case ADDR: {
        Ucg *dest = codegen_dest(node->left);
        node->token->ucg = ucg_inst(ADDR, NULL, dest, NULL);
        break;
    }
    case INT: case FLOAT: {
        node->token->ucg = codegen_value(node->value_type, node->token->num);
        break;
    }
    case STRING_VALUE: {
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
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg *item = codegen_type_of(node->value_type->data_type);
        Ucg *array = ucg_inst(ARRAY_VALUE, NULL, item, NULL);
        for (int i = 0; i < node->children_count; i++)
            append(array->items, node->children[i]->token->ucg);
        node->token->ucg = array;
        break;
    }
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT:
    case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND_LIT: case OR_LIT: {
        ura_codegen(node->left);
        ura_codegen(node->right);
        Ucg *left = node->left->token->ucg;
        Ucg *right = node->right->token->ucg;
        bool is_uint = node->left->value_type->token->is_uint;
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
    case FORMAT: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg *text = ucg_inst(FORMAT, NULL, NULL, NULL);
        text->value = node->token->string;
        for (int i = 0; i < node->children_count; i++)
            append(text->args, node->children[i]->token->ucg);
        node->token->ucg = text;
        break;
    }
    case CAST: {
        ura_codegen(node->left);
        Ucg *to = codegen_type_of(node->value_type);
        Ucg *cast = ucg_inst(CAST, NULL, node->left->token->ucg, to);
        cast->is_uint = node->left->value_type->token->is_uint;
        node->token->ucg = cast;
        break;
    }
    case ASSIGN: {
        Ucg *dest = NULL;
        if (node->token->is_rebind)
            dest = node->left->declared->token->ucg;
        else
            dest = codegen_dest(node->left);
        if (node->left->token->type == DECLARE)
            dest->is_set = true;
        ura_codegen(node->right);
        bool is_first = node->left->token->type == DECLARE || node->token->is_rebind;
        bool cond2 = !is_first && needs_clean(node->left->value_type);
        if (cond2)
            codegen_clean(dest, node->left->value_type);
        ucg_inst(ASSIGN, NULL, dest, node->right->token->ucg);
        break;
    }
    case ADD_ASSIGN: case SUB_ASSIGN:
    case MUL_ASSIGN: case DIV_ASSIGN: case MOD_ASSIGN:
    case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN: {
        Ucg *dest = codegen_dest(node->left);
        ura_codegen(node->right);
        bool is_uint = node->left->value_type->token->is_uint;
        ucg_op(node->token->type, dest, node->right->token->ucg, is_uint);
        break;
    }
    case IF: {
        Ucg *result = NULL;
        if (node->token->is_value) {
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
            codegen_body(branch, 0);
            if (result)
                ucg_inst(ASSIGN, NULL, result, branch_value(branch)->token->ucg);
        }
        ucg_bloc(ENDIF, head);
        if (result)
            node->token->ucg = ucg_inst(DREF, NULL, result, NULL);
        break;
    }
    case CLEAN: {
        Node *var = node->declared;
        if (var) {
            codegen_clean(var->token->ucg, var->value_type);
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
        ura_codegen(node->left);
        Ucg *subject = node->left->token->ucg;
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
                ura_codegen(branch->params[j]);
                Ucg *value = branch->params[j]->token->ucg;
                Ucg *same = ucg_inst(EQ, NULL, subject, value);
                if (cond == NULL)
                    cond = same;
                else
                    cond = ucg_inst(OR_LIT, NULL, cond, same);
            }
            if (is_case) {
                then = ucg_bloc(THEN, head);
                then->cond = cond;
            }
            codegen_body(branch, 0);
        }
        exit_scope();
        ucg_bloc(ENDIF, head);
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
        ura_codegen(node->children[0]);
        Ucg *copied = ucg_inst(VAR, "copy", codegen_type_of(node->value_type), NULL);
        Ucg *self = ucg_inst(ADDR, NULL, copied, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        append(call->args, self);
        append(call->args, node->children[0]->token->ucg);
        node->token->ucg = ucg_inst(DREF, NULL, copied, NULL);
        break;
    }
    case FOR: {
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
        ucg_bloc(node->token->type, node->declared->token->ucg);
        break;
    }
    default: break;
    }
    // clang-format on
}

// LLVM
TypeRef llvm_type(Ucg *type) {
    Context ctx = ucg.ctx;
    // clang-format off
    switch (type->type) {
    case VOID:  return LLVMVoidTypeInContext(ctx);
    case ARRAY: return LLVMPointerType(llvm_type(type->item_type), 0);
    case REF:   return LLVMPointerType(llvm_type(type->to_ref), 0);
    case STRUCT: {
        if (type->lltype == NULL)
            type->lltype = LLVMStructCreateNamed(ctx, type->name);
        return type->lltype;
    }
    case FLOAT: {
        if (type->bits == 16) return LLVMHalfTypeInContext(ctx);
        if (type->bits == 32) return LLVMFloatTypeInContext(ctx);
        if (type->bits == 64) return LLVMDoubleTypeInContext(ctx);
        if (type->bits == 80) return LLVMX86FP80TypeInContext(ctx);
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

void llvm_op(Ucg *inst) {
    // clang-format off
    OpCode opcodes[LAST + 1] = {
        [ADD] = LLVMAdd,     [SUB] = LLVMSub,    [MUL] = LLVMMul,
        [DIV] = LLVMSDiv,    [MOD] = LLVMSRem,
        [AND_LIT] = LLVMAnd, [OR_LIT] = LLVMOr,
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
    if (inst->is_uint) {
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

void llvm_cast(Ucg *inst) {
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
    bool from_uint = bits == 1 || inst->is_uint;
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
        OpCode op = to->is_uint ? LLVMFPToUI : LLVMFPToSI;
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

    char *triple = LLVMGetDefaultTargetTriple();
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
    CodeGenOptLevel level = LLVMCodeGenLevelDefault;
    RelocMode reloc = LLVMRelocPIC;
    CodeModel model = LLVMCodeModelDefault;
    ucg.machine = LLVMCreateTargetMachine(target, triple, "", "", level, reloc, model);

    TargetData layout = LLVMCreateTargetDataLayout(ucg.machine);
    LLVMSetTarget(ucg.module, triple);
    LLVMSetModuleDataLayout(ucg.module, layout);
    LLVMDisposeTargetData(layout);
    LLVMDisposeMessage(triple);
}

void llvm_finish(void) {
    if (ucg.ctx == NULL)
        return;
    LLVMDisposeBuilder(ucg.builder);
    LLVMDisposeModule(ucg.module);
    LLVMDisposeTargetMachine(ucg.machine);
    LLVMContextDispose(ucg.ctx);
}

void llvm_leave(Bloc to) {
    Builder lmb = ucg.builder;
    Bloc at = LLVMGetInsertBlock(lmb);
    if (LLVMGetBasicBlockTerminator(at) == NULL)
        LLVMBuildBr(lmb, to);
}

Value llvm_extern(char *name, TypeRef type) {
    Value fn = LLVMGetNamedFunction(ucg.module, name);
    if (fn == NULL)
        fn = LLVMAddFunction(ucg.module, name, type);
    return LLVMConstBitCast(fn, LLVMPointerType(type, 0));
}

void llvm_format(Ucg *inst) {
    Builder lmb = ucg.builder;
    TypeRef i32 = LLVMInt32TypeInContext(ucg.ctx);
    TypeRef i64 = LLVMInt64TypeInContext(ucg.ctx);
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
    args[1] = LLVMBuildSExt(lmb, size, i64, "");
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

void llvm_compile(void) {
    Module mod = ucg.module;
    Context ctx = ucg.ctx;
    Builder lmb = ucg.builder;

    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *fn = ucg.insts[i];
        bool cond0 = includes(fn->type, FN_DEC, PROTO, NULL);
        if (!cond0)
            continue;
        int count = fn->params_count;
        TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
        for (int j = 0; j < count; j++)
            types[j] = llvm_type(fn->params[j]->data_type);
        fn->lltype = LLVMFunctionType(llvm_type(fn->ret), types, count, fn->is_varg);
        fn->elem = LLVMAddFunction(mod, fn->name, fn->lltype);
    }

    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        // clang-format off
        switch (inst->type) {
        case STRUCT: {
            int count = inst->attrs_count;
            TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
            for (int j = 0; j < count; j++)
                types[j] = llvm_type(inst->attrs[j]->data_type);
            LLVMStructSetBody(llvm_type(inst), types, count, 0);
            break;
        }
        case FN_DEC: {
            Bloc entry = LLVMAppendBasicBlockInContext(ctx, inst->elem, "entry");
            LLVMPositionBuilderAtEnd(lmb, entry);
            for (int j = 0; j < inst->params_count; j++) {
                Ucg *param = inst->params[j];
                TypeRef type = llvm_type(param->data_type);
                param->elem = LLVMBuildAlloca(lmb, type, param->name);
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, j), param->elem);
            }
            break;
        }
        case FN_CALL: {
            Ucg *fn = inst->to_call;
            int count = inst->args_count;
            Value *args = arena_alloc(count + 1, sizeof(Value));
            for (int j = 0; j < count; j++)
                args[j] = llvm_value(inst->args[j]);
            inst->elem = LLVMBuildCall2(lmb, fn->lltype, fn->elem, args, count, "");
            break;
        }
        case RETURN: {
            if (inst->to_ret)
                LLVMBuildRet(lmb, llvm_value(inst->to_ret));
            else
                LLVMBuildRetVoid(lmb);
            break;
        }
        case GLOBAL: {
            TypeRef type = llvm_type(inst->data_type);
            inst->elem = LLVMAddGlobal(mod, type, inst->name);
            LLVMSetInitializer(inst->elem, LLVMConstNull(type));
            break;
        }
        case VAR: {
            TypeRef type = llvm_type(inst->data_type);
            inst->elem = LLVMBuildAlloca(lmb, type, inst->name);
            if (!inst->is_set)
                LLVMBuildStore(lmb, LLVMConstNull(type), inst->elem);
            break;
        }
        case DREF: {
            Ucg *var = inst->to_dref;
            TypeRef type = LLVMGetElementType(LLVMTypeOf(var->elem));
            inst->name = "";
            if (var->name)
                inst->name = var->name;
            inst->elem = LLVMBuildLoad2(lmb, type, var->elem, inst->name);
            break;
        }
        case DOT: {
            Value base = llvm_value(inst->left);
            TypeRef type = LLVMGetElementType(LLVMTypeOf(base));
            Value zero = LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0);
            Value path[2] = { zero, llvm_value(inst->right) };
            inst->elem = LLVMBuildInBoundsGEP2(lmb, type, base, path, 2, inst->name);
            break;
        }
        case ACCESS: {
            Value base = llvm_value(inst->left);
            Value at = llvm_value(inst->right);
            TypeRef item = LLVMGetElementType(LLVMTypeOf(base));
            inst->elem = LLVMBuildInBoundsGEP2(lmb, item, base, &at, 1, inst->name);
            break;
        }
        case ADDR: inst->elem = llvm_value(inst->left); break;
        case ARRAY_VALUE: {
            TypeRef item = llvm_type(inst->item_type);
            // [] is no array: a null pointer, safe to compare and to free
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
            Value slot = LLVMBuildAlloca(lmb, type, "");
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
        case AND_LIT: case OR_LIT: case ASSIGN: llvm_op(inst); break;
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
        case FORMAT: llvm_format(inst); break;
        case FREE: llvm_free(inst); break;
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
}

void llvm_link(char *name) {
    char *object = fmt("%s.o", name);
    char *error = NULL;
    Module mod = ucg.module;
    TargetMachine machine = ucg.machine;
    CodeGenFileType kind = LLVMObjectFile;
    bool failed = LLVMTargetMachineEmitToFile(machine, mod, object, kind, &error);
    if (failed) {
        assert_error_at(NULL, 0, 0, fmt("can't write %s: %s", object, error), NULL);
        return;
    }

    pid_t pid = fork();
    if (pid == 0) {
        execlp("clang", "clang", object, "-o", name, NULL);
        _exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    remove(object);

    bool ok = WIFEXITED(status) && WEXITSTATUS(status) == 0;
    if (!ok)
        assert_error_at(NULL, 0, 0, fmt("linking %s failed", name), NULL);
}

// ERRORS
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
int main(int ac, char **av) {
    atexit(arena_free);
    atexit(llvm_finish);
    ura.colors = isatty(STDOUT_FILENO);
    arena_reserve(10000);

    // PARSE ARGS
    for (int i = 1; i < ac; i++) {
        char *arg = av[i];
        if (arg[0] != '-') {
            append(ura.paths, arg);
            continue;
        }
        bool is_help = strcmp2(arg, "-help") || strcmp2(arg, "-h");
        bool is_version = strcmp2(arg, "-version") || strcmp2(arg, "-v");
        if (is_help) {
            help(
                "compile files into an executable named after the first one:\n"
                "  ura <file>.ura [more.ura] [flags]\n"
                "\n"
                "flags:\n"
                "  -tokens     print the tokens\n"
                "  -ast        print the analyzed tree\n"
                "  -ucg        print the ucg instructions\n"
                "  -ll         print the LLVM IR\n"
                "  -oast       write the analyzed tree to <name>.ast\n"
                "  -oucg       write the ucg instructions to <name>.ucg\n"
                "  -oll        write the LLVM IR to <name>.ll\n"
                "\n"
                "projects (ura.conf):\n"
                "  ura init <name>         create a project\n"
                "  ura deps install        get the dependencies\n"
                "  ura deps add <name>[@version] [repo url | ./folder]\n"
                "                          add a dependency (no url: "
                "ura-computing/ura-<name>)\n"
                "  ura deps update [name]  move dependencies to their latest version\n"
                "  ura deps remove <name>[@version] ...\n"
                "                          remove dependencies (no version: every "
                "version)\n"
                "  ura deps list           show the dependencies\n"
                "  ura <script>            run a @script (run, build, ...)\n"
                "\n"
                "  ura -version / -v       print the ura and LLVM versions\n"
                "  ura -help / -h          show this help\n"
            );
        }
        if (is_version)
            help("ura %s (LLVM %s)\n", URA_VERSION, LLVM_VERSION_STRING);
        bool cond0 = is_help || is_version;
        if (cond0)
            exit(0);
#define check_arg(str, flag) \
    if (strcmp2(arg, str)) { \
        ura.flags |= flag;   \
        continue;            \
    }
        check_arg("-tokens", PRINT_TOKENS);
        check_arg("-ast", PRINT_AST);
        check_arg("-ucg", PRINT_UCG);
        check_arg("-ll", PRINT_LL);
        check_arg("-oast", SAVE_AST);
        check_arg("-oucg", SAVE_UCG);
        check_arg("-oll", SAVE_LL);

        char *fix = "ura main.ura -tokens -ast -ucg -ll -oast -oucg -oll";
        assert_error_at(NULL, 0, 0, fmt("unknown flag %s", arg), fix);
    }
    if (ura.paths_count == 0) {
        assert_error_at(NULL, 0, 0, "expected a .ura file", "ura main.ura");
    }
    ucg_report_errors();

    // TOKENIZE
    for (int i = 0; i < ura.paths_count; i++) {
        char *path = ura.paths[i];
        if (!ura_use_file(path)) {
            assert_error_at(NULL, 0, 0, fmt("can't open %s", path), "check the path");
        }
    }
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
    ucg_report_errors();

    // ANALYZE
    ura_analyze(ura.tree);
    ucg_report_errors();
    if (ura.flags & PRINT_AST) {
        ptitle("AST");
        print("%n\n", ura.tree);
    }
    if (ura.flags & SAVE_AST) {
        bool colors = ura.colors;
        ura.colors = false;
        save("ast", fmt("%n\n", ura.tree));
        ura.colors = colors;
    }

    // ASSERT
    ura_assert(ura.tree);
    ucg_report_errors();

    // NORMALIZE
    ura_normalize(ura.tree);

    // CODEGEN
    ura_codegen(ura.tree);
    if (ura.flags & PRINT_UCG) {
        ptitle("UCG");
        pcode(ucg_text());
        print("\n");
    }
    if (ura.flags & SAVE_UCG)
        save("ucg", ucg_text());

    // LLVM
    llvm_start();
    llvm_compile();
    bool is_print = ura.flags & PRINT_LL;
    bool is_save = ura.flags & SAVE_LL;
    do {
        bool cond1 = !is_print && !is_save;
        if (cond1)
            break;
        char *ir = LLVMPrintModuleToString(ucg.module);
        if (is_print) {
            ptitle("LLVM");
            pcode(ir);
            print("\n");
        }
        if (is_save)
            save("ll", ir);
        LLVMDisposeMessage(ir);
    } while (0);
    llvm_link(file_stem(ura.paths[0]));
    ucg_report_errors();
    return 0;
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

char *getcwd2(void) {
    char *path = getcwd(NULL, 0);
    if (path == NULL) {
        eprint("%s:%d getcwd failed\n", FILE, LINE);
        exit(1);
    }
    char *copy = fmt("%s", path);
    free(path);
    return copy;
}

char *home2(void) {
    char *home = getenv("HOME");
    // clang-format off
    if (home == NULL) home = getenv("USERPROFILE");
    if (home == NULL) home = ".";
    // clang-format on
    return home;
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

char *dirname2(char *path) {
    return dirname(fmt("%s", path));
}

char *realpath2(char *path) {
    char *real = realpath(path, NULL);
    if (real == NULL)
        return path;
    char *copy = fmt("%s", real);
    free(real);
    return copy;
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
    bool cond0 = mkdir(path, 0755) != 0 && errno != EEXIST;
    if (cond0) {
        eprint("%s:%d mkdir failed\n", FILE, LINE);
        exit(1);
    }
}

void symlink2(char *src, char *dest) {
#if WINDOWS_MACHINE
    DWORD flags =
        SYMBOLIC_LINK_FLAG_DIRECTORY | SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;
    RemoveDirectoryA(dest);
    bool is_linked = CreateSymbolicLinkA(dest, src, flags) != 0;
#else
    unlink(dest);
    bool is_linked = symlink(src, dest) == 0;
#endif
    if (!is_linked) {
        eprint("%s:%d can't link %s to %s\n", FILE, LINE, dest, src);
        exit(1);
    }
}

void remove2(char *path) {
    char *cmd[] = { "rm", "-rf", path, NULL };
    run_cmd(cmd, NULL);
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

int run_cmd(char **argv, char *out_path) {
    pid_t pid = fork();
    if (pid == 0) {
        int quiet = open("/dev/null", O_WRONLY);
        int out = quiet;
        if (out_path != NULL)
            out = open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        dup2(out, 1);
        dup2(quiet, 2);
        execvp(argv[0], argv);
        _exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    if (!WIFEXITED(status))
        return 1;
    return WEXITSTATUS(status);
}

// IO
// reads a file once; tabs become spaces so that columns match what is shown
ucgFile *open_file(char *path) {
    char *real = realpath2(path);
    for (int i = 0; i < ucg.files_count; i++) {
        if (strcmp2(ucg.files[i]->path, real))
            return ucg.files[i];
    }

    ioFile fp = fopen(real, "r");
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

// PRINTING
int line_width(int last_line) {
    int width = 3;
    for (int n = last_line; n >= 1000; n /= 10)
        width++;
    return width;
}

void fnum(ioFile out, int width, int line) {
    if (ura.colors)
        fputs("\033[2m", out);
    if (line == 0)
        fprintf(out, "%*s │ ", width, "");
    else
        fprintf(out, "%0*d │ ", width, line);
    if (ura.colors)
        fputs(RESET, out);
}

void ptitle(char *title) {
    char *file = file_stem(ura.paths[0]);
    char *head = fmt("%s   %s.ura", title, file);
    if (ura.colors)
        print(CYAN("%s") DIM("   %s.ura\n"), title, file);
    else
        print("%s\n", head);
    for (int i = 0; head[i]; i++)
        print(ura.colors ? DIM("─") : "─");
    print("\n");
}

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
        case FN_DEC: case PROTO: {
            char *params = "";
            for (int j = 0; j < inst->params_count; j++) {
                Ucg *param = inst->params[j];
                char *sep = j ? ", " : "";
                params = fmt("%s%s%s %U", params, sep, param->name, param->data_type);
            }
            if (inst->is_varg) {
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
            fprintf(out, "global %s %s\n", inst->name, vtype);
            break;
        }
        case VAR: {
            char *vtype = fmt("%U", inst->data_type);
            fprintf(out, "declare %s %s\n", inst->name, vtype);
            break;
        }
        case DREF: {
            char *var = fmt("%U", inst->to_dref);
            fprintf(out, "t%lu = load %s\n", inst->inst_index, var);
            break;
        }
        case DOT: {
            char *base = fmt("%U", inst->left);
            char *index = fmt("%U", inst->right);
            fprintf(out, "t%lu = attr %s, %s\n", inst->inst_index, base, index);
            break;
        }
        case ACCESS: {
            char *array = fmt("%U", inst->left);
            char *index = fmt("%U", inst->right);
            fprintf(out, "t%lu = access %s, %s\n", inst->inst_index, array, index);
            break;
        }
        case ADDR: {
            char *dest = fmt("%U", inst->left);
            fprintf(out, "t%lu = ref %s\n", inst->inst_index, dest);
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
        case ADD: case SUB: case MUL: case DIV: case MOD: case BAND: case BOR:
        case BXOR: case LSHIFT: case RSHIFT: case EQ: case NQ: case GT: case LT:
        case GE: case LE: case AND_LIT: case OR_LIT: {
            char *left = fmt("%U", inst->left);
            char *right = fmt("%U", inst->right);
            char *op = ucg_ops[type];
            fprintf(out, "t%lu = %s %s, %s\n", inst->inst_index, op, left, right);
            break;
        }
        case NOT: case NEG: case BNOT: {
            char *value = fmt("%U", inst->left);
            char *op = ucg_ops[type];
            fprintf(out, "t%lu = %s %s\n", inst->inst_index, op, value);
            break;
        }
        case SIZEOF: {
            char *type_text = fmt("%U", inst->left);
            fprintf(out, "t%lu = sizeof %s\n", inst->inst_index, type_text);
            break;
        }
        case CAST: {
            char *from = fmt("%U", inst->left);
            char *to = fmt("%U", inst->to_type);
            fprintf(out, "t%lu = cast %s to %s\n", inst->inst_index, from, to);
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
        default: break;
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
    if (!ura.colors)
        fwrite(line, 1, size, stdout);

    char *names = "abcdefghijklmnopqrstuvwxyz"
                  "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                  "0123456789_.";
    int i = 0;
    while (true) {
        bool cond0 = ura.colors && i < size;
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
    case STRUCT: fputs(ucg->name, out); return;
    case REF:    fputc('&', out); fucg(out, ucg->to_ref); return;
    case INT:    fprintf(out, "%c%d", ucg->is_uint ? 'u' : 'i', ucg->bits); return;
    // clang-format on
    case ARRAY: {
        fucg(out, ucg->item_type);
        fputc('[', out);
        if (ucg->items_count)
            fprintf(out, "%zu", ucg->items_count);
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
    if (token->is_uint) kind = 'u';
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
    bool cond0 = is_number && token->is_type;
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
    if (token->name) {
        fputs(token->name, out);
        return;
    }
    bool cond0 = token->type == INT && token->bits == 1 && token->is_uint;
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
    bool cond0 = node->right && !is_fn && !is_link && !token->is_type;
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

        while (strchr2("hlz", pattern[i]))
            spec[sp_size++] = pattern[i++];

        if (pattern[i] == '\0')
            break;

        char conv = pattern[i];
        spec[sp_size++] = conv;
        spec[sp_size] = '\0';

        bool is_ll = strstr(spec, "ll") != NULL;
        bool is_l = !is_ll && strchr(spec, 'l') != NULL;
        bool is_z = strchr(spec, 'z') != NULL;
        bool is_signed = conv == 'd' || conv == 'i';
        bool is_unsigned = strchr2("uxXo", conv);
        bool is_double = strchr2("fFeEgGaA", conv);
        if (conv == 't') {
            fputs(to_string(va_arg(ap, Type)), out);
            continue;
        }
        if (conv == 'U') {
            fucg(out, va_arg(ap, Ucg *));
            continue;
        }
        if (conv == 'T') {
            ftype(out, va_arg(ap, Node *));
            continue;
        }
        if (conv == 'k') {
            ftoken(out, va_arg(ap, Token *), 9);
            continue;
        }
        if (conv == 'n') {
            fnode(out, va_arg(ap, Node *), "", "", -1);
            continue;
        }
        char *string = "";
        if (conv == 's')
            string = va_arg(ap, char *);
        if (string == NULL)
            string = "(null)";
        if (conv == 's') {
            fprintf(out, spec, string);
            continue;
        }
#define arg_as(T)                          \
    {                                      \
        fprintf(out, spec, va_arg(ap, T)); \
        continue;                          \
    }
        // clang-format off
        if (conv == 'c') arg_as(int)
        if (conv == 'p') arg_as(void *)
        bool cond0 = is_signed && is_ll;
        if (cond0) arg_as(long long)
        bool cond1 = is_signed && is_l;
        if (cond1) arg_as(long)
        bool cond2 = is_signed && is_z;
        if (cond2) arg_as(ssize_t)
        if (is_signed) arg_as(int)
        bool cond3 = is_unsigned && is_ll;
        if (cond3) arg_as(unsigned long long)
        bool cond4 = is_unsigned && is_l;
        if (cond4) arg_as(unsigned long)
        bool cond5 = is_unsigned && is_z;
        if (cond5) arg_as(size_t)
        if (is_unsigned) arg_as(unsigned)
        if (is_double) arg_as(double)
        fputs(spec, out);
        // clang-format on
#undef arg_as
    }
    va_end(ap);

    fclose(out);
    char *copy = arena_alloc(size + 1, sizeof(char));
    memcpy(copy, text, size + 1);
    free(text);
    return copy;
}

char *to_string(Type type) {
#define NAME(t) [t] = #t
    char *types[LAST + 1] = {
        // clang-format off
        NAME(ERR),
        NAME(ID),            NAME(SCOPE),         NAME(URA),

        NAME(VAR),           NAME(DECLARE),       NAME(INIT_VAR),
        NAME(ARG),           NAME(PARAM),         NAME(GLOBAL),

        NAME(VAL_CREATE),    NAME(TEMPLATE),      NAME(TEMPLATE_TYPE),
        NAME(TYPES),

        NAME(ANY),           NAME(VOID),          NAME(FN_TYPE),       NAME(INT),
        NAME(FLOAT),         NAME(STRING_VALUE),  NAME(REF),  NAME(ADDR),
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
        NAME(SIZEOF),        NAME(TYPEOF),        NAME(CLEAN),          NAME(HOLD),
        NAME(COPY),          NAME(HEAP_ALLOC),    NAME(MEMCPY),
        NAME(FREE),          NAME(IS_ZERO),       NAME(STACK_ALLOC),

        NAME(IF),            NAME(ELIF),          NAME(ELSE),
        NAME(THEN),          NAME(END),           NAME(BLOC),
        NAME(LOOP),          NAME(BRK),           NAME(CNT),
        NAME(MATCH),         NAME(CASE),          NAME(DEFAULT),
        NAME(TRY),           NAME(CATCH),         NAME(THROW),
        NAME(CHECK),

        NAME(CAST),          NAME(FROM),          NAME(AND_LIT),
        NAME(OR_LIT),        NAME(SELF),          NAME(FOR),
        NAME(IN),            NAME(MODULE),        NAME(ARGC),
        NAME(ARGV),          NAME(LINE_NUMBER),   NAME(FILE_NAME),
        NAME(FN_NAME),
        NAME(LAST),
    }; // clang-format on
#undef NAME

    bool cond0 = (unsigned)type > LAST || types[type] == NULL;
    if (cond0)
        return fmt("UNKNOWN(%d)", type);
    return types[type];
}
