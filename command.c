#include <stdlib.h>
#include "command.h"

Command *create_command(size_t i, char **arg_list, Builtin *builtin, char *path)
{
    Command *commands = malloc(sizeof(Command));
    if (commands == NULL)
    {
        free(arg_list);
        return NULL;
    }
    commands->argc = i;
    commands->argv = arg_list;
    commands->builtin = builtin;
    commands->path = path;
    return commands;
}
void destroy_command(Command *inp)
{
    if (inp->path != NULL)
        free(inp->path);
    free(inp->argv);
    free(inp);
}