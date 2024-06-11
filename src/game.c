/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:58:39 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/11 18:13:57 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	move_player(t_cube *cube, double move_x, double move_y)
{
	int	x_new;
	int	y_new;
	int	x_pos;
	int	y_pos;

	x_pos = cube->pc->pos_x;
	y_pos = cube->pc->pos_y;
	x_new = cube->pc->pos_x - move_x * SPEED;
	y_new = cube->pc->pos_y - move_y * SPEED;
	if (cube->map[x_new][x_pos] == '0')
		cube->pc->pos_x -= (move_x * SPEED);
	if (cube->map[y_pos][y_new] == '0')
		cube->pc->pos_y -= (move_y * SPEED);
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}

void	rotate_camera(t_cube *cube, double rot)
{
	double	plane_x;
	double	dir_x;

	plane_x = cube->pc->plane_x * cos(rot) - cube->pc->plane_y * sin(rot);
	cube->pc->plane_y = cube->pc->plane_x * sin(rot) \
		+ cube->pc->plane_y * cos(rot);
	dir_x = cube->pc->dir_x * cos(rot) - cube->pc->dir_y * sin(rot);
	cube->pc->dir_y = cube->pc->dir_x * sin(rot)
		+ cube->pc->dir_y * cos(rot);
	cube->pc->plane_x = plane_x;
	cube->pc->dir_x = dir_x;
	printf("x: %f y: %f dirx: %f diry: %f planex: %f planey: %f\n", cube->pc->pos_x, cube->pc->pos_y, cube->pc->dir_x, cube->pc->dir_y, cube->pc->plane_x, cube->pc->plane_y);
}

void	handle_keys(void *param)
{
	t_cube	*cube;

	cube = param;
	if (mlx_is_key_down(cube->mlx, MLX_KEY_ESCAPE))
		mlx_close_window(cube->mlx);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_W))
		move_player(cube, 1, 0);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_A))
		move_player(cube, 0, -1);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_S))
		move_player(cube, -1, 0);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_D))
		move_player(cube, 0, 1);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_RIGHT))
		rotate_camera(cube, SPEED);
	if (mlx_is_key_down(cube->mlx, MLX_KEY_LEFT))
		rotate_camera(cube, -(SPEED));
}

int	get_color(t_cube *cube, int y, int start_stop[2], int side)
{
	if (start_stop[0] < 0)
		start_stop[0] = 0;
	if (start_stop[1] >= (int)cube->image->height)
		start_stop[1] = cube->image->height - 1;
	if (y < (start_stop[0]))
		return (0x00CCFF33);
	else if (y > (start_stop[1]))
		return (0x0000FF00);
	if (side == 0)
		return (0x006633FF);
	return (0x0066CCFF);
}

void	draw_screen(void *param)
{
	t_cube		*cube;
	uint32_t	x_y[2];
	double		wall;
	int			start_stop[2];
	int			side;

	cube = param;
	side = 0;
	x_y[X] = 0;
	while (x_y[X] < cube->image->width)
	{
		x_y[Y] = 0;
		wall = test_ray(cube, x_y[X], &side);
		if (wall != 0)
			wall = (int)(cube->image->height / wall);
		start_stop[0] = -wall / 2 + cube->image->height / 2;
		start_stop[1] = wall / 2 + cube->image->height / 2;
		while (x_y[Y] < cube->image->height)
		{
			mlx_put_pixel(cube->image, x_y[X], x_y[Y],
				get_color(cube, x_y[Y], start_stop, side));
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
	mlx_loop_hook(cube->mlx, &draw_screen, cube);
	mlx_loop(cube->mlx);
	mlx_terminate(cube->mlx);
}
