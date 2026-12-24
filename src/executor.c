#include "executor.h"
#include "builtins.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int setup_redirections(const Command *cmd) {
    if (cmd->input_file) {
        int fd_in = open(cmd->input_file, O_RDONLY);
        if (fd_in < 0) {
            perror("minishell: input redirection");
            return -1;
        }
        if (dup2(fd_in, STDIN_FILENO) < 0) {
            perror("minishell: dup2 stdin");
            close(fd_in);
            return -1;
        }
        close(fd_in);
    }

    if (cmd->output_file) {
        int flags = O_WRONLY | O_CREAT | (cmd->append_output ? O_APPEND : O_TRUNC);
        int fd_out = open(cmd->output_file, flags, 0644);
        if (fd_out < 0) {
            perror("minishell: output redirection");
            return -1;
        }
        if (dup2(fd_out, STDOUT_FILENO) < 0) {
            perror("minishell: dup2 stdout");
            close(fd_out);
            return -1;
        }
        close(fd_out);
    }

    return 0;
}

static int execute_single_command(Command *cmd, int background) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("minishell: fork");
        return 1;
    }

    if (pid == 0) {
        if (setup_redirections(cmd) < 0) {
            exit(EXIT_FAILURE);
        }
        execvp(cmd->argv[0], cmd->argv);
        fprintf(stderr, "minishell: %s: command not found or cannot execute\n", cmd->argv[0]);
        exit(127);
    }

    if (background) {
        printf("[Background PID %d]\n", pid);
        return 0;
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("minishell: waitpid");
        return 1;
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}

static int execute_piped_commands(Command *cmd1, Command *cmd2, int background) {
    int pipefd[2];
    if (pipe(pipefd) < 0) {
        perror("minishell: pipe");
        return 1;
    }

    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("minishell: fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return 1;
    }

    if (pid1 == 0) {
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) < 0) {
            perror("minishell: dup2 pipe write");
            close(pipefd[1]);
            exit(EXIT_FAILURE);
        }
        close(pipefd[1]);

        if (setup_redirections(cmd1) < 0) {
            exit(EXIT_FAILURE);
        }
        execvp(cmd1->argv[0], cmd1->argv);
        fprintf(stderr, "minishell: %s: command not found\n", cmd1->argv[0]);
        exit(127);
    }

    pid_t pid2 = fork();
    if (pid2 < 0) {
        perror("minishell: fork");
        close(pipefd[0]);
        close(pipefd[1]);
        waitpid(pid1, NULL, 0);
        return 1;
    }

    if (pid2 == 0) {
        close(pipefd[1]);
        if (dup2(pipefd[0], STDIN_FILENO) < 0) {
            perror("minishell: dup2 pipe read");
            close(pipefd[0]);
            exit(EXIT_FAILURE);
        }
        close(pipefd[0]);

        if (setup_redirections(cmd2) < 0) {
            exit(EXIT_FAILURE);
        }
        execvp(cmd2->argv[0], cmd2->argv);
        fprintf(stderr, "minishell: %s: command not found\n", cmd2->argv[0]);
        exit(127);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    if (background) {
        printf("[Background Pipeline PIDs %d, %d]\n", pid1, pid2);
        return 0;
    }

    int status2 = 0;
    waitpid(pid1, NULL, 0);
    waitpid(pid2, &status2, 0);
    return WIFEXITED(status2) ? WEXITSTATUS(status2) : 1;
}

int execute_pipeline(Pipeline *pipeline, int *should_exit) {
    if (!pipeline) return 0;

    if (pipeline->assign_var) {
        if (setenv(pipeline->assign_var, pipeline->assign_val, 1) != 0) {
            perror("minishell: setenv");
            return 1;
        }
        return 0;
    }

    if (!pipeline->cmd1) return 0;

    if (!pipeline->cmd2 && is_builtin(pipeline->cmd1->argv[0])) {
        return execute_builtin(pipeline->cmd1, should_exit);
    }

    if (pipeline->cmd2) {
        return execute_piped_commands(pipeline->cmd1, pipeline->cmd2, pipeline->background);
    }

    return execute_single_command(pipeline->cmd1, pipeline->background);
}