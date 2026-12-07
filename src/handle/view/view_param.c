/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_param.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:37:08 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/07 17:54:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	view_amblight(t_data *data, uint32_t w, uint32_t h)
{
	t_control	*control;

	control = &data->ren->control;
	put_info(data, "ambient light : ", w, h);
	control->d_value = data->ambient.brightness;
	pam_view_double_value(data, "B : Brightness :", w, h);
	pam_view_color(data, data->ambient.color, w, h);
}

void	view_light(t_data *data, uint32_t w, uint32_t h)
{
	t_control	*control;

	control = &data->ren->control;
	put_info(data, "lights : ", w, h);
	control->d_value = data->lights.brightness;
	pam_view_double_value(data, "B : Brightness :", w, h);
	pam_view_color(data, data->lights.color, w, h);
	pam_view_coordinate(data, data->lights.coordinate, w, h);
}

void	view_cam(t_data *data, uint32_t w, uint32_t h)
{
	t_vector	vec;

	vec.x = data->camera.coordinate.x + data->ren->offset_x;
	vec.y = data->camera.coordinate.y + data->ren->offset_x;
	vec.x = data->camera.coordinate.z;
	put_info(data, "Camera : ", w, h);
	pam_view_normal(data, data->camera.orient, w, h);
	pam_view_coordinate(data, vec, w, h);
}
