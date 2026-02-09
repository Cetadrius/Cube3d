/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:13:22 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Cleans up all allocated resources, clears any remaining get_next_line
 * static buffers, and exits the program with the given exit code.
 */
int	quit_game(t_game *game, int code)
{
	get_next_line(-1);
	free_everything(game);
	exit(code);
}

/*
 * Frees a NULL-terminated array of strings by freeing each line and then
 * the array itself.
 */
void	free_lines(char **lines)
{
	int	i;

	if (lines == NULL)
		return ;
	i = 0;
	while (lines[i])
	{
		free(lines[i]);
		i++;
	}
	free(lines);
}

/*
 * Frees all dynamically allocated resources used by the game, including
 * texture paths, map data, MLX resources, and finally the game structure
 * itself.
 */
void	free_everything(t_game *game)
{
	if (game == NULL)
		return ;
	if (game->textures.north != NULL)
		free(game->textures.north);
	if (game->textures.south != NULL)
		free(game->textures.south);
	if (game->textures.west != NULL)
		free(game->textures.west);
	if (game->textures.east != NULL)
		free(game->textures.east);
	if (game->textures.floor_hex != NULL)
		free(game->textures.floor_hex);
	if (game->textures.ceiling_hex != NULL)
		free(game->textures.ceiling_hex);
	if (game->map.map != NULL)
		free_lines(game->map.map);
	if (game->map.map_copy != NULL)
		free_lines(game->map.map_copy);
	clean_mlx(game);
	free(game);
}

/*
 * Destroys all MLX images, the window, and the display, then frees the MLX
 * context if they were created.
 */
void	clean_mlx(t_game *game)
{
	if (game->mlx != NULL && game->frame.img != NULL)
		mlx_destroy_image(game->mlx, game->frame.img);
	if (game->mlx != NULL && game->textures.no_tex.img != NULL)
		mlx_destroy_image(game->mlx, game->textures.no_tex.img);
	if (game->mlx != NULL && game->textures.so_tex.img != NULL)
		mlx_destroy_image(game->mlx, game->textures.so_tex.img);
	if (game->mlx != NULL && game->textures.we_tex.img != NULL)
		mlx_destroy_image(game->mlx, game->textures.we_tex.img);
	if (game->mlx != NULL && game->textures.ea_tex.img != NULL)
		mlx_destroy_image(game->mlx, game->textures.ea_tex.img);
	if (game->mlx != NULL && game->textures.door_tex.img != NULL)
		mlx_destroy_image(game->mlx, game->textures.door_tex.img);
	if (game->mlx != NULL && game->textures.door_tex2.img != NULL)
		mlx_destroy_image(game->mlx, game->textures.door_tex2.img);
	if (game->mlx != NULL && game->window != NULL)
		mlx_destroy_window(game->mlx, game->window);
	if (game->mlx != NULL)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}
