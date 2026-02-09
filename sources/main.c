/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:05:45 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Entry point of the program.
 * Checks arguments, initializes all game structures, parses and validates
 * the map file, starts MLX and loads textures, sets up rendering and input
 * hooks, then enters the MLX main loop.
 */
int	main(int ac, char *av[])
{
	t_game	*game;

	if (ac != 2)
	{
		ft_putstr_fd("Error\n How to use: ./cub3d /maps/map.cub\n", 2);
		exit(1);
	}
	game = setup_structs_orchestrator();
	parsing_and_validation_orchestrator(game, av[1]);
	start_mlx(game);
	start_textures(game);
	print_controls();
	mlx_loop_hook(game->mlx, game_render, game);
	listen_for_input(game);
	mlx_loop(game->mlx);
	quit_game(game, ERROR);
	return (0);
}

/*
 * Prints an ASCII art banner and a colored help menu showing all game controls
 * (movement, rotation, and exit keys) to the terminal.
 */
void	print_controls(void)
{
	ft_putstr_fd("\033[1;33m═══════════════════════════════════════════\n", 1);
	ft_putstr_fd("  ██████╗██╗   ██╗██████╗ ███████╗██████╗ \n", 1);
	ft_putstr_fd(" ██╔════╝██║   ██║██╔══██╗     ██║██╔══██╗\n", 1);
	ft_putstr_fd(" ██║     ██║   ██║██████╔╝███████║██║  ██║\n", 1);
	ft_putstr_fd(" ██║     ██║   ██║██╔══██╗     ██║██║  ██║\n", 1);
	ft_putstr_fd(" ╚██████╗╚██████╔╝██████╔╝███████║██████╔╝\n", 1);
	ft_putstr_fd(" ╚═════╝ ╚═════╝ ╚═════╝ ╚══════╝╚═════╝ \n", 1);
	ft_putstr_fd("═══════════════════════════════════════════\n\033[0m", 1);
	ft_putstr_fd("\033[1;36m═══════════════════════════════════════════\n", 1);
	ft_putstr_fd("        Cub3D — Controls          \n", 1);
	ft_putstr_fd("═══════════════════════════════════════════\n\033[0m", 1);
	ft_putstr_fd("\033[1;36m Movement:\033[0m\n", 1);
	ft_putstr_fd("\033[1;31m   W  -> walk forward\n\033[0m", 1);
	ft_putstr_fd("\033[1;31m   S  -> walk backward\n\033[0m", 1);
	ft_putstr_fd("\033[1;31m   A  -> strafe left\n\033[0m", 1);
	ft_putstr_fd("\033[1;31m   D  -> strafe right\n\033[0m", 1);
	ft_putstr_fd("\033[1;36m Look / Rotate:\033[0m\n", 1);
	ft_putstr_fd("\033[1;31m   Left Arrow   -> rotate left\n\033[0m", 1);
	ft_putstr_fd("\033[1;31m   Right Arrow  -> rotate right\n\033[0m", 1);
	ft_putstr_fd("\033[1;31m   (bonus) Mouse -> look around\n\033[0m", 1);
	ft_putstr_fd("\033[1;36m Other:\033[0m\n", 1);
	ft_putstr_fd("\033[1;31m   ESC -> quit\n\033[0m", 1);
	ft_putstr_fd("\033[1;31m   X (window close) -> quit\n\033[0m", 1);
	ft_putstr_fd("\033[1;33m═══════════════════════════════════════════\n", 1);
	ft_putstr_fd("\n\033[0m", 1);
}
