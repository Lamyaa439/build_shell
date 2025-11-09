#include "main.h"

int main(int ac, char **argv)
{
	char *prompt = "#cisfun$ ";
	char *lineptr = NULL, *lineptr_copy = NULL; /*to store the address of the buffer holding whatever typed.*/
	size_t n = 0; /* to store the allocated size in bytes.*/
	ssize_t char_read;
	const char *delim = " \n"; /*the possible delimiters.*/
	int i, num_tokens = 0;
	char *token;

	(void)ac;

	while (1)/* create an infinite loop */
	{
		printf("%s", prompt);
		char_read = getline(&lineptr, &n, stdin);

		/* Handle EOF (Ctrl+D) or read error */
		if (char_read == -1)
		{
			printf("\n");
			return (-1);
		}
		/*allocate space to store a copy of the string read*/
		lineptr_copy = malloc(sizeof(char) * char_read);
		if (lineptr_copy == NULL)
		{
			perror("tsh: memory allocation error");
			return (-1);
		}
		/* copy lineptr to lineptr_copy */
		strcpy(lineptr_copy, lineptr);

		/*split the string (lineptr) into an array of words*/
		token = strtok(lineptr, delim);

		/* calculate the total number of tokens */
		while (token != NULL)
		{
			num_tokens++;
			token = strtok(NULL, delim);
		}
		num_tokens++;

		/* Allocate space to hold the array of strings (tokens).*/
		argv = malloc(sizeof(char *) * num_tokens);

		/* Store each token in the argv array */
		token = strtok(lineptr_copy, delim);

		for (i = 0; token != NULL; i++)
		{
			argv[i] = malloc(sizeof(char) * strlen(token));
			strcpy(argv[i], token);

			token = strtok(NULL, delim);
		}
		argv[i] = NULL;

		/* execute the command */
		execmd(argv);
	}

	/*free up allocated memory*/
	free(lineptr);
	free(lineptr_copy);
	return (0);
}
