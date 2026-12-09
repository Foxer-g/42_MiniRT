/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key1.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 11:52:38 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	full_screen(t_data *data)
{
	if (data->ren->stor.full)
	{
		data->width = DEF_WIDTH;
		data->height = DEF_HEIGHT;
		free(data->img_c);
		init_img_c(data);
		fill_control(data);
		data->ren->stor.full = false;
	}
	else
	{
		data->width = POS_X * 2;
		data->height = POS_Y * 2;
		free(data->img_c);
		init_img_c(data);
		fill_control(data);
		data->ren->stor.full = true;
	}
	mlx_set_window_fullscreen(data->mlx->mlx,
		data->mlx->win, data->ren->stor.full);
	render(data);
}

void	ctrl_manage(t_data *data)
{
	if (data->ren->stor.ctrl)
	{
		data->ren->stor.diameter = false;
		data->ren->stor.radius = false;
		data->ren->stor.height = false;
		data->ren->stor.brght = false;
		data->ren->stor.param = false;
	}
	data->ren->stor.ctrl = !data->ren->stor.ctrl;
	render(data);
}

static void	param_manage(t_data *data, int64_t key)
{
	if (key == K_KP_4)
		data->ren->p_index = 0;
	else if (key == K_KP_5)
		data->ren->p_index = 1;
	else if (key == K_KP_6)
		data->ren->p_index = 2;
	data->ren->stor.brght = false;
	render(data);
}

static void	extend_keypress(t_data *data, int key)
{
	t_bool_storage	*s;

	s = &data->ren->stor;
	if (s->ctrl && (key == K_KP_1 || key == K_KP_2
			|| key == K_P || key == K_B))
		select_data(data, key);
	else if (s->ctrl && (s->radius || s->diameter || s->height || s->brght)
		&& (key == K_MINUS || key == K_KP_MINUS || key == K_KP_PLUS))
		key_touch_objs_data(data, key);
	else if (s->ctrl && !s->radius && !s->diameter && !s->height && !s->param
		&& !s->brght
		&& (key == K_MINUS || key == K_KP_MINUS || key == K_KP_PLUS))
		select_objs(data, key);
}

void	central_keypress(int key, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (key == K_ESCAPE)
		mlx_loop_end(data->mlx->mlx);
	else if (key == K_LCTRL)
		ctrl_manage(data);
	else if (is_rotate(key))
		rotate(data, key);
	else if ((key == K_MINUS || key == K_KP_MINUS || key == K_KP_PLUS)
		&& !data->ren->stor.ctrl)
		zoom(data, key);
	else if (key == K_F)
		full_screen(data);
	else if (!data->ren->stor.ctrl && (key == K_KP_0 || key == K_R))
		reset_sim(data);
	else if (is_k_arrow(key))
		arrow_move(data, key);
	else if (data->ren->stor.ctrl
		&& (key == K_KP_4 || key == K_KP_5 || key == K_KP_6))
		param_manage(data, key);
	else
		extend_keypress(data, key);
}
