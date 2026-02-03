/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_hook.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nadeluge <nadeluge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 15:50:17 by nadeluge          #+#    #+#             */
/*   Updated: 2026/01/27 20:07:12 by nadeluge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	handle_close(t_cub *cub)
{
	clean_exit(cub);
	return (0);
}

/*la dir depend de la direction dans laquelle le joueur est ?
si player_dir = S et que je vais a droite -> je "vais a gauche " ?
*/
void	move_camera(t_cub *cub, int dir)
{
	float old_plane_x;
	float old_plane_y;
	float old_dir_x;
	float old_dir_y;
	float angle;

	angle = ROTSPEED;
	if (dir == LEFT)
		angle *= -1;
	old_dir_x = cub->player.dir.x;
	old_dir_y = cub->player.dir.y;
	old_plane_x = cub->player.plane.x;
	old_plane_y = cub->player.plane.y;
	cub->player.plane.x = old_plane_x * cos(angle) - old_plane_y * sin(angle);
	cub->player.plane.y = old_plane_x * sin(angle) + old_plane_y * cos(angle);
	//to learn.
	cub->player.dir.x = old_dir_x * cos(angle) - old_dir_y * sin(angle);
	cub->player.dir.y = old_dir_x * sin(angle) + old_dir_y * cos(angle);

	#ifdef DEBUG
	printf(YELLOW"plane x = %f, plane y = %f\n"RESET, cub->player.plane.x, cub->player.plane.y);
	#endif
}

int		is_wall(char **map, int x, int y)
{
	if (map[y][x] == '1')
		return (1);
	return (0);
}
int		can_move(t_cub *cub, double x, double y)
{
	if (cub->map.map[(int)(y + COLLAPSE)][(int)(x + COLLAPSE)] == '1')
		return (0);  // Collision
	if (cub->map.map[(int)(y + COLLAPSE)][(int)(x - COLLAPSE)] == '1')
		return (0);
	if (cub->map.map[(int)(y - COLLAPSE)][(int)(x + COLLAPSE)] == '1')
		return (0);
	if (cub->map.map[(int)(y - COLLAPSE)][(int)(x - COLLAPSE)] == '1')
		return (0);
	return (1);  // Peut bouger
}
void	 move_player(t_cub *cub, int dir)
{
	double	new_x;
	double	new_y;

	#ifdef DEBUG
	printf(RED"\n\nplayer x = %f, player y = %f", cub->player.pos.x, cub->player.pos.y);
	printf("in map index -> x = %d, y = %d\n\n"RESET, (int)cub->player.pos.x, (int)cub->player.pos.y);
	printf(YELLOW"plane x = %f, plane y = %f\n"RESET, cub->player.plane.x, cub->player.plane.y);
	#endif

	new_x = cub->player.pos.x;
	new_y = cub->player.pos.y;
	if (dir == W) //up
	{
		new_x += MOVESPEED * cub->player.dir.x;
		new_y += MOVESPEED * cub->player.dir.y;
	}
	else if (dir == S) //dowmn
	{
		new_x -= MOVESPEED * cub->player.dir.x;
		new_y -= MOVESPEED * cub->player.dir.y;
	}
	else if (dir == D) //right
	{
		new_x -= MOVESPEED * cub->player.dir.y;
		new_y += MOVESPEED * cub->player.dir.x;
	}
	else if (dir == A) //left
	{
		new_x += MOVESPEED * cub->player.dir.y;
		new_y -= MOVESPEED * cub->player.dir.x;
	}
	if (can_move(cub, cub->player.pos.x, new_y))
		cub->player.pos.y = new_y;
	if (can_move(cub, new_x, cub->player.pos.y))
		cub->player.pos.x = new_x;
}

int handle_keypress(int keycode, t_cub *cub)
{
	printf("key: %d\n", keycode);
	if (keycode == 53 || keycode == 65307)
		handle_close(cub);
	else if (keycode == LEFT)
		move_camera(cub, LEFT);
	else if (keycode == RIGHT)
		move_camera(cub, RIGHT);
	else if (keycode == W || keycode == A || keycode == S || keycode == D)
		move_player(cub, keycode);
	return (0);
}

int	close_win(void *param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	mlx_loop_end(cub->mlx);
	return (0);
}
