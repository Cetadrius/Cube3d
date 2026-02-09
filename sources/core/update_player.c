/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_player.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:40:25 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Checks if a map tile is inside bounds and walkable 
 * (floor '0' or open door 'd')
 * Returns true if the player can move into that tile.
 */
bool	is_walkable(t_game *game, int possible_x, int possible_y)
{
	char	c;

	if (possible_y < 0 || possible_y >= game->map.map_height || possible_x < 0
		|| possible_x >= game->map.map_width)
		return (false);
	c = game->map.map[possible_y][possible_x];
	if (c == '0' || c == 'd')
		return (true);
	return (false);
}

/*
 * Attempts to move the player to (new_x, new_y) with simple collision handling:
 * uses a small radius and checks X and Y separately to reduce wall clipping.
 */
void	attempt_move(t_game *game, double new_x, double new_y)
{
	double	radius;

	radius = 0.1;
	if (is_walkable(game, (int)(new_x + game->player.dir_x * radius),
		(int)(game->player.current_y)) == true)
	{
		game->player.current_x = new_x;
	}
	if (is_walkable(game, (int)(game->player.current_x), (int)(new_y
		+ game->player.dir_y * radius)) == true)
	{
		game->player.current_y = new_y;
	}
}

/*
 * Rotates the player's direction vector and camera plane by the given angle
 * using a 2D rotation matrix, updating where the player looks and the FOV.
 * If East:
 * dir = (1, 0)
 * Rotate 90° left (π/2):
 * cos(π/2) = 0
 * sin(π/2) = 1
 * new_dir_x = 1*0 - 0*1 = 0
 * new_dir_y = 1*1 + 0*0 = 1
 * Now:
 * dir = (0, 1)   // facing South
 * Angle is the rotation speed
 */
void	rotate_player(t_game *game, double angle)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = game->player.dir_x;
	game->player.dir_x = game->player.dir_x * cos(angle) - game->player.dir_y
		* sin(angle);
	game->player.dir_y = old_dir_x * sin(angle) + game->player.dir_y
		* cos(angle);
	old_plane_x = game->player.plane_x;
	game->player.plane_x = game->player.plane_x * cos(angle)
		- game->player.plane_y * sin(angle);
	game->player.plane_y = old_plane_x * sin(angle) + game->player.plane_y
		* cos(angle);
}

/*
 * Handles strafing (A/D) using the camera plane vector and applies rotation
 * with left/right arrow keys.
 */
void	movements_a_d_and_rotate(t_game *game)
{
	double	amount_to_move;
	double	new_x;
	double	new_y;

	amount_to_move = game->player.move_speed;
	if (game->keys.a == 1)
	{
		new_x = game->player.current_x - game->player.plane_x * amount_to_move;
		new_y = game->player.current_y - game->player.plane_y * amount_to_move;
		attempt_move(game, new_x, new_y);
	}
	if (game->keys.d == 1)
	{
		new_x = game->player.current_x + game->player.plane_x * amount_to_move;
		new_y = game->player.current_y + game->player.plane_y * amount_to_move;
		attempt_move(game, new_x, new_y);
	}
	if (game->keys.left == 1)
		rotate_player(game, -game->player.rot_speed);
	if (game->keys.right == 1)
		rotate_player(game, game->player.rot_speed);
}

/*
 * Updates player movement each frame based on pressed keys:
 * forward/backward (W/S), strafing + rotation (A/D + arrows),
 * and triggers bonus door interaction when enabled.
 */
void	update_player(t_game *game)
{
	double	amount_to_move;
	double	new_x;
	double	new_y;

	amount_to_move = game->player.move_speed;
	if (game->keys.w == 1)
	{
		new_x = game->player.current_x + (game->player.dir_x * amount_to_move);
		new_y = game->player.current_y + (game->player.dir_y * amount_to_move);
		attempt_move(game, new_x, new_y);
	}
	if (game->keys.s == 1)
	{
		new_x = game->player.current_x - (game->player.dir_x * amount_to_move);
		new_y = game->player.current_y - (game->player.dir_y * amount_to_move);
		attempt_move(game, new_x, new_y);
	}
	movements_a_d_and_rotate(game);
	if (BONUS == true)
	{
		enable_key_for_door(game);
	}
}
