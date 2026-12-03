/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 16:58:45 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/02 17:56:06 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	fov(t_data *data, int key)
{
	double	factor;

	factor = exp(FACTOR);
	if (key == K_MINUS || key == K_KP_MINUS)
		factor = 1.0 / factor;
	if (factor < 0.15)
		factor = 0.15;
	data->camera.fov *= factor;
	if (data->camera.fov > 175)
		data->camera.fov = 175;
	if (data->camera.fov < 1)
		data->camera.fov = 1;
	render(data);
}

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
	data->ren->scale = 1;
	data->ren->z_scale = 1;
	data->camera.fov = data->camera.cop_fov;
	render(data);
}
