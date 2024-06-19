/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_attributes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 21:20:11 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/19 17:43:08 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/**
 * @brief checks direction of wall texture;
 * @return type of direction, -1 when not found;
*/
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

/**
 * @brief validate texture and saves convert colors in double array;
 * @return error msg or NULL by success;
*/
char	*save_texture(mlx_texture_t *texture, int32_t tex[TEX_SIZE][TEX_SIZE])
{
	int	x;
	int	y;
	int	i;
	int	rgba[4];

	if (texture->height < TEX_SIZE || texture->width < TEX_SIZE)
		return ("Error\nTexture is too small");
	y = -1;
	while (++y < TEX_SIZE)
	{
		x = -1;
		while (++x < TEX_SIZE)
		{
			i = 4 * (texture->width * y + x);
			rgba[0] = texture->pixels[i];
			rgba[1] = texture->pixels[i + 1];
			rgba[2] = texture->pixels[i + 2];
			rgba[3] = texture->pixels[i + 3];
			tex[y][x] = get_color_parser(rgba[0], rgba[1], rgba[2], rgba[3]);
		}
	}
	return (NULL);
}

/**
 * @brief get right path and load png in texture;
 * @param type corresponding direction of path to wall texture; 
 * @return error msg or NULL is success;
*/
char	*set_wall_texture(t_cube *cube, char *line, int type)
{
	char			*path;
	mlx_texture_t	*texture;
	char			*err_msg;

	path = ft_strtrim(line, " \n");
	if (path == NULL)
		return ("Error\nMalloc error in set_wall_texture");
	if (is_valid_image(path) == FALSE)
	{
		free(path);
		return ("Error\nTexture file extension should be .png");
	}
	texture = mlx_load_png(path);
	free(path);
	if (texture == NULL)
		return ("Error\nCan't load texture file");
	err_msg = save_texture(texture, cube->textures[type]);
	mlx_delete_texture(texture);
	return (err_msg);
}

/**
 * @brief validate line with numbers;
 * @param rgb saves colors;
 * @return 0 when success, -1 when error;
*/
int	parse_colors(char *line, int rgb[3])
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
		rgb[i++] = num;
	}
	while (*line == ' ')
		line++;
	if (*line != '\n')
		return (-1);
	return (0);
}

/**
 * @brief checks numbers for color of floor / ceiling and saves it;
 * @param type bigger than 3, ceiling or floor;
 * @return error msg or NULL by success;
*/
char	*set_color_attr(t_cube *cube, char *line, int type)
{
	int	rgb[3];

	if (parse_colors(line, rgb) == -1)
		return ("Error\nColor attribute is invalid");
	if (type == 4)
		cube->floor_color = get_color_parser(rgb[0], rgb[1], rgb[2], 255);
	else
		cube->ceiling_color = get_color_parser(rgb[0], rgb[1], rgb[2], 255);
	return (NULL);
}

/**
 * @brief all aspects from the attributes and saves right value;
 * @param attr_is_set collection to save  when a attribute is found;
 * @return error msg or NULL by success;
*/
char	*set_one_attribute(t_cube *cube, char **line_ptr, char *attr_is_set)
{
	char	*line;
	int		type;
	char	*err_msg;

	if (*line_ptr == NULL)
		return ("Error\nCan't parse all map attributes");
	err_msg = NULL;
	line = *line_ptr;
	while (*line == ' ')
		line++;
	type = find_attr_type(line);
	if (type >= 0 && attr_is_set[type] == '1')
		err_msg = "Error\nMap attributes set twice";
	else if (type >= 0 && type <= 3)
		err_msg = set_wall_texture(cube, line + 2, type);
	else if (type > 3)
		err_msg = set_color_attr(cube, line + 1, type);
	free(*line_ptr);
	if (type == -1)
		return ("Error\nIncorrect attribute type");
	attr_is_set[type] = '1';
	return (err_msg);
}
