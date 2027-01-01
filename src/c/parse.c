#include "./header.h"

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
        //     ...args          Any[]
        //     ...args i32      i32[]
        //     ...args char[]   char[][]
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
        Token *lbrack = copy_token(name, LBRACK);
        Token *rbrack = copy_token(name, RBRACK);
        int count = 3 + (typed ? type_len : 1);
        Token **items = arena_alloc(count, sizeof(Token *));
        items[0] = name;
        if (typed) {
            for (int t = 0; t < type_len; t++)
                items[1 + t] = ura.tokens[type_at + t];
        } else {
            Token *any = copy_token(name, ID);
            any->name = "Any";
            items[1] = any;
        }
        items[count - 2] = lbrack;
        items[count - 1] = rbrack;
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
    //     packs rewrite before types, so T[] packs parse as arrays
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
