/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:19:06 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Parses the map block: finds map end, ensures nothing exists after the map,
 * copies the map into the game struct, validates allowed characters (bonus/non),
 * normalizes it to a rectangle, and finds/sets the player start position.
 */
int	parse_map_and_player_pos(t_game *game, char **lines, int map_start)
{
	int	map_end;
	int	state;

	map_end = find_map_end(lines, map_start);
	if (map_end == -1)
		return (FAILURE);
	if (is_file_clean_after_map(lines, map_end) == FAILURE)
		return (FAILURE);
	game->map.map_height = map_end - map_start;
	if (copy_map_to_struct(game, lines, map_start) == FAILURE)
		return (FAILURE);
	if (BONUS != true)
		state = check_map_chars(game);
	else
		state = check_map_chars_bonus(game);
	if (state == FAILURE)
	{
		ft_putstr_fd("Error\n Invalid chars on the map\n", 2);
		return (FAILURE);
	}
	if (normalize_map(game) == FAILURE)
		return (FAILURE);
	if (find_player_pos(game) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

/*
 * Finds the end of the map block by scanning from map_start until it hits an
 * empty/whitespace-only line. Returns the index of that line, or the last
 * index if the map reaches EOF.
 */
int	find_map_end(char **lines, int map_start)
{
	int	i;
	int	j;

	if (map_start < 0)
	{
		ft_putstr_fd("Error\n Error with map start\n", 2);
		return (-1);
	}
	i = map_start;
	while (lines[i] != NULL)
	{
		j = 0;
		while (lines[i][j] != '\0' && ft_isspace(lines[i][j]))
			j++;
		if (lines[i][j] == '\0')
			return (i);
		i++;
	}
	return (i);
}

/*
 * Checks that all lines after the map end contain only whitespace (no extra
 * content after the map). Returns FAILURE if any non-empty line is found.
 */
int	is_file_clean_after_map(char **lines, int map_end_index)
{
	int	i;
	int	j;

	if (map_end_index < 0)
	{
		ft_putstr_fd("Error\n Error with map end\n", 2);
		return (FAILURE);
	}
	i = map_end_index;
	while (lines[i] != NULL)
	{
		j = 0;
		while (lines[i][j] != '\0' && ft_isspace(lines[i][j]))
			j++;
		if (lines[i][j] != '\0')
		{
			ft_putstr_fd("Error\n There are things after the map\n", 2);
			return (FAILURE);
		}
		i++;
	}
	return (SUCCESS);
}

/*
 * Allocates and copies the map lines from the file into game->map.map,
 * stripping trailing newlines. Returns FAILURE on allocation/dup errors.
 */
int	copy_map_to_struct(t_game *game, char **lines, int map_start)
{
	int	i;

	if (game->map.map_height < 1)
	{
		ft_putstr_fd("Error\n Problem with copying the map\n", 2);
		return (FAILURE);
	}
	game->map.map = malloc(sizeof(char *) * (game->map.map_height + 1));
	if (game->map.map == NULL)
		return (FAILURE);
	i = 0;
	while (i < game->map.map_height)
	{
		game->map.map[i] = ft_strdup_no_newline(lines[map_start + i]);
		if (game->map.map[i] == NULL)
		{
			free_lines(game->map.map);
			ft_putstr_fd("Error\n Problem with copying the map\n", 2);
			return (FAILURE);
		}
		i++;
	}
	game->map.map[i] = NULL;
	return (SUCCESS);
}

/*
 * Validates map characters for bonus mode, allowing walls, floor, spaces,
 * player starts (N/S/E/W), and bonus tiles (e.g. doors). Also counts player
 * start positions.
 */
int	check_map_chars_bonus(t_game *game)
{
	int		y;
	int		x;
	char	c;

	game->flags.player_count = 0;
	y = 0;
	while (y < game->map.map_height)
	{
		x = 0;
		while (game->map.map[y][x] != '\0')
		{
			c = game->map.map[y][x];
			if (c == '0' || c == '1' || c == ' ' || c == 'N' || c == 'S'
				|| c == 'E' || c == 'W' || c == 'D' || c == 'A')
			{
				if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
					game->flags.player_count++;
			}
			else
				return (FAILURE);
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
