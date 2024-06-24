/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 10:16:34 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/24 16:27:57 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	get_fire(t_cube *cube)
{
	cube->sprite.fire[0] = NULL;
	cube->sprite.fire[0] = mlx_load_png("textures/fire/fire0.png");
	if (!cube->sprite.fire[0])
		return (1);
	cube->sprite.fire[1] = NULL;
	cube->sprite.fire[1] = mlx_load_png("textures/fire/fire1.png");
	if (!cube->sprite.fire[1])
		return (1);
	cube->sprite.fire[2] = NULL;
	cube->sprite.fire[2] = mlx_load_png("textures/fire/fire2.png");
	if (!cube->sprite.fire[2])
		return (1);
	cube->sprite.fire[3] = NULL;
	cube->sprite.fire[3] = mlx_load_png("textures/fire/fire3.png");
	if (!cube->sprite.fire[3])
		return (1);
	cube->sprite.fire[4] = NULL;
	cube->sprite.fire[4] = mlx_load_png("textures/fire/fire4.png");
	if (!cube->sprite.fire[4])
		return (1);
	cube->sprite.fire[5] = NULL;
	cube->sprite.fire[5] = mlx_load_png("textures/fire/fire5.png");
	if (!cube->sprite.fire[5])
		return (1);
	return (0);
}

int	get_ghost(t_cube *cube)
{
	cube->sprite.ghost[0] = NULL;
	cube->sprite.ghost[0] = mlx_load_png("textures/ghost/ghost0.png");
	if (!cube->sprite.ghost[0])
		return (1);
	cube->sprite.ghost[1] = NULL;
	cube->sprite.ghost[1] = mlx_load_png("textures/ghost/ghost1.png");
	if (!cube->sprite.ghost[1])
		return (1);
	cube->sprite.ghost[2] = NULL;
	cube->sprite.ghost[2] = mlx_load_png("textures/ghost/ghost2.png");
	if (!cube->sprite.ghost[2])
		return (1);
	cube->sprite.ghost[3] = NULL;
	cube->sprite.ghost[3] = mlx_load_png("textures/ghost/ghost3.png");
	if (!cube->sprite.ghost[3])
		return (1);
	cube->sprite.ghost[4] = NULL;
	cube->sprite.ghost[4] = mlx_load_png("textures/ghost/ghost4.png");
	if (!cube->sprite.ghost[4])
		return (1);
	cube->sprite.ghost[5] = NULL;
	cube->sprite.ghost[5] = mlx_load_png("textures/ghost/ghost5.png");
	if (!cube->sprite.ghost[5])
		return (1);
	return (0);
}

t_anime	*new_anime(mlx_texture_t **png, int x, int y, int sort)
{
	t_anime	*new;

	new = malloc(sizeof(t_anime));
	if (!new)
		return (NULL);
	new->x = x + 0.5;
	new->y = y + 0.5;
	new->png = png;
	new->frames = 6;
	new->sort = sort;
	new->next = NULL;
	return (new);
}

int	get_anime(t_cube *cube, int x, int y, int sort)
{
	t_anime	*current;

	if (cube->sprite.anime == NULL)
	{
		if (sort == 0)
		cube->sprite.anime = new_anime(cube->sprite.fire, x, y, 1);
		else
			cube->sprite.anime = new_anime(cube->sprite.ghost, x, y, 2);
		if (!cube->sprite.anime)
			return (1);
		return (0);
	}
	current = cube->sprite.anime;
	while (current->next != NULL)
		current = current->next;
	if (sort == 0)
		current->next = new_anime(cube->sprite.fire, x, y, 1);
	else
		current->next = new_anime(cube->sprite.ghost, x, y, 2);
	if (!current->next)
			return (1);
	return (0);
}

int	get_amount(t_cube *cube)
{
	int	y;
	int	x;

	y = 0;
	while (y < cube->map_height - 1)
	{
		x = 0;
		while (x < cube->map_width - 1)
		{
			if (cube->map[y][x] == 'F')
			{
				cube->sprite.amount_f++;
				get_anime(cube, x, y, 0);
			}
			if (cube->map[y][x] == 'G')
			{
				get_anime(cube, x, y, 1);
				cube->sprite.amount_g++;
			}
			if (cube->map[y][x] == 'G' || cube->map[y][x] == 'F')
				cube->map[y][x] = '0';
			x++;
		}
		y++;
	}
	return (0);
}

int	get_sprite(t_cube *cube)
{
	get_amount(cube);
	if (cube->sprite.amount_g == 0 && cube->sprite.amount_f == 0)
		return (0);
	if (get_fire(cube))
		return (delete_sprites(cube));
	if (get_ghost(cube))
		return (delete_sprites(cube));
	if (get_amount(cube))
		return (1);
	return (0);
}
