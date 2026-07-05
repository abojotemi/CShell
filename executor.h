#ifndef EXECUTOR_H
#define EXECUTOR_H

typedef struct Command Command;

void execute_builtin(Command *inp);
void execute_external(Command *inp);
void execute(Command *inp);
#endif