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

/*
+ parse args
+ read file
+ tokenize file
+ build ast
+ print ast
*/


void tokenize_range(int start, int end) {
    char *buff = ura.file->buff;
    int s = start;

    while (s < end && buff[s]) {
        char c = buff[s];
        int e = s;

        if (c == '\n') {
            e = s + 1;
            while (e < end && buff[e] == ' ')
                e++;
            ura.line++;
            ura.space = align_space(e - s - 1);
            s = e;
            continue;
        }
        if (isspace((unsigned char)c)) {
            s++;
            continue;
        }
        if (strncmp2(buff + s, "//", 2)) {
            while (e < end && buff[e] != '\n')
                e++;
            s = e;
            continue;
        }
        if (strncmp2(buff + s, "/*", 2)) {
            e = s + 2;
            int line = 0;
            while (e < end && !strncmp2(buff + e, "*/", 2)) {
                if (buff[e] == '\n')
                    line++;
                e++;
            }
            if (e == end) {
                ucg_error(
                    ura.file, s, s + 2, "unterminated comment", "close it with */"
                );
                continue;
            }
            e += 2;
            ura.line += line;
            s = e;
            continue;
        }
        if (c == '"' || c == '\'') {
            s = lex_quoted(buff, s, end);
            continue;
        }
        if (isdigit((unsigned char)c)) {
            s = lex_number(buff, s, end);
            continue;
        }
        bool is_at = c == '@' && isalpha((unsigned char)buff[s + 1]);
        if (isalpha((unsigned char)c) || c == '_' || is_at) {
            s = lex_id(buff, s, end);
            continue;
        }
        s = lex_special(buff, s, end);
    }
}

int main(int ac, char **av) {
    atexit(arena_free);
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
            char *compile_flags[][2] = {
                { "-tokens", "print the tokens" },
                { "-ast", "write the analyzed tree to <name>.ast" },
                { "-ucg", "write the ucg instructions to <name>.ucg" },
                { "-ll", "write the LLVM IR to <name>.ll" },
                { NULL, NULL },
            };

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
            help(
                "  ura deps update [name]  move dependencies to their latest version\n"
            );
            help("  ura deps remove <name>[@version] ...\n");
            help(
                "                          remove dependencies (no version: every "
                "version)\n"
            );
            help("  ura deps list           show the dependencies\n");
            help("  ura <script>            run a @script (run, build, ...)\n");
            help("\n");
            help("  ura -version / -v       print the ura and LLVM versions\n");
            help("  ura -help / -h          show this help\n");
        }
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
        else { // clang-format off
			// TODO: check this one, need to take the actual file name
            ucg_error( NULL, 0, 0,
                format("unknown flag %s", arg),
                "ura main.ura "
                "-tokens -ast -ucg -ll"
            ); // clang-format on
        }
    }
    if (ura.paths_count == 0)
        ucg_error(NULL, 0, 0, "expected a .ura file", "ura main.ura");
    ucg_report_errors();

    // TOKENIZE
    for (int i = 0; i < ura.paths_count; i++) {
        char *path = ura.paths[i];
        ucgFile *file = open_file(path);
        if (file == NULL) {
            ucg_error(NULL, 0, 0, format("can't open %s", path), "check the path");
            continue;
        }
        ura.file = file;
        ura.line = 1;
        ura.space = 0;

        if (!file->parsed)
            tokenize_range(0, file->len);
        else {
            // TODO: handle this one
            assert(0);
        }
    }
    ucg_report_errors();
    ura.space = -1;
    new_token(LAST, ura.file->len, ura.file->len);

#if DEBUG
    print_tokens(NULL);
#endif
}
