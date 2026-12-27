#include "shell.h"

/**
 * _getenv - gets the value of an environment variable
 * @name: name of the variable
 *
 * Return: pointer to the value inside environ, or NULL if not set
 */
char *_getenv(const char *name)
{
	size_t len = strlen(name);
	int i;

	for (i = 0; environ != NULL && environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * is_executable - checks that a path is a regular file we may execute
 * @path: the path to check
 *
 * Return: 1 if executable, 0 otherwise
 */
static int is_executable(const char *path)
{
	struct stat st;

	if (stat(path, &st) == 0 && S_ISREG(st.st_mode) && access(path, X_OK) == 0)
		return (1);
	return (0);
}

/**
 * build_path - joins a directory and a command with a '/'
 * @dir: the directory (empty means the current directory)
 * @dlen: length of @dir
 * @cmd: the command name
 *
 * Return: a malloc'd full path, or NULL on failure
 */
static char *build_path(const char *dir, size_t dlen, const char *cmd)
{
	char *full;
	size_t clen = strlen(cmd);

	if (dlen == 0)
	{
		dir = ".";
		dlen = 1;
	}
	full = malloc(dlen + clen + 2);
	if (full == NULL)
		return (NULL);
	memcpy(full, dir, dlen);
	full[dlen] = '/';
	memcpy(full + dlen + 1, cmd, clen + 1);
	return (full);
}

/**
 * find_command - finds the full path of a command
 * @cmd: the command typed by the user
 *
 * Description: a command containing '/' is used as given; otherwise
 * each directory of PATH is searched (an empty entry means the current
 * directory). If PATH is not set, the command is not found.
 * Return: a malloc'd path the caller must free, or NULL if not found
 */
char *find_command(char *cmd)
{
	char *path, *full;
	const char *start, *end;

	if (strchr(cmd, '/') != NULL)
	{
		if (access(cmd, F_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path = _getenv("PATH");
	if (path == NULL)
		return (NULL);
	start = path;
	while (1)
	{
		end = strchr(start, ':');
		if (end == NULL)
			end = start + strlen(start);
		full = build_path(start, end - start, cmd);
		if (full == NULL)
			return (NULL);
		if (is_executable(full))
			return (full);
		free(full);
		if (*end == '\0')
			break;
		start = end + 1;
	}
	return (NULL);
}
