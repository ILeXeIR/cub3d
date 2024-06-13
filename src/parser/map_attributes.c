/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   map_attributes.c                                   :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/12 21:20:11 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/13 16:42:53 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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
			num = num * 10 + (*line++ - '0');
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
		cube->floor_color = get_color_parser(colors[0], colors[1], colors[2], 255);
	else
		cube->ceiling_color = get_color_parser(colors[0], colors[1], colors[2], 255);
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
