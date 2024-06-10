/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   player_init.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 19:35:30 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/10 20:03:31 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	get_char_index(char *str, char ch)
{
	int	i;

	i = 0;
	while (str[i] != '\0' && str[i] != ch)
		i++;
	if (str[i] == '\0')
		return (-1);
	return (i);
}

void	init_pc(t_player *pc, int x, int y, int dir)
{
	const double	*preset;
	const double	presets[4][4] = {{0, -1, 0.66, 0}, {0, 1, -0.66, 0}, \
									{-1, 0, 0, -0.66}, {1, 0, 0, 0.66}};

	pc->pos_x = x + 0.5;
	pc->pos_y = y + 0.5;
	preset = presets[dir];
	pc->dir_x = preset[0];
	pc->dir_y = preset[1];
	pc->plane_x = preset[2];
	pc->plane_y = preset[3];
	// printf("x: %f, y: %f\ndir_x: %f, dir_y: %f\nplane_x: %f, plane_y %f\n", pc->pos_x, pc->pos_y, pc->dir_x, pc->dir_y, pc->plane_x, pc->plane_y);
}

void	find_pc(t_cube *cube, t_player *pc)
{
	int	x;
	int	y;
	int	dir;

	cube->pc = pc;
	x = 0;
	while (++x < cube->map_width - 1)
	{
		y = 0;
		while (++y < cube->map_height - 1)
		{
			dir = get_char_index("NSWE", cube->map[y][x]);
			if (dir == -1)
				continue ;
			init_pc(pc, x, y, dir);
			cube->map[y][x] = '0';
			return ;
		}
	}
}
