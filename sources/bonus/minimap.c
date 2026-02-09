/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:56:45 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Draws the player as a small green square on the minimap, centered on the
 * player's current tile position.
 */
void	draw_minimap_player(t_game *game)
{
	game->draw.x = (MINIMAP_MARGIN + (int)(game->player.current_x
				* (double)MINIMAP_TILE_SIZE)) - 2;
	game->draw.y = (MINIMAP_MARGIN + (int)(game->player.current_y
				* (double)MINIMAP_TILE_SIZE)) - 2;
	game->draw.height = 5;
	game->draw.width = 5;
	tile_drawer(&game->frame, game, PLAYER_GREEN);
}

/*
 * Chooses the minimap color for a given map tile and draws it at the correct
 * minimap position.
 */
void	tiles_color_picker(t_game *game, char tile, int x, int y)
{
	game->draw.x = MINIMAP_MARGIN + x * MINIMAP_TILE_SIZE;
	game->draw.y = MINIMAP_MARGIN + y * MINIMAP_TILE_SIZE;
	if (tile == '1')
	{
		tile_drawer(&game->frame, game, WALL_GREY);
	}
	else if (is_floor_tile(tile) == 1)
	{
		tile_drawer(&game->frame, game, FLOOR_LIGHT_GREY);
	}
	else if (tile == 'D')
	{
		tile_drawer(&game->frame, game, DOOR_RED);
	}
	else if (tile == 'd')
	{
		tile_drawer(&game->frame, game, DOOR_OPEN);
	}
	else
	{
		tile_drawer(&game->frame, game, OUT_OF_BOUNDS_BLACK);
	}
}

/*
 * Draws all map tiles on the minimap by iterating over the map grid and
 * rendering each tile with the appropriate color.
 */
void	draw_minimap_tiles(t_game *game)
{
	int		y;
	int		x;
	int		row_len;
	char	tile;

	y = 0;
	game->draw.height = MINIMAP_TILE_SIZE;
	game->draw.width = MINIMAP_TILE_SIZE;
	while (y < game->map.map_height)
	{
		row_len = ft_strlen(game->map.map[y]);
		x = 0;
		while (x < game->map.map_width)
		{
			tile = ' ';
			if (x < row_len)
			{
				tile = game->map.map[y][x];
			}
			tiles_color_picker(game, tile, x, y);
			x++;
		}
		y++;
	}
}

/*
 * Draws a rectangular border around the minimap using a fixed margin and
 * border thickness.
 * Minimap is 1/8th of the map size
 */
void	draw_minimap_border(t_game *game)
{
	int	minimap_width;
	int	minimap_height;

	minimap_width = game->map.map_width * MINIMAP_TILE_SIZE;
	minimap_height = game->map.map_height * MINIMAP_TILE_SIZE;
	game->draw.width = minimap_width + (MINIMAP_BORDER_THICKNESS * 2);
	game->draw.height = minimap_height + (MINIMAP_BORDER_THICKNESS * 2);
	game->draw.x = MINIMAP_MARGIN - MINIMAP_BORDER_THICKNESS;
	game->draw.y = MINIMAP_MARGIN - MINIMAP_BORDER_THICKNESS;
	tile_drawer(&game->frame, game, WHITE_OUTLINE);
}

/*
 * Renders the complete minimap: border, tiles, and player indicator.
 */
void	draw_minimap(t_game *game)
{
	if (game->frame.img == NULL || game->frame.addr == NULL)
	{
		return ;
	}
	draw_minimap_border(game);
	draw_minimap_tiles(game);
	draw_minimap_player(game);
}
