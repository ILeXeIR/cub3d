/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   map_parsing.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 19:34:46 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/12 21:42:42 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	add_map_string(t_list **map_strings, char *line, int *len)
{
	t_list	*new_node;

	if (is_empty_string(line) == TRUE)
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

// static int	create_map(t_cube *cube, t_list *map_strings, int len)
// {
// 	int		i;
// 	char	*line;

// 	cube->map = (char **)malloc(len * sizeof(char *));
// 	if (cube->map == NULL)
// 		return (1);
// 	cube->map_height = len;
// 	i = 0;
// 	while (i < len)
// 	{
// 		line = ft_strtrim((char *)map_strings->content, "\n");
// 		cube->map[i++] = line;
// 		if (line == NULL)
// 			return (1);
// 		map_strings = map_strings->next;
// 	}
// 	cube->map_width = ft_strlen(cube->map[0]);
// 	return (0);
// }

// char	*get_map_strings(int fd, t_list **map_strings, t_cube *cube, int *len)
// {
// 	char	*line;
// 	int		phase;

// 	*map_strings = NULL;
// 	line = get_next_line(fd);
// 	if (line == NULL)
// 		return ("Error\nEmpty map");
// 	*len = 0;
// 	phase = 1;
// 	while (line != NULL)
// 	{
// 		if (phase == 1)
// 			phase += get_map_attributes(cube, line);
// 		if (phase == 2)
// 			phase += add_map_string(map_strings, line, len);
// 		if (phase == 3 && is_empty_string(line) != 1)
// 			phase = 0;
// 		if (phase != 2)
// 			free(line);
// 		if (phase == 0)
// 			return ("Error\nMap format is incorrect");
// 		line = get_next_line(fd);
// 	}
// 	return (NULL);
// }

char	*get_map_attributes(t_cube *cube, int fd, char **line)
{
	char	attr_is_set[7];

	*line = get_next_line(fd);
	if (*line == NULL)
		return ("Error\nEmpty map file");
	ft_strlcpy(attr_is_set, "000000", 7);
	while (ft_strncmp(attr_is_set, "111111", 6) != 0 && line != NULL)
	{
		skip_empty_strings(line, fd);
		if (set_one_attribute(cube, line, attr_is_set) != 0)
			break ;
		*line = get_next_line(fd);
	}
	if (ft_strncmp(attr_is_set, "111111", 6) != 0)
		return ("Error\nCan't parse all map attributes");
	skip_empty_strings(line, fd);
	return (NULL);
}

char	*process_file_strings(int fd, t_cube *cube, t_list **map_strings)
{
	char	*line;
	char	*err_msg;

	*map_strings = NULL;
	err_msg = get_map_attributes(cube, fd, &line);
	// if (err_msg == NULL)
	// 	err_msg = get_map_strings(fd, map_strings, cube, &line);
	if (err_msg != NULL)
		return (err_msg);
	skip_empty_strings(&line, fd);
	return (NULL);
	// if (line == NULL)
	// 	return (NULL);
	// free(line);
	// return ("Error\nNo lines allowed after map");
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
	err_msg = process_file_strings(fd, cube, &map_strings);
	close(fd);
	// if (err_msg == NULL)
	// 	err_msg = create_map(cube, map_strings, len);
	ft_lstclear(&map_strings, &free);
	if (err_msg != NULL)
		clean_and_exit(cube, 1, err_msg);
	printf("Walls\nN: %s\nS: %s\nW: %s\nE: %s\n", cube->textures[0], cube->textures[1], cube->textures[2], cube->textures[3]);
	printf("Floor: %X\nCeiling: %X\n", cube->floor_color, cube->ceiling_color);
}
