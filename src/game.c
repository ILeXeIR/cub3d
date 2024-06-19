/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:58:39 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/19 18:22:37 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:58:39 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/19 17:17:38 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	handle_keys(void *param)
{
	t_cube	*cube;

	cube = param;
	if (mlx_is_key_down(cube->mlx, MLX_KEY_ESCAPE))
		mlx_close_window(cube->mlx);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_W))
		move_straight(cube, SPEED);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_S))
		move_straight(cube, -SPEED);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_D))
		move_sideways(cube, SPEED);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_A))
		move_sideways(cube, -SPEED);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_RIGHT))
		rotate_camera(cube, SPEED);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_LEFT))
		rotate_camera(cube, -SPEED);
}

void	handle_cursor(double xpos, double ypos, void *param)
{
	t_cube	*cube;
	double	delta_x;

	cube = param;
	if (cube->cursor_x == xpos)
		return ;
	(void)ypos;
	delta_x = xpos - cube->cursor_x;
	cube->cursor_x = xpos;
	if (delta_x > 0)
		rotate_camera(cube, SPEED);
	else if (delta_x < 0)
		rotate_camera(cube, -SPEED);
}

int	get_color(t_cube *cube, uint32_t x_y[2], int start_stop[2], t_direction side)
{
	int		wall_height;
	double	step;
	int		tex_pos;

	if ((int)x_y[Y] < start_stop[0] || (int)x_y[Y] > start_stop[1])
	{
		if (start_stop[0] < 0)
			start_stop[0] = 0;
		if (start_stop[1] >= (int)cube->image->height)
			start_stop[1] = cube->image->height - 1;
		if ((int)x_y[Y] < start_stop[0])
			return (cube->ceiling_color);
		if ((int)x_y[Y] > start_stop[1])
			return (cube->floor_color);
	}
	wall_height = start_stop[1] - start_stop[0];
	step = 1.0 * TEX_SIZE / wall_height;
	tex_pos = (int)((x_y[Y] - start_stop[0]) * step);
	return (cube->textures[side][tex_pos % TEX_SIZE][cube->tex_x]);
int	get_color(t_cube *cube, uint32_t x_y[2], int start_stop[2], t_direction side)
{
	int		wall_height;
	double	step;
	int		tex_pos;
	
	if ((int)x_y[0] < start_stop[0] || (int)x_y[0] > start_stop[1])
	{
		if (start_stop[0] < 0)
			start_stop[0] = 0;
		if (start_stop[1] >= (int)cube->image->height)
			start_stop[1] = cube->image->height - 1;
		if ((int)x_y[0] < start_stop[0])
			return (cube->ceiling_color);
		if ((int)x_y[0] > start_stop[1])
			return (cube->floor_color);
	}
	if (start_stop[0] <= 0)
		printf("start: %d stop: %d\n", start_stop[0], start_stop[1]);
	wall_height = start_stop[1] - start_stop[0];
	step = 1.0 * TEX_SIZE / wall_height;
	tex_pos = (int)((x_y[0] - start_stop[0]) * step);
	return (cube->textures[side][tex_pos % TEX_SIZE][x_y[1] % TEX_SIZE]);
}

void	draw_screen(void *param)
{
	t_cube		*cube;
	uint32_t	x_y[2];
	double		wall;
	int			start_stop[2];
	t_direction	side;

	cube = param;
	x_y[X] = 0;
	while (x_y[X] < cube->image->width)
	{
		wall = raycasting(cube, x_y[X], &side);
		if (wall == 0)
			wall = INT_MAX;
		else
			wall = (int)(cube->image->height / wall);
		start_stop[0] = (cube->image->height - wall) / 2;
		start_stop[1] = (cube->image->height + wall) / 2;
		x_y[Y] = 0;
		while (x_y[Y] < cube->image->height)
		{
			mlx_put_pixel(cube->image, x_y[X], x_y[Y],
				get_color(cube, x_y, start_stop, side));
				get_color(cube, x_y, start_stop, side));
			x_y[Y]++;
		}
		x_y[X]++;
	}
	draw_minimap(cube);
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
	mlx_cursor_hook(cube->mlx, &handle_cursor, cube);
	mlx_loop_hook(cube->mlx, &draw_screen, cube);
	mlx_loop(cube->mlx);
	mlx_terminate(cube->mlx);
}
