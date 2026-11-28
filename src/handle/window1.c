/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 14:40:03 by ethutin-          #+#    #+#             */
/*   Updated: 2026/11/26 17:41:38 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	central_window(int key, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (key == K_CROSS)
		mlx_loop_end(data->mlx->mlx);
}
