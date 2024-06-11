/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_details.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 10:28:25 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/11 15:42:50 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/**
 * @brief compares the founded type with the directions or ceiling/floor;
*/
static int	check_type(char type[2], int j)
{
	if (j == 2 && ft_strncmp(type, "NO", 2) == 0)
		return (1);
	else if (j == 2 && ft_strncmp(type, "SO", 2) == 0)
		return (2);
	else if (j == 2 && ft_strncmp(type, "WE", 2) == 0)
		return (3);
	else if (j == 2 && ft_strncmp(type, "EA", 2) == 0)
		return (4);
	else if (j == 1 && type[0] == 'C')
		return (5);
	else if (j == 1 && type[0] == 'F')
		return (6);
	return (0);
}

/**
 * @brief saves the first capital letters to get the type;
 * @return type number, 1 - 6 or 0 by error and -1 if only spaces;
*/
static int	find_type(char *str, int *i)
{
	char	type[3];
	int		j;

	j = 0;
	ft_memset(type, '\0', sizeof(type));
	while (str[*i] && str[*i] == ' ')
		(*i)++;
	if (str[*i] == '\0' || str[*i] == '\n')
		return (-1);
	while (str[*i] && j < 2)
	{
		if (str[*i] >= 'A' && str[*i] <= 'Z')
		{
			type[j] = str[*i];
			j++;
		}
		else if (str[*i] != ' ' && ft_isdigit(str[*i]) != 1)
			return (0);
		if (j == 1 && (type[0] == 'C' || type[0] == 'F'))
			return (check_type(type, j));
		(*i)++;
	}
	return (check_type(type, j));
}

/**
 * @brief gets the path and saves the image;
*/
static int	get_path(t_cube *cube, char *str, int i, int type)
{
	char	*path;

	if (type < 1 || type > 4)
		return (0);
	while (i)
	{
		str++;
		i--;
	}
	path = ft_strtrim(str, " ");
	if (!path)
		return (1);
	// cube->image = mlx_new_image(cube->mlx, WIDTH / 10, HEIGHT / 10);
	if (cube->style.dir[type - 1] == NULL)
		return (0); // 1!
	return (0);
}

/**
 * @brief saves the colors from floor and ceiling;
*/
static int	get_color(t_cube *cube, char *str, int i, int type)
{
	int	j;

	if (type < 5)
		return (0);
	while (i)
	{
		str++;
		i--;
	}
	j = 0;
	while (*str && j < 3)
	{
		cube->style.fc[type - 5][j] = ft_atoi(str);
		j++;
		while (*str && *str != ',')
			str++;
	}
	if (j != 3)
		return (1);
	return (0);
}

/**
 * @brief walks through the lines and catches the first lines till the map;
*/
int	get_details(t_cube *cube, t_list **map_strings, int *num)
{
	int		nr;
	int		found_detail;
	int		i;

	found_detail = 0;
	while (*map_strings && found_detail < 6)
	{
		i = 0;
		if ((*map_strings)->content != NULL)
		{
			nr = find_type((char *)(*map_strings)->content, &i);
			if (nr == 0)
				return (1);
			if (get_color(cube, (char *)(*map_strings)->content, i, nr))
				return (1);
			if (get_path(cube, (char *)(*map_strings)->content, i, nr))
				return (1);
			if (nr > 0)
				found_detail++;
		}
		*map_strings = (*map_strings)->next;
		(*num)--;
	}
	return (0);
}
