#ifndef PARSER_H
#define PARSER_H
#include <stdint.h>

typedef struct Command Command;

Command *tokenize(char *args);
Command *parse_line(char *input);
#endif