/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 18:13:41 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/14 08:06:43 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	color_map(char c)
{
	if (c == '1')
		return (0x00000033);
	return (0x006633FF);
}

void	draw_square(t_cube *cube, int start_y, int start_x, int color)
{
	int	y;
	int	x;

	y = start_y;
	while (y < start_y + MM_PIXEL)
	{
		x = start_x;
		while (x < start_x + MM_PIXEL)
		{
			mlx_put_pixel(cube->image, x, y, color);
			x++;
		}
		y++;
	}
}

void	draw_line(t_cube *cube, int start_y, int start_x, int color, int weight)
{
	int	x;
	int	y;

	x = 0;
	while (x < weight)
	{
		y = 0;
		while(y < weight)
		{
			mlx_put_pixel(cube->image, start_x + x, start_y + y, color);
			y++;
		}
		x++;
	}
}

void	draw_player(t_cube *cube, int start_y, int start_x, int color)
{
	int	line;
	
	line = 0;
	draw_line(cube, start_y, start_x, 0xFF0000FF, 8);
	while (line < 5)
	{
		start_y += (cube->pc->dir_y * start_y / cube->map_height);
		start_x += (cube->pc->dir_x * start_x / cube->map_width);
		if (start_y && start_x && start_y < (MM_PIXEL * cube->map_height) && start_x < (MM_PIXEL * cube->map_width))
			draw_line(cube, start_y, start_x, color, 3);
		line++;
	}
}

void	draw_minimap(t_cube *cube)
{
	int	color;
	int	y;
	int	x;
	int	len;

	y = 0;
	while (y < cube->map_height)
	{
		x = 0;
		len = ft_strlen(cube->map[y]);
		while (x < len)
		{
			color = color_map(cube->map[y][x]);
			draw_square(cube, y * MM_PIXEL, x * MM_PIXEL, color);
			x++;
		}
		y++;
	}
	draw_player(cube, cube->pc->pos_y * MM_PIXEL, cube->pc->pos_x * MM_PIXEL, 0xFFFFFFFF);
}
