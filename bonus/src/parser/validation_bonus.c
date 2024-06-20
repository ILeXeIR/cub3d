/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 14:52:15 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/20 15:18:24 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

/**
 * @brief checks if a door is (only) placed between two walls;
 * @return 0 if correct, 1 if not placed correct;
*/
int	check_doors(t_cube *cube)
{
	int	i;
	int	j;

	i = 0;
	while (i < cube->map_height)
	{
		j = 0;
		while (j < cube->map_width)
		{
			if (cube->map[i][j] == 'D')
			{
				if (cube->map[i + 1][j] == '1' && cube->map[i - 1][j] == '1')
				{
					if (cube->map[i][j + 1] == '1' || cube->map[i][j - 1] == '1')
						return (1);
				}
				else if (cube->map[i][j + 1] == '1' && cube->map[i][j - 1] == '1')
				{
					if (cube->map[i + 1][j] == '1' || cube->map[i - 1][j] == '1')
						return (1);
				}
				else
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}
