/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 11:19:43 by mvan-ess          #+#    #+#             */
/*   Updated: 2024/06/19 12:03:08 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	add_map_string(t_list **map_strings, char *line, int *len)
{
	t_list	*new_node;

	new_node = ft_lstnew(line);
	if (new_node == NULL)
	{
		free(line);
		return (1);
	}
	ft_lstadd_back(map_strings, new_node);
	*len += 1;
	return (0);
}

char	*create_map_line(char *src, int len)
{
	char	*line;
	int		i;

	line = (char *)malloc(len + 1);
	if (line == NULL)
		return (NULL);
	i = 0;
	line[len] = '\0';
	while (i < len && src[i] != '\n' && src[i] != '\0')
	{
		line[i] = src[i];
		i++;
	}
	while (i < len)
		line[i++] = ' ';
	return (line);
}

char	*create_map(t_cube *cube, t_list *map_strings)
{
	int		i;
	char	*line;

	// printf("H: %d, W: %d\n", cube->map_height, cube->map_width);
	cube->map = (char **)malloc(cube->map_height * sizeof(char *));
	if (cube->map == NULL)
		return ("Error\nMalloc error create_map");
	i = 0;
	// printf("MAP:\n");
	while (i < cube->map_height)
	{
		line = create_map_line((char *)map_strings->content, cube->map_width);
		// printf("%s\n", line);
		cube->map[i++] = line;
		if (line == NULL)
			return ("Error\nMalloc error create_map");
		map_strings = map_strings->next;
	}
	return (find_pc(cube, cube->pc));
}

t_bool	is_map_string(char *line, int *width)
{
	int	i;

	i = 0;
	while (line[i] != '\0')
	{
		if (ft_strchr("01DNSWE \n", line[i]) == NULL)
			return (FALSE);
		if (i >= *width && line[i] != ' ' && line[i] != '\n')
			*width = i + 1;
		i++;
	}
	return (TRUE);
}

char	*get_map_strings(int fd, t_list **map_strings, t_cube *cube,
						char **line)
{
	if (*line == NULL)
		return ("Error\nEmpty map");
	while (*line != NULL && is_empty_string(*line) == FALSE)
	{
		if (add_map_string(map_strings, *line, &cube->map_height) == 1)
			return ("Error\nMalloc error add_map_string");
		if (is_map_string(*line, &cube->map_width) == FALSE)
			return ("Error\nMap line or char is incorrect");
		*line = get_next_line(fd);
	}
	if (cube->map_height < 3 || cube->map_width < 3)
		return ("Error\nMap is too small");
	return (NULL);
}
