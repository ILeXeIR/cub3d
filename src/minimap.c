/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 18:13:41 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/13 13:41:30 by mvan-ess         ###   ########.fr       */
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
	while (i < start_i + MM_PIXEL)
	{
		j = start_j;
		while (j < start_j + MM_PIXEL)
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
	int	y;
	int	x;
	int	len;

	x = 0;
	while (x < cube->map_height)
	{
		y = 0;
		len = ft_strlen(cube->map[x]);
		while (y < len)
		{
			color = color_map(cube->map[x][y]);
			draw_square(cube, x * MM_PIXEL, y * MM_PIXEL, color);
			y++;
		}
		x++;
	}
	// draw_square(cube, (cube->pc->pos_x - 0.5) * 25,
	// 	(cube->pc->pos_y - 0.5) * 25, 0x00660066);
	mlx_image_to_window(cube->mlx, cube->pc->img, (cube->pc->pos_x - 0.5)
		* MM_PIXEL, (cube->pc->pos_y - 0.5) * MM_PIXEL);
}
