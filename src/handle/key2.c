/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:44:18 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/07 17:52:10 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	key_touch_objs_data(t_data *data, int key)
{
	void	**objs;
	double	add;

	add = ADD;
	if (key == K_MINUS || key == K_KP_MINUS)
		add = -add;
	objs = (void **)data->objs;
	if (((t_plane *)objs[data->ren->s_index])->type == OBJ_SPHERE
		&& !data->ren->stor.height && !data->ren->stor.diameter)
		((t_sphere *)objs[data->ren->s_index])->radius += add;
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_CYLINDER)
	{
		if (!data->ren->stor.radius && !data->ren->stor.diameter)
			((t_cylinder *)objs[data->ren->s_index])->height += add;
		else if (!data->ren->stor.radius && !data->ren->stor.height)
			((t_cylinder *)objs[data->ren->s_index])->diameter += add;
	}
	render(data);
}

void	reset_sim(t_data *data)
{
	data->ren->offset_x = 0;
	data->ren->offset_y = 0;
	data->ren->alpha = DEFAULT_ALPHA;
	data->ren->beta = DEFAULT_BETA;
	data->ren->gamma = DEFAULT_GAMMA;
	data->camera.fov = data->camera.cop_fov;
	data->ren->s_index = 0;
	data->ren->p_index = 0;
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
