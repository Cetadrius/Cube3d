/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:28:08 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Handles key press events by setting the corresponding key state to pressed
 * and exits the game immediately if ESC is pressed.
 */
int	handle_key_press(int char_key_code, t_game *game)
{
	if (char_key_code == KEY_ESC)
		quit_game(game, ERROR);
	if (char_key_code == KEY_W)
		game->keys.w = 1;
	if (char_key_code == KEY_A)
		game->keys.a = 1;
	if (char_key_code == KEY_S)
		game->keys.s = 1;
	if (char_key_code == KEY_D)
		game->keys.d = 1;
	if (char_key_code == KEY_LEFT)
		game->keys.left = 1;
	if (char_key_code == KEY_RIGHT)
		game->keys.right = 1;
	if (char_key_code == KEY_E)
		game->keys.e = 1;
	return (0);
}

/*
 * Handles key release events by resetting the corresponding key state to not
 * pressed.
 */
int	handle_key_release(int char_key_code, t_game *game)
{
	if (char_key_code == KEY_W)
		game->keys.w = 0;
	if (char_key_code == KEY_A)
		game->keys.a = 0;
	if (char_key_code == KEY_S)
		game->keys.s = 0;
	if (char_key_code == KEY_D)
		game->keys.d = 0;
	if (char_key_code == KEY_LEFT)
		game->keys.left = 0;
	if (char_key_code == KEY_RIGHT)
		game->keys.right = 0;
	if (char_key_code == KEY_E)
		game->keys.e = 0;
	return (0);
}

/*
 * Handles the window close (X button) event by quitting the game cleanly.
 */
int	handle_close_button(t_game *game)
{
	quit_game(game, ERROR);
	return (0);
}

/*
 * In bonus mode, handles mouse movement to control left/right rotation using
 * a dead zone around the screen center.
 */
int	handle_mouse_move(int x, int y, t_game *game)
{
	int	middle;

	(void)y;
	if (BONUS != true)
	{
		return (0);
	}
	middle = game->window_width / 2;
	game->keys.left = 0;
	game->keys.right = 0;
	if (x < middle - 80)
	{
		game->keys.left = 1;
	}
	else if (x > middle + 80)
	{
		game->keys.right = 1;
	}
	return (0);
}

/*
 * Registers MLX event hooks for keyboard input, mouse movement, and window
 * close events to enable real-time player controls.
 * Event 2 → KeyPress
 * Event 3 → KeyRelease
 * Event 17 → Window close
 * Event 6 → Mouse move
 */
void	listen_for_input(t_game *game)
{
	if (game->mlx == NULL || game->window == NULL)
	{
		quit_game(game, ERROR);
	}
	mlx_hook(game->window, 2, KeyPressMask, handle_key_press, game);
	mlx_hook(game->window, 3, KeyReleaseMask, handle_key_release, game);
	mlx_hook(game->window, 17, NoEventMask, handle_close_button, game);
	mlx_hook(game->window, 6, PointerMotionMask, handle_mouse_move, game);
}
