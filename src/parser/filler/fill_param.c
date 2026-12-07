/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_param.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 15:24:14 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/05 14:52:09 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	fill_ambient_lighting(t_data *data, t_parse *p, char **obj)
{
	if (p->al)
		err_gen_rt(p, ERR_ALREADY_USE, __func__, NULL);
	else if (nb_arg(obj) != 3)
		err_gen_rt(p, RT_INVALID_DATA, __func__, NULL);
	else if (valid_ratio(data, obj[1], TEST_RATIO))
		return ;
	else if (valid_color(data, &data->ambient.color, obj[2]))
		return ;
	p->al = true;
}

void	fill_camera(t_data *data, t_parse *p, char **obj)
{
	data->cam_pos_one = (t_vector){0};
	if (p->c)
		err_gen_rt(p, ERR_ALREADY_USE, __func__, NULL);
	else if (nb_arg(obj) != 4)
		err_gen_rt(p, RT_INVALID_DATA, __func__, NULL);
	else if (valid_vector(data, &data->cam_pos_one, obj[1], TEST_DEFAULT))
		return ;
	else if (valid_vector(data, &data->camera.orient, obj[2], TEST_NORMALIZE))
		return ;
	else if (valid_fov(data, obj[3]))
		return ;
	data->camera.coordinate = (t_vector){0};
	data->camera.up_vector = (t_vector){0, 1, 0};
	data->initial_camera = data->camera;
	data->camera.cop_fov = data->camera.fov;
	p->c = true;
}

void	fill_light(t_data *data, t_parse *p, char **obj)
{
	if (p->l)
	{
		err_gen_rt(p, ERR_ALREADY_USE, __func__, NULL);
		return ;
	}
	if (nb_arg(obj) != 4)
	{
		err_gen_rt(p, RT_INVALID_DATA, __func__, NULL);
		return ;
	}
	else if (valid_vector(data, &data->lights.coordinate, obj[1], TEST_DEFAULT))
		return ;
	else if (valid_brightness(data, obj[2], TEST_RATIO))
		return ;
	else if (valid_color(data, &data->lights.color, obj[3]))
		return ;
	p->l = true;
}
