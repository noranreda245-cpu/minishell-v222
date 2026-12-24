#include "command.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Command *create_command(const char *cmd_name) {
    Command *cmd = (Command *)malloc(sizeof(Command));
    if (!cmd) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    cmd->capacity = 8;
    cmd->argc = 0;
    cmd->argv = (char **)malloc(sizeof(char *) * cmd->capacity);
    if (!cmd->argv) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    cmd->argv[0] = NULL;
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->append_output = 0;

    if (cmd_name) {
        add_argument(cmd, cmd_name);
    }
    return cmd;
}

void add_argument(Command *cmd, const char *arg) {
    if (!cmd || !arg) return;

    if (cmd->argc + 1 >= cmd->capacity) {
        cmd->capacity *= 2;
        char **new_argv = (char **)realloc(cmd->argv, sizeof(char *) * cmd->capacity);
        if (!new_argv) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        cmd->argv = new_argv;
    }
    cmd->argv[cmd->argc] = strdup(arg);
    cmd->argc++;
    cmd->argv[cmd->argc] = NULL;
}

void free_command(Command *cmd) {
    if (!cmd) return;
    for (int i = 0; i < cmd->argc; i++) {
        free(cmd->argv[i]);
    }
    free(cmd->argv);
    free(cmd->input_file);
    free(cmd->output_file);
    free(cmd);
}

Pipeline *create_pipeline(Command *cmd1, Command *cmd2) {
    Pipeline *p = (Pipeline *)calloc(1, sizeof(Pipeline));
    if (!p) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    p->cmd1 = cmd1;
    p->cmd2 = cmd2;
    return p;
}

Pipeline *create_assignment(const char *var, const char *val) {
    Pipeline *p = (Pipeline *)calloc(1, sizeof(Pipeline));
    if (!p) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    p->assign_var = strdup(var);
    p->assign_val = strdup(val ? val : "");
    return p;
}

void free_pipeline(Pipeline *pipeline) {
    if (!pipeline) return;
    free_command(pipeline->cmd1);
    free_command(pipeline->cmd2);
    free(pipeline->assign_var);
    free(pipeline->assign_val);
    free(pipeline);
}