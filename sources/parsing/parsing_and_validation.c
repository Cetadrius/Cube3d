/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_and_validation.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:14:52 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Orchestrates the full parsing and validation process: checks the map file,
 * reads all lines, parses elements and the map, handles errors and initializes
 * the player's current position from the parsed start position.
 */
void	parsing_and_validation_orchestrator(t_game *game, char *map_name)
{
	char	**lines;

	if (does_map_exist_and_extension(map_name) == false)
	{
		quit_game(game, ERROR);
	}
	lines = read_all_lines(game, map_name);
	if (lines == NULL)
	{
		ft_putstr_fd("Error\nFailed reading file\n", 2);
		quit_game(game, ERROR);
	}
	if (parse_map_info(game, lines) == FAILURE)
	{
		free_lines(lines);
		quit_game(game, ERROR);
	}
	free_lines(lines);
	game->player.current_x = game->player.start_x;
	game->player.current_y = game->player.start_y;
}

/*
 * Checks if the given map file exists, is readable, and has the ".cub"
 * extension. Prints an error message and returns false on failure.
 */
bool	does_map_exist_and_extension(char *map_name)
{
	int	fd;
	int	len;

	if (map_name == NULL)
		return (false);
	len = ft_strlen(map_name);
	if (len < 5 || ft_strncmp(map_name + len - 4, ".cub", 4) != 0)
	{
		ft_printf("Error\nMap needs to be a <name>.cub\n");
		return (false);
	}
	fd = open(map_name, O_RDONLY);
	if (fd < 0 || read(fd, NULL, 0) < 0)
	{
		if (fd >= 0)
		{
			close(fd);
		}
		ft_printf("Error\nInvalid map file or directory.\n");
		return (false);
	}
	close(fd);
	return (true);
}

/*
 * Parses and validates the map file content: extracts elements, ensures the
 * map is the last block, parses the map and player position, initializes the
 * player direction, duplicates the map, and checks that the map is closed.
 */
int	parse_map_info(t_game *game, char **lines)
{
	int	map_start;

	map_start = -1;
	if (parse_elements_and_map_start(game, lines, &map_start) == FAILURE)
	{
		return (FAILURE);
	}
	if (is_map_last(game, lines, map_start) == FAILURE)
	{
		ft_putstr_fd("Error\n Map isnt the last element\n", 2);
		return (FAILURE);
	}
	if (parse_map_and_player_pos(game, lines, map_start) == FAILURE)
		return (FAILURE);
	init_player_direction(game);
	if (make_map_copy(game) == FAILURE)
	{
		return (FAILURE);
	}
	if (validate_map_closed(game) == FAILURE)
	{
		return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Initializes the player's camera plane vector based on the starting
 * direction, defining the field of view for the raycasting camera.
 */
void	init_player_camera_plane(t_player *player)
{
	if (player->start_direction == 'N')
	{
		player->plane_x = 0.66;
		player->plane_y = 0;
	}
	else if (player->start_direction == 'S')
	{
		player->plane_x = -0.66;
		player->plane_y = 0;
	}
	else if (player->start_direction == 'E')
	{
		player->plane_x = 0;
		player->plane_y = 0.66;
	}
	else if (player->start_direction == 'W')
	{
		player->plane_x = 0;
		player->plane_y = -0.66;
	}
}

/*
 * Initializes the player's direction vector based on the starting orientation
 * (N, S, E, W) and sets up the camera plane accordingly.
 */
void	init_player_direction(t_game *game)
{
	if (game->player.start_direction == 'N')
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
	}
	else if (game->player.start_direction == 'S')
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
	}
	else if (game->player.start_direction == 'E')
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
	}
	else if (game->player.start_direction == 'W')
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
	}
	init_player_camera_plane(&game->player);
}
