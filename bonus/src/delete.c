/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delete.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 11:12:58 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/24 12:38:49 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	delete_sprites(t_cube *cube)
{
	int	i;

	i = 0;
	while (i < 6)
	{
		if (cube->sprite.fire[i])
			mlx_delete_texture(cube->sprite.fire[i]);
		if (cube->sprite.ghost[i])
			mlx_delete_texture(cube->sprite.ghost[i]);
		i++;
	}
	return (1);
}

void	delete_anime(t_cube *cube)
{
	t_anime	*current;

	if (cube->sprite.anime == NULL)
		return ;
	current = cube->sprite.anime->next;
	while (current)
	{
		free(cube->sprite.anime);
		cube->sprite.anime = current;
		current = current->next;
	}
	free(cube->sprite.anime);
}

/**
 * @brief frees the t_cube struct
*/
void	free_cube_struct(t_cube *cube)
{
	int		i;
	t_door	*door;

	delete_anime(cube);
	delete_sprites(cube);
	while (cube->doors != NULL)
	{
		door = cube->doors;
		cube->doors = door->next;
		free(door);
	}
	if (cube->map != NULL)
	{
		i = 0;
		while (i < cube->map_height && cube->map[i] != NULL)
			free(cube->map[i++]);
		free(cube->map);
	}
	i = -1;
	while (++i < 6)
	{
		if (cube->textures[i] != NULL)
			mlx_delete_texture(cube->textures[i]);
	}
}
