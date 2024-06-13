/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   validators.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/06/12 21:16:35 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/06/12 21:18:54 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

t_bool	is_valid_image(char *path)
{
	if (path == NULL || *path == '\0')
		return (FALSE);
	return (TRUE);
}
