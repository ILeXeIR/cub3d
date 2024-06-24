/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites_position.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 11:20:02 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/24 14:18:30 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	check_empty_space(t_cube *cube, int x, int y)
{
	if (x <= 0 || y <= 0 || x >= cube->map_width - 1
		|| y >= cube->map_height - 1)
		return (0);
	if (cube->map[y][x] != '0')
		return (0);
	if (cube->map[y - 1][x] != '0' || cube->map[y + 1][x] != '0')
		return (0);
	if (cube->map[y][x - 1] != '0' || cube->map[y][x + 1] != '0')
		return (0);
	if (cube->map[y - 1][x - 1] != '0' || cube->map[y + 1][x + 1] != '0')
		return (0);
	if (cube->map[y + 1][x - 1] != '0' || cube->map[y - 1][x + 1] != '0')
		return (0);
	return (1);
}

int	random_animation_placer(t_cube *cube, int *x_pos, int *y_pos, int sprite)
{
	int	skip;
	int	x;

	skip = 3;
	x = *x_pos;
	while (*y_pos < cube->map_height)
	{
		*x_pos = x;
		while (*x_pos < cube->map_width)
		{
			if (check_empty_space(cube, *x_pos, *y_pos))
			{
				if (sprite == 0)
					return (0);
				skip--;
				if (skip == 0)
					return (0);
			}
			(*x_pos)++;
		}
		skip--;
		(*y_pos)++;
	}
	return (0);
}

void	position_anime(t_cube *cube)
{
	t_anime	*current;
	int		sprite;
	int		x;
	int		y;

	current = cube->sprite.anime;
	sprite = 0;
	x = 0;
	y = 0;
	while (current != NULL)
	{
		x++;
		y++;
		random_animation_placer(cube, &x, &y, sprite);
		if (y == 14)
		{
			x = 1;
			y = 1 + sprite;
		}
		current->x = x;
		current->y = y;
		sprite++;
		current = current->next;
	}
}

int	count_posibilities(t_cube *cube)
{
	int	pos;
	int	x;
	int	y;

	pos = 0;
	y = 0;
	while (y < cube->map_height)
	{
		x = 0;
		while (x < cube->map_width)
		{
			if (check_empty_space(cube, x, y))
				pos++;
			x++;
		}
		y++;
	}
	return (pos);
}
