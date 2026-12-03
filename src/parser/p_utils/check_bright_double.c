/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_bright_double.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 17:08:09 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/02 16:45:35 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	check_obj_dvalue(double *value, uint16_t type)
{
	if (type == 0)
		return (false);
	if (*value <= 0)
		return (true);
	if (type == 2)
		*value /= 2;
	return (false);
}

bool	valid_double(t_data *data, double *value, char *str, uint16_t type)
{
	char	**arr;
	char	*end;

	*value = 0.0;
	arr = ft_split(str, SEP);
	if (!arr)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(arr) != 1)
		return (error_generic_rt(&data->p,
				ERR_RT_FORMAT_DOUBLE, __func__, arr));
	*value = ft_strtod(str, &end);
	if (str == end)
		return (error_generic_rt(&data->p,
				ERR_RT_VOID_DOUBLE, __func__, arr));
	if (*end && !ft_isspace(*end))
		return (error_generic_rt(&data->p,
				ERR_RT_INCORECT_DOUBLE, __func__, arr));
	if (check_obj_dvalue(value, type))
		return (error_generic_rt(&data->p,
				ERR_RT_OBJS_VALUE, __func__, arr));
	free_nt_arr(arr);
	return (false);
}

static bool	check_brightness(t_data *data, char *str, char *end, double brght)
{
	if (str == end)
		return (error_generic_rt(&data->p,
				ERR_RT_VOID_BRIGHTNESS, __func__, NULL));
	if (*end && !ft_isspace(*end))
		return (error_generic_rt(&data->p,
				ERR_RT_INVALID_BRIGHTNESS, __func__, NULL));
	if (brght < 0.0 || brght > 1)
		return (error_generic_rt(&data->p,
				ERR_RT_INCORECT_BRIGHTNESS, __func__, NULL));
	return (false);
}

bool	valid_brightness(t_data *data, char *str)
{
	char	**brightness;
	char	*end;
	double	brgh;

	brightness = ft_split(str, SEP);
	if (!brightness)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(brightness) != 1)
	{
		free_nt_arr(brightness);
		return (error_generic_rt(&data->p,
				ERR_RT_FORMAT_BRIGHTNESS, __func__, NULL));
	}
	brgh = ft_strtod(str, &end);
	if (check_brightness(data, str, end, brgh))
	{
		free_nt_arr(brightness);
		return (true);
	}
	data->lights.brightness = brgh;
	free_nt_arr(brightness);
	return (false);
}
