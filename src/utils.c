/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        utils.c                         */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\                                    */
/*                                                             */
/* *********************************************************** */
#include "./header.h"

// ARENA ALLOCATOR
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

// FORMAT
void format_ucg(ioFile out, Ucg *ucg) {
    if (ucg == NULL) {
        fputs("(null)", out);
        return;
    }
    switch (ucg->type) { // clang-format off
    case VOID:	 fputs("void", out); break;
    case INT:	 fprintf(out, "%c%d", ucg->is_uint ? 'u' : 'i', ucg->bits); break;
    case FLOAT:	 fprintf(out, "f%d", ucg->bits); break;
    case STRUCT: fputs(ucg->name, out); break;
    case REF: { // clang-format on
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
    } // clang-format off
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
    char c = token->type == FLOAT ? 'f' : token->is_uint ? 'u' : 'i';
    fprintf(out, "%c%d", c, token->bits);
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

void vfprint2(ioFile out, char *fmt, va_list ap) {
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
                spec_size += snprintf(spec + spec_size, spec_max - spec_size, "%d", prec);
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

char *format(char *fmt, ...) {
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

void print_tokens(char *pathname) {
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

// STRING
char *strdup2(char *str) {
    char *copy = arena_alloc(strlen(str) + 1, sizeof(char));
    strcpy(copy, str);
    return copy;
}

char *strndup2(char *str, size_t count) {
    char *copy = arena_alloc(count + 1, sizeof(char));
    strncpy(copy, str, count);
    return copy;
}

bool strcmp2(char *left, char *right) {
    return strcmp(left, right) == 0;
}

bool strncmp2(char *left, char *right, size_t count) {
    return strncmp(left, right, count) == 0;
}

bool ends_with(char *str, char *end) {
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
                file, s, s + 2, format("unknown escape '\\%c'", text[s + 1]), NULL
            );
        } else {
            out[count++] = escape[0];
        }
        s += 2;
    }
    return out;
}

char *clean_text(char *text) {
    char *res = arena_alloc(strlen(text) * TAB + 1, 1);
    int j = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] == '\t') {
            for (int k = 0; k < TAB; k++)
                res[j++] = ' ';
            continue;
        }
        res[j++] = text[i];
    }
    return res;
}


// FILESYSTEM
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

int run_command(char **argv, char *out_path) {
    pid_t pid = fork();
    if (pid == 0) {
        int quiet = open("/dev/null", O_WRONLY);
        int out =
            out_path ? open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0644) : quiet;
        dup2(out, 1);
        dup2(quiet, 2);
        execvp(argv[0], argv);
        _exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}

