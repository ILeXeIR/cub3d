/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/21 13:47:56 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/21 14:31:49 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	get_animation_color(mlx_texture_t *png, uint32_t x, uint32_t y)
{
	int	i;
	int	rgba[4];

	i = 4 * (png[0].height * y + x);
	rgba[0] = png->pixels[i];
	rgba[1] = png->pixels[i + 1];
	rgba[2] = png->pixels[i + 2];
	rgba[3] = png->pixels[i + 3];
	if (rgba[3] == 0)
		return (-1);
	return (get_color_parser(rgba[0], rgba[1], rgba[2], rgba[3]));	
}

void	draw_animation(t_cube *cube)
{
	int			color;
	t_direction	side;
	uint32_t	x;
	uint32_t	y;

	y = 0;
	side = 0;
	if (cube->frames % 3 == 0)
	{
		cube->frame_nr++;
		if (cube->frame_nr == 3)
			cube->frame_nr = 0;
	}
	while (y < HEIGHT && y < cube->png.fire_png[cube->frame_nr]->height)
	{
		x = 0;
		while (x < WIDTH && x < cube->png.fire_png[cube->frame_nr]->width)
		{
				raycasting_animation(cube, x, &side);
				color = get_animation_color(cube->png.fire_png[cube->frame_nr], x, y);
				if (x < WIDTH && y < HEIGHT && color != -1)
					mlx_put_pixel(cube->image, x + 200, y + 200, color);
			x++;
		}
		y++;
	}
}