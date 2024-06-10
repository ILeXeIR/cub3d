/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 16:31:36 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/10 16:58:53 by mvan-ess         ###   ########.fr       */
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

typedef struct s_player
{
	int	pos_y;
	int	pos_x;
	int	pos_view;
	int	fov; // field of view
}		t_player;

typedef struct s_img
{
	int		fault;
	void	*img;
	int		height;
	int		width;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_style
{
	int		floor[3];
	int		ceiling[3];
	t_img	wall_e;
	t_img	wall_w;
	t_img	wall_s;
	t_img	wall_n;
}			t_style

typedef struct s_cube
{
	void	*ptr;
	void	*window;
	char	**map;
	int		height;
	int		width;
	t_style	style;
}			t_cube;

#endif
