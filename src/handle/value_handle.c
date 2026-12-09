/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   value_handle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:30:56 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/08 15:31:41 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	c_bri(t_data *data, double add)
{
	if (data->ren->p_index == 0)
	{
		data->ambient.brightness += add / 10;
		if (data->ambient.brightness > 1)
			data->ambient.brightness = 1;
		else if (data->ambient.brightness <= 0)
			data->ambient.brightness = 0;
	}
	else if (data->ren->p_index == 1)
	{
		data->lights.brightness += add / 10;
		if (data->lights.brightness > 1)
			data->lights.brightness = 1;
		else if (data->lights.brightness <= 0)
			data->lights.brightness = 0;
	}
}

void	c_dim(double add, double *value, bool operator)
{
	if (!operator)
		*value += add;
	else if (operator)
		*value *= add;
	if (*value <= 0)
		*value = 0.000001;
}
