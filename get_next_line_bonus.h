#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define MAX_FD 1024

char	*get_next_line(int fd);
char	*ft_strjoin_bonus(char *s1, char *s2);
char	*ft_strchr_bonus(char *s, int c);
size_t	ft_strlen_bonus(char *s);
char	*ft_substr_bonus(char *s, unsigned int start, size_t len);

#endif
