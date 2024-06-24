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
	int				tmp;
	mlx_texture_t	**img;
	double			dist;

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

int	delete_sprites(t_cube *cube)
{
	int	i;

	i = 0;
	while (i < 6)
	{
		if (cube->sprite.fire[i])
			mlx_delete_texture(cube->sprite.fire[i]);
		i++;
	}
	return (1);
}
