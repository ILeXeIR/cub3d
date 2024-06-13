/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 16:31:45 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/13 13:40:25 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	clean_and_exit(t_cube *cube, int code, char *err_msg)
{
	int	i;

	if (err_msg != NULL)
		ft_putendl_fd(err_msg, 2);
	if (cube->map != NULL)
	{
		i = 0;
		while (i < cube->map_height && cube->map[i] != NULL)
			free(cube->map[i++]);
		free(cube->map);
	}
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
	t_player	pc;

	cube.map = NULL;
	ft_memset(&cube, 0, sizeof(cube));
	if (argc != 2)
		clean_and_exit(&cube, 1, "Error\nOne argument 'filepath' required");
	parse_map(&cube, argv[1]);
	find_pc(&cube, &pc);
	run_game(&cube);
	clean_and_exit(&cube, 0, NULL);
	return (0);
}
