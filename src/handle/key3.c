/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 16:58:45 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:43:45 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	arrow_in_control(t_data *data, int key)
{
	t_vector	*vec;

	vec = &((t_plane *)((void **)data->objs)[data->ren->s_index])->coordinate;
	if (data->ren->stor.param)
	{
		if (data->ren->p_index == 0)
			return ;
		else if (data->ren->p_index == 1)
			vec = &data->lights.coordinate;
		else
			vec = &data->camera.coordinate;
	}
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
			data->camera.coordinate.x += SPACE;
		else if (key == K_LEFT)
			data->camera.coordinate.x -= SPACE;
		else if (key == K_UP)
			data->camera.coordinate.y += SPACE;
		else if (key == K_DOWN)
			data->camera.coordinate.y -= SPACE;
		else if (key == K_KP_MULTIPLY)
			data->camera.coordinate.z += SPACE;
		else if (key == K_KP_DIVIDE)
			data->camera.coordinate.z -= SPACE;
	}
	render(data);
}

static void	rotate_in_control_extend(t_plane *obj, int key, double c, double s)
{
	double	tmp;

	if (key == K_W || key == K_S)
	{
		if (key == K_W)
			s = -s;
		tmp = obj->normal.x;
		obj->normal.x = tmp * c + obj->normal.z * s;
		obj->normal.z = -tmp * s + obj->normal.z * c;
	}
	else if (key == K_E || key == K_Q)
	{
		if (key == K_E)
			s = -s;
		tmp = obj->normal.x;
		obj->normal.x = tmp * c - obj->normal.y * s;
		obj->normal.y = tmp * s + obj->normal.y * c;
	}
}

static bool	rotate_in_control(t_data *data, int key)
{
	t_plane		*obj;
	double		tmp;
	double		c;
	double		s;

	obj = ((t_plane *)((void **)data->objs)[data->ren->s_index]);
	if (obj->type == OBJ_SPHERE)
		return (true);
	c = cos(2.0 * M_PI / 180.0);
	s = sin(2.0 * M_PI / 180.0);
	if (key == K_A || key == K_D)
	{
		if (key == K_A)
			s = -s;
		tmp = obj->normal.y;
		obj->normal.y = tmp * c - obj->normal.z * s;
		obj->normal.z = tmp * s + obj->normal.z * c;
	}
	else if (1)
		rotate_in_control_extend(obj, key, c, s);
	return (false);
}

void	rotate(t_data *data, int key)
{
	if (data->ren->stor.ctrl)
	{
		if (rotate_in_control(data, key))
			return ;
	}
	else
	{
		if (key == K_A)
			data->ren->beta -= 0.02;
		else if (key == K_D)
			data->ren->beta += 0.02;
		else if (key == K_S)
			data->ren->alpha -= 0.02;
		else if (key == K_W)
			data->ren->alpha += 0.02;
		else if (key == K_Q)
			data->ren->gamma -= 0.02;
		else if (key == K_E)
			data->ren->gamma += 0.02;
	}
	normalize_angles(data->ren);
	render(data);
}
