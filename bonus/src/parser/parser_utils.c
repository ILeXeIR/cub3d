/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvan-ess <mvan-ess@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 21:17:08 by alpetukh          #+#    #+#             */
/*   Updated: 2024/06/19 12:03:03 by mvan-ess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int32_t	get_color_parser(int32_t r, int32_t g, int32_t b, int32_t a)
{
	return (r << 24 | g << 16 | b << 8 | a);
}

t_bool	is_empty_string(char *line)
{
	while (*line == ' ')
		line++;
	if (*line == '\n' || *line == '\0')
		return (TRUE);
	return (FALSE);
}

void	skip_empty_strings(char **line, int fd)
{
	while (*line != NULL)
	{
		if (is_empty_string(*line) == FALSE)
			break ;
		free(*line);
		*line = get_next_line(fd);
	}
}

void	copy_column(char *row, char **map, int x, int len)
{
	int	y;

	y = -1;
	while (++y < len)
		row[y] = map[y][x];
	row[len] = '\0';
}
