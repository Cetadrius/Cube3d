/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:31:53 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Checks whether the player's current tile position matches the given (x, y)
 * tile coordinates.
 */
bool	is_player_is_in_tile(t_game *game, int x, int y)
{
	int	player_x;
	int	player_y;

	player_x = (int)game->player.current_x;
	player_y = (int)game->player.current_y;
	if (player_x == x && player_y == y)
	{
		return (true);
	}
	return (false);
}

/*
 * Toggles a door tile between closed ('D') and open ('d'), preventing the
 * door from closing if the player is standing inside that tile.
 */
void	toggle_door(t_game *game, int x, int y)
{
	if (game->map.map[y][x] == 'D')
	{
		game->map.map[y][x] = 'd';
	}
	else if (game->map.map[y][x] == 'd')
	{
		if (is_player_is_in_tile(game, x, y) == false)
		{
			game->map.map[y][x] = 'D';
		}
	}
}

/*
 * Checks the tile in front of the player within a fixed distance and toggles
 * it if it is a door tile (open or closed).
 */
void	attempt_use_door(t_game *game)
{
	int	distance_to_x;
	int	distance_to_y;

	distance_to_x = (int)(game->player.current_x + game->player.dir_x
			* DOOR_USE_DISTANCE);
	distance_to_y = (int)(game->player.current_y + game->player.dir_y
			* DOOR_USE_DISTANCE);
	if (distance_to_x < 0 || distance_to_x >= game->map.map_width)
	{
		return ;
	}
	if (distance_to_y < 0 || distance_to_y >= game->map.map_height)
	{
		return ;
	}
	if (game->map.map[distance_to_y][distance_to_x] != 'D'
		&& game->map.map[distance_to_y][distance_to_x] != 'd')
	{
		return ;
	}
	toggle_door(game, distance_to_x, distance_to_y);
}

/*
 * Handles the door interaction key: when 'E' is pressed, attempts to use the
 * door in front of the player and resets the key state.
 */
void	enable_key_for_door(t_game *game)
{
	if (game->keys.e == 1)
	{
		attempt_use_door(game);
		game->keys.e = 0;
	}
}
