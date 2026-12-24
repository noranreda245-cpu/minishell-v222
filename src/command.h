#ifndef COMMAND_H
#define COMMAND_H

typedef struct Command {
    char **argv;
    int argc;
    int capacity;
    char *input_file;
    char *output_file;
    int append_output;
} Command;

typedef struct Pipeline {
    Command *cmd1;
    Command *cmd2;
    int background;
    char *assign_var;
    char *assign_val;
} Pipeline;

Command *create_command(const char *cmd_name);
void add_argument(Command *cmd, const char *arg);
void free_command(Command *cmd);

Pipeline *create_pipeline(Command *cmd1, Command *cmd2);
Pipeline *create_assignment(const char *var, const char *val);
void free_pipeline(Pipeline *pipeline);

#endif