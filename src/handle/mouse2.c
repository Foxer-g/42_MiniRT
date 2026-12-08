/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 14:56:16 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/08 15:31:13 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	drag_cursor(t_data *data)
{
	if ((data->ren->mouse.prev_x == data->ren->mouse.x)
		&& (data->ren->mouse.prev_y == data->ren->mouse.y))
		return ;
	data->camera.coordinate.x
		+= ((data->ren->mouse.prev_x - data->ren->mouse.x) / 20);
	data->camera.coordinate.y
		-= ((data->ren->mouse.prev_y - data->ren->mouse.y) / 20);
	data->ren->mouse.prev_x = data->ren->mouse.x;
	data->ren->mouse.prev_y = data->ren->mouse.y;
	render(data);
}

static	void	mouse_touch_objs_data_extend(t_data *data, t_bool_storage *s,
	void **objs, double factor)
{
	if (((t_plane *)objs[data->ren->s_index])->type == OBJ_CYLINDER)
	{
		if (!s->radius && !s->diameter && !s->param && !s->brght && s->height)
			c_dim(exp(factor),
				&((t_cylinder *)objs[data->ren->s_index])->height, true);
		else if (!s->radius && !s->height && !s->param
			&& !s->brght && s->diameter)
			c_dim(exp(factor),
				&((t_cylinder *)objs[data->ren->s_index])->diameter, true);
	}
	return ;
}

void	mouse_touch_objs_data(t_data *data, int key)
{
	t_bool_storage	*s;
	void			**objs;
	double			factor;

	s = &data->ren->stor;
	factor = FACTOR;
	if (key == M_SCROLL_DOWN)
		factor = -factor;
	objs = (void **)data->objs;
	if (!s->radius && !s->height && !s->diameter && !s->param && s->brght)
		c_bri(data, factor);
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_SPHERE
		&& !s->height && !s->diameter && !s->param && !s->brght && s->radius)
		c_dim(exp(factor),
			&((t_sphere *)objs[data->ren->s_index])->radius, true);
	else if (1)
		mouse_touch_objs_data_extend(data, s, objs, factor);
	render(data);
}

void	middle_rotate(t_data *data)
{
	double	tmp_x;
	double	tmp_y;

	if ((data->ren->mouse.prev_x == data->ren->mouse.x)
		&& (data->ren->mouse.prev_y == data->ren->mouse.y))
		return ;
	tmp_x = (data->ren->mouse.prev_x - data->ren->mouse.x);
	tmp_y = (data->ren->mouse.prev_y - data->ren->mouse.y);
	if (data->ren->mouse.r_click)
		data->ren->gamma -= (tmp_x * 0.0025);
	else
	{
		data->ren->beta -= (tmp_x * 0.0025);
		data->ren->alpha += (tmp_y * 0.0025);
	}
	data->ren->mouse.prev_x = data->ren->mouse.x;
	data->ren->mouse.prev_y = data->ren->mouse.y;
	normalize_angles(data->ren);
	render(data);
}
