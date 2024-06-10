/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/10 16:31:45 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/10 19:02:11 by alpetukh      ########   odam.nl         */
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
	if (code > 0)
		exit(code);
}

int	get_map_strings(int fd, t_list **map_strings)
{
	t_list	*new_node;
	char	*line;
	int		len;

	*map_strings = NULL;
	line = get_next_line(fd);
	if (line == NULL)
		return (0);
	len = 0;
	while (line != NULL)
	{
		new_node = ft_lstnew(line);
		if (new_node == NULL)
		{
			free(line);
			ft_lstclear(map_strings, &free);
			return (0);
		}
		ft_lstadd_back(map_strings, new_node);
		len++;
		line = get_next_line(fd);
	}
	return (len);
}

int	create_map(t_cube *cube, t_list *map_strings, int len)
{
	int		i;
	char	*line;

	cube->map = (char **)malloc(len * sizeof(char *));
	if (cube->map == NULL)
		return (1);
	cube->map_height = len;
	i = 0;
	while (i < len)
	{
		line = ft_strtrim((char *)map_strings->content, "\n");
		cube->map[i++] = line;
		if (line == NULL)
			return (1);
		map_strings = map_strings->next;
	}
	cube->map_width = ft_strlen(cube->map[0]);
	return (0);
}

void	parse_map(t_cube *cube, char *filepath)
{
	int		fd;
	t_list	*map_strings;
	int		num;

	fd = open(filepath, O_RDONLY);
	if (fd == -1)
		clean_and_exit(cube, 1, "Error\nCan't open file");
	num = get_map_strings(fd, &map_strings);
	close(fd);
	if (map_strings == NULL)
		clean_and_exit(cube, 1, "Error\nget_map_strings");
	num = create_map(cube, map_strings, num);
	ft_lstclear(&map_strings, &free);
	if (num == 1)
		clean_and_exit(cube, 1, "Error\ncreate_map");
}

int	main(int argc, char *argv[])
{
	t_cube	cube;

	cube.map = NULL;
	if (argc != 2)
		clean_and_exit(&cube, 1, "Error\nOne argument 'filepath' required");
	parse_map(&cube, argv[1]);
	// find_pc(&cube, &pc);
	// run_game(&cube);
	printf("%s\n", cube.map[1]);
	clean_and_exit(&cube, 0, NULL);
	return (0);
}
