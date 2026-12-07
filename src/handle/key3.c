/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 16:58:45 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/07 17:52:56 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	select_data(t_data *data, int key)
{
	void	**objs;

	objs = (void **)data->objs;
	if (((t_plane *)objs[data->ren->s_index])->type == OBJ_SPHERE
		&& key == K_KP_1 && !data->ren->stor.height
		&& !data->ren->stor.diameter)
		data->ren->stor.radius = !data->ren->stor.radius;
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_CYLINDER)
	{
		if (key == K_KP_1 && !data->ren->stor.radius
			&& !data->ren->stor.height)
			data->ren->stor.diameter = !data->ren->stor.diameter;
		else if (key == K_KP_2 && !data->ren->stor.radius
			&& !data->ren->stor.diameter)
			data->ren->stor.height = !data->ren->stor.height;
	}
}

void	zoom(t_data *data, int key)
{
	if (key == K_KP_PLUS || key == M_SCROLL_UP)
		data->camera.fov -= 1;
	else
		data->camera.fov += 1;
	if (data->camera.fov > 175)
		data->camera.fov = 175;
	if (data->camera.fov < 1)
		data->camera.fov = 1;
	render(data);
}

static void	arrow_in_control(t_data *data, int key)
{
	t_vector	*vec;

	if (data->ren->stor.param)
	{
		if (data->ren->p_index == 0)
			return ;
		else if (data->ren->p_index == 1)
			vec = &data->lights.coordinate;
		else
			vec = &data->camera.coordinate;
	}
	else
		vec = &((t_plane *)((void **)data->objs)[data->ren->s_index])->coordinate;
	if (key == K_RIGHT)
		vec->x += 1;
	else if (key == K_LEFT)
		vec->x -= 1;
	else if (key == K_UP)
		vec->y += 1;
	else if (key == K_DOWN)
		vec->y -= 1;
	else if (key == K_KP_MULTIPLY)
		vec->z += 1;
	else if (key == K_KP_DIVIDE)
		vec->z -= 1;
}

void	arrow_move(t_data *data, int key)
{
	if (data->ren->stor.ctrl)
		arrow_in_control(data, key);
	else
	{
		if (key == K_RIGHT)
			data->ren->offset_x += SPACE;
		else if (key == K_LEFT)
			data->ren->offset_x -= SPACE;
		else if (key == K_UP)
			data->ren->offset_y -= SPACE;
		else if (key == K_DOWN)
			data->ren->offset_y += SPACE;
	}
	render(data);
}
