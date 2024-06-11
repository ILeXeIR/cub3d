/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 15:29:04 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/11 16:02:01 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ray_pos_dir(t_math *m, t_cube *cube, uint32_t x)
{
	m->map[X] = (int)cube->pc->pos_x;
	m->map[Y] = (int)cube->pc->pos_y;
	m->camera_x = 2 * x / cube->image->width - 1;
	m->ray_dir[X] = cube->pc->dir_x + cube->pc->plane_x * m->camera_x;
	m->ray_dir[Y] = cube->pc->dir_y + cube->pc->plane_y * m->camera_x;
}

void	length_till_wall(t_math *m)
{
	if (m->ray_dir[X] == 0)
		m->delta_dist[X] = 1e30;
	else
	{
		if (m->ray_dir[X] < 0) 
			m->delta_dist[X] = -1 / m->ray_dir[X];
		else
			m->delta_dist[X] = 1 / m->ray_dir[X];
	}
	if (m->ray_dir[Y] == 0)
		m->delta_dist[Y] = 1e30;
	else
	{
		if (m->ray_dir[Y] < 0)
			m->delta_dist[Y] = -1 / m->ray_dir[Y];
		else
			m->delta_dist[Y] = 1 / m->ray_dir[Y];
	}
}

void	calculate_step(t_math *m, double pos_x, double pos_y)
{
	if (m->ray_dir[X] < 0)
	{
		m->step[X] = -1;
		m->side_dist[X] = (pos_x - m->map[X]) * m->delta_dist[X];
	}
	else
	{
		m->step[Y] = 1;
		m->side_dist[X] = (m->map[X] + 1.0 - pos_y) * m->delta_dist[X];
	}
	if (m->ray_dir[Y] < 0)
	{
		m->step[Y] = -1;
		m->side_dist[Y] = (pos_y - m->map[Y]) * m->delta_dist[Y];
	}
	else
	{
		m->step[Y] = 1;
		m->side_dist[Y] = (m->map[Y] + 1.0 - pos_y) * m->delta_dist[Y];
	}
}

int	test_ray(t_cube *cube, uint32_t x)
{
	t_math	m;
	int		hit;
	int		side;
	int		wall_dist;

	ray_pos_dir(&m, cube, x);
	length_till_wall(&m);
	calculate_step(&m, cube->pc->pos_x, cube->pc->pos_y);
	hit = 0;
	while (hit == 0)
	{
		if (m.side_dist[X] < m.side_dist[Y])
		{
			m.map[X] += m.step[X];
			side = 0;
		}
		else
		{
			m.side_dist[Y] += m.delta_dist[Y];
			m.map[Y] += m.step[Y];
			side = 1;
		}
		if (cube->map[m.map[X]][m.map[Y]] == '1')
		{
			printf("x: %d %d %d, %c\n", x, m.map[X], m.map[Y], cube->map[m.map[X]][m.map[Y]]);
			hit = 1;
		}
	}
	printf("hit??");
	if (side == 0)
		wall_dist = (m.side_dist[X] - m.delta_dist[X]);
	else
		wall_dist = (m.side_dist[Y] - m.delta_dist[Y]);
	return (wall_dist);
}
