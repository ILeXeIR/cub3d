#include "cub3d_bonus.h"

void	order_sprites(t_cube *cube, int x, int y)
{
	t_anime		*current;
	
	current = cube->sprite.anime;
	while (current)
	{
		cube->sprite.anime->dist = ((x - current->x) * (x - current->x)
			+ (y - current->y) * (y - current->y));
		current = current->next;
	}
}
void	swap_sprites(t_anime **sprite1, t_anime **sprite2)
{
	int			tmp;
	mlx_image_t	*img;
	double		dist;

	tmp = (*sprite1)->x;
	(*sprite1)->x = (*sprite2)->x;
	(*sprite2)->x = tmp;
	tmp = (*sprite1)->y;
	(*sprite1)->y = (*sprite2)->y;
	(*sprite2)->y = tmp;
	dist = (*sprite1)->dist;
	(*sprite1)->dist = (*sprite2)->dist;
	(*sprite2)->dist = dist;
	img = (*sprite1)->png;
	(*sprite1)->png = (*sprite2)->png;
	(*sprite2)->png = img;
}

void	sort_sprites(t_cube *cube)
{
	t_anime		*current;
	int			swap;
	
	swap = 1;
	while (swap)
	{
		current = cube->sprite.anime;
		swap = 0;
		while (current)
		{
			if (current->next && current->dist > current->next->dist)
			{
				swap_sprites(&current, &current->next);
				swap = 1;
			}
			current = current->next;
		}
	}
}

int	get_calculation(t_cube *cube, t_sp *sp, int x, int y)
{
	sp->sprite[X] = x - cube->pc->pos_x;
	sp->sprite[Y] = y - cube->pc->pos_y;
	sp->inv_det = 1.0 / (cube->pc->plane_x * cube->pc->dir_y
		- cube->pc->dir_x * cube->pc->plane_y);
	sp->transform[X] = sp->inv_det * (cube->pc->dir_y * sp->sprite[X]
		- cube->pc->dir_x * sp->sprite[Y]);
	sp->transform[Y] = sp->inv_det * (-cube->pc->plane_y * sp->sprite[X]
		+ cube->pc->plane_x * sp->sprite[Y]);
	sp->sprite_screen[X] = (int)((WIDTH / 2) *
		(1 + sp->transform[X]/ sp->transform[Y]));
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
		sp->draw_stop[Y] = WIDTH - 1;
	return (sp->draw_start[X]);
}

void	draw_sprite(t_cube *cube, t_sp sp, t_anime *current, int x_y[2])
{
	sp.d = (x_y[X]) * 256 - HEIGHT * 128 + sp.sprite_height * 128;
	sp.tex_y = ((sp.d * current->png->height) / sp.sprite_height) / 256;
	sp.color = current->png->pixels[current->png->width * sp.tex_y + sp.tex_x];
	if ((sp.color & 0x00FFFFFF) != 0)
		mlx_put_pixel(cube->image, x_y[Y], x_y[X], sp.color);
}

void	draw_sprites(t_cube *cube, t_wall wall)
{
	t_anime	*current;
	t_sp	sp;
	int		x_y[2];

	current = cube->sprite.anime;
	while (current)
	{
		x_y[Y] = get_calculation(cube, &sp, current->x, current->y);
		while (x_y[Y] < sp.draw_stop[X])
		{
			sp.tex_x = (int)(256 * (x_y[Y] - (-(sp.sprite_width)
				/ 2 + sp.sprite_screen[X])) * current->png->width) / 256;
			if (sp.transform[Y] > 0 && x_y[Y] > 0 && x_y[Y] < WIDTH
				&& sp.transform[Y] < wall.wall_buf[x_y[Y]])
			{
				x_y[X] = sp.draw_start[Y] - 1;
				while (++x_y[X] < sp.draw_stop[Y])
					draw_sprite(cube, sp, current, x_y);
			}
			x_y[Y]++;
		}
		current = current->next;
	}
}
