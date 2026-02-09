/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:39:42 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Selects the correct wall texture (NO/SO/WE/EA) based on which side of a wall
 * was hit and the ray direction.
 */
t_img	*choose_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0.0)
		{
			return (&game->textures.ea_tex);
		}
		else
		{
			return (&game->textures.we_tex);
		}
	}
	if (ray->ray_dir_y > 0.0)
	{
		return (&game->textures.so_tex);
	}
	else
	{
		return (&game->textures.no_tex);
	}
}

/*
 * Returns the texture to use for the current ray hit: if the tile is a closed
 * door ('D'), alternates between two door textures every 300ms to animate it;
 * otherwise returns the appropriate wall texture.
 */
t_img	*choose_tex_with_doors(t_game *game, t_ray *ray)
{
	char		tile;
	static int	i = 0;
	static long	last = 0;
	long		time_now;

	time_now = get_time_ms();
	if (last == 0)
		last = time_now;
	if (time_now - last >= ANIMATION_SPEED)
	{
		last = time_now;
		if (i == 0)
			i = 1;
		else
			i = 0;
	}
	tile = game->map.map[ray->map_y][ray->map_x];
	if (tile == 'D')
	{
		if (i == 0)
			return (&game->textures.door_tex);
		return (&game->textures.door_tex2);
	}
	return (choose_wall_texture(game, ray));
}

/*
 * Performs the full raycasting process for one screen column: initializes the
 * ray, runs DDA to find a hit, computes distance and slice bounds, chooses the
 * texture, computes texture X coordinate, and draws the textured column.
 */
void	cast_one_column(t_game *game, int x)
{
	t_ray	ray;
	t_slice	s;
	t_img	*tex;

	init_ray_for_column(game, &ray, x);
	init_ray_steps(game, &ray);
	run_dda_until_wall(game, &ray);
	calc_perp_distance(game, &ray);
	calc_wall_slice(game, &ray, &s);
	tex = choose_tex_with_doors(game, &ray);
	if (tex == NULL || tex->img == NULL || tex->addr == NULL)
	{
		return ;
	}
	calc_texture_x(game, &ray, tex, &s);
	draw_textured_column(game, tex, &s, x);
}

/*
 * Raycasts and draws all wall columns across the entire window width.
 */
void	cast_and_draw_walls(t_game *game)
{
	int	x;

	x = 0;
	while (x < game->window_width)
	{
		cast_one_column(game, x);
		x++;
	}
}
