#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

/* parse.c */
char **split_line(char *line);
void free_args(char **args);

/* path.c */
char *_getenv(const char *name);
char *find_command(char *cmd);

/* execute.c */
int execute(char **args, char *prog, unsigned long count);
void print_error(char *prog, unsigned long count, char *cmd, char *msg);

/* builtins.c */
int handle_builtin(char **args, char *line, int status);
void print_env(void);

#endif /* SHELL_H */
