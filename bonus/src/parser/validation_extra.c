/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_extra.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 11:19:47 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/19 12:02:56 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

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
				if (cube->map[i][j - 1] == '1' && cube->map[i][j + 1] == '1')
				{
					if (cube->map[i - 1][j] == '1' || cube->map[i + 1][j] == '1')
						return (1);
				}
				if (cube->map[i - 1][j] == '1' && cube->map[i + 1][j] == '1')
				{
					if (cube->map[i][j - 1] == '1' || cube->map[i][j + 1] == '1')
						return (1);
				}
			}
			j++;
		}
		i++;
	}
}