/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   utils.c                                            :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/21 17:10:33 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/21 17:12:34 by alpetukh      ########   odam.nl         */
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
