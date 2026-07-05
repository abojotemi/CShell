#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "path.h"

char *find_exec(char *arg)
{
    char *path = getenv("PATH"), *saveptr;
    if (path == NULL)
        return NULL;
    path = strdup(path);
    char *dir;
    for (dir = strtok_r(path, ":", &saveptr); dir != NULL; dir = strtok_r(NULL, ":", &saveptr))
    {
        int d_length = strlen(dir) + 2 + strlen(arg);
        char *fpath = malloc(d_length);
        if (fpath == NULL)
        {
            free(path);
            return NULL;
        }

        snprintf(fpath, d_length, "%s/%s", dir, arg);
        if (access(fpath, X_OK) == 0)
        {
            free(path);
            return fpath;
        }
        free(fpath);
    }
    free(path);
    return NULL;
}