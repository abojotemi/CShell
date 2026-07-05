#ifndef COMMAND_H
#define COMMAND_H
#include <stdint.h>
#include <stdio.h>

typedef struct Builtin Builtin;
typedef struct Command
{
    char **argv;
    size_t argc;
    char *path;
    Builtin *builtin;
} Command;

Command *create_command(size_t i, char **arg_list, Builtin *builtin, char *path);
void destroy_command(Command *inp);
#endif