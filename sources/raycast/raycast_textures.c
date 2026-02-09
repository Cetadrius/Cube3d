/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_textures.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:36:26 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Computes the X coordinate in the wall texture to sample from, based on the
 * exact hit position on the wall and the ray direction (with flips to keep
 * texture orientation correct).
 */
void	calc_texture_x(t_game *game, t_ray *ray, t_img *tex, t_slice *s)
{
	if (ray->side == 0)
	{
		s->wall_x = game->player.current_y + ray->perp_dist * ray->ray_dir_y;
	}
	else
	{
		s->wall_x = game->player.current_x + ray->perp_dist * ray->ray_dir_x;
	}
	s->wall_x = s->wall_x - floor(s->wall_x);
	s->tex_x = (int)(s->wall_x * (double)tex->width);
	if (ray->side == 0 && ray->ray_dir_x < 0.0)
	{
		s->tex_x = tex->width - s->tex_x - 1;
	}
	if (ray->side == 1 && ray->ray_dir_y > 0.0)
	{
		s->tex_x = tex->width - s->tex_x - 1;
	}
}

/*
 * Draws one vertical wall slice (column) by sampling the selected texture
 * from top to bottom and writing pixels into the frame buffer.
 */
void	draw_textured_column(t_game *game, t_img *tex, t_slice *s, int x)
{
	int				y;
	int				tex_y;
	unsigned int	color;

	s->tex_step = (double)tex->height / (double)s->line_h;
	s->tex_pos = (s->draw_start - game->window_height / 2.0 + s->line_h / 2.0)
		* s->tex_step;
	y = s->draw_start;
	while (y <= s->draw_end)
	{
		tex_y = (int)s->tex_pos;
		if (tex_y < 0)
		{
			tex_y = 0;
		}
		if (tex_y >= tex->height)
		{
			tex_y = tex->height - 1;
		}
		s->tex_pos += s->tex_step;
		color = get_tex_pixel(tex, s->tex_x, tex_y);
		put_pixel(&game->frame, x, y, (int)color);
		y++;
	}
}

/*
 * Returns the raw pixel color at (x, y) from a texture image buffer using its
 * bpp and line length. Returns 0 if the texture or address is invalid.
 */
unsigned int	get_tex_pixel(t_img *tex, int x, int y)
{
	int		bytes_per_pixel;
	int		row_offset;
	int		pixel_offset;
	char	*pixel_address;

	if (tex == NULL || tex->addr == NULL)
	{
		return (0);
	}
	bytes_per_pixel = tex->bpp / 8;
	row_offset = y * tex->line_len;
	pixel_offset = x * bytes_per_pixel;
	pixel_address = tex->addr + row_offset + pixel_offset;
	return (*(unsigned int *)pixel_address);
}

/*
 * Checks whether a given map cell should be treated as a wall for raycasting.
 * Out-of-bounds counts as wall; 
 * returns true for '1', padding '2', and doors 'D'.
 */
bool	is_wall_tile(t_game *game, int x, int y)
{
	char	c;

	if (x < 0 || x >= game->map.map_width)
	{
		return (true);
	}
	if (y < 0 || y >= game->map.map_height)
	{
		return (true);
	}
	c = game->map.map[y][x];
	if (c == '1' || c == '2' || c == 'D')
	{
		return (true);
	}
	return (false);
}

/*
 * Returns the current time in milliseconds using gettimeofday (useful for
 * animations, frame timing, or door texture switching).
 */
long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}
