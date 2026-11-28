/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 09:39:35 by ethutin-          #+#    #+#             */
/*   Updated: 2026/11/26 17:30:53 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	view_object(t_data *data, t_mlx *m, t_control *control, void **objs)
{
	int32_t	index;
	char	*tmp;

	index = data->ren->s_index;
	control->level = 0;
	if (((t_plane *)objs[index])->type == OBJ_DEFAULT)
		mlx_string_put(m->mlx, m->win, control->ob_w, control->ob_h,
			(mlx_color){.rgba = RGBA_ORANGE}, "Uknown object are not show");
	else if (((t_plane *)objs[index])->type == OBJ_PLANE)
		view_plane(data, objs, control->ob_w, control->ob_h);
	else if (((t_plane *)objs[index])->type == OBJ_SPHERE)
		view_sphere(data, objs, control->ob_w, control->ob_h);
	else if (((t_plane *)objs[index])->type == OBJ_CYLINDER)
		view_cylinder(data, objs, control->ob_w, control->ob_h);
	mlx_string_put(m->mlx, m->win, control->ob_w,
		(control->ob_h - (++control->level * control->p_h)),
		(mlx_color){.rgba = RGBA_ORANGE}, objs_str(objs, data->ren->s_index));
	tmp = ft_itoa(data->ren->s_index);
	if (!tmp)
		data_malloc_error(data, ERR_MALOC, __func__);
	mlx_string_put(m->mlx, m->win, control->ob_w + (2 * control->sp),
		(control->ob_h - (control->level * control->p_h)),
		(mlx_color){.rgba = RGBA_ORANGE}, tmp);
	free(tmp);
}

void	view_info(t_data *data, t_mlx *m, t_control *control)
{
	char	*tmp[2];

	tmp[0] = ft_itoa(FPS);
	if (data->count > MAX_IMG)
		tmp[1] = ft_itoa(MAX_IMG);
	else
		tmp[1] = ft_itoa(data->count);
	if (!tmp[0] || !tmp[1])
	{
		free_size_arr(tmp, 2);
		data_malloc_error(data, ERR_MALOC, __func__);
	}
	mlx_string_put(m->mlx, m->win, control->in_w, control->p_h,
		(mlx_color){.rgba = RGBA_ORANGE}, tmp[1]);
	mlx_string_put(m->mlx, m->win, control->in_w
		- (2 * control->sp), control->p_h,
		(mlx_color){.rgba = RGBA_ORANGE}, "Image :");
	mlx_string_put(m->mlx, m->win, control->in_w, (2 * control->p_h),
		(mlx_color){.rgba = RGBA_ORANGE}, tmp[0]);
	mlx_string_put(m->mlx, m->win, (control->in_w
			- (2 * control->sp)), (2 * control->p_h),
		(mlx_color){.rgba = RGBA_ORANGE}, "FPS max :");
	free_size_arr(tmp, 2);
}
