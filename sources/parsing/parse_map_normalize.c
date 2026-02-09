/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_normalize.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:22:23 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Normalizes the map by converting whitespace to walls, computing the maximum
 * row width, padding all rows to a rectangle, and verifying the final shape.
 */
int	normalize_map(t_game *game)
{
	replace_whitespace_with_walls(game->map.map);
	game->map.map_width = get_biggest_width(game->map.map);
	if (pad_map_to_rectangle(game) == FAILURE)
	{
		ft_putstr_fd("Error\n Problem with normalizing the map\n", 2);
		return (FAILURE);
	}
	if (is_map_rectangle(game->map.map, game->map.map_height,
			game->map.map_width) == FAILURE)
	{
		return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Replaces any whitespace characters inside the map with '1' so that empty
 * spaces are treated as walls during rendering/validation.
 */
void	replace_whitespace_with_walls(char **map)
{
	int	y;
	int	x;

	y = 0;
	while (map[y] != NULL)
	{
		x = 0;
		while (map[y][x] != '\0')
		{
			if (ft_isspace(map[y][x]) != 0)
			{
				map[y][x] = '1';
			}
			x++;
		}
		y++;
	}
}

/*
 * Returns the length of the longest row in the map (used to define map_width
 * for rectangular padding).
 */
int	get_biggest_width(char **map)
{
	int	i;
	int	biggest_width;
	int	len;

	i = 0;
	biggest_width = 0;
	while (map[i] != NULL)
	{
		len = ft_strlen(map[i]);
		if (len > biggest_width)
		{
			biggest_width = len;
		}
		i++;
	}
	return (biggest_width);
}

/*
 * Creates a new rectangular map of size (map_height x map_width) by allocating
 * padded rows and copying existing map content into them, then replaces the
 * old map.
 */
int	pad_map_to_rectangle(t_game *game)
{
	char	**new_map;
	int		y;
	int		x;

	new_map = malloc(sizeof(char *) * (game->map.map_height + 1));
	if (new_map == NULL)
		return (FAILURE);
	y = -1;
	while (++y < game->map.map_height)
	{
		new_map[y] = create_padded_row(game->map.map_width);
		if (new_map[y] == NULL)
			return (free_lines(new_map), FAILURE);
		x = 0;
		while ((x < (int)ft_strlen(game->map.map[y]))
			&& x < game->map.map_width)
		{
			new_map[y][x] = game->map.map[y][x];
			x++;
		}
	}
	new_map[y] = NULL;
	free_lines(game->map.map);
	game->map.map = new_map;
	return (SUCCESS);
}

/*
 * Allocates a row of the given width filled with the padding character '2'
 * and NULL-terminates it.
 */
char	*create_padded_row(int width)
{
	char	*row;
	int		i;

	row = malloc(width + 1);
	if (row == NULL)
	{
		return (NULL);
	}
	i = 0;
	while (i < width)
	{
		row[i] = '2';
		i++;
	}
	row[i] = '\0';
	return (row);
}
