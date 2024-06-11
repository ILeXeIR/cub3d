/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 18:13:41 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/11 18:21:02 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	color_map(char c)
{
	if (c == '1')
		return (0x00000033);
	return (0x006633FF);
}

void	draw_square(t_cube *cube, int start_i, int start_j, int color)
{
	int	j;
	int	i;

	i = start_i;
	while (i < start_i + 25)
	{
		j = start_j;
		while (j < start_j + 25)
		{
			mlx_put_pixel(cube->image, j, i, color);
			j++;
		}
		i++;
	}
}

void	draw_minimap(t_cube *cube)
{
	int	color;
	int	i;
	int	j;

	i = 0;
	while (i < cube->map_height)
	{
		j = 0;
		while (cube->map[i][j])
		{
			color = color_map(cube->map[i][j]);
			draw_square(cube, i * 25, j * 25, color);
			j++;
		}
		i++;
	}
	draw_square(cube, (cube->pc->pos_x - 0.5) * 25,
		(cube->pc->pos_y - 0.5) * 25, 0x00660066);
}
