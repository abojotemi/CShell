#include <stdlib.h>
#include "resolver.h"
#include "command.h"
#include "builtins.h"
#include "path.h"

void resolve(Command *inp)
{
  Builtin *builtin = find_builtin(inp->argv[0]);
  if (builtin != NULL)
  {
    inp->builtin = builtin;
    return;
  }

  char *f = find_exec(inp->argv[0]);
  if (f == NULL)
  {
    return;
  }
  inp->path = f;
}
