#include "command.h"
#include "executor.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

extern int yyparse(void);
extern int yylex_destroy(void);
extern Pipeline *g_parsed_pipeline;
extern int g_eof_reached;

static void reap_background_processes(void) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        /* Keep reaping terminated background children */
    }
}

int main(void) {
    int should_exit = 0;

    while (!should_exit && !g_eof_reached) {
        reap_background_processes();

        if (isatty(STDIN_FILENO)) {
            printf("minishell> ");
            fflush(stdout);
        }

        g_parsed_pipeline = NULL;
        yyparse();

        if (g_parsed_pipeline != NULL) {
            execute_pipeline(g_parsed_pipeline, &should_exit);
            free_pipeline(g_parsed_pipeline);
            g_parsed_pipeline = NULL;
        }
    }

    if (isatty(STDIN_FILENO) && g_eof_reached) {
        printf("\n");
    }

    yylex_destroy();
    return 0;
}