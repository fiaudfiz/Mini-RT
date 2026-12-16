#include "parser.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <stdio.h>

static bool	parse_error(const char *msg, int line)
{
	ft_putstr_fd("Error\n", 2);
	if (line > 0)
	{
		ft_putstr_fd("line ", 2);
		ft_putnbr_fd(line, 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd((char *)msg, 2);
	ft_putstr_fd("\n", 2);
	return (false);
}

static bool	has_rt_ext(const char *path)
{
	size_t	len;

	len = ft_strlen(path);
	return (len > 3 && path[len - 3] == '.' && path[len - 2] == 'r'
		&& path[len - 1] == 't' && path[len - 4] != '/');
}

/* Make the text buffer twice as big when it is full. */
static bool	grow_text(char **text, size_t *cap)
{
	char	*data;

	data = ft_realloc(*text, *cap + 1, *cap * 2 + 1);
	if (!data)
		return (false);
	*text = data;
	*cap *= 2;
	return (true);
}

static char	*read_all(int fd)
{
	char	*text;
	size_t	len;
	size_t	cap;
	ssize_t	r;

	cap = 4096;
	len = 0;
	text = malloc(cap + 1);
	if (!text)
		return (NULL);
	r = read(fd, text, cap);
	while (r > 0)
	{
		len += r;
		if (len == cap && !grow_text(&text, &cap))
		{
			free(text);
			return (NULL);
		}
		r = read(fd, text + len, cap - len);
	}
	if (r < 0)
	{
		free(text);
		return (NULL);
	}
	text[len] = '\0';
	return (text);
}

bool	parse_scene_file(const char *path, t_minirt *rt)
{
	t_parser	ps;
	char		*text;
	int			fd;
	bool		ok;
	struct timespec start;
    struct timespec end;

	clock_gettime(CLOCK_MONOTONIC, &start);
	if (!has_rt_ext(path))
		return (parse_error("scene file must end with .rt", 0));
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (parse_error("cannot open scene file", 0));
	text = read_all(fd);
	close(fd);
	if (!text)
		return (parse_error("cannot read scene file", 0));
	ps = (t_parser){text, 1, 0, 0, 0, rt};
	ok = parse_lines(&ps);
	free(text);
	if (!ok)
		return (parse_error("invalid line", ps.line));
	if (ps.count_c != 1)
		return (parse_error("the scene needs one camera C", 0));
	clock_gettime(CLOCK_MONOTONIC, &end);
    printf("Parseur time: %.3f seconds\n",
		(end.tv_sec - start.tv_sec)
		+ (end.tv_nsec - start.tv_nsec) / 1000000000.0);
	return (true);
}