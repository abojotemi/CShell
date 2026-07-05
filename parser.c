#define _POSIX_C_SOURCE 200809L
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "command.h"

#define MAX_INPUT 1024

Command *tokenize(char *args)
{
    char *saveptr, *token;
    size_t capacity = 4;
    char **arg_list = malloc(sizeof(char *) * capacity);
    char **tmp;
    if (arg_list == NULL)
        return NULL;
    size_t i;
    for (token = strtok_r(args, " ", &saveptr), i = 0; token != NULL; token = strtok_r(NULL, " ", &saveptr))
    {
        if ((i + 2) >= capacity)
        {
            capacity *= 2;
            tmp = realloc(arg_list, sizeof(char *) * capacity);
            if (tmp == NULL)
            {
                free(arg_list);
                return NULL;
            }
            arg_list = tmp;
        }
        arg_list[i++] = token;
    };
    arg_list[i] = NULL;

    return create_command(i, arg_list, NULL, NULL);
}

Command *parse_line(char *input)
{
    fgets(input, MAX_INPUT, stdin);
    size_t len = strlen(input);
    if (len <= 1)
        return NULL;
    input[len - 1] = '\0';
    Command *args = tokenize(input);
    return args;
}