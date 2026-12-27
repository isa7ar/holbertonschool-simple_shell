#include "shell.h"

/**
 * count_tokens - counts the words in a line
 * @line: the line to scan
 *
 * Return: number of words separated by spaces, tabs or newlines
 */
static size_t count_tokens(const char *line)
{
	size_t n = 0;
	int in_word = 0;

	while (*line)
	{
		if (*line == ' ' || *line == '\t' || *line == '\n')
			in_word = 0;
		else if (!in_word)
		{
			in_word = 1;
			n++;
		}
		line++;
	}
	return (n);
}

/**
 * split_line - splits a line into a NULL-terminated array of words
 * @line: the line to split (modified by strtok)
 *
 * Return: a malloc'd array of pointers into @line, or NULL on failure
 */
char **split_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	args = malloc(sizeof(char *) * (count_tokens(line) + 1));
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
 * free_args - frees an array returned by split_line
 * @args: the array (the words point into the line, not freed here)
 */
void free_args(char **args)
{
	free(args);
}
