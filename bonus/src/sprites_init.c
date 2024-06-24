/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 10:16:34 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/24 12:47:55 by mvan-ess         ###   ########.fr       */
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

t_anime	*new_anime(int x, int y, mlx_texture_t **png, int frames)
{
	t_anime	*new;

	new = malloc(sizeof(t_anime));
	if (!new)
		return (NULL);
	new->x = x;
	new->y = y;
	new->png = png;
	new->frames = frames;
	new->next = NULL;
	return (new);
}

int	get_anime(t_cube *cube)
{
	t_anime	*current;
	int		amount;

	cube->sprite.anime = new_anime(1, 1, cube->sprite.fire, 6);
	if (!cube->sprite.anime)
		return (1);
	amount = 1;
	current = cube->sprite.anime;
	while (amount < cube->sprite.amount)
	{
		if (amount % 2 == 0)
			current->next = new_anime(1, 1, cube->sprite.fire, 6);
		else
			current->next = new_anime(1, 1, cube->sprite.ghost, 6);
		if (!cube->sprite.anime->next)
		{
			delete_anime(cube);
			return (delete_sprites(cube));
		}
		current = current->next;
		amount++;
	}
	return (0);
}

int	get_sprite(t_cube *cube)
{
	cube->sprite.amount = count_posibilities(cube) / 3;
	if (cube->sprite.amount == 0)
		return (0);
	if (get_fire(cube))
		return (delete_sprites(cube));
	if (get_ghost(cube))
		return (delete_sprites(cube));
	if (get_anime(cube))
		return (1);
	position_anime(cube);
	return (0);
}
