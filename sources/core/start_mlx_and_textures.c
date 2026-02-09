/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_mlx_and_textures.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:26:18 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Initializes the MLX context and creates the game window using the
 * configured window dimensions. Exits cleanly on failure.
 */
void	start_mlx(t_game *game)
{
	game->window_width = WIN_WIDTH;
	game->window_height = WIN_HEIGHT;
	game->mlx = mlx_init();
	if (game->mlx == NULL)
	{
		ft_putstr_fd("Error\n mlx startup failed\n", 2);
		quit_game(game, ERROR);
	}
	game->window = mlx_new_window(game->mlx, game->window_width,
			game->window_height, "cub3D");
	if (game->window == NULL)
	{
		ft_putstr_fd("Error\n mlx_new_window failed\n", 2);
		quit_game(game, ERROR);
	}
}

/*
 * Loads an XPM file into an MLX image and fills the t_img fields (img pointer,
 * width/height, pixel address and format data). Returns FAILURE on error.
 */
int	load_xpm_texture(t_game *game, t_img *tex, char *path)
{
	if (tex == NULL || path == NULL)
	{
		ft_putstr_fd("Error\n Load xmp texture - tex or path NULL\n", 2);
		return (FAILURE);
	}
	tex->img = mlx_xpm_file_to_image(game->mlx, path, &tex->width,
			&tex->height);
	if (tex->img == NULL)
	{
		return (FAILURE);
	}
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (tex->addr == NULL)
	{
		return (FAILURE);
	}
	return (SUCCESS);
}

/*
 * Loads all required wall textures into memory (NO/SO/WE/EA) and, in bonus
 * mode, also loads door textures. Quits the game if any load fails.
 */
void	start_textures(t_game *game)
{
	if (load_xpm_texture(game, &game->textures.no_tex,
			game->textures.north) == FAILURE || load_xpm_texture(game,
			&game->textures.so_tex, game->textures.south) == FAILURE
		|| load_xpm_texture(game, &game->textures.we_tex,
			game->textures.west) == FAILURE || load_xpm_texture(game,
			&game->textures.ea_tex, game->textures.east) == FAILURE)
	{
		ft_putstr_fd("Error\n Failed to loading textures\n", 2);
		quit_game(game, ERROR);
	}
	if (BONUS == true)
	{
		if (load_xpm_texture(game, &game->textures.door_tex,
				"textures/door.xpm") == FAILURE || load_xpm_texture(game,
				&game->textures.door_tex2, "textures/door2.xpm") == FAILURE)
		{
			ft_putstr_fd("Error\n Failed to load door textures\n", 2);
			quit_game(game, ERROR);
		}
	}
}