// IO
ucgFile *ucg_find_file(char *path) {
    for (int i = 0; i < ucg.files_count; i++) {
        if (strcmp2(ucg.files[i]->path, path))
            return ucg.files[i];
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
	file->buff = clean_text(file->buff);
	file->len = strlen(file->buff);
    append(ucg.files, file);
    return file;
}

ucgFile *open_file(char *path) {
    ucgFile *found = ucg_find_file(realpath2(path));
    if (found)
        return found;
    ucgFile *file = ucg_open_file(path);
    if (file == NULL)
        return NULL;

    // tokenize_range(0, file->len);
    return file;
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

// LEXER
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

// TOKENIZER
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
	print("new token %k\n", new);
#endif
    append(ura.file->tokens, new);
    append(ura.tokens, new);
    return new;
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

void count_lines(char *buff, int s, int e) {
    for (int i = s; i < e; i++)
        ura.line += buff[i] == '\n';
}

int lex_block_comment(char *buff, int s, int end) {
    int e = s + 2;
    while (e + 1 < end && !ends_with(buff + s, "*/"))
        e++;
    if (e + 1 >= end) {
        ucg_error(ura.file, s, s + 2, "unterminated comment", "close it with */");
        e = end;
    } else {
        e += 2;
    }
    count_lines(buff, s, e);
    return e;
}

int lex_quoted(char *buff, int s, int end) {
    char quote = buff[s];
    int e = s + 1;
    bool terminated = false;

    while(1) {
        while (e < end && buff[e] && buff[e] != quote && buff[e] != '\n')
            e += (buff[e] == '\\' && e + 1 < end) ? 2 : 1;
        terminated = e < end && buff[e] == quote;
        if (!terminated) {
            ucg_error(
                ura.file, s, e,
                format("unterminated %c", quote),
                format("close it with %c on the same line", quote)
            );
            break;
        }
        e++;
        // "a" "b"  -> "ab" 
        if (quote != '"')
            break;

        int next = e;
        while (next < end && isspace((unsigned char)buff[next]))
            next++;

        bool joins = next < end && buff[next] == '"' &&
                     memchr(buff + e, '\n', next - e) != NULL;
        if (!joins)
            break;
        e = next + 1;
    }

    if (terminated) {
        char *text = parse_escaped(escaped, ura.file, s + 1, e - 1);

        if (quote == '"') {
            new_token(STRING_VALUE, s, e)->string = text;
        } else {
            // UTF-8 code
            unsigned char *b = (unsigned char *)text;
            int count = 1;
            int value = b[0];
			// clang-format off
            if (b[0] >= 0xF0)      { count = 4; value = b[0] & 0x07; }
            else if (b[0] >= 0xE0) { count = 3; value = b[0] & 0x0F; }
            else if (b[0] >= 0xC0) { count = 2; value = b[0] & 0x1F; }
			// clang-format on
            for (int i = 1; i < count && b[i]; i++)
                value = value * 64 + (b[i] & 0x3F);

            Token *token = new_token(INT, s, e);
            token->num = format("%d", value);
            token->bits = count > 1 ? 21 : 8;
        }
    }
    count_lines(buff, s, e);
    return e;
}


int lex_number(char *buff, int s, int end) {
    int e = s;

    while (e < end && isdigit((unsigned char)buff[e]))
        e++;
    bool is_float = e + 1 < end && buff[e] == '.' && isdigit((unsigned char)buff[e + 1]);
    if (is_float) {
        e++;
        while (e < end && isdigit((unsigned char)buff[e]))
            e++;
    }
    bool has_sign = e + 1 < end && (buff[e + 1] == '-' || buff[e + 1] == '+');
    if (e + 1 + has_sign < end && (buff[e] == 'e' || buff[e] == 'E') &&
        isdigit((unsigned char)buff[e + 1 + has_sign])) {
        is_float = true;
        e += 1 + has_sign;
        while (e < end && isdigit((unsigned char)buff[e]))
            e++;
    }
    int number_end = e;

    bool is_uint = !is_float && e < end && buff[e] == 'u';
    if (is_uint)
        e++;

    bool has_width = e < end && buff[e] == 'f';
    int bits = 0;
    if (has_width) {
        is_float = true;
        e++;
        while (e < end && isdigit((unsigned char)buff[e]))
            bits = bits * 10 + (buff[e++] - '0');
    }

    Token *token = new_token(is_float ? FLOAT : INT, s, e);
    token->num = strndup2(buff + s, number_end - s);
    token->is_uint = is_uint;

    if (is_float) {
        if (!has_width) bits = 64;
        else if (!bits) bits = 32;
        token->bits = bits;

        if (bits != 16 && bits != 32 && bits != 64 && bits != 80 && bits != 128)
            ucg_error(
                ura.file, s, e,
                format("invalid float width f%d", bits),
                "use f16, f32, f64, f80 or f128"
            );
    } else {
        int widths[] = { 32, 64, 128, 256 };
        bool ok = false;
        for (int i = 0; i < 4 && !ok; i++) {
            if (fits_int(token->num, false, is_uint, widths[i])) {
                token->bits = widths[i];
                ok = true;
            }
        }
        if (!ok)
            ucg_error(
                ura.file, s, e,
                format("integer %s is too big", token->num),
                "the biggest integer is 256 bits"
            );
    }

    return e;
}

int lex_id(char *buff, int s, int end) {
    int e = s + 1;

    while (e < end && (isalnum((unsigned char)buff[e]) || buff[e] == '_'))
        e++;

    Token *token = new_token(ID, s, e);
    for (int i = 0; keywords[i].value; i++) {
        char *value = keywords[i].value;
        if (e - s == (int)strlen(value) && strncmp2(buff + s, value, e - s)) {
            *token = keywords[i].token;
            break;
        }
    }
    if (token->type == ID)
        token->name = strndup2(buff + s, e - s);

    token->filename = ura.file->path;
    token->line = ura.line;
    token->space = ura.space;
    token->s = s;
    token->e = e;

    return e;
}

int lex_special(char *buff, int s, int end) {
    int found = -1, found_len = 0;

    for (int i = 0; specials[i].value; i++) {
        int len = (int)strlen(specials[i].value);
        if (len > found_len && len <= end - s &&
            strncmp2(specials[i].value, buff + s, len)) {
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
