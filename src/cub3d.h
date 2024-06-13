/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 16:31:36 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/13 13:22:28 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <errno.h>
# include <fcntl.h>
# include <math.h>
# include "libft.h"
# include "MLX42.h"

# define WIDTH 1200
# define HEIGHT 800
# define SPEED 0.05
# define X 0
# define Y 1
# define MM_PIXEL 25

typedef struct s_math
{
	double	camera_x;
	double	ray_dir[2];
	double	delta_dist[2];
	double	side_dist[2];
	int		map[2];
	int		step[2];
}	t_math;

typedef struct s_style
{
	mlx_image_t	*dir[4];
	int			fc[2][3];
}	t_style;

typedef struct s_player
{
	double			pos_x;
	double			pos_y;
	double			dir_x;
	double			dir_y;
	double			plane_x;
	double			plane_y;
	mlx_image_t		*img;
	mlx_texture_t	*txt;
}	t_player;

typedef struct s_cube
{
	mlx_t		*mlx;
	mlx_image_t	*image;
	char		**map;
	int			map_width;
	int			map_height;
	t_player	*pc;
	t_style		style;
}	t_cube;

void	clean_and_exit(t_cube *cube, int code, char *err_msg);

void	run_game(t_cube *cube);
double	raycasting(t_cube *cube, uint32_t x, int *side);

// parser
void	parse_map(t_cube *cube, char *filepath);
int		get_details(t_cube *cube, t_list **map_strings, int *num);
void	find_pc(t_cube *cube, t_player *pc);

// minimap
void	draw_minimap(t_cube *cube);

// keys
void	move_a(t_cube *cube);
void	move_w(t_cube *cube);
void	move_s(t_cube *cube);
void	move_d(t_cube *cube);
void	rotate_camera(t_cube *cube, double rot);

#endif
