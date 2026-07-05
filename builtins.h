#ifndef BUILTINS_H
#define BUILTINS_H

#include <stdint.h>

typedef struct Command Command;

typedef int32_t (*CommandFunc)(Command *);

typedef struct Builtin
{
    const char *name;
    CommandFunc func;
} Builtin;

Builtin *find_builtin(const char *name);

int32_t builtin_echo(Command *cmd);
int32_t builtin_exit(Command *cmd);
int32_t builtin_type(Command *cmd);
int32_t builtin_pwd(Command *cmd);

#endif