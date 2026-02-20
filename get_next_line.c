#include "get_next_line.h"

static char	*extract_line(char *stash)
{
	char	*newline;
	char	*line;

	newline = ft_strchr(stash, '\n');
	if (newline)
		line = ft_substr(stash, 0, newline - stash + 1);
	else
		line = ft_substr(stash, 0, ft_strlen(stash));
	if (!line || line[0] == '\0')
	{
		free(line);
		return (NULL);
	}
	return (line);
}

static char	*update_stash(char *stash)
{
	char	*newline;
	char	*new_stash;

	newline = ft_strchr(stash, '\n');
	if (!newline)
	{
		free(stash);
		return (NULL);
	}
	new_stash = ft_substr(stash, newline - stash + 1, ft_strlen(newline + 1));
	free(stash);
	if (!new_stash || new_stash[0] == '\0')
	{
		free(new_stash);
		return (NULL);
	}
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = update_stash(stash);
	return (line);
}
