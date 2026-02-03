/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_parse_map.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nadeluge <nadeluge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 15:46:05 by nadeluge          #+#    #+#             */
/*   Updated: 2026/01/12 11:15:02 by nadeluge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	print_line(int max)
{
	int	i;

	i = 0;
	printf(" ");
	while (i++ < max)
		printf("_");
	printf("\n");
}

int get_max_width(t_map *map)
{
	int i;
	int max_width;

	i = 0;
	max_width = ft_strlen(map->map[i]);
	// printf("max_width = %d\n", max_width);
	while (map->map[i])
	{
		if (map->width[i] > max_width)
			max_width = map->width[i];
		i++;
	}
	// printf("height = %d\n", map->height);
	// printf("i = %d\n", i );
	// printf("max_width = %d\n", max_width);
	// exit_error("");
	return (max_width);
}

void	print_map(t_map *map, int x, int y)
{
	int	i;
	int	j;
	int max_width = get_max_width(map);

	i = 0;
	j = 0;
	while (map->map[i])
	{
		j = 0;
		print_line(max_width * 7);
		while (map->map[i][j])
		{
			if (map->map[i][j] == 'N')
				printf(GREEN);
			else if (i == y && j == x)
				printf(RED);
			if (j == 0)
				printf("|  %c  |", map->map[i][j]);
			else
				printf("  %c  |", map->map[i][j]);
			j++;
			printf(RESET);
		}
		while (j <= max_width)
		{
			printf("     |");
			j++;
		}
		printf("\n");
		i++;
	}
	print_line(max_width * 7);

}
