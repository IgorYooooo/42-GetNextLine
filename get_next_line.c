#include "get_next_line.h"

char	*ft_strjoin_frees(char *stash, char *str_temp)
{
	char	*new;

	new = ft_strjoin(stash, str_temp);
	free(stash);
	return (new);
}

char	*ft_update_stash(char **stash)
{
	int		i;
	char	*line;
	char	*stash_temp;

	i = 0;
	if (!*stash || **stash == '\0')
		return (NULL);
	while ((*stash)[i] != '\0' && (*stash)[i] != '\n')
		i++;
	line = malloc(i + 2);
	if (!line)
		return (NULL);
	i = 0;
	while ((*stash)[i] != '\0' && (*stash)[i] != '\n')
	{
		line[i] = (*stash)[i];
		i++;
	}
	if ((*stash)[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	stash_temp = ft_strdup(*stash + i);
	free(*stash);
	*stash = stash_temp;
	return (line);
}

char	*get_stash_till_n(int fd, char *stash)
{
	char	*str_temp;
	int		read_len;

	str_temp = malloc(BUFFER_SIZE + 1);
	if (!str_temp)
		return (NULL);
	read_len = 1;
	while (read_len > 0)
	{
		read_len = read(fd, str_temp, BUFFER_SIZE);
		if (read_len == -1)
		{
			free(str_temp);
			free(stash);
			return (NULL);
		}
		str_temp[read_len] = '\0';
		stash = ft_strjoin_frees(stash, str_temp);
		if (!stash || ft_strchr(stash, '\n'))
			break ;
	}
	free(str_temp);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line_readed;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash)
		stash = ft_strdup("");
	stash = get_stash_till_n(fd, stash);
	if (!stash)
		return (NULL);
	line_readed = ft_update_stash(&stash);
	if (!stash || stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
	}
	return (line_readed);
}

int	main(int argc, char *argv[])
{
	int		fd;
	char	*line;
	int		i;

	i = 1;
	if (argc == 1)
	{
		fd = open("LoremIpsum.txt", O_RDONLY);
		while ((line = get_next_line(fd)) != NULL)
		{
			printf("%s", line);
			free(line);
		}
		close(fd);
	}
	else
	{
		while (i < argc)
		{
			printf("%d: %s", i, argv[i]);
			printf("\n");
			i++;
		}
	}
	return (0);
}
