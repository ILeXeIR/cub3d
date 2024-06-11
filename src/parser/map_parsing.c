/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   map_parsing.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 19:34:46 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/11 20:19:48 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_empty_string(char *line)
{
	while (*line == ' ')
		line++;
	if (*line == '\n' || *line == '\0')
		return (1);
	return (0);
}

int	add_map_string(t_list **map_strings, char *line, int *len)
{
	t_list	*new_node;

	if (is_empty_string(line) == 1)
		return (1);
	new_node = ft_lstnew(line);
	if (new_node == NULL)
	{
		free(line);
		ft_lstclear(map_strings, &free);
		return (0);
	}
	ft_lstadd_back(map_strings, new_node);
	*len += 1;
	return (0);
}

int	get_map_attributes(t_cube *cube, char *line);
{
	
}

char	*get_map_strings(int fd, t_list **map_strings, t_cube *cube, int *len)
{
	char	*line;
	int		phase;

	*map_strings = NULL;
	line = get_next_line(fd);
	if (line == NULL)
		return ("Error\nEmpty map");
	*len = 0;
	phase = 1;
	while (line != NULL)
	{
		if (phase == 1)
			phase += get_map_attributes(cube, line);
		if (phase == 2)
			phase += add_map_string(map_strings, line, len);
		if (phase == 3 && is_empty_string(line) != 1)
			phase = 0;
		if (phase != 2)
			free(line);
		if (phase == 0)
			return ("Error\nMap format is incorrect");
		line = get_next_line(fd);
	}
	return (NULL);
}

static int	create_map(t_cube *cube, t_list *map_strings, int len)
{
	int		i;
	char	*line;

	cube->map = (char **)malloc(len * sizeof(char *));
	if (cube->map == NULL)
		return (1);
	cube->map_height = len;
	i = 0;
	while (i < len)
	{
		line = ft_strtrim((char *)map_strings->content, "\n");
		cube->map[i++] = line;
		if (line == NULL)
			return (1);
		map_strings = map_strings->next;
	}
	cube->map_width = ft_strlen(cube->map[0]);
	return (0);
}

int	process_map_strings(t_cube *cube, t_list *map_strings, int len)
{
	
}

void	parse_map(t_cube *cube, char *filepath)
{
	int		fd;
	t_list	*map_strings;
	int		len;
	char	*err_msg;

	len = ft_strlen(filepath);
	if (len < 5 || ft_strncmp(filepath + len - 4, ".cub", 4) != 0)
		clean_and_exit(cube, 1, "Error\nFile extension should be .cub");
	fd = open(filepath, O_RDONLY);
	if (fd == -1)
		clean_and_exit(cube, 1, "Error\nCan't open file");
	err_msg = get_map_strings(fd, &map_strings, cube, &len);
	close(fd);
	// if (map_strings == NULL)
	// 	clean_and_exit(cube, 1, "Error\nget_map_strings");
	if (err_msg == NULL)
		err_msg = create_map(cube, map_strings, len);
	ft_lstclear(&map_strings, &free);
	if (err_msg != NULL)
		clean_and_exit(cube, 1, err_msg);
}
