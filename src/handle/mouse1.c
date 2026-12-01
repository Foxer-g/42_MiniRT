/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 13:47:02 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/01 17:42:06 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	z_scale_mouse(t_data *data, int key)
{
	double	factor;

	factor = FACTOR;
	if (key == M_SCROLL_DOWN)
		factor = -factor;
	data->ren->z_scale *= exp(factor);
	if (data->ren->z_scale <= Z_MIN)
		data->ren->z_scale = Z_MIN;
	if (data->ren->z_scale >= Z_MAX)
		data->ren->z_scale = Z_MAX;
	render(data);
}

void	motion_manage(void *param)
{
	t_data	*data;

	data = (t_data *)param;
	mlx_mouse_get_pos(data->mlx->mlx,
		&data->ren->mouse.x, &data->ren->mouse.y);
	if (!data->ren->stor.ctrl && data->ren->mouse.l_click)
		drag_cursor(data);
	else if (!data->ren->stor.ctrl && (data->ren->mouse.m_click
			|| data->ren->mouse.r_click))
		middle_rotate(data);
}

void	central_scroll(int key, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	mlx_mouse_get_pos(data->mlx->mlx, &data->ren->mouse.x, &data->ren->mouse.y);
	if ((key == M_SCROLL_DOWN || key == M_SCROLL_UP)
		&& !data->ren->stor.space && !data->ren->stor.ctrl)
		zoom_mouse(data, data->ren, key);
	else if ((key == M_SCROLL_DOWN || key == M_SCROLL_UP)
		&& data->ren->stor.space && !data->ren->stor.ctrl)
		z_scale_mouse(data, key);
	else if (data->ren->stor.ctrl && (data->ren->stor.radius
			|| data->ren->stor.height || data->ren->stor.diameter)
		&& (key == M_SCROLL_DOWN || key == M_SCROLL_UP))
		mouse_touch_objs_data(data, key);
	else if (data->ren->stor.ctrl
		&& (key == M_SCROLL_DOWN || key == M_SCROLL_UP))
		select_objs(data, key);
}

void	central_mouse_up(int key, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (key == M_LEFT && data->ren->mouse.l_click)
		data->ren->mouse.l_click = false;
	if (key == M_MIDDLE && data->ren->mouse.m_click)
		data->ren->mouse.m_click = false;
	if (key == M_RIGHT && data->ren->mouse.r_click)
		data->ren->mouse.r_click = false;
}

void	central_mouse(int key, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	mlx_mouse_get_pos(data->mlx->mlx, &data->ren->mouse.x, &data->ren->mouse.y);
	if (key == M_LEFT && !data->ren->mouse.l_click)
	{
		data->ren->mouse.l_click = true;
		data->ren->mouse.prev_x = data->ren->mouse.x;
		data->ren->mouse.prev_y = data->ren->mouse.y;
	}
	else if (key == M_MIDDLE && !data->ren->mouse.m_click)
	{
		data->ren->mouse.m_click = true;
		data->ren->mouse.prev_x = data->ren->mouse.x;
		data->ren->mouse.prev_y = data->ren->mouse.y;
	}
	else if (key == M_RIGHT && !data->ren->mouse.r_click)
	{
		data->ren->mouse.r_click = true;
		data->ren->mouse.prev_x = data->ren->mouse.x;
		data->ren->mouse.prev_y = data->ren->mouse.y;
	}
}
