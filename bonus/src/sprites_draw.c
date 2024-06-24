/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites_draw.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 11:23:41 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/24 17:13:52 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	calculate_sprite_size(t_sp *sp)
{
	sp->sprite_height = abs((int)(HEIGHT / (sp->transform[Y])));
	sp->draw_start[Y] = -sp->sprite_height / 2 + HEIGHT / 2;
	if (sp->draw_start[Y] < 0)
		sp->draw_start[Y] = 0;
	sp->draw_stop[Y] = sp->sprite_height / 2 + HEIGHT / 2;
	if (sp->draw_stop[Y] >= HEIGHT)
		sp->draw_stop[Y] = HEIGHT - 1;
	sp->sprite_width = abs((int)(HEIGHT / (sp->transform[Y])));
	sp->draw_start[X] = -sp->sprite_width / 2 + sp->sprite_screen[X];
	if (sp->draw_start[X] < 0)
		sp->draw_start[X] = 0;
	sp->draw_stop[X] = sp->sprite_width / 2 + sp->sprite_screen[X];
	if (sp->draw_stop[X] >= WIDTH)
		sp->draw_stop[X] = WIDTH - 1;
	return (sp->draw_start[X]);
}

int	get_calculation(t_cube *cube, t_sp *sp, double x, double y)
{
	sp->sprite[X] = x - cube->pc->pos_x;
	sp->sprite[Y] = y - cube->pc->pos_y;
	sp->inv_det = 1.0 / (cube->pc->plane_x * cube->pc->dir_y
			- cube->pc->dir_x * cube->pc->plane_y);
	sp->transform[X] = sp->inv_det * (cube->pc->dir_y * sp->sprite[X]
			- cube->pc->dir_x * sp->sprite[Y]);
	sp->transform[Y] = sp->inv_det * (-cube->pc->plane_y * sp->sprite[X]
			+ cube->pc->plane_x * sp->sprite[Y]);
	sp->sprite_screen[X] = (int)((WIDTH / 2)
			* (1 + sp->transform[X] / sp->transform[Y]));
	return (calculate_sprite_size(sp));
}

void	draw_sprite(t_cube *cube, t_sp sp, t_anime *current, int x_y[2])
{
	int	frame;

	frame = cube->frame;
	sp.d = (x_y[Y]) * 256 - HEIGHT * 128 + sp.sprite_height * 128;
	sp.tex_y = ((sp.d * current->png[frame]->height) / sp.sprite_height) / 256;
	sp.color = get_texture_color(current->png[frame], sp.tex_y, sp.tex_x);
	if ((int)sp.color != -1 && (sp.color & 0x00FFFFFF) != 0)
		mlx_put_pixel(cube->image, x_y[X], x_y[Y], sp.color);
}

void	draw_sprites(t_cube *cube, t_wall wall)
{
	t_anime	*current;
	t_sp	sp;
	int		x_y[2];

	current = cube->sprite.anime;
	while (current)
	{
		cube->frame = cube->frames / 3 % current->frames;
		x_y[X] = get_calculation(cube, &sp, current->x, current->y);
		while (x_y[X] < sp.draw_stop[X])
		{
			sp.tex_x = (int)(256 * (x_y[X] - (-(sp.sprite_width) / 2
				+ sp.sprite_screen[X])) * current->png[cube->frame]->width)
				/ sp.sprite_width / 256;
			if (sp.transform[Y] > 0 && x_y[X] > 0 && x_y[X] < WIDTH
				&& sp.transform[Y] < wall.wall_buf[x_y[X]])
			{
				x_y[Y] = sp.draw_start[Y] - 1;
				while (++x_y[Y] < sp.draw_stop[Y])
					draw_sprite(cube, sp, current, x_y);
			}
			x_y[X]++;
		}
		current = current->next;
	}
}
