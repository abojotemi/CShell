#include "builtins.h"
#include "path.h"    // for find_exec()
#include "command.h" // for Command

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static Builtin builtins[] =
    {
        {"echo", builtin_echo},
        {"exit", builtin_exit},
        {"type", builtin_type},
        {"pwd", builtin_pwd},
};

static const size_t nbuiltins =
    sizeof(builtins) / sizeof(builtins[0]);

Builtin *find_builtin(const char *name)
{
    for (size_t i = 0; i < nbuiltins; i++)
    {
        if (strcmp(name, builtins[i].name) == 0)
            return &builtins[i];
    }

    return NULL;
}

int32_t builtin_pwd(Command *inp)
{
    char *cwd = getcwd(NULL, 0);
    if (cwd == NULL)
    {
        perror("pwd");
        return 1;
    }
    printf("%s\n", cwd);
    free(cwd);
}

int32_t builtin_echo(Command *inp)
{
    for (size_t i = 1; i < inp->argc; i++)
    {
        if (i > 1)
            printf(" ");
        printf("%s", inp->argv[i]);
    }
    puts("");
    return 0;
}

int32_t builtin_exit(Command *inp)
{
    exit(0);
}

int32_t builtin_type(Command *inp)
{
    if (inp->argc < 2)
        return 1;
    char *arg = inp->argv[1];
    if (find_builtin(arg) != NULL)
    {
        printf("%s is a shell builtin\n", arg);
        return 0;
    }
    char *f;
    if ((f = find_exec(arg)) != NULL)
    {
        printf("%s is %s\n", arg, f);
        free(f);
        return 0;
    }
    printf("%s: not found\n", arg);
    return 0;
}