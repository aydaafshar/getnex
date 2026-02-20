#include "get_next_line_bonus.h"

static char	*extract_line(char *stash)
{
	char	*newline;
	char	*line;

	newline = ft_strchr_bonus(stash, '\n');
	if (newline)
		line = ft_substr_bonus(stash, 0, newline - stash + 1);
	else
		line = ft_substr_bonus(stash, 0, ft_strlen_bonus(stash));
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

	newline = ft_strchr_bonus(stash, '\n');
	if (!newline)
	{
		free(stash);
		return (NULL);
	}
	new_stash = ft_substr_bonus(stash, newline - stash + 1,
			ft_strlen_bonus(newline + 1));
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
	static char	*stash[MAX_FD];
	char		*buf;
	char		*tmp;
	ssize_t		bytes_read;
	char		*line;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr_bonus(stash[fd], '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buf);
			free(stash[fd]);
			stash[fd] = NULL;
			return (NULL);
		}
		buf[bytes_read] = '\0';
		tmp = ft_strjoin_bonus(stash[fd], buf);
		free(stash[fd]);
		stash[fd] = tmp;
	}
	free(buf);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	stash[fd] = update_stash(stash[fd]);
	return (line);
}
