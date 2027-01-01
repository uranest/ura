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

char *stages[4][3] = {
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
