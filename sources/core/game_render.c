/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_render.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:42:16 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Main render loop called by MLX each frame: updates the player, ensures the
 * frame image exists, draws background and walls (and minimap in bonus),
 * then displays the final frame to the window.
 */
int	game_render(t_game *game)
{
	if (game->mlx == NULL || game->window == NULL)
	{
		quit_game(game, ERROR);
	}
	update_player(game);
	if (game->frame.img == NULL && init_frame(game) == FAILURE)
	{
		ft_putstr_fd("Error\n Error initializing frame\n", 2);
		quit_game(game, ERROR);
	}
	draw_background(game);
	cast_and_draw_walls(game);
	if (BONUS == true)
	{
		draw_minimap(game);
	}
	mlx_put_image_to_window(game->mlx, game->window, game->frame.img, 0, 0);
	return (SUCCESS);
}

/*
 * Creates the frame buffer image for rendering and retrieves its pixel buffer
 * address and format info. Returns FAILURE if MLX image creation fails.
*/
int	init_frame(t_game *game)
{
	game->frame.img = mlx_new_image(game->mlx, game->window_width,
			game->window_height);
	if (game->frame.img == NULL)
	{
		return (FAILURE);
	}
	game->frame.addr = mlx_get_data_addr(game->frame.img, &game->frame.bpp,
			&game->frame.line_len, &game->frame.endian);
	if (game->frame.addr == NULL)
	{
		mlx_destroy_image(game->mlx, game->frame.img);
		game->frame.img = NULL;
		return (FAILURE);
	}
	game->frame.width = game->window_width;
	game->frame.height = game->window_height;
	return (SUCCESS);
}

/*
 * Writes a single pixel color into an image buffer at coordinates (x, y)
 * using the image's bytes-per-pixel and line length.
 * 1 - How many bytes to skip to reach row y
 * 2 -How many bytes to skip inside that row to reach column x
 * 3 -Final address of the pixel (x, y)
 * 4 -Write the color (4 bytes) at that address
 * usually 4 bytes: 0xRRGGBB or 0xAARRGGBB with alpha
*/
void	put_pixel(t_img *img, int x, int y, int color)
{
	int		bytes_per_pixel;
	int		row_offset;
	int		pixel_offset;
	char	*pixel_address;

	bytes_per_pixel = img->bpp / 8;
	row_offset = y * img->line_len;
	pixel_offset = x * bytes_per_pixel;
	pixel_address = img->addr + row_offset + pixel_offset;
	*(unsigned int *)pixel_address = (unsigned int)color;
}

/*
 * Fills the entire frame with ceiling color on the top half and floor color
 * on the bottom half.
 */
void	draw_background(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->window_height)
	{
		x = 0;
		while (x < game->window_width)
		{
			if (y < game->window_height / 2)
			{
				put_pixel(&game->frame, x, y, game->textures.ceiling_color);
			}
			else
			{
				put_pixel(&game->frame, x, y, game->textures.floor_color);
			}
			x++;
		}
		y++;
	}
}
