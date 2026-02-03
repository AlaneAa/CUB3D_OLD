/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alane.a <alane.a@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:09:38 by nadeluge          #+#    #+#             */
/*   Updated: 2026/02/03 15:26:00 by alane.a          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	rgb_to_int(t_rgb rgb)
{
	int color;

	color = rgb.r;
	color = (color << 8) + rgb.g;
	color = (color << 8) + rgb.b;

	return (color);
}
void	draw_ver_line(t_cub *cub, int x, t_wall *wall)
{
	int i = 0;
	int	floor;
	int ceiling;
	int color;
	int tex_y;
	double tex_pos;
	double step;

	floor = rgb_to_int(cub->graphic.floor);
	ceiling = rgb_to_int(cub->graphic.ceiling);
	// printf("floor = %d, ceiling = %d\n", floor, ceiling);

	while (i < wall->start)
	{
		img_pix_put(cub, x, i, ceiling);
		i++;
	}
	step = (double)wall->texture.height / wall->height;

	tex_pos = (wall->start - cub->graphic.w_height / 2 + wall->height / 2) * step;

	while (i < wall->end)
	{
		tex_y = (int)tex_pos;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= wall->texture.height)
			tex_y = wall->texture.height - 1;
		tex_pos += step;
		color = get_texture_color(&wall->texture, wall->tex_x, tex_y);
		img_pix_put(cub, x, i, color);
		i++;
	}
	while (i < cub->graphic.w_height)
	{
		img_pix_put(cub, x, i, floor);
		i++;
	}
}

void	get_next_dist(t_cub *cub, t_ray *ray)
{
	if (ray->dir.x < 0) //gauche
	{
		ray->map_step_x = -1;
		ray->next_dist.x = (cub->player.pos.x - ray->map_x) * ray->step.x;
	}
	else
	{
		ray->map_step_x = 1;
		//+1 pr aller jusqua la prochaine grille
		ray->next_dist.x = (ray->map_x + 1.0 - cub->player.pos.x) * ray->step.x;
	}
	if (ray->dir.y < 0)
	{
		ray->map_step_y = -1;
		ray->next_dist.y = (cub->player.pos.y - ray->map_y) * ray->step.y;
	}
	else
	{
		ray->map_step_y = 1;
		ray->next_dist.y = (ray->map_y + 1.0 - cub->player.pos.y) * ray->step.y;
	}
}

void	create_ray(t_cub *cub, t_ray *ray, int i)
{
		ray->point_x = 2.0 * i / (double)cub->graphic.w_width - 1.0;
		//calcul de la dir du rayon.
		ray->dir.x = cub->player.dir.x + cub->player.plane.x * ray->point_x;
		ray->dir.y = cub->player.dir.y + cub->player.plane.y * ray->point_x;
		ray->map_x = (int)cub->player.pos.x;
		ray->map_y = (int)cub->player.pos.y;
		if (ray->dir.x == 0)
			ray->step.x = INT_MAX;
		else
			ray->step.x = fabs(1.0 / ray->dir.x);
		if (ray->dir.y == 0)
			ray->step.y = INT_MAX;
		else
			ray->step.y = fabs(1.0 / ray->dir.y);
		get_next_dist(cub, ray);
}

//dda
void	go_to_wall(t_cub *cub, t_ray *ray)
{
	int	hit = 0;

	while (hit == 0)
	{
		//jump to the next square, x or y direction
		if (ray->next_dist.x < ray->next_dist.y)
		{
			ray->next_dist.x += ray->step.x;
			ray->map_x += ray->map_step_x;
			ray->side = HORIZONTAL;
		}
		else
		{	ray->next_dist.y += ray->step.y;
			ray->map_y += ray->map_step_y;
			ray->side = VERTICAL;
		}
		if (ray->map_y < 0 || ray->map_y >= cub->map.height)
		{
			hit = 1;
			break;
		}
		if (ray->map_x < 0 || ray->map_x >= cub->map.width[ray->map_y])
		{
			hit = 1;
			break;
		}
		if (cub->map.map[ray->map_y][ray->map_x] == '1')
			hit = 1;
	}
}

void	get_wall(t_cub *cub, t_ray *ray, t_wall *wall)
{
	double  	wall_x = 0;

	//on a avancer de 1 de trop, donc on enleve le bon step selon le side.
	if (ray->side == HORIZONTAL)
	{
		if (ray->dir.x > 0)
			wall->texture = cub->graphic.ea_tex;
		else
			wall->texture = cub->graphic.we_tex;
		wall->dist = ray->next_dist.x - ray->step.x;
		wall_x = cub->player.pos.y + (wall->dist * ray->dir.y);
	}
	else if (ray->side == VERTICAL)
	{
		if (ray->dir.y > 0)
			wall->texture = cub->graphic.so_tex;
		else
			wall->texture = cub->graphic.no_tex;
		wall->dist = ray->next_dist.y - ray->step.y;
		wall_x = cub->player.pos.x + (wall->dist * ray->dir.x);
	}

	//on prend la decimale de wall_x pr avoir le pourcentage de text...
	wall_x -= floor(wall_x);
	//.. selon la largeur
	wall->tex_x = (int)(wall_x * (double)wall->texture.width);

	if (wall->tex_x < 0)
		wall->tex_x = 0;
	if (wall->tex_x >= wall->texture.width)
		wall->tex_x = wall->texture.width - 1;

	wall->height = (int)(cub->graphic.w_height / wall->dist);
	wall->start = (wall->height * -1) / 2 + cub->graphic.w_height / 2;
	if (wall->start < 0)
		wall->start = 0;
	wall->end = wall->height / 2 + cub->graphic.w_height / 2;
	if (wall->end >= cub->graphic.w_height)
		wall->end = cub->graphic.w_height - 1;

}

int raycasting(void *param)
{
	t_cub		*cub;
	t_ray		ray;
	t_wall		wall;

	cub = param;
	//loop through every pixel
	ft_bzero(cub->img.addr, cub->img.line_len * cub->graphic.w_height);
	for (int i = 0; i < cub->graphic.w_width; i++)
	{
		create_ray(cub, &ray, i);
		go_to_wall(cub, &ray);
		get_wall(cub, &ray, &wall);
		draw_ver_line(cub, i, &wall);
	}
	display_minimap(cub);
	mlx_put_image_to_window(cub->mlx, cub->win, cub->img.mlx_img, 0, 0);
	return (0);
}
