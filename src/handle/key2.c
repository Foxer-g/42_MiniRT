/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:44:18 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/02 18:03:50 by ethutin-         ###   ########.fr       */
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

void	arrow_move(t_data *data, int key)
{
	if (data->ren->stor.ctrl)
		return ;
	else if (key == K_RIGHT || key == K_KP_6)
		data->ren->offset_x += SPACE;
	else if (key == K_LEFT || key == K_KP_4)
		data->ren->offset_x -= SPACE;
	else if (key == K_UP || key == K_KP_8)
		data->ren->offset_y -= SPACE;
	else if (key == K_DOWN || key == K_KP_5)
		data->ren->offset_y += SPACE;
	render(data);
}

void	z_scale(t_data *data, int key)
{
	double	factor;

	factor = FACTOR;
	if (key == K_KP_DIVIDE)
		factor = -factor;
	data->ren->z_scale *= exp(factor);
	if (data->ren->z_scale <= Z_MIN)
		data->ren->z_scale = Z_MIN;
	render(data);
}

void	rotate(t_data *data, int key)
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
	if (data->ren->alpha > (2 * M_PI) || data->ren->alpha < (-2 * M_PI))
		data->ren->alpha = 0.0;
	if (data->ren->beta > (2 * M_PI) || data->ren->beta < (-2 * M_PI))
		data->ren->beta = 0.0;
	if (data->ren->gamma > (2 * M_PI) || data->ren->gamma < (-2 * M_PI))
		data->ren->gamma = 0.0;
	// if (update_camera(data))
	render(data);
}

void	zoom(t_data *data, int key)
{
	double	factor;

	factor = FACTOR;
	if (key == K_MINUS || key == K_KP_MINUS)
		factor = -factor;
	data->ren->offset_x = (data->width / 2)
		- ((data->width / 2) - data->ren->offset_x) * exp(factor);
	data->ren->offset_y = (data->height / 2)
		- ((data->height / 2) - data->ren->offset_y) * exp(factor);
	data->ren->scale *= exp(factor);
	render(data);
}

// void	zoom(t_data *data, int key)
// {
// 	double	factor;

// 	factor = FACTOR;
// 	if (key == K_MINUS || key == K_KP_MINUS)
// 		factor = -factor;
// 	data->ren->offset_x = (data->width / 2)
// 		- ((data->width / 2) - data->ren->offset_x) * exp(factor);
// 	data->ren->offset_y = (data->height / 2)
// 		- ((data->height / 2) - data->ren->offset_y) * exp(factor);
// 	data->ren->scale *= exp(factor);
// 	render(data);
// }