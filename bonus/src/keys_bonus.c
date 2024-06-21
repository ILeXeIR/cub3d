/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   keys_bonus.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/21 16:43:42 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/21 17:22:47 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	open_close_door(t_cube *cube)
{
	int	x;
	int	y;

	x = (int)cube->pc->pos_x;
	y = (int)cube->pc->pos_y;
	if (cube->doors_timer > 0 || cube->map[y][x] == 'D')
		return ;
	cube->doors_open = !cube->doors_open;
	cube->doors_timer = 40;
}
