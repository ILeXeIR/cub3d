/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   keys.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: mvan-ess <mvan-ess@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/12 08:00:27 by mvan-ess      #+#    #+#                 */
/*   Updated: 2024/06/19 21:06:27 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief calculate the new position of the player while moving ahead/back;
 * @param speed positive or negative speed of ahead/back direction;
*/
void	move_straight(t_cube *cube, double speed)
{
	t_player	*pc;
	int			x_new;
	int			y_new;

	pc = cube->pc;
	x_new = (int)(pc->pos_x + 8 * pc->dir_x * speed);
	y_new = (int)(pc->pos_y + 8 * pc->dir_y * speed);
	if (cube->map[(int)pc->pos_y][x_new] == '0')
		pc->pos_x += (pc->dir_x * speed);
	if (cube->map[y_new][(int)pc->pos_x] == '0')
		pc->pos_y += (pc->dir_y * speed);
	// printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", pc->pos_x, pc->pos_y, pc->dir_x, pc->dir_y, pc->plane_x, pc->plane_y);
}

/**
 * @brief calculate the new position of the player while moving left/right;
 * @param speed positive or negative speed of left/right direction;
*/
void	move_sideways(t_cube *cube, double speed)
{
	t_player	*pc;
	int			x_new;
	int			y_new;

	pc = cube->pc;
	x_new = (int)(pc->pos_x + 12 * pc->plane_x * speed);
	y_new = (int)(pc->pos_y + 12 * pc->plane_y * speed);
	if (cube->map[(int)pc->pos_y][x_new] == '0')
		pc->pos_x += (pc->plane_x * speed);
	if (cube->map[y_new][(int)pc->pos_x] == '0')
		pc->pos_y += (pc->plane_y * speed);
	// printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", pc->pos_x, pc->pos_y, pc->dir_x, pc->dir_y, pc->plane_x, pc->plane_y);
}

/**
 * @brief rotates the camera, change player plane and direction point;
 * @param rot positive or negative speed of rotating direction; 
*/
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
	// printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}
