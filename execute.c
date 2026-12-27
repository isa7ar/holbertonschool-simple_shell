#include "shell.h"

/**
 * print_error - prints an error message in the same format as sh
 * @prog: name of the shell (argv[0])
 * @count: line number of the command
 * @cmd: the command that failed
 * @msg: the error description
 */
void print_error(char *prog, unsigned long count, char *cmd, char *msg)
{
	fprintf(stderr, "%s: %lu: %s: %s\n", prog, count, cmd, msg);
}

/**
 * execute - finds and runs a command in a child process
 * @args: NULL-terminated command and arguments
 * @prog: name of the shell (argv[0]), for error messages
 * @count: line number of the command, for error messages
 *
 * Description: fork is only called when the command exists.
 * Return: the exit status of the command, 127 if not found,
 * 126 if it cannot be executed
 */
int execute(char **args, char *prog, unsigned long count)
{
	char *path;
	pid_t pid;
	int wstatus;

	path = find_command(args[0]);
	if (path == NULL)
	{
		print_error(prog, count, args[0], "not found");
		return (127);
	}
	if (access(path, X_OK) != 0)
	{
		print_error(prog, count, args[0], "Permission denied");
		free(path);
		return (126);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		print_error(prog, count, args[0], "Permission denied");
		free(path);
		_exit(126);
	}
	free(path);
	if (waitpid(pid, &wstatus, 0) == -1)
		return (1);
	if (WIFEXITED(wstatus))
		return (WEXITSTATUS(wstatus));
	return (128 + WTERMSIG(wstatus));
}
