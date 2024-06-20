/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:58:39 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/20 14:35:20 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief hook to register key movement;
*/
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

/**
 * @brief hook to register cursor movement;
*/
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

/**
 * @brief checks which color, ceiling, floor or wall;
 * @return int with color;
*/
int	get_color(t_cube *cube, uint32_t x_y[2], t_wall *wall, t_direction side)
{
	if ((int)x_y[Y] < wall->y_start)
		return (cube->ceiling_color);
	if ((int)x_y[Y] > wall->y_stop)
		return (cube->floor_color);
	return (cube->textures[side][cube->tex_y][cube->tex_x]);
}

/**
 * @brief sets variables after wall calculation to determine right pixel/color;
*/
void	describe_wall(t_wall *wall, t_cube *cube)
{
	wall->height = (int)(cube->image->height / wall->distance);
	wall->y_start = ((int)cube->image->height - wall->height) / 2;
	wall->y_stop = ((int)cube->image->height + wall->height) / 2;
	wall->step = 1.0 * TEX_SIZE / (wall->y_stop - wall->y_start);
	wall->tex_pos = -wall->y_start * wall->step;
}

/**
 * @brief draws pixels on screen after calculation;
 * @param param void pointer to t_cube cube information;
*/
void	draw_screen(void *param)
{
	t_cube		*cube;
	uint32_t	x_y[2];
	t_direction	side;
	t_wall		wall;

	cube = param;
	x_y[X] = 0;
	while (x_y[X] < cube->image->width)
	{
		wall.distance = raycasting(cube, x_y[X], &side);
		describe_wall(&wall, cube);
		x_y[Y] = 0;
		while (x_y[Y] < cube->image->height)
		{
			cube->tex_y = (int)wall.tex_pos;
			wall.tex_pos += wall.step;
			mlx_put_pixel(cube->image, x_y[X], x_y[Y],
				get_color(cube, x_y, &wall, side));
			x_y[Y]++;
		}
		x_y[X]++;
	}
	draw_minimap(cube);
}

/**
 * @brief start xserver and hooks;
*/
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
