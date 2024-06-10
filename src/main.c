/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 16:31:45 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/10 17:06:00 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	clean_and_exit(t_cube *cube, int code)
{
	int	i;

	i = 0;
	while (i < cube->map_height)
		free(cube->map[i++]);
	free(cube->map);
	if (code > 0)
		exit(code);
}

char	**get_map_array(int fd)
{
	t_list	*map_strings;
	char	*line;
	int		i;

	line = get_next_line(fd);
	i = 0;

}

void	parse_map(t_cube *cube, char *filepath)
{
	int		fd;

	fd = open(filepath, O_RDONLY);
	if (fd == -1)
	{
		ft_putendl_fd("Can't open file", 2);
		exit(1);
	}
	cube->map = get_map_array(fd);
}

int	main(int argc, char *argv[])
{
	t_cube	cube;

	if (argc != 2)
		exit(1);
	parse_map(&cube, argv[1]);
	// find_pc(&cube, &pc);
	// run_game(&cube);
	clean_and_exit(&cube, 0);
	return (0);
}