/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   utils.c                                            :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/21 17:10:33 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/21 17:55:57 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

t_bool	can_go(t_cube *cube, int y, int x)
{
	if (cube->map[y][x] == '0')
		return (TRUE);
	if (cube->map[y][x] == 'D' && cube->doors_open == TRUE)
		return (TRUE);
	return (FALSE);
}

void	check_door_texture(t_cube *cube, t_math *m, t_direction *side)
{
	int	x;
	int	y;

	x = m->map[X];
	y = m->map[Y];
	if (cube->map[y][x] == 'D')
	{
		*side = DOOR;
		return ;
	}
	if (*side > 1)
		x -= m->step[X];
	else
		y -= m->step[Y];
	if (cube->map[y][x] == 'D')
		*side = DOOR_WALL;
}
