#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include "shell.h"

/**
 * parse_line - Split a line into arguments
 * @line: Input line
 *
 * Return: Array of arguments or NULL on failure
 */
char **parse_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	args = malloc((strlen(line) + 1) * sizeof(char *));
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\n");
	while (token != NULL)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\n");
	}
	args[i] = NULL;

	return (args);
}

/**
 * execute_command - Execute a command in a child process
 * @args: Command and arguments
 * @name: Name of the shell
 *
 * Return: Exit status of the command
 */
int execute_command(char **args, char *name)
{
	pid_t pid;
	int status, error;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		error = errno;
		perror(name);
		_exit(error == ENOENT ? 127 : 126);
	}
	while (waitpid(pid, &status, 0) == -1)
	{
		if (errno != EINTR)
		{
			perror(name);
			return (1);
		}
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/**
 * main - Entry point of the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	int interactive, status = 0;

	(void)argc;
	interactive = isatty(STDIN_FILENO);
	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);
		if (getline(&line, &len, stdin) == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		args = parse_line(line);
		if (args == NULL)
		{
			free(line);
			return (1);
		}
		if (args[0] != NULL)
			status = execute_command(args, argv[0]);
		free(args);
	}
	free(line);
	return (status);
}
