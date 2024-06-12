/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   map_parsing.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 19:34:46 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/12 21:00:24 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int32_t	get_color(int32_t r, int32_t g, int32_t b, int32_t a)
{
	return (r << 24 | g << 16 | b << 8 | a);
}

t_bool	is_empty_string(char *line)
{
	while (*line == ' ')
		line++;
	if (*line == '\n' || *line == '\0')
		return (TRUE);
	return (FALSE);
}

void	skip_empty_strings(char **line, int fd)
{
	while (*line != NULL)
	{
		if (is_empty_string(*line) == FALSE)
			break ;
		free(*line);
		*line = get_next_line(fd);
	}
}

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

int	find_attr_type(char *line)
{
	const char	attrs[6][3] = {"NO\0", "SO\0", "WE\0", "EA\0", "F\0", "C\0"};
	int			type;

	type = 0;
	while (type < 6)
	{
		if (ft_strncmp(line, attrs[type], ft_strlen(attrs[type])) == 0)
			return (type);
		type++;
	}
	return (-1);
}

t_bool	is_valid_image(char *path)
{
	if (path == NULL || *path == '\0')
		return (FALSE);
	return (TRUE);
}

int	set_wall_texture(t_cube *cube, char *line, int type)
{
	char	*path;

	path = ft_strtrim(line, " \n");
	if (is_valid_image(path) == FALSE)
	{
		if (path != NULL)
			free(path);
		return (-1);
	}
	cube->textures[type] = path;
	return (type);
}

int	parse_colors(char *line, int colors[3])
{
	int	i;
	int	num;

	i = 0;
	while (i < 3)
	{
		num = 0;
		while (*line == ' ')
			line++;
		if (ft_isdigit(*line) == 0)
			return (-1);
		while (ft_isdigit(*line) > 0 && num < 256)
		{
			num = num * 10 + (*line - '0');
			line++;
		}
		if (num > 255 || (i < 2 && *line != ','))
			return (-1);
		if (i < 2 && *line == ',')
			line++;
		colors[i++] = num;
	}
	while (*line == ' ')
		line++;
	if (*line != '\n')
		return (-1);
	return (0);
}


int	set_color_attr(t_cube *cube, char *line, int type)
{
	int	colors[3];

	if (parse_colors(line, colors) == -1)
		return (-1);
	if (type == 4)
		cube->floor_color = get_color(colors[0], colors[1], colors[2], 255);
	else
		cube->ceiling_color = get_color(colors[0], colors[1], colors[2], 255);
	return (type);
}

int	set_one_attribute(t_cube *cube, char **line_ptr, char *attr_is_set)
{
	char	*line;
	int		type;

	if (*line_ptr == NULL)
		return (1);
	line = *line_ptr;
	while (*line == ' ')
		line++;
	type = find_attr_type(line);
	if (attr_is_set[type] == '1')
		type = -1;
	if (type >= 0 && type <= 3)
		type = set_wall_texture(cube, line + 2, type);
	else if (type > 3)
		type = set_color_attr(cube, line + 1, type);
	free(*line_ptr);
	if (type == -1)
		return (1);
	attr_is_set[type] = '1';
	return (0);
}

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
