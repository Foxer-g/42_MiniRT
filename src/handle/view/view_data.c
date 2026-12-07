/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:34:44 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/03 10:06:15 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	view_coordinate(t_data *data, t_vector vec, uint32_t w, uint32_t h)
{
	t_control	*c;
	char		*tmp[3];

	c = &data->ren->control;
	tmp[0] = ft_dtoa(vec.x + data->cam_pos_one.x);
	tmp[1] = ft_dtoa(vec.y + data->cam_pos_one.y);
	tmp[2] = ft_dtoa(vec.z + data->cam_pos_one.z);
	if (!tmp[0] || !tmp[1] || !tmp[2])
	{
		free_size_arr(tmp, 3);
		data_malloc_error(data, ERR_MALOC, __func__);
	}
	put_info(data, tmp[0], w, h);
	put_info(data, tmp[1], w + c->sp, h);
	put_info(data, tmp[2], w + (2 * c->sp), h);
	put_info(data, "Coordinate :", c->ob_w, c->ob_h - (++c->level * c->p_h));
	free_size_arr(tmp, 3);
}

void	view_color(t_data *data, mlx_color color, uint32_t w, uint32_t h)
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
	h_color = h + (++c->level * -c->p_h);
	put_info(data, tmp[0], c->ob_w, h_color);
	put_info(data, tmp[1], w + c->sp, h_color);
	put_info(data, tmp[2], w + (2 * c->sp), h_color);
	put_info(data, "Color RGB :", w, h - (++c->level * c->p_h));
	free_size_arr(tmp, 3);
}

void	view_normal(t_data *data, t_vector vec, uint32_t w, uint32_t h)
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
	h_normal = h + (++c->level * -c->p_h);
	put_info(data, tmp[2], w, h_normal);
	put_info(data, tmp[1], w + c->sp, h_normal);
	put_info(data, tmp[0], w + (2 * c->sp), h_normal);
	put_info(data, "Vector Normal :", w, h - (++c->level * c->p_h));
	free_size_arr(tmp, 3);
}

void	view_double_value(t_data *data, char *msg, uint32_t w, uint32_t h)
{
	t_control	*c;
	char		*tmp;
	uint32_t	h_value;

	c = &data->ren->control;
	tmp = ft_dtoa(data->ren->control.d_value);
	if (!tmp)
		data_malloc_error(data, ERR_MALOC, __func__);
	h_value = h + (++c->level * -c->p_h);
	put_info(data, tmp, c->ob_w, h_value);
	put_info(data, msg, w, h - (++c->level * c->p_h));
	free(tmp);
}

void	view_int_value(t_data *data, char *msg, uint32_t w, uint32_t h)
{
	t_control	*c;
	char		*tmp;
	uint32_t	h_value;

	c = &data->ren->control;
	tmp = ft_itoa(c->i_value);
	if (!tmp)
		data_malloc_error(data, ERR_MALOC, __func__);
	h_value = h + (++c->level * -c->p_h);
	put_info(data, tmp, c->ob_w, h_value);
	put_info(data, msg, w, h - (++c->level * c->p_h));
	free(tmp);
}

// void	view_vector(t_data *data, t_vector vec, uint32_t w, uint32_t h)
// {
// 	t_control	*c;
// 	char		*tmp[3];

// 	c = &data->ren->control;
// 	tmp[0] = ft_dtoa(vec.x);
// 	tmp[1] = ft_dtoa(vec.y);
// 	tmp[2] = ft_dtoa(vec.z);
// 	if (!tmp[0] || !tmp[1] || !tmp[2])
// 	{
// 		free_size_arr(tmp, 3);
// 		data_malloc_error(data, ERR_MALOC, __func__);
// 	}
// 	put_info(data, tmp[2], w, h);
// 	put_info(data, tmp[1], w + c->sp, h);
// 	put_info(data, tmp[0], w + (2 * c->sp), h);
// 	free_size_arr(tmp, 3);
// }
