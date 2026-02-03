/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphic_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alane.a <alane.a@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 16:34:44 by nadeluge          #+#    #+#             */
/*   Updated: 2026/02/03 15:25:39 by alane.a          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	dda(t_cub *cub, t_vector start, t_vector end, int color)
{
	t_vector	diff;
	t_vector	incr;
	int			j;
	double		len;

	j = 0;
	diff.x = end.x - start.x;
	diff.y = end.y - start.y;
	if (fabs(diff.x) >= fabs(diff.y))
		len = fabs(diff.x);
	else
		len = fabs(diff.y);
	incr.x = diff.x / len;
	incr.y = diff.y / len;
	for (j = 0; j <= (int)len; j++)
	{
		img_pix_put(cub, (int)round(start.x), (int)round(start.y), color);
		start.x += incr.x;
		start.y += incr.y;
	}

}
