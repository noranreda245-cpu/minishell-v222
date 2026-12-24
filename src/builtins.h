#ifndef BUILTINS_H
#define BUILTINS_H

#include "command.h"

int is_builtin(const char *cmd_name);

int execute_builtin(Command *cmd, int *should_exit);

#endif