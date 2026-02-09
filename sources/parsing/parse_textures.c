/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:16:22 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Parses the file lines and extracts texture paths and floor/ceiling color
 * strings, storing them in the game textures structure.
 */
void	set_textures(t_game *game, char **ar)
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
			game->textures.north = set_text_path(ar[i]);
		if (ft_strncmp(ar[i] + j, "SO", 2) == 0 && ar[i][j + 2] == ' ')
			game->textures.south = set_text_path(ar[i]);
		if (ft_strncmp(ar[i] + j, "WE", 2) == 0 && ar[i][j + 2] == ' ')
			game->textures.west = set_text_path(ar[i]);
		if (ft_strncmp(ar[i] + j, "EA", 2) == 0 && ar[i][j + 2] == ' ')
			game->textures.east = set_text_path(ar[i]);
		if (ar[i][j] == 'F' && ar[i][j + 1] == ' ')
			game->textures.floor_hex = set_text_path_rgb(ar[i]);
		if (ar[i][j] == 'C' && ar[i][j + 1] == ' ')
			game->textures.ceiling_hex = set_text_path_rgb(ar[i]);
		i++;
	}
}

/*
 * Extracts and allocates the texture path from a line of the form "ID path",
 * skipping leading spaces and returning a newly allocated string.
 */
char	*set_text_path(char *ar)
{
	char	*path;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (ft_isspace(ar[i]) != 0)
		i++;
	i = i + 2;
	while (ft_isspace(ar[i]) != 0)
		i++;
	j = i;
	while (ft_isspace(ar[j]) == 0 && ar[j] != '\0')
		j++;
	j = j - i;
	path = malloc(j + 1);
	if (!path)
		return (NULL);
	j = 0;
	while (ft_isspace(ar[i]) == 0 && ar[i] != '\0')
		path[j++] = ar[i++];
	path[j] = '\0';
	return (path);
}

/*
 * Checks that all required texture and color strings are present in the game
 * structure and returns an error if any are missing.
 */
int	check_textures_strings(t_game *game)
{
	if (game->textures.north == NULL)
	{
		return (textures_errors(NO_NULL));
	}
	if (game->textures.south == NULL)
	{
		return (textures_errors(SO_NULL));
	}
	if (game->textures.west == NULL)
	{
		return (textures_errors(WE_NULL));
	}
	if (game->textures.east == NULL)
	{
		return (textures_errors(EA_NULL));
	}
	if (game->textures.floor_hex == NULL)
	{
		return (textures_errors(F_NULL));
	}
	if (game->textures.ceiling_hex == NULL)
	{
		return (textures_errors(C_NULL));
	}
	return (SUCCESS);
}

/*
 * Checks that all wall texture files can be opened and returns an error
 * if any of them cannot be accessed.
 */
int	check_textures_open(t_game *game)
{
	int	fd;

	fd = open(game->textures.north, O_RDONLY);
	if (fd < 0)
		return (textures_errors(NO_OPEN));
	close(fd);
	fd = open(game->textures.south, O_RDONLY);
	if (fd < 0)
		return (textures_errors(SO_OPEN));
	close(fd);
	fd = open(game->textures.west, O_RDONLY);
	if (fd < 0)
		return (textures_errors(WE_OPEN));
	close(fd);
	fd = open(game->textures.east, O_RDONLY);
	if (fd < 0)
		return (textures_errors(EA_OPEN));
	close(fd);
	return (SUCCESS);
}

/*
 * Validates that wall textures have the .xpm extension and that floor and
 * ceiling color strings have a valid RGB format.
 */
int	are_files_xpm(t_game *game)
{
	if (check_extension(game->textures.north, ".xpm") == FAILURE)
		return (parser_errors(NO_EXTENSION));
	if (check_extension(game->textures.south, ".xpm") == FAILURE)
		return (parser_errors(SO_EXTENSION));
	if (check_extension(game->textures.west, ".xpm") == FAILURE)
		return (parser_errors(WE_EXTENSION));
	if (check_extension(game->textures.east, ".xpm") == FAILURE)
		return (parser_errors(EA_EXTENSION));
	if (check_rgb_format(game->textures.floor_hex) == FAILURE)
		return (textures_errors(F_FORMAT));
	if (check_rgb_format(game->textures.ceiling_hex) == FAILURE)
		return (textures_errors(C_FORMAT));
	return (SUCCESS);
}
