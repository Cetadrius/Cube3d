/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_structs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:09:07 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Allocates the main game structure and initializes all sub-structures
 * (game, map, textures, player, flags, and draw helper). Exits the program
 * if memory allocation fails.
 */
t_game	*setup_structs_orchestrator(void)
{
	t_game	*game;

	game = malloc(sizeof(t_game));
	if (game == NULL)
	{
		ft_putstr_fd("Error\n>> Game struct allocation problem >>\n", 2);
		exit(1);
	}
	init_game_struct(game);
	init_map_struct(&game->map);
	init_textures_struct(&game->textures);
	init_player_struct(&game->player);
	init_flags_struct(&game->flags);
	init_draw_struct(&game->draw);
	return (game);
}

/*
 * Initializes the main game struct with default values, sets MLX pointers
 * to NULL, window dimensions, clears the frame image, and resets all key
 * states to not pressed.
 */
void	init_game_struct(t_game *game)
{
	game->mlx = NULL;
	game->window = NULL;
	game->window_height = WIN_HEIGHT;
	game->window_width = WIN_WIDTH;
	init_img_struct(&game->frame);
	game->keys.w = 0;
	game->keys.a = 0;
	game->keys.s = 0;
	game->keys.d = 0;
	game->keys.e = 0;
	game->keys.left = 0;
	game->keys.right = 0;
}

/*
 * Initializes the map structure by setting map pointers to NULL and
 * resetting map dimensions to zero.
 */
void	init_map_struct(t_map *map)
{
	map->map = NULL;
	map->map_copy = NULL;
	map->map_height = 0;
	map->map_width = 0;
}

/*
 * Initializes the textures structure by setting all texture path strings
 * to NULL and initializing all texture image structs (walls and doors).
 */
void	init_textures_struct(t_textures *textures)
{
	textures->north = NULL;
	textures->south = NULL;
	textures->east = NULL;
	textures->west = NULL;
	textures->floor_hex = NULL;
	textures->ceiling_hex = NULL;
	init_img_struct(&textures->no_tex);
	init_img_struct(&textures->so_tex);
	init_img_struct(&textures->we_tex);
	init_img_struct(&textures->ea_tex);
	init_img_struct(&textures->door_tex);
	init_img_struct(&textures->door_tex2);
}

/*
 * Initializes the player structure with default values, resets position and
 * direction vectors, sets a default start direction, and defines movement
 * and rotation speeds.
 */
void	init_player_struct(t_player *player)
{
	player->start_x = 0;
	player->start_y = 0;
	player->current_x = 0;
	player->current_y = 0;
	player->start_direction = 'N';
	player->dir_x = 0.0;
	player->dir_y = 0.0;
	player->plane_x = 0.0;
	player->plane_y = 0.0;
	player->move_speed = MOVE_SPEED;
	player->rot_speed = ROT_SPEED;
}
