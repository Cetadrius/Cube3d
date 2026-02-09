/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_structs_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:12:12 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Initializes the parsing flags structure by resetting all element counters
 * and the player count to zero.
 */
void	init_flags_struct(t_flags *flags)
{
	flags->no_count = 0;
	flags->so_count = 0;
	flags->we_count = 0;
	flags->ea_count = 0;
	flags->f_count = 0;
	flags->c_count = 0;
	flags->elements_count = 0;
	flags->player_count = 0;
}

/*
 * Initializes an image structure by resetting all MLX image pointers,
 * metadata fields, and dimensions to zero or NULL.
 */
void	init_img_struct(t_img *img)
{
	img->img = NULL;
	img->addr = NULL;
	img->bpp = 0;
	img->line_len = 0;
	img->endian = 0;
	img->width = 0;
	img->height = 0;
}

/*
 * Initializes the drawer helper structure by resetting its position and
 * size fields to zero.
 */
void	init_draw_struct(t_drawer *draw)
{
	draw->x = 0;
	draw->y = 0;
	draw->height = 0;
	draw->width = 0;
}
