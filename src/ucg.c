/* *********************************************************** */
/*                                                             */
/*    _   _ ____      _        ucg.c                           */
/*   | | | |  _ \    / \                                       */
/*   | | | | |_) |  / _ \      Mohammed Hrima                  */
/*   | |_| |  _ <  / ___ \     mohammedxhrima@gmail.com        */
/*    \___/|_| \_\/_/   \_\                                    */
/*                                                             */
/* *********************************************************** */

#include "header.h"

#define UCG_MAX_INT_BITS 256

GlobalUcg ucg;

void ucg_report_errors(void) {
    if (ucg.errors_count == 0)
        return;
    for (int i = 0; i < ucg.errors_count; i++) {
        UcgError *error = &ucg.errors[i];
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
        RED("aborting") " due to %d error%s\n",
        (int)ucg.errors_count,
        ucg.errors_count > 1 ? "s" : ""
    );
    exit(1);
}