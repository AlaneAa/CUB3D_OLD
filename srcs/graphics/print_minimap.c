/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_minimap.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nadeluge <nadeluge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 14:24:43 by aamphima          #+#    #+#             */
/*   Updated: 2026/01/23 15:10:26 by nadeluge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int get_map_scale(t_cub *cub, int map_width, int map_height)
{
	int scale_x;
	int scale_y;

	map_width++;
	scale_x = ((cub->graphic.w_width - 2 * cub->graphic.minimap.offset_x) / map_width);
	scale_y = ((cub->graphic.w_height - 2 * cub->graphic.minimap.offset_y) / map_height);
	if (scale_x < scale_y)
		return (scale_x);
	return (scale_y);
}

void	put_square(t_cub *cub, int x, int y, int color)
{
	int	px;
	int	py;
	int screen_x;
	int screen_y;
	int scale;

	scale = cub->graphic.minimap.scale;
	screen_x = cub->graphic.minimap.offset_x + (x * scale);
	screen_y = cub->graphic.minimap.offset_y + (y * scale);
	// 1 pr laisser une ligne noire entre les cubes.
	py = 0;
	while (py < scale)
	{
		px = 0;
		while (px < scale)
		{
			img_pix_put(cub, px + screen_x, py + screen_y, color);
			px++;
		}
		py++;
	}
}

void    draw_circle(t_cub *cub, float x, float y, int radius, int color)
{
	int px;
	int py;
	int screen_x;
	int screen_y;
	int scale;
	int center_x;
	int center_y;

	scale = cub->graphic.minimap.scale;
	screen_x = cub->graphic.minimap.offset_x + (x * scale);
	screen_y = cub->graphic.minimap.offset_y + (y * scale);

	// Centre du carré -> /2
	center_x = screen_x + scale / 2;
	center_y = screen_y + scale / 2;

	py = -radius;
	while (py <= radius)
	{
		px = -radius;
		while (px <= radius)
		{
			// Équation du cercle : x² + y² <= r²
			if (px * px + py * py <= radius * radius)
				img_pix_put(cub, center_x + px, center_y + py, color);
			px++;
		}
		py++;
	}
}

void	display_player(t_cub * cub)
{

	draw_circle(cub, cub->player.pos.x - 0.5, cub->player.pos.y - 0.5, 5, 0xFF000);
}

void	display_plane(t_cub *cub)
{
	t_vector	plane_start;
	t_vector	plane_end;
	t_vector	start_pixel;
	t_vector	end_pixel;
	int scale = cub->graphic.minimap.scale;
	int offset_x = cub->graphic.minimap.offset_x;
	int offset_y = cub->graphic.minimap.offset_y;

	cub->player.pos.x -= 0.5;
	cub->player.pos.y -= 0.5;
	plane_start.x = cub->player.pos.x + cub->player.dir.x - cub->player.plane.x;
	plane_start.y = cub->player.pos.y + cub->player.dir.y - cub->player.plane.y;

	plane_end.x = cub->player.pos.x + cub->player.dir.x + cub->player.plane.x;
	plane_end.y = cub->player.pos.y + cub->player.dir.y + cub->player.plane.y;

	start_pixel.x = offset_x + cub->player.pos.x	* scale + scale / 2;
	start_pixel.y = offset_y + cub->player.pos.y * scale + scale / 2;

	end_pixel.x = offset_x + plane_start.x * scale + scale / 2;
	end_pixel.y = offset_y + plane_start.y * scale + scale / 2;
	dda(cub, start_pixel, end_pixel, 0x00FF0);

	end_pixel.x = offset_x + plane_end.x * scale + scale / 2;
	end_pixel.y = offset_y + plane_end.y * scale + scale / 2;
	dda(cub, start_pixel, end_pixel, 0x00FF0);

	cub->player.pos.x += 0.5;
	cub->player.pos.y += 0.5;
}

void	get_graphic_stuff(t_cub *cub)
{
	//On calcule tout avant car sinon le scale retrecit (relation circulaire avec offset)
	cub->graphic.minimap.scale = get_map_scale(cub, get_max_width(&cub->map), cub->map.height) / 5;
	// #ifdef DEBUG
	// printf("scale = %d\n", cub->graphic.minimap.scale);
	// #endif
	// cub->graphic.minimap.offset_x = (cub->graphic.w_width - (get_max_width(&cub->map) * cub->graphic.minimap.scale)) / 2;
	// cub->graphic.minimap.offset_y = (cub->graphic.w_height - (cub->map.height * cub->graphic.minimap.scale)) / 2;
	cub->graphic.minimap.offset_x = 0;
	cub->graphic.minimap.offset_y = 0;
}

int	display_minimap(void *param)
{
	int i;
	int	j;
	int color;

	t_cub *cub = (t_cub *)param;
	i = 0;
	get_graphic_stuff(cub);
	// ft_bzero(cub->img.addr, cub->img.line_len * cub->graphic.w_height);
	while (cub->map.map[i])
	{
		j = 0;
		while (cub->map.map[i][j])
		{
			if (cub->map.map[i][j] == '1')
				color = 0xFFFFFF;
			else
				color = 0x808080;
			put_square(cub, j, i, color);
				j++;
		}
		i++;
	}
	display_player(cub);
	display_plane(cub);
	// mlx_put_image_to_window(cub->mlx, cub->win, cub->img.mlx_img, 0, 0);
	return 0;
}
