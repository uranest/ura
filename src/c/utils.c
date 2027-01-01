#include "./header.h"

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
