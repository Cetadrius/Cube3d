/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:21:25 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Duplicates a string while trimming any trailing newline characters.
 * Returns a newly allocated string, or NULL on allocation error.
 */
char	*ft_strdup_no_newline(const char *str)
{
	size_t	len;
	char	*dup;

	if (str == NULL)
	{
		return (NULL);
	}
	len = ft_strlen(str);
	while (len > 0 && str[len - 1] == '\n')
	{
		len--;
	}
	dup = (char *)malloc(len + 1);
	if (dup == NULL)
	{
		return (NULL);
	}
	ft_memcpy(dup, str, len);
	dup[len] = '\0';
	return (dup);
}

/*
 * Checks whether all map rows have exactly the same length (map_width),
 * ensuring the map is a proper rectangle. Returns FAILURE if any row
 * differs or is NULL.
 */
int	is_map_rectangle(char **map, int map_height, int map_width)
{
	int	y;
	int	len;

	if (map_height <= 0 || map_width <= 0)
	{
		ft_putstr_fd("Error\n Rectangle check - width or height issue\n", 2);
		return (FAILURE);
	}
	y = 0;
	while (y < map_height)
	{
		if (map[y] == NULL)
		{
			ft_putstr_fd("Error\n Rectangle check - null row issue\n", 2);
			return (FAILURE);
		}
		len = ft_strlen(map[y]);
		if (len != map_width)
		{
			ft_putstr_fd("Error\n Rectangle check - not a rectangle\n", 2);
			return (FAILURE);
		}
		y++;
	}
	return (SUCCESS);
}

/*
 * Validates map characters for mandatory mode (no bonus tiles), allowing only
 * '0', '1', spaces, and a single player start (N/S/E/W). Also counts player
 * start positions.
 */
int	check_map_chars(t_game *game)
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
				|| c == 'E' || c == 'W')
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

/*
 * Locates the player's start tile (N/S/E/W), stores the spawn position and
 * direction in the player struct, and replaces the map tile with '0'.
 * Fails if there isn't exactly one player start.
 * It will be pos + 0.5 because of 2.5D
 */
int	find_player_pos(t_game *game)
{
	int		y;
	int		x;
	char	c;

	if (game->flags.player_count != 1)
	{
		ft_putstr_fd("Error\n Invalid player count\n", 2);
		return (FAILURE);
	}
	y = -1;
	while (++y < game->map.map_height)
	{
		x = 0;
		while (x < game->map.map_width)
		{
			c = game->map.map[y][x];
			if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
			{
				set_player(game, x, y, game->map.map[y][x]);
				game->map.map[y][x] = '0';
			}
			x++;
		}
	}
	return (SUCCESS);
}

/*
 * Sets the player's starting position centered in the tile (x+0.5, y+0.5)
 * and stores the starting direction character.
 */
void	set_player(t_game *game, int x, int y, char start_dir)
{
	game->player.start_x = x + 0.5;
	game->player.start_y = y + 0.5;
	game->player.start_direction = start_dir;
}
