/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 14:40:03 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	central_window(int key, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (key == K_CROSS)
		mlx_loop_end(data->mlx->mlx);
	if (data->ren->mouse.l_click)
		data->ren->mouse.l_click = false;
	if (data->ren->mouse.m_click)
		data->ren->mouse.m_click = false;
	if (data->ren->mouse.r_click)
		data->ren->mouse.r_click = false;
}
