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

int	get_sprite(t_cube *cube)
{
	if (get_fire(cube))
		return (delete_sprites(cube));
	// cube->sprite.amount = cube->map_height * cube->map_width / 30;
	cube->sprite.amount = 1;
	cube->sprite.anime = new_anime(2, 2, cube->sprite.fire, 6);
	if (!cube->sprite.anime)
		return (1);
	return (0);
}


