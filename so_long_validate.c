/*
I have added only these functions from so long and changed them a bit for cube. 
The other ones are not for cube. 
I don't think we have to check if all the floor fields are available for the player because we don't have to collect items.

*/

#include "cub3d.h"

static int	is_wrong_icon(char c, t_cube *cube, int *person)
{
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
		(*person)++;
	if (c == '0' || c == '1' || c == 'N'
		|| c == 'E' || c == 'S' || c == 'W')
		return (0);
	return (1);
}

/**
* @brief checks if there are other icon than wall or emptyness around emptyness;
* @return 1 if it is an other icon, 0 if not;
*/
int	check_wall(char **map, int height, int i, int j)
{
	if (i != 0)
	{
		if (map[i - 1][j] != '1' || map[i - 1][j] != ' ')
			return (1);
	}
	if (i != height - 1)
	{
		if (map[i + 1][j] != '1' || map[i + 1][j] != ' ')
			return (1);
	}
	if (j != 0)
	{
		if (map[i][j - 1] != '1' || map[i][j - 1] != ' ')
			return (1);
	}
	if (j != ft_strlen(map[i]) - 1)
	{
		if (map[i][j + 1] != '1' || map[i][j + 1] != ' ')
			return (1);
	}
	return (0);
}

/**
* @param height amount of lines in the map;
* @brief checks if the field is outlined with walls(1);
* @return 1 if there is a hole in the wall, 0 if not;
*/
int	find_wall(char **map, int height)
{
	int	i;
	int	j;

	i = 0;
	while (i < height)
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == ' ')
			{
				if (check_wall(map, height, i, j))
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

void	validate_map(t_cube *cube)
{
	if (find_wall(cube->map, cube->map_height))
		exit_program(cube, 1, "No valid wall\n");
}