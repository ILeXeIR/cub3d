/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 16:31:45 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/13 16:36:05 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_cube_strings(t_cube *cube)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (cube->textures[i] != NULL)
			free(cube->textures[i]);
		i++;
	}
	if (cube->map != NULL)
	{
		i = 0;
		while (i < cube->map_height && cube->map[i] != NULL)
			free(cube->map[i++]);
		free(cube->map);
	}
}

void	clean_and_exit(t_cube *cube, int code, char *err_msg)
{
	if (err_msg != NULL)
		ft_putendl_fd(err_msg, 2);
	free_cube_strings(cube);
	if (code >= 2)
	{
		mlx_close_window(cube->mlx);
		mlx_terminate(cube->mlx);
	}
	if (code > 0)
		exit(code);
}

int	main(int argc, char *argv[])
{
	t_cube		cube;
	// t_player	pc;

	ft_bzero(&cube, sizeof(cube));
	if (argc != 2)
		clean_and_exit(&cube, 1, "Error\nOne argument 'filepath' required");
	parse_map(&cube, argv[1]);
	// find_pc(&cube, &pc);
	// run_game(&cube);
	clean_and_exit(&cube, 0, NULL);
	return (0);
}
