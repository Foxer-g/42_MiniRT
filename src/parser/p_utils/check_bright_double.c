/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_bright_double.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 17:08:09 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/05 14:49:10 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

bool	double_check(t_data *data, char **arr, double *value, int err)
{
	if (isnan(*value))
		return (err_gen_rt(&data->p, RT_NAN, __func__, arr));
	if (isinf(*value))
		return (err_gen_rt(&data->p, RT_INFINITY, __func__, arr));
	if (err == ERANGE && *value == 0.0)
		return (err_gen_rt(&data->p, RT_UNDERFLOW, __func__, arr));
	// if (err == ERANGE)
	//     return (err_gen_rt(&data->p, RT_UNDERFLOW, __func__, arr));
	return (false);
}

bool	check_obj_dvalue(double *value, t_type_test type)
{
	if (type == TEST_DEFAULT)
		return (false);
	else if (type == TEST_DIMENSION && *value > 0.0)
		return (false);
	else if (type == TEST_RADIUS && (*value > 0.0))
	{
		*value /= 2;
		return (false);
	}
	else if (type == TEST_RATIO && (*value >= 0.0 && *value <= 1.0))
		return (false);
	else if (type == TEST_NORMALIZE && (*value >= -1.0 && *value <= 1.0))
		return (false);
	return (true);
}

bool	valid_double(t_data *data, double *value, char *str, t_type_test type)
{
	char	**arr;
	char	*end;
	int		err;

	*value = 0.0;
	arr = ft_split(str, SEP);
	if (!arr)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(arr) != 1)
		return (err_gen_rt(&data->p,
				RT_FORMAT_DOUBLE, __func__, arr));
	*value = ft_strtod(str, &end);
	err = errno;
	if (str == end)
		return (err_gen_rt(&data->p, RT_VOID_DOUBLE, __func__, arr));
	if (*end && !ft_isspace(*end))
		return (err_gen_rt(&data->p, RT_INCORECT_DOUBLE, __func__, arr));
	if (double_check(data, arr, value, err))
		return (true);
	if (check_obj_dvalue(value, type))
		return (err_gen_rt(&data->p, RT_OBJS_VALUE, __func__, arr));
	free_nt_arr(arr);
	return (false);
}

bool	valid_brightness(t_data *data, char *str, t_type_test type)
{
	char	**bri;
	char	*end;
	double	value;
	int		err;

	bri = ft_split(str, SEP);
	if (!bri)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(bri) != 1)
		return (err_gen_rt(&data->p, RT_FORMAT_BRI, __func__, bri));
	value = ft_strtod(str, &end);
	err = errno;
	if (str == end)
		return (err_gen_rt(&data->p, RT_VOID_BRI, __func__, bri));
	if (*end && !ft_isspace(*end))
		return (err_gen_rt(&data->p, RT_INVALID_BRI, __func__, bri));
	if (double_check(data, bri, &value, err))
		return (true);
	if (check_obj_dvalue(&value, type))
		return (err_gen_rt(&data->p, RT_INCORECT_BRI, __func__, bri));
	data->lights.brightness = value;
	free_nt_arr(bri);
	return (false);
}
