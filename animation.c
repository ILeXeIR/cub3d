/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 17:25:15 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/20 18:05:03 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
- load image
- location image (random place in field, amount -> field size)
- 
- calculate size related to distance
- draw efter printing map if in plane range



*/

typedef struct s_animation
{
	t_list	*head;
	t_list	*frame;
	int		current_frame;
	int		frames;
	int		width;
	int		height;
	int		delay;
	int		x_pos;
	int		y_pos;
}	t_animation;

typedef struct s_png
{
	t_animation	fire;
}	t_png;

int	add_frame(t_animation animation, char *file, int nr)
{
	mlx_texture_t *new;

	new = mlx_load_png(file);
	if (!new)
		
}

int	get_fire(t_cube *cube)
{
	if(add_frame(cube->png.fire, "fire.png", 0))
		return (1);
}

int	make_sprites(t_cube *cube)
{
	if (get_fire(cube))
		return (1);
}