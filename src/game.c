/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:58:39 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/11 16:51:45 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	move_player(t_cube *cube, double dir_x, double dir_y)
{
	cube->pc->pos_x += (dir_x * cube->pc->plane_x * SPEED);
	cube->pc->pos_y += (dir_y * cube->pc->plane_y * SPEED);
	//printf("pos: %f %f\n", cube->pc->pos_x, cube->pc->pos_y);
}

void	rotate_camera(t_cube *cube, double rot)
{
	double	plane_x;
	double	dir_x;
	
	plane_x = cube->pc->plane_x * cos(rot) - cube->pc->plane_y * sin(rot);
	cube->pc->plane_y = cube->pc->plane_x * sin(rot)
		+ cube->pc->plane_y* cos(rot);
	dir_x = cube->pc->dir_x * cos(rot) - cube->pc->dir_y * sin(rot);
	cube->pc->dir_y = cube->pc->dir_x * sin(rot)
		+ cube->pc->dir_y * cos(rot);
	cube->pc->plane_x = plane_x;
	cube->pc->dir_x = dir_x;
	//printf("%f %f %f %f\n", cube->pc->dir_y, cube->pc->dir_x, cube->pc->plane_y, cube->pc->plane_x);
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

int	get_color(int y, int draw_start, int draw_stop, int side)
{
	if (y < (draw_start))
		return (0x00CCFF33);
	else if (y > (draw_stop))
		return (0x0000FF00);
	if (side == 0)
		return (0x006633FF);
	return (0x0066CCFF);
}

void	test_draw_picture(void *param)
{
	t_cube		*cube;
	uint32_t	x;
	uint32_t	y;
	uint32_t	color;
	double		wall;
	int			draw_start;
	int			draw_stop;
	int			side;

	cube = param;
	side = 0;
	x = 0;
	while (x < cube->image->width)
	{
		y = 0;
		wall = test_ray(cube, x, &side);
		if (wall != 0)
			wall = (int)(cube->image->height / wall);
		draw_start = -wall / 2 + cube->image->height / 2;
		if (draw_start < 0)
			draw_start = 0;
		draw_stop = wall / 2 + cube->image->height / 2;
		if (draw_stop >= (int)cube->image->height)
			draw_stop = cube->image->height - 1;
		while (y < cube->image->height)
		{
			color = get_color(y, draw_start, draw_stop, side);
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
