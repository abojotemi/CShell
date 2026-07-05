#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "executor.h"
#include "command.h"
#include "builtins.h"

void execute_builtin(Command *inp)
{
    inp->builtin->func(inp);
}

void execute_external(Command *inp)
{
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        return;
    }
    if (pid == 0)
    {
        execv(inp->path, inp->argv);

        perror(inp->path);
        _exit(EXIT_FAILURE);
    }
    int status;
    while (waitpid(pid, NULL, 0) == -1);
}
void execute(Command *inp)
{
    if (inp->builtin != NULL)
        execute_builtin(inp);
    else if (inp->path != NULL)
        execute_external(inp);
    else
        printf("%s: command not found\n", inp->argv[0]);
}
