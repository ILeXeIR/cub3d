/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   game.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 19:58:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/10 19:59:05 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	handle_keys(void *param)
{
	t_cube	*cube;

	cube = param;
	if (mlx_is_key_down(cube->mlx, MLX_KEY_ESCAPE))
		mlx_close_window(cube->mlx);
}

void	test_draw_picture(void *param)
{
	t_cube		*cube;
	uint32_t	x;
	uint32_t	y;
	uint32_t	color;

	cube = param;
	x = 0;
	while (x < cube->image->width)
	{
		y = 0;
		while (y < cube->image->height)
		{
			if (x < cube->image->width / 2)
				color = 0xFFFFFFFF;
			else
				color = 0x000000FF;
			mlx_put_pixel(cube->image, x, y, color);
			y++;
		}
		x++;
	}
}

void	run_game(t_cube *cube)
{
	cube->mlx = mlx_init(WIDTH, HEIGHT, "Cub3D", true);
	if (cube->mlx == NULL)
		clean_and_exit(cube, 1, "Error\nmlx_init");
	cube->image = mlx_new_image(cube->mlx, WIDTH, HEIGHT);
	if (cube->image == NULL)
		clean_and_exit(cube, 2, "Error\nmlx_new_image");
	if (mlx_image_to_window(cube->mlx, cube->image, 0, 0) == -1)
		clean_and_exit(cube, 2, "Error\nmlx_image_to_window");
	mlx_loop_hook(cube->mlx, &handle_keys, cube);
	mlx_loop_hook(cube->mlx, &test_draw_picture, cube);
	mlx_loop(cube->mlx);
	mlx_terminate(cube->mlx);
}
