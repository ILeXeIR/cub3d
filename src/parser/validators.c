/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   validators.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/12 21:16:35 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/13 20:10:32 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

t_bool	is_valid_image(char *path)
{
	if (path == NULL || *path == '\0')
		return (FALSE);
	return (TRUE);
}

t_bool	is_valid_row(char *row, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		while (row[i] == ' ')
			i++;
		if (row[i] == '0')
			return (FALSE);
		while (i < len && row[i] != ' ')
			i++;
		if (row[i - 1] == '0')
			return (FALSE);
	}
	return (TRUE);
}

void	copy_column(char *row, char **map, int x, int len)
{
	
}

char	*validate_map(t_cube *cube)
{
	int		i;
	char	*row;
	t_bool	flag;

	i = 0;
	while (i < cube->map_height)
	{
		if (is_valid_row(cube->map[i++], cube->map_width) == FALSE)
			return ("Error\nMap is invalid");
	}
	row = (char *)malloc(cube->map_height + 1);
	if (row == NULL)
		return ("Error\nMalloc error in validate_map");
	i = 0;
	flag = TRUE;
	while (i < cube->map_width && flag == TRUE)
	{
		copy_column(row, cube->map, i, cube->map_height);
		flag = is_valid_row(row, cube->map_height);
	}
	free(row);
	if (flag == FALSE)
		return ("Error\nMap is invalid");
	// check_corners();
	return (NULL);
}
