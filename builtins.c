#include "shell.h"

/**
 * print_env - prints the current environment, one variable per line
 */
void print_env(void)
{
	int i;

	for (i = 0; environ != NULL && environ[i] != NULL; i++)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
	}
}

/**
 * handle_builtin - runs a built-in command if args[0] is one
 * @args: NULL-terminated command and arguments
 * @line: the input line, freed before exiting
 * @status: exit status of the last command, used by exit
 *
 * Return: 0 if a built-in was run, -1 if args[0] is not a built-in
 */
int handle_builtin(char **args, char *line, int status)
{
	if (strcmp(args[0], "exit") == 0)
	{
		free(args);
		free(line);
		exit(status);
	}
	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		return (0);
	}
	return (-1);
}
