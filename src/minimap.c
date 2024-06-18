/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 18:13:41 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/18 13:48:41 by mvan-ess         ###   ########.fr       */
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

typedef struct s_minimap
{
	int		width;
	int		height;
	double	start_x;
	double	start_y;
}	t_minimap;


void	draw_minimap(t_cube *cube)
{
	t_minimap	mm;
	int			color;
	int			x;
	int			y;
	double		start_map_x;
	double		start_map_y;
	double		map_x;
	double		map_y;
	
	mm.width = WIDTH / 5;
	mm.height = HEIGHT / 5;
	start_map_x = cube->pc->pos_x - (mm.width / 2.0 / MM_PIXEL);
	start_map_y = cube->pc->pos_y - (mm.height / 2.0 / MM_PIXEL);
	y = 0;
	while (y < mm.height)
	{
		x = 0;
		while (x < mm.width)
		{
			map_x = start_map_x + (x / MM_PIXEL);
			map_y = start_map_y + (y / MM_PIXEL);
			if (map_x >= 0 && map_x < cube->map_width && map_y >= 0 && map_y < cube->map_height)
			{
				color = color_map(cube->map[(int)map_y][(int)map_x]);
				mlx_put_pixel(cube->image, x, y, color);
			}
			else
				mlx_put_pixel(cube->image, x, y, 0x0);
			x += 1;
		}
		y += 1;
	}
	draw_player(cube, mm.width / 2, mm.height / 2, 0xFFFFFFFF);
}

void	draw_minimap2(t_cube *cube)
{
	int	color;
	int	y;
	int	x;
	int	x_max;
	int	y_max;
	int	len;

	y = 0;
	x = 0;
	// get_miniscreen_size(cube, &y, &x);
	y_max = y + 4;
	x_max = x + 4;
	printf("x = %d, y = %d\n", x, y);
	while (y < y_max)
	{
		x = x_max - 4;
		len = ft_strlen(cube->map[y]);
		while (x < x_max)
		{
			color = color_map(cube->map[y][x]);
			draw_square(cube, y * MM_PIXEL, x * MM_PIXEL, color);
			x++;
		}
		y++;
	}
	draw_player(cube, cube->pc->pos_y * MM_PIXEL, cube->pc->pos_x * MM_PIXEL, 0xFFFFFFFF);
}

