/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 15:29:04 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/13 16:47:54 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	set_delta_dist(t_math *m)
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

void	find_next_line(t_math *m, double pos_x, double pos_y)
{
	if (m->ray_dir[X] < 0)
	{
		m->step[X] = -1;
		m->side_dist[X] = (pos_x - m->map[X]) * m->delta_dist[X];
	}
	else
	{
		m->step[Y] = 1;
		m->side_dist[X] = (m->map[X] + 1.0 - pos_x) * m->delta_dist[X];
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

int	find_wall(t_math *m)
{
	if (m->side_dist[X] < m->side_dist[Y])
	{
		m->side_dist[X] += m->delta_dist[X];
		m->map[X] += m->step[X];
		return (0);
	}
	m->side_dist[Y] += m->delta_dist[Y];
	m->map[Y] += m->step[Y];
	return (1);
}

double	raycasting(t_cube *cube, uint32_t x, int *side)
{
	t_math	m;
	int		hit;
	double	wall_dist;

	m.map[X] = (int)cube->pc->pos_x;
	m.map[Y] = (int)cube->pc->pos_y;
	m.camera_x = 2 * x / (double)cube->image->width - 1;
	m.ray_dir[X] = cube->pc->dir_x + cube->pc->plane_x * m.camera_x;
	m.ray_dir[Y] = cube->pc->dir_y + cube->pc->plane_y * m.camera_x;
	set_delta_dist(&m);
	find_next_line(&m, cube->pc->pos_x, cube->pc->pos_y);
	hit = 0;
	while (hit == 0)
	{
		*side = find_wall(&m);
		if (cube->map[m.map[X]][m.map[Y]] != '0')
			hit = 1;
	}
	if (*side == 0)
		wall_dist = (m.side_dist[X] - m.delta_dist[X]);
	else
		wall_dist = (m.side_dist[Y] - m.delta_dist[Y]);
	return (wall_dist);
}
