#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>
#include "builtins.h"
#include "command.h"
#include "executor.h"
#include "parser.h"
#include "path.h"
#include "resolver.h"

#define MAX_INPUT 1024

int main(int argc, char *argv[])
{
  // Flush after every printf
  setbuf(stdout, NULL);

  // TODO: Uncomment the code below to pass the first stage
  char input[MAX_INPUT];
  while (1)
  {
    printf("$ ");
    Command *inp = parse_line(input);
    if (inp == NULL)
      continue;
    resolve(inp);
    execute(inp);
    destroy_command(inp);
  }

  return 0;
}
