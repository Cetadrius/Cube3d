/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_validate.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:19:52 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Creates a duplicate of the parsed map into map_copy (used for validation).
 * Prints an error and returns FAILURE if copying fails.
 */
int	make_map_copy(t_game *game)
{
	if (copy_map_into_copy(game) == FAILURE)
	{
		ft_putstr_fd("Error\n Problem making the map copy\n", 2);
		return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Allocates and fills game->map.map_copy by duplicating each row of the map.
 * Frees partially allocated memory and returns FAILURE on error.
 */
int	copy_map_into_copy(t_game *game)
{
	int	y;

	game->map.map_copy = malloc(sizeof(char *) * (game->map.map_height + 1));
	if (game->map.map_copy == NULL)
		return (FAILURE);
	y = 0;
	while (y < game->map.map_height)
	{
		if (game->map.map[y] == NULL)
		{
			free_lines(game->map.map_copy);
			game->map.map_copy = NULL;
			return (FAILURE);
		}
		game->map.map_copy[y] = ft_strdup(game->map.map[y]);
		if (game->map.map_copy[y] == NULL)
		{
			free_lines(game->map.map_copy);
			game->map.map_copy = NULL;
			return (FAILURE);
		}
		y++;
	}
	game->map.map_copy[y] = NULL;
	return (SUCCESS);
}

/*
 * Recursively flood-fills from a given tile to detect open maps:
 * - Fails if it reaches outside map bounds (map not closed)
 * - Stops on walls ('1') or non-walkable tiles
 * - Marks visited floor tiles to avoid infinite recursion
 */
int	flood_fill_check(char **map, t_game *game, int y, int x)
{
	if (y < 0 || y >= game->map.map_height || x < 0 || x >= game->map.map_width)
		return (FAILURE);
	if (map[y][x] == '1')
		return (SUCCESS);
	if (map[y][x] == '2')
		return (FAILURE);
	if (map[y][x] != '0')
		return (SUCCESS);
	map[y][x] = 'V';
	if (flood_fill_check(map, game, y + 1, x) == FAILURE)
		return (FAILURE);
	if (flood_fill_check(map, game, y - 1, x) == FAILURE)
		return (FAILURE);
	if (flood_fill_check(map, game, y, x + 1) == FAILURE)
		return (FAILURE);
	if (flood_fill_check(map, game, y, x - 1) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

/*
 * Validates that the map is closed by running flood fill on a copy of the map
 * starting from the player's spawn tile. Returns FAILURE if the flood reaches
 * outside the map or if the spawn tile is invalid.
 */
int	validate_map_closed(t_game *game)
{
	int	start_x;
	int	start_y;

	if (game->map.map_copy == NULL)
		return (FAILURE);
	start_x = (int)game->player.start_x;
	start_y = (int)game->player.start_y;
	if (start_x < 0 || start_x >= game->map.map_width || start_y < 0
		|| start_y >= game->map.map_height)
		return (FAILURE);
	if (game->map.map_copy[start_y][start_x] != '0')
		return (FAILURE);
	if (flood_fill_check(game->map.map_copy, game, start_y, start_x) == FAILURE)
	{
		ft_putstr_fd("Error\n Map is not closed\n", 2);
		return (FAILURE);
	}
	return (SUCCESS);
}
