/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_region.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 09:39:35 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/07 15:36:15 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	put_info(t_data *data, char *str, uint32_t w, uint32_t h)
{
	mlx_string_put(data->mlx->mlx, data->mlx->win,
		w, h, (mlx_color){.rgba = RGBA_ORANGE}, str);
}

static void	put_info_value(t_data *data, int value, uint32_t w, uint32_t h)
{
	char	*tmp;

	tmp = ft_itoa(value);
	if (!tmp)
		data_malloc_error(data, ERR_MALOC, __func__);
	put_info(data, tmp, w, h);
	free(tmp);
}

void	view_object(t_data *data, t_control *c, void **objs)
{
	int32_t	index;

	index = data->ren->s_index;
	c->level = 0;
	if (((t_plane *)objs[index])->type == OBJ_DEFAULT)
		put_info(data, "Unknown object are not show", c->ob_w, c->ob_h);
	else if (((t_plane *)objs[index])->type == OBJ_PLANE)
		view_plane(data, objs, c->ob_w, c->ob_h);
	else if (((t_plane *)objs[index])->type == OBJ_SPHERE)
		view_sphere(data, objs, c->ob_w, c->ob_h);
	else if (((t_plane *)objs[index])->type == OBJ_CYLINDER)
		view_cylinder(data, objs, c->ob_w, c->ob_h);
	put_info(data, objs_str(objs, index), c->ob_w,
		c->ob_h - (++c->level * c->p_h));
	put_info_value(data, index, c->ob_w + (2 * c->sp),
		c->ob_h - (c->level * c->p_h));
}

void	view_info(t_data *data, t_control *c)
{
	int32_t	image_count;

	image_count = data->count;
	if (image_count > MAX_IMG)
		image_count = MAX_IMG;
	put_info_value(data, data->camera.fov,
		c->in_w, c->p_h);
	put_info(data, "FOV :", c->in_w - (2 * c->sp), c->p_h);
	put_info_value(data, image_count, c->in_w, 2 * c->p_h);
	put_info(data, "Image :", c->in_w - (2 * c->sp), 2 * c->p_h);
	put_info_value(data, FPS, c->in_w, 3 * c->p_h);
	put_info(data, "FPS max :", c->in_w - (2 * c->sp), 3 * c->p_h);
}

void	view_param(t_data *data, t_control *c)
{
	c->level = 0;
	if (data->ren->p_index == 0)
		view_amblight(data, c->pam_w, c->pam_h);
	else if (data->ren->p_index == 1)
		view_light(data, c->pam_w, c->pam_h);
	else if (data->ren->p_index == 2)
		view_cam(data, c->pam_w, c->pam_h);
}
