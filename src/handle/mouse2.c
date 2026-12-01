/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 14:56:16 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/01 17:43:12 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	zoom_mouse(t_data *data, t_ren *r, int key)
{
	double	factor;

	factor = FACTOR;
	if (key == M_SCROLL_DOWN)
		factor = -factor;
	r->offset_x = r->mouse.x - (r->mouse.x - r->offset_x)
		* ((r->scale * exp(factor)) / r->scale);
	r->offset_y = r->mouse.y - (r->mouse.y - r->offset_y)
		* ((r->scale * exp(factor)) / r->scale);
	r->scale *= exp(factor);
	render(data);
}

void	mouse_touch_objs_data(t_data *data, int key)
{
	void	**objs;
	double	factor;

	factor = FACTOR;
	if (key == M_SCROLL_DOWN)
		factor = -factor;
	objs = (void **)data->objs;
	if (((t_plane *)objs[data->ren->s_index])->type == OBJ_SPHERE
		&& !data->ren->stor.height && !data->ren->stor.diameter)
		((t_sphere *)objs[data->ren->s_index])->radius *= exp(factor);
	else if (((t_plane *)objs[data->ren->s_index])->type == OBJ_CYLINDER)
	{
		if (!data->ren->stor.radius && !data->ren->stor.diameter)
			((t_cylinder *)objs[data->ren->s_index])->height *= exp(factor);
		else if (!data->ren->stor.radius && !data->ren->stor.height)
			((t_cylinder *)objs[data->ren->s_index])->diameter *= exp(factor);
	}
	render(data);
}

void	drag_cursor(t_data *data)
{
	if ((data->ren->mouse.prev_x == data->ren->mouse.x)
		&& (data->ren->mouse.prev_y == data->ren->mouse.y))
		return ;
	data->ren->offset_x += (data->ren->mouse.prev_x - data->ren->mouse.x);
	data->ren->offset_y += (data->ren->mouse.prev_y - data->ren->mouse.y);
	data->ren->mouse.prev_x = data->ren->mouse.x;
	data->ren->mouse.prev_y = data->ren->mouse.y;
	// printf(ORANGE"===============cursor================"RESET"\n");
	// printf(ORANGE"x = %d"RESET"\n", data->ren->mouse.x);
	// printf(ORANGE"y = %d"RESET"\n", data->ren->mouse.x);
	render(data);
}

static void	gamma_rotate(t_data *data, double tmp_y)
{
	data->ren->gamma -= (tmp_y * 0.0025);
	data->ren->mouse.prev_x = data->ren->mouse.x;
	data->ren->mouse.prev_y = data->ren->mouse.y;
	if (data->ren->gamma > (2 * M_PI) || data->ren->gamma < -(2 * M_PI))
		data->ren->gamma = 0.0;
}

void	middle_rotate(t_data *data)
{
	double	tmp_x;
	double	tmp_y;

	if ((data->ren->mouse.prev_x == data->ren->mouse.x)
		&& (data->ren->mouse.prev_y == data->ren->mouse.y))
			return ;
	tmp_y = (data->ren->mouse.prev_y - data->ren->mouse.y);
	if (data->ren->mouse.r_click)
		gamma_rotate(data, tmp_y);
	else
	{
		tmp_x = (data->ren->mouse.prev_x - data->ren->mouse.x);
		data->ren->alpha += (tmp_x * 0.0025);
		data->ren->beta -= (tmp_y * 0.0025);
		data->ren->mouse.prev_x = data->ren->mouse.x;
		data->ren->mouse.prev_y = data->ren->mouse.y;
		if (data->ren->alpha > (2 * M_PI) || data->ren->alpha < -(2 * M_PI))
			data->ren->alpha = 0.0;
		if (data->ren->beta > (2 * M_PI) || data->ren->beta < -(2 * M_PI))
			data->ren->beta = 0.0;
	}
	// printf(ORANGE"===============rotate================"RESET"\n");
	// printf(ORANGE"alpha = %f"RESET"\n", data->ren->alpha);
	// printf(ORANGE"beta = %f"RESET"\n", data->ren->beta);
	// printf(ORANGE"gamma = %f"RESET"\n", data->ren->gamma);
	// if (update_camera(data))
	render(data);
}
