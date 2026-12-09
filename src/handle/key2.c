/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:44:18 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	key_touch_objs_data(t_data *data, int key)
{
	t_bool_storage	*s;
	void			**objs;
	double			add;

	s = &data->ren->stor;
	add = ADD;
	if (key == K_MINUS || key == K_KP_MINUS)
		add = -add;
	objs = (void **)data->objs;
	if (!s->radius && !s->height && !s->diameter && !s->param && s->brght)
		c_bri(data, add);
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_SPHERE
		&& !s->height && !s->diameter && !s->param && !s->brght && s->radius)
		c_dim(add, &((t_sphere *)objs[data->ren->s_index])->radius, 0);
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_CYLINDER)
	{
		if (!s->radius && !s->diameter && !s->param && !s->brght && s->height)
			c_dim(add, &((t_cylinder *)objs[data->ren->s_index])->height, 0);
		else if (!s->radius && !s->height && !s->param
			&& !s->brght && s->diameter)
			c_dim(add, &((t_cylinder *)objs[data->ren->s_index])->diameter, 0);
	}
	render(data);
}

void	select_data(t_data *data, int key)
{
	t_bool_storage	*s;
	void			**objs;

	s = &data->ren->stor;
	objs = (void **)data->objs;
	if (key == K_P && !s->radius && !s->height && !s->diameter && !s->brght)
		s->param = !s->param;
	else if (key == K_B && !s->radius && !s->height
		&& !s->diameter && !s->param)
		s->brght = !s->brght;
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_SPHERE
		&& key == K_KP_1 && !s->height && !s->diameter && !s->brght
		&& !s->param)
		s->radius = !s->radius;
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_CYLINDER)
	{
		if (key == K_KP_1 && !s->radius && !s->height && !s->brght && !s->param)
			s->diameter = !s->diameter;
		else if (key == K_KP_2 && !s->radius && !s->diameter
			&& !s->brght && !s->param)
			s->height = !s->height;
	}
}

void	reset_sim(t_data *data)
{
	data->ren->alpha = DEFAULT_ALPHA;
	data->ren->beta = DEFAULT_BETA;
	data->ren->gamma = DEFAULT_GAMMA;
	data->camera.fov = data->camera.cop_fov;
	data->camera.coordinate = data->initial_camera.coordinate;
	data->ren->s_index = 0;
	data->ren->p_index = 0;
	render(data);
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
