/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:37:47 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Initializes ray parameters for a given screen column: computes camera_x,
 * ray direction from player dir+plane, sets starting map cell, and calculates
 * delta distances for DDA stepping.
 */
void	init_ray_for_column(t_game *game, t_ray *ray, int x)
{
	ray->camera_x = 2.0 * x / (double)game->window_width - 1.0;
	ray->ray_dir_x = game->player.dir_x + game->player.plane_x * ray->camera_x;
	ray->ray_dir_y = game->player.dir_y + game->player.plane_y * ray->camera_x;
	ray->map_x = (int)game->player.current_x;
	ray->map_y = (int)game->player.current_y;
	if (ray->ray_dir_x == 0.0)
	{
		ray->delta_x = 1e30;
	}
	else
	{
		ray->delta_x = fabs(1.0 / ray->ray_dir_x);
	}
	if (ray->ray_dir_y == 0.0)
	{
		ray->delta_y = 1e30;
	}
	else
	{
		ray->delta_y = fabs(1.0 / ray->ray_dir_y);
	}
	ray->hit = 0;
	ray->side = 0;
}

/*
 * Sets the DDA step direction (step_x/step_y) and initial side distances
 * (side_x/side_y) based on the ray direction and player position.
 */
void	init_ray_steps(t_game *game, t_ray *ray)
{
	if (ray->ray_dir_x < 0.0)
	{
		ray->step_x = -1;
		ray->side_x = (game->player.current_x - ray->map_x) * ray->delta_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_x = (ray->map_x + 1.0 - game->player.current_x)
			* ray->delta_x;
	}
	if (ray->ray_dir_y < 0.0)
	{
		ray->step_y = -1;
		ray->side_y = (game->player.current_y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_y = (ray->map_y + 1.0 - game->player.current_y)
			* ray->delta_y;
	}
}

/*
 * Performs the DDA grid traversal: steps through map cells along the ray until
 * a wall tile is hit, storing which side (x or y) was crossed last.
 */
void	run_dda_until_wall(t_game *game, t_ray *ray)
{
	while (ray->hit == 0)
	{
		if (ray->side_x < ray->side_y)
		{
			ray->side_x += ray->delta_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_y += ray->delta_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (is_wall_tile(game, ray->map_x, ray->map_y) == true)
		{
			ray->hit = 1;
		}
	}
}

/*
 * Computes the perpendicular distance from the player to the wall hit point,
 * correcting fish-eye distortion by using the hit side and step direction.
 */
void	calc_perp_distance(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		ray->perp_dist = (ray->map_x - game->player.current_x + (1
					- ray->step_x) / 2.0) / ray->ray_dir_x;
	}
	else
	{
		ray->perp_dist = (ray->map_y - game->player.current_y + (1
					- ray->step_y) / 2.0) / ray->ray_dir_y;
	}
	if (ray->perp_dist < 0.0001)
	{
		ray->perp_dist = 0.0001;
	}
}

/*
 * Computes the height and vertical draw range of the wall slice on screen
 * based on the perpendicular wall distance, clamping to window bounds.
 */
void	calc_wall_slice(t_game *game, t_ray *ray, t_slice *s)
{
	s->line_h = (int)((double)game->window_height / ray->perp_dist);
	s->draw_start = -s->line_h / 2 + game->window_height / 2;
	s->draw_end = s->line_h / 2 + game->window_height / 2;
	if (s->draw_start < 0)
	{
		s->draw_start = 0;
	}
	if (s->draw_end >= game->window_height)
	{
		s->draw_end = game->window_height - 1;
	}
}
