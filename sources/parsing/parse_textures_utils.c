/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:17:15 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Prints a specific texture-related error message based on the given error
 * code (missing identifiers, file open failure, or bad RGB format) and
 * returns FAILURE.
 */
int	textures_errors(int error_code)
{
	if (error_code == NO_NULL)
		ft_putstr_fd("Error\nError parsing the elements, NO is NULL\n", 2);
	if (error_code == SO_NULL)
		ft_putstr_fd("Error\nError parsing the elements, SO is NULL\n", 2);
	if (error_code == WE_NULL)
		ft_putstr_fd("Error\nError parsing the elements, WE is NULL\n", 2);
	if (error_code == EA_NULL)
		ft_putstr_fd("Error\nError parsing the elements, EA is NULL\n", 2);
	if (error_code == F_NULL)
		ft_putstr_fd("Error\nError parsing the elements, F is NULL\n", 2);
	if (error_code == C_NULL)
		ft_putstr_fd("Error\nError parsing the elements, C is NULL\n", 2);
	if (error_code == NO_OPEN)
		ft_putstr_fd("Error\nError, NO texture cant be opened\n", 2);
	if (error_code == SO_OPEN)
		ft_putstr_fd("Error\nError, SO texture cant be opened\n", 2);
	if (error_code == WE_OPEN)
		ft_putstr_fd("Error\nError, WE texture cant be opened\n", 2);
	if (error_code == EA_OPEN)
		ft_putstr_fd("Error\nError, EA texture cant be opened\n", 2);
	if (error_code == F_FORMAT)
		ft_putstr_fd("Error\n F texture issue format 0,0,0 range[0,255]\n", 2);
	if (error_code == C_FORMAT)
		ft_putstr_fd("Error\n C texture issue format 0,0,0 range[0,255]\n", 2);
	return (FAILURE);
}

/*
 * Prints a specific parser-related error message based on the given error
 * code (wrong extension or duplicated/missing element counts) and returns
 * FAILURE.
 */
int	parser_errors(int error_code)
{
	if (error_code == NO_EXTENSION)
		ft_putstr_fd("Error\nError, NO texture is not a .xpm file\n", 2);
	if (error_code == SO_EXTENSION)
		ft_putstr_fd("Error\nError, SO texture is not a .xpm file\n", 2);
	if (error_code == WE_EXTENSION)
		ft_putstr_fd("Error\nError, WE texture is not a .xpm file\n", 2);
	if (error_code == EA_EXTENSION)
		ft_putstr_fd("Error\nError, EA texture is not a .xpm file\n", 2);
	if (error_code == NO_COUNT)
		ft_putstr_fd("Error\nError parsing the elements, NO error\n", 2);
	if (error_code == SO_COUNT)
		ft_putstr_fd("Error\nError parsing the elements, SO error\n", 2);
	if (error_code == WE_COUNT)
		ft_putstr_fd("Error\nError parsing the elements, WE error\n", 2);
	if (error_code == EA_COUNT)
		ft_putstr_fd("Error\nError parsing the elements, EA error\n", 2);
	if (error_code == F_COUNT)
		ft_putstr_fd("Error\nError parsing the elements, F error\n", 2);
	if (error_code == C_COUNT)
		ft_putstr_fd("Error\nError parsing the elements, C error\n", 2);
	return (FAILURE);
}

/*
 * Verifies that a file path ends with the expected extension (e.g. ".xpm").
 * Returns SUCCESS if it matches, otherwise FAILURE.
 */
int	check_extension(char *path, char *extension)
{
	int	len;

	len = ft_strlen(path);
	if (len < 5 || ft_strncmp((path + len - 4), extension, 4) != 0)
	{
		return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Checks if a character represents a valid player start ('N', 'S', 'E', 'W')
 * in the map, while making sure it's not the beginning of a texture identifier
 * (NO, SO, WE, EA).
 */
int	is_player_start(char indx, char next)
{
	if (!ft_strchr("NSEW", indx))
	{
		return (0);
	}
	if (ft_isspace(next) || next == '0' || next == '1' || next == '\0')
	{
		if (!(indx == 'N' && next == 'O') && !(indx == 'S' && next == 'O')
			&& !(indx == 'W' && next == 'E') && !(indx == 'E' && next == 'A'))
		{
			return (1);
		}
	}
	return (0);
}

/*
 * Scans all lines before the map start to count valid element identifiers
 * (NO, SO, WE, EA, F, C). Returns SUCCESS only if exactly 6 elements are
 * found, ensuring the map is the last block in the file.
 */
int	is_map_last(t_game *game, char **ar, int map_start)
{
	int	i;
	int	j;

	i = -1;
	while (ar[++i] && i < map_start)
	{
		j = 0;
		while (ft_isspace(ar[i][j]))
			j++;
		if (ft_strncmp(ar[i] + j, "NO", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.elements_count++;
		if (ft_strncmp(ar[i] + j, "SO", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.elements_count++;
		if (ft_strncmp(ar[i] + j, "WE", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.elements_count++;
		if (ft_strncmp(ar[i] + j, "EA", 2) == 0 && ar[i][j + 2] == ' ')
			game->flags.elements_count++;
		if (ar[i][j] == 'F' && ar[i][j + 1] == ' ')
			game->flags.elements_count++;
		if (ar[i][j] == 'C' && ar[i][j + 1] == ' ')
			game->flags.elements_count++;
	}
	if (game->flags.elements_count != 6)
		return (FAILURE);
	return (SUCCESS);
}
