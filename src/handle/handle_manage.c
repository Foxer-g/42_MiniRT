/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_manage.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 13:59:15 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/07 14:10:32 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

// void	select_objs(t_data *data, int64_t key)
// {
// 	if (key == M_SCROLL_DOWN || key == K_KP_PLUS)
// 	{
// 		if (data->ren->s_index >= data->nb_objs - 1)
// 			data->ren->s_index = 0;
// 		else
// 			data->ren->s_index++;
// 	}
// 	else if (key == M_SCROLL_UP || key == K_MINUS || key == K_KP_MINUS)
// 	{
// 		if (data->ren->s_index <= 0)
// 			data->ren->s_index = data->nb_objs -1;
// 		else
// 			data->ren->s_index--;
// 	}
// 	render(data);
// }

void	select_objs(t_data *data, int64_t key)
{
	if (key == M_SCROLL_DOWN || key == K_KP_PLUS)
	{
		if (data->ren->s_index >= data->nb_objs - 1)
			data->ren->s_index = 0;
		else
			data->ren->s_index++;
	}
	else if (key == M_SCROLL_UP || key == K_MINUS || key == K_KP_MINUS)
	{
		if (data->ren->s_index <= 0)
			data->ren->s_index = data->nb_objs -1;
		else
			data->ren->s_index--;
	}
	render(data);
}

void	mlx_option(t_data *data)
{
	mlx_set_fps_goal(data->mlx->mlx, FPS);
	mlx_set_window_position(data->mlx->mlx, data->mlx->win,
		POS_X - (data->width / 2), POS_Y - (data->height / 2));
	mlx_set_fps_goal(data->mlx->mlx, FPS);
	mlx_set_font(data->mlx->mlx, TYPO);
}

void	get_hook(t_data *data)
{
	mlx_on_event(data->mlx->mlx, data->mlx->win,
		MLX_KEYDOWN, central_keypress, data);
	mlx_on_event(data->mlx->mlx, data->mlx->win,
		MLX_WINDOW_EVENT, central_window, data);
	mlx_on_event(data->mlx->mlx, data->mlx->win,
		MLX_MOUSEDOWN, central_mouse, data);
	mlx_on_event(data->mlx->mlx, data->mlx->win,
		MLX_MOUSEUP, central_mouse_up, data);
	mlx_on_event(data->mlx->mlx, data->mlx->win,
		MLX_MOUSEWHEEL, central_scroll, data);
}

void	generate_control(t_data *data)
{
	void		**objs;

	objs = (void **)data->objs;
	data->ren->control.d_value = 0.0;
	data->ren->control.i_value = 0;
	view_object(data, &data->ren->control, objs);
	view_param(data, &data->ren->control);
	view_info(data, &data->ren->control);
}

bool	generate_img(t_data *data)
{
	int64_t	i;
	int64_t	j;
	t_mlx	*m;

	m = data->mlx;
	i = -1;
	if (m->img)
		mlx_destroy_image(m->mlx, m->img);
	m->img = mlx_new_image(m->mlx, data->width, data->height);
	if (!m->img)
		return (error_generic(ERR_NEW_IMG, __func__, true));
	mlx_clear_window(m->mlx, m->win, (mlx_color){.rgba = RGBA_NULL});
	while (++i < data->height)
	{
		j = -1;
		while (++j < data->width)
			mlx_set_image_pixel(m->mlx, m->img,
				j, i, data->img_c[i * data->width + j]);
	}
	mlx_put_image_to_window(m->mlx, m->win, m->img, 0, 0);
	if (!data->ren->stor.ctrl)
		++data->count;
	if (data->ren->stor.ctrl)
		generate_control(data);
	return (false);
}
