/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:34:46 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/11 12:53:09 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	get_map_strings(int fd, t_list **map_strings)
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

static int	create_map(t_cube *cube, t_list *map_strings, int len)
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

void	skip_empty_space(t_list **map_strings, int *num)
{
	char	*str;
	int		i;

	while (*map_strings)
	{
		i = 0;
		if (*map_strings && (*map_strings)->content)
			str = (*map_strings)->content;
		while (str[i] && str[i] != '1')
			i++;
		if (str[i] == '1')
			return ;
		*map_strings = (*map_strings)->next;
		(*num)--;
	}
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
	if (get_details(cube, &map_strings, &num))
		clean_and_exit(cube, 1, "Error\ndetails");
	skip_empty_space(&map_strings, &num);
	if (!map_strings)
		clean_and_exit(cube, 1, "Error\nno map");
	num = create_map(cube, map_strings, num);
	ft_lstclear(&map_strings, &free);
	if (num == 1)
		clean_and_exit(cube, 1, "Error\ncreate_map");
}
