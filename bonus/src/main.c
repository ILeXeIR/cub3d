/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: mvan-ess <mvan-ess@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 16:31:45 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/24 20:04:30 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/**
 * @brief clean program and exit program;
 * @param code exit code, bigger than 2 when closing window;
 * @param erro_msg string with error message;
*/
void	clean_and_exit(t_cube *cube, int code, char *err_msg)
{
	if (err_msg != NULL)
		ft_putendl_fd(err_msg, 2);
	free_cube_struct(cube);
	if (code >= 2)
	{
		delete_sprites(cube);
		mlx_close_window(cube->mlx);
		mlx_terminate(cube->mlx);
	}
	if (code > 0)
		exit(code);
}

void	cube_bzero(t_cube *cube)
{
	int	i;

	cube->mlx = NULL;
	cube->image = NULL;
	cube->map = NULL;
	cube->pc = NULL;
	cube->map_height = 0;
	cube->map_width = 0;
	cube->cursor_x = 0;
	i = 0;
	while (i < 6)
	{
		cube->textures[i] = NULL;
		cube->sprite.fire[i] = NULL;
		cube->sprite.ghost[i] = NULL;
		i++;
	}
	cube->frames = 0;
	cube->doors = NULL;
	cube->sprite.anime = NULL;
	cube->sprite.amount_g = 0;
	cube->sprite.amount_f = 0;
	cube->show_map = TRUE;
	cube->key_timer = 0;
}

int	main(int argc, char *argv[])
{
	t_cube		cube;
	t_player	pc;

	cube_bzero(&cube);
	if (argc != 2)
		clean_and_exit(&cube, 1, "Error\nOne argument 'filepath' required");
	cube.pc = &pc;
	parse_map(&cube, argv[1]);
	if (get_sprite(&cube))
		clean_and_exit(&cube, 2, "Error\nTexture fault");
	run_game(&cube);
	clean_and_exit(&cube, 0, NULL);
	return (0);
}
