/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alane.a <alane.a@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 21:52:10 by nadeluge          #+#    #+#             */
/*   Updated: 2026/02/03 15:23:42 by alane.a          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	parse_exit(t_cub *cub, char *line, char **split, char *msg)
{
	free_double_char(split);
	read_all_file(cub);
	free_cub(cub);
	free(line);
	exit_error(msg);
}

void	clean_parse_exit(t_cub *cub, char *line, char **split, char *msg)
{
	int	i;

	i = 0;
	if (line)
		free(line);
	if (split)
	{
		while (split[i])
			free(split[i++]);
		free(split);
	}
	read_all_file(cub);
	printf("%s\n", msg);
	clean_exit(cub);
}
