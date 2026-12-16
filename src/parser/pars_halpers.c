#include "parser.h"

/* If the char under the cursor is c: step over it, return 1. Else 0. */
int	eat(const char **s, char c)
{
	if (**s != c)
		return (0);
	(*s)++;
	return (1);
}

/* Skip blanks between two fields. At least one is required. */
int	sep(const char **s)
{
	int	n;

	n = 0;
	while (char_class(**s) == K_SPACE)
	{
		(*s)++;
		n++;
	}
	return (n > 0);
}

/*
** Only blanks and an optional # comment may follow the last field.
** The cursor stays ON the '\n': the main loop steps over it.
*/
int	end_of_line(const char **s)
{
	while (char_class(**s) == K_SPACE)
		(*s)++;
	if (char_class(**s) == K_HASH)
		while (**s && **s != '\n')
			(*s)++;
	return (char_class(**s) == K_ENDL || char_class(**s) == K_EOS);
}

/*
** Does the line start with this identifier followed by a blank?
** Yes: move the cursor past the identifier, return 1. No: return 0.
*/
int	id_is(const char **s, const char *id)
{
	int	i;

	i = 0;
	while (id[i] && (*s)[i] == id[i])
		i++;
	if (id[i] != '\0' || char_class((*s)[i]) != K_SPACE)
		return (0);
	*s += i;
	return (1);
}



