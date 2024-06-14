/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 08:00:27 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/14 07:31:37 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub3d.h"

void	move_s(t_cube *cube)
{
	int	x_new;
	int	y_new;
	int	x_pos;
	int	y_pos;

	x_pos = (int)cube->pc->pos_x;
	y_pos = (int)cube->pc->pos_y;
	x_new = (int)cube->pc->pos_x - (cube->pc->dir_x * SPEED);
	y_new = (int)cube->pc->pos_y - (cube->pc->dir_y * SPEED);
	if (cube->map[y_pos][x_new] == '0')
		cube->pc->pos_x -= (cube->pc->dir_x * SPEED);
	if (cube->map[y_new][x_pos] == '0')
		cube->pc->pos_y -= (cube->pc->dir_y * SPEED);
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}

void	move_w(t_cube *cube)
{
	int	x_new;
	int	y_new;
	int	x_pos;
	int	y_pos;

	x_pos = (int)cube->pc->pos_x;
	y_pos = (int)cube->pc->pos_y;
	x_new = (int)cube->pc->pos_x + (cube->pc->dir_x * SPEED);
	y_new = (int)cube->pc->pos_y + (cube->pc->dir_y * SPEED);
	if (cube->map[y_pos][x_new] == '0')
		cube->pc->pos_x += (cube->pc->dir_x * SPEED);
	if (cube->map[y_new][x_pos] == '0')
		cube->pc->pos_y += (cube->pc->dir_y * SPEED);
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}

void	move_a(t_cube *cube)
{
	int		x_new;
	int		y_new;
	int		x_pos;
	int		y_pos;
	
	x_pos = (int)cube->pc->pos_x;
	y_pos = (int)cube->pc->pos_y;
	x_new = (int)cube->pc->pos_x - (cube->pc->plane_x * SPEED);
	y_new = (int)cube->pc->pos_y - (cube->pc->plane_y * SPEED);
	if (cube->map[y_pos][x_new] == '0')
		cube->pc->pos_x -= (cube->pc->plane_x * SPEED);
	if (cube->map[y_new][x_pos] == '0')
		cube->pc->pos_y -= (cube->pc->plane_y * SPEED);
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}

void	move_d(t_cube *cube)
{
	int		x_new;
	int		y_new;
	int		x_pos;
	int		y_pos;

	x_pos = (int)cube->pc->pos_x;
	y_pos = (int)cube->pc->pos_y;
	x_new = (int)cube->pc->pos_x + (cube->pc->plane_x * SPEED);
	y_new = (int)cube->pc->pos_y + (cube->pc->plane_y * SPEED);
	if (cube->map[y_pos][x_new] == '0')
		cube->pc->pos_x += (cube->pc->plane_x * SPEED);
	if (cube->map[y_new][x_pos] == '0')
		cube->pc->pos_y += (cube->pc->plane_y * SPEED);
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}

void	rotate_camera(t_cube *cube, double rot)
{
	double	plane_x;
	double	dir_x;

	plane_x = cube->pc->plane_x * cos(rot) - cube->pc->plane_y * sin(rot);
	cube->pc->plane_y = cube->pc->plane_x * sin(rot) \
		+ cube->pc->plane_y * cos(rot);
	dir_x = cube->pc->dir_x * cos(rot) - cube->pc->dir_y * sin(rot);
	cube->pc->dir_y = cube->pc->dir_x * sin(rot)
		+ cube->pc->dir_y * cos(rot);
	cube->pc->plane_x = plane_x;
	cube->pc->dir_x = dir_x;
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}
