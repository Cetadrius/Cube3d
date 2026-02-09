/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:33:24 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Draws a filled rectangle (tile) at the position and size defined in
 * game->draw onto the given image using the specified color.
 */
void	tile_drawer(t_img *img, t_game *game, int color)
{
	int	i;
	int	j;

	if (game->draw.width <= 0 || game->draw.height <= 0)
	{
		return ;
	}
	j = 0;
	while (j < game->draw.height)
	{
		i = 0;
		while (i < game->draw.width)
		{
			put_pixel(img, (game->draw.x + i), (game->draw.y + j), color);
			i++;
		}
		j++;
	}
}

/*
 * Checks whether a map character represents a floor or player-start tile.
 * Returns 1 for walkable/floor-like tiles, 0 otherwise.
 */
int	is_floor_tile(char c)
{
	if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		return (1);
	}
	return (0);
}
