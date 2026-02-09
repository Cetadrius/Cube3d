/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map_file.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 22:44:18 by tdaniel-          #+#    #+#             */
/*   Updated: 2026/02/09 08:15:28 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
 * Reads the entire map file into a NULL-terminated array of strings.
 * Counts the number of lines, allocates the array, fills it using GNL,
 * and exits on empty file or returns NULL on allocation/read failure.
 */
char	**read_all_lines(t_game *game, char *map_name)
{
	char	**lines;
	int		count;

	count = count_lines(map_name);
	if (count == 0)
	{
		ft_putstr_fd("Error\nEmpty file\n", 2);
		quit_game(game, ERROR);
	}
	lines = malloc(sizeof(char *) * (count + 1));
	if (lines == NULL)
		return (NULL);
	if (fill_lines(map_name, lines) == false)
	{
		free(lines);
		return (NULL);
	}
	return (lines);
}

/*
 * Counts the number of lines in the given file using get_next_line.
 * Returns the total number of lines, or 0 if the file cannot be opened.
 */
int	count_lines(char *map_name)
{
	int		fd;
	int		count;
	char	*line;

	fd = open(map_name, O_RDONLY);
	if (fd < 0)
		return (0);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

/*
 * Fills a pre-allocated array with all lines from the given file using
 * get_next_line and NULL-terminates the array. Returns false on open failure.
 */
bool	fill_lines(char *map_name, char **lines)
{
	int		fd;
	int		i;
	char	*line;

	fd = open(map_name, O_RDONLY);
	if (fd < 0)
		return (false);
	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		lines[i] = line;
		i++;
		line = get_next_line(fd);
	}
	lines[i] = NULL;
	close(fd);
	return (true);
}
