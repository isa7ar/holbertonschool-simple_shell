#include "shell.h"

/**
 * main - entry point of the simple shell
 * @argc: number of arguments (unused)
 * @argv: argument vector, argv[0] is used in error messages
 *
 * Return: exit status of the last command executed
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	ssize_t nread;
	unsigned long count = 0;
	int status = 0, interactive = isatty(STDIN_FILENO);

	(void)argc;
	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);
		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		count++;
		args = split_line(line);
		if (args == NULL)
			continue;
		if (args[0] == NULL)
		{
			free_args(args);
			continue;
		}
		if (handle_builtin(args, line, status) == 0)
		{
			status = 0;
			free_args(args);
			continue;
		}
		status = execute(args, argv[0], count);
		free_args(args);
	}
	free(line);
	return (status);
}
