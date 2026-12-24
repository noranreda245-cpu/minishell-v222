#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "command.h"

int execute_pipeline(Pipeline *pipeline, int *should_exit);

#endif