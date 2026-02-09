/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:23:17 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Parses and validates the required elements (NO/SO/WE/EA/F/C): checks line
 * beginnings, counts identifiers, validates duplicates/missing elements,
 * stores texture/color strings, validates files and formats, converts RGB to
 * colors, and finally finds the map start index.
 */
int	parse_elements_and_map_start(t_game *game, char **lines, int *map_start)
{
	if (check_lines_start(lines) == FAILURE)
		return (FAILURE);
	count_elements(game, lines);
	if (check_elements_count(game) == FAILURE)
		return (FAILURE);
	set_textures(game, lines);
	if (check_textures_strings(game) == FAILURE)
		return (FAILURE);
	if (check_textures_open(game) == FAILURE)
		return (FAILURE);
	if (are_files_xpm(game) == FAILURE)
		return (FAILURE);
	if (handle_f_and_c_rgb(game) == FAILURE)
	{
		ft_putstr_fd("Error\n F or C texture issue\n", 2);
		return (FAILURE);
	}
	*map_start = find_map_start(lines);
	if (*map_start == -1)
	{
		ft_putstr_fd("Error\n Map start not found\n", 2);
		return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Validates that each non-space line starts with an expected character
 * (map chars 0/1/N/S/E/W or identifiers F/C) to catch invalid tokens early.
 */
int	check_lines_start(char **lines)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (lines[i])
	{
		while (ft_isspace(lines[i][j]))
		{
			j++;
		}
		if (lines[i][j] != '1' && lines[i][j] != '0' && lines[i][j] != 'N'
			&& lines[i][j] != 'S' && lines[i][j] != 'W' && lines[i][j] != 'E'
			&& lines[i][j] != 'F' && lines[i][j] != 'C' && lines[i][j] != '\0')
		{
			ft_putstr_fd("Error\nError at the start of lines\n", 2);
			return (FAILURE);
		}
		j = 0;
		i++;
	}
	return (SUCCESS);
}

/*
 * Scans all lines and counts occurrences of each required identifier
 * (NO, SO, WE, EA, F, C) to detect duplicates or missing elements.
 */
void	count_elements(t_game *game, char **ar)
{
	int	i;
	int	j;

	i = 0;
	while (ar[i] != NULL)
	{
		j = 0;
		while (ft_isspace(ar[i][j]))
			j++;
		if (ft_strncmp(ar[i] + j, "NO", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.no_count++;
		if (ft_strncmp(ar[i] + j, "SO", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.so_count++;
		if (ft_strncmp(ar[i] + j, "WE", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.we_count++;
		if (ft_strncmp(ar[i] + j, "EA", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.ea_count++;
		if (ar[i][j] == 'F' && ar[i][j + 1] == ' ')
			game->flags.f_count++;
		if (ar[i][j] == 'C' && ar[i][j + 1] == ' ')
			game->flags.c_count++;
		i++;
	}
}

/*
 * Ensures each required element identifier appears exactly once.
 * Returns an appropriate parser error if any count is not 1.
 */
int	check_elements_count(t_game *game)
{
	if (game->flags.no_count != 1)
	{
		return (parser_errors(NO_COUNT));
	}
	if (game->flags.so_count != 1)
	{
		return (parser_errors(SO_COUNT));
	}
	if (game->flags.we_count != 1)
	{
		return (parser_errors(WE_COUNT));
	}
	if (game->flags.ea_count != 1)
	{
		return (parser_errors(EA_COUNT));
	}
	if (game->flags.f_count != 1)
	{
		return (parser_errors(F_COUNT));
	}
	if (game->flags.c_count != 1)
	{
		return (parser_errors(C_COUNT));
	}
	return (SUCCESS);
}

/*
 * Finds the first line that looks like the start of the map (starts with
 * '0', '1', or a valid player start N/S/E/W), skipping empty/whitespace lines.
 * Returns the index, or -1 if not found.
 */
int	find_map_start(char **lines)
{
	int	i;
	int	j;

	i = 0;
	while (lines[i])
	{
		j = 0;
		while (lines[i][j] && ft_isspace(lines[i][j]))
		{
			j++;
		}
		if (lines[i][j] == '\0')
		{
			i++;
			continue ;
		}
		if (lines[i][j] == '0' || lines[i][j] == '1'
			|| is_player_start(lines[i][j], lines[i][j + 1]))
		{
			return (i);
		}
		i++;
	}
	return (-1);
}
