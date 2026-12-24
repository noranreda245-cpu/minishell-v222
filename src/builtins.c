#include "builtins.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int is_builtin(const char *cmd_name) {
    if (!cmd_name) return 0;
    return (strcmp(cmd_name, "cd") == 0 ||
            strcmp(cmd_name, "pwd") == 0 ||
            strcmp(cmd_name, "exit") == 0);
}

int execute_builtin(Command *cmd, int *should_exit) {
    if (!cmd || !cmd->argv[0]) return 1;

    if (strcmp(cmd->argv[0], "cd") == 0) {
        if (cmd->argc < 2 || cmd->argv[1][0] == '\0') {
            fprintf(stderr, "minishell: cd: missing directory argument\n");
            return 1;
        }
        if (cmd->argc > 2) {
            fprintf(stderr, "minishell: cd: too many arguments\n");
            return 1;
        }
        if (chdir(cmd->argv[1]) != 0) {
            perror("minishell: cd");
            return 1;
        }
        return 0;
    }

    if (strcmp(cmd->argv[0], "pwd") == 0) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
            return 0;
        } else {
            perror("minishell: pwd");
            return 1;
        }
    }

    if (strcmp(cmd->argv[0], "exit") == 0) {
        *should_exit = 1;
        return 0;
    }

    return 1;
}