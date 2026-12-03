/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 15:32:24 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/02 18:08:36 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	check_get_color_extend(t_data *data, char **arr,
		int param[3], int value[3])
{
	while (arr[param[0]][param[1]])
	{
		if (!ft_isdigit(arr[param[0]][param[1]]))
			return (error_generic_rt(&data->p,
					ERR_INCORECT_COLOR, __func__, arr));
		value[param[0]] = value[param[0]]
			* 10 + (arr[param[0]][param[1]] - '0');
		if (value[param[0]] > 255)
			return (error_generic_rt(&data->p,
					ERR_INVALID_COLOR, __func__, arr));
		++param[1];
	}
	if (param[2] < 0 && value[param[0]] != 0)
		return (error_generic_rt(&data->p,
				ERR_INVALID_COLOR, __func__, arr));
	return (false);
}

static bool	check_get_color(t_data *data, mlx_color *color, char **arr)
{
	int	param[3];
	int	value[3];

	param[0] = -1;
	while (arr[++param[0]])
	{
		param[1] = 0;
		param[2] = get_sign(arr[param[0]], &param[1]);
		value[param[0]] = 0;
		if (!arr[param[0]][param[1]])
			return (error_generic_rt(&data->p,
					ERR_INCORECT_COLOR, __func__, arr));
		if (check_get_color_extend(data, arr, param, value))
			return (true);
	}
	color->a = 255;
	color->r = value[0];
	color->g = value[1];
	color->b = value[2];
	return (false);
}

bool	valid_color(t_data *data, mlx_color *color, char *str)
{
	char	**arr;

	arr = ft_split(str, SEP);
	if (!arr)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(arr) != 3)
		return (error_generic_rt(&data->p,
				ERR_RT_INVALID_DATA, __func__, arr));
	if (check_get_color(data, color, arr))
		return (true);
	free_nt_arr(arr);
	return (false);
}
