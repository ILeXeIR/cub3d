/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 17:25:15 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/21 14:28:11 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
- load image
- location image (random place in field, amount -> field size)
- 
- calculate size related to distance
- sort on distance (print from small to big)
- draw efter printing map if in plane range
*/

mlx_texture_t	*add_frame(char *file)
{
	mlx_texture_t	*texture;

	texture = mlx_load_png(file);
	return (texture);
}

int	get_fire(t_cube *cube)
{
	cube->png.fire_png[0] = add_frame("bonus/png/fire_0.png");
	if (!cube->png.fire_png[0])
		return (printf("check\n"));
	cube->png.fire_png[1] = add_frame("bonus/png/fire_1.png");
	if (!cube->png.fire_png[1])
		return (1);
	cube->png.fire_png[2] = add_frame("bonus/png/fire_2.png");
	if (!cube->png.fire_png[2])
		return (1);
	return (0);
}

int	random_animation_placer(t_cube *cube, int *x_pos, int *y_pos)
{
	int	skip;
	int	y;
	int	x;

	skip = cube->map_height * cube->map_width / 5;
	y = *y_pos + 1;
	while (y < cube->map_height)
	{
		x = *x_pos + 1;
		while (x < cube->map_width)
		{
			if (cube->map[y][x] == '0')
			{
				skip--;
				if (skip == 0)
				{
					*x_pos = x;
					*y_pos = y;
					return (0);
				}
			}
			x++;
		}
		y++;
	}
	return (0);
}

int	make_sprites(t_cube *cube)
{
	int	nr;

	cube->png.fire_amount = cube->map_height * cube->map_width / 20;
	cube->png.fire = malloc(sizeof(t_animation) * cube->png.fire_amount);
	if (!cube->png.fire)
		return (1);
	if (get_fire(cube))
		return (1);
	nr = 0;
	cube->png.fire[0].x_pos = 1;
	cube->png.fire[0].y_pos = 1;
	while (nr < cube->png.fire_amount)
	{
		random_animation_placer(cube, &cube->png.fire[nr].x_pos, &cube->png.fire[nr].y_pos);
		nr++;
		if (nr == cube->png.fire_amount)
			break ;
		cube->png.fire[nr].x_pos = cube->png.fire[nr - 1].x_pos;
		cube->png.fire[nr].y_pos = cube->png.fire[nr - 1].y_pos;
	}
	return (0);
}