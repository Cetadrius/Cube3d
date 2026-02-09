/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures_rgb.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:18:10 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Validates an RGB string format like "R,G,B" allowing spaces, ensuring it
 * contains exactly two commas and only digits, commas, and spaces.
 */
int	check_rgb_format(char *ar)
{
	int	i;
	int	count;
	int	len;

	len = ft_strlen(ar);
	i = 0;
	count = 0;
	while (ar[i])
	{
		if (ar[i] == ',' && ar[i + 1] != ',' && i != 0 && i != (len - 1))
			count++;
		i++;
	}
	if (count != 2)
		return (FAILURE);
	i = 0;
	count = 0;
	while (ar[i])
	{
		if ((ar[i] >= '0' && ar[i] <= '9') || ar[i] == ',' || ar[i] == ' ')
			i++;
		else
			return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Splits the floor and ceiling RGB strings, validates and converts them into
 * integer RGB arrays, then packs them into final integer colors in the game.
 */
int	handle_f_and_c_rgb(t_game *game)
{
	char	**f_split;
	char	**c_split;
	int		f_values[3];
	int		c_values[3];

	f_split = ft_split(game->textures.floor_hex, ',');
	c_split = ft_split(game->textures.ceiling_hex, ',');
	if (!f_split || !c_split || !f_split[0] || !f_split[1] || !f_split[2]
		|| !c_split[0] || !c_split[1] || !c_split[2])
	{
		free_lines(f_split);
		free_lines(c_split);
		return (FAILURE);
	}
	if (fill_rgb_values(f_split, f_values) == FAILURE
		|| fill_rgb_values(c_split, c_values) == FAILURE)
	{
		free_lines(f_split);
		free_lines(c_split);
		return (FAILURE);
	}
	free_lines(f_split);
	free_lines(c_split);
	return (fill_colors_in_struct(game, f_values, c_values));
}

/*
 * Converts a 3-part RGB split array into integers and checks each value is
 * in the valid range [0, 255].
 */
int	fill_rgb_values(char **split, int values[3])
{
	int	i;
	int	val;

	i = 0;
	while (i < 3)
	{
		val = ft_atoi(split[i]);
		if (val < 0 || val > 255)
		{
			return (FAILURE);
		}
		values[i] = val;
		i++;
	}
	return (SUCCESS);
}

/*
 * Packs floor and ceiling RGB components into 24-bit integer colors and
 * stores them in the textures struct.
 */
int	fill_colors_in_struct(t_game *game, int f[3], int c[3])
{
	game->textures.floor_color = (f[0] << 16) | (f[1] << 8) | f[2];
	game->textures.ceiling_color = (c[0] << 16) | (c[1] << 8) | c[2];
	return (SUCCESS);
}

/*
 * Extracts and allocates the RGB string after the 'F' or 'C' identifier,
 * trimming leading spaces and stopping before the newline.
 */
char	*set_text_path_rgb(char *line)
{
	char	*path;
	int		start;
	int		len;
	int		i;

	start = 0;
	while (line[start] && ft_isspace(line[start]))
		start++;
	if (line[start])
		start++;
	while (line[start] && ft_isspace(line[start]))
		start++;
	len = 0;
	while (line[start + len] && line[start + len] != '\n')
		len++;
	path = malloc(sizeof(char) * (len + 1));
	if (!path)
		return (NULL);
	i = -1;
	while (++i < len)
	{
		path[i] = line[start + i];
	}
	path[i] = '\0';
	return (path);
}
