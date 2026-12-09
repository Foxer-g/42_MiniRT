/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_param_data.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:23:25 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	pam_view_coordinate(t_data *data, t_vector vec,
		uint32_t w, uint32_t h)
{
	t_control	*c;
	uint32_t	h_value;
	char		*tmp[3];

	c = &data->ren->control;
	tmp[0] = ft_dtoa(vec.x);
	tmp[1] = ft_dtoa(vec.y);
	tmp[2] = ft_dtoa(vec.z);
	if (!tmp[0] || !tmp[1] || !tmp[2])
	{
		free_size_arr(tmp, 3);
		data_malloc_error(data, ERR_MALOC, __func__);
	}
	if (data->ren->p_index == 2)
		put_info(data, "Coordinate :", w, h + (++c->level * h));
	else
		put_info(data, "P : Coordinate :", w, h + (++c->level * h));
	h_value = h + (++c->level * h);
	put_info(data, tmp[0], w, h_value);
	put_info(data, tmp[1], w + (1.5 * c->sp), h_value);
	put_info(data, tmp[2], w + (3 * c->sp), h_value);
	free_size_arr(tmp, 3);
}

void	pam_view_double_value(t_data *data, char *msg, uint32_t w, uint32_t h)
{
	t_control	*c;
	char		*tmp;
	uint32_t	h_value;

	c = &data->ren->control;
	tmp = ft_dtoa(data->ren->control.d_value);
	if (!tmp)
		data_malloc_error(data, ERR_MALOC, __func__);
	h_value = h + (++c->level * h);
	put_info(data, msg, w, h_value);
	put_info(data, tmp, w + (2 * c->sp), h_value);
	free(tmp);
}

void	pam_view_color(t_data *data, mlx_color color, uint32_t w, uint32_t h)
{
	t_control	*c;
	char		*tmp[3];
	uint32_t	h_color;

	c = &data->ren->control;
	tmp[0] = ft_itoa(color.r);
	tmp[1] = ft_itoa(color.g);
	tmp[2] = ft_itoa(color.b);
	if (!tmp[0] || !tmp[1] || !tmp[2])
	{
		free_size_arr(tmp, 3);
		data_malloc_error(data, ERR_MALOC, __func__);
	}
	put_info(data, "Color RGB :", w, h + (++c->level * h));
	h_color = h + (++c->level * h);
	put_info(data, tmp[0], w, h_color);
	put_info(data, tmp[1], w + c->sp, h_color);
	put_info(data, tmp[2], w + (2 * c->sp), h_color);
	free_size_arr(tmp, 3);
}

void	pam_view_normal(t_data *data, t_vector vec, uint32_t w, uint32_t h)
{
	t_control	*c;
	char		*tmp[3];
	uint32_t	h_normal;

	c = &data->ren->control;
	tmp[0] = ft_dtoa(vec.x);
	tmp[1] = ft_dtoa(vec.y);
	tmp[2] = ft_dtoa(vec.z);
	if (!tmp[0] || !tmp[1] || !tmp[2])
	{
		free_size_arr(tmp, 3);
		data_malloc_error(data, ERR_MALOC, __func__);
	}
	if (data->ren->p_index == 2)
		put_info(data, "Vector Normal :", w, h + (++c->level * h));
	else
		put_info(data, "V : Vector Normal :", w, h + (++c->level * h));
	h_normal = h + (++c->level * h);
	put_info(data, tmp[0], w, h_normal);
	put_info(data, tmp[1], w + (1.5 * c->sp), h_normal);
	put_info(data, tmp[2], w + (3 * c->sp), h_normal);
	free_size_arr(tmp, 3);
}
