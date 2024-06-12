/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   cub3d.h                                            :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 16:31:36 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/12 21:32:33 by alpetukh      ########   odam.nl         */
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

typedef enum e_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef enum e_directions
{
	NORTH = 0,
	SOUTH = 1,
	WEST = 2,
	EAST = 3
}	t_directions;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_cube
{
	mlx_t		*mlx;
	mlx_image_t	*image;
	char		**map;
	int			map_width;
	int			map_height;
	t_player	*pc;
	char		*textures[4];
	int			floor_color;
	int			ceiling_color;
}	t_cube;

void	clean_and_exit(t_cube *cube, int code, char *err_msg);

void	run_game(t_cube *cube);

// parser
void	parse_map(t_cube *cube, char *filepath);
void	find_pc(t_cube *cube, t_player *pc);

int		set_one_attribute(t_cube *cube, char **line_ptr, char *attr_is_set);

int32_t	get_color(int32_t r, int32_t g, int32_t b, int32_t a);
t_bool	is_empty_string(char *line);
void	skip_empty_strings(char **line, int fd);

t_bool	is_valid_image(char *path);

#endif
