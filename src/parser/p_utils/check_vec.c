/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_vec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:43:31 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/07 11:28:54 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	test_normal(t_data *data, double value[3], char **arr)
{
	double	norm;

	if (check_obj_dvalue(&value[0], TEST_NORMALIZE)
		|| check_obj_dvalue(&value[1], TEST_NORMALIZE)
		|| check_obj_dvalue(&value[2], TEST_NORMALIZE))
		return (err_gen_rt(&data->p, RT_INVALID_ORIENT, __func__, arr));
	norm = sqrt(value[0] * value[0]
			+ value[1] * value[1]
			+ value[2] * value[2]);
	if (fabs(norm - 1.0) > 1e-6)
		return (err_gen_rt(&data->p, RT_UNORMALIZE_VECTOR, __func__, arr));
	return (false);
}

static bool	check_normal(t_data *data, t_vector *vector, char **arr)
{
	char	*end;
	double	value[3];
	int		i;
	int		err;

	i = -1;
	while (arr[++i])
	{
		if (!arr[i][0])
			return (err_gen_rt(&data->p, RT_VOID_VECTOR, __func__, arr));
		value[i] = ft_strtod(arr[i], &end);
		err = errno;
		if (arr[i] == end)
			return (err_gen_rt(&data->p, RT_VOID_DOUBLE, __func__, arr));
		if (*end && !ft_isspace(*end))
			return (err_gen_rt(&data->p, RT_INCORECT_VECTOR, __func__, arr));
		if (double_check(data, arr, value, err))
			return (true);
	}
	if (test_normal(data, value, arr))
		return (true);
	vector->x = value[0];
	vector->y = value[1];
	vector->z = value[2];
	return (false);
}

static bool	check_vector(t_data *data, t_vector *vector, char **arr)
{
	char	*end;
	double	value[3];
	int		i;
	int		err;

	i = -1;
	while (arr[++i])
	{
		if (!arr[i][0])
			return (err_gen_rt(&data->p, RT_VOID_VECTOR, __func__, arr));
		value[i] = ft_strtod(arr[i], &end);
		err = errno;
		if (arr[i] == end)
			return (err_gen_rt(&data->p, RT_VOID_DOUBLE, __func__, arr));
		if (*end && !ft_isspace(*end))
			return (err_gen_rt(&data->p, RT_INCORECT_VECTOR, __func__, arr));
		if (double_check(data, arr, value, err))
			return (true);
		if (check_obj_dvalue(value, TEST_DEFAULT))
			return (err_gen_rt(&data->p, RT_OBJS_VALUE, __func__, arr));
	}
	vector->x = value[0];
	vector->y = value[1];
	vector->z = value[2];
	return (false);
}

bool	valid_vector(t_data *data, t_vector *vector, char *str, bool type)
{
	char		**arr;

	arr = ft_split(str, SEP);
	if (!arr)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(arr) != 3)
		return (err_gen_rt(&data->p, RT_FORMAT_VECTOR, __func__, arr));
	if (type)
	{
		if (check_normal(data, vector, arr))
			return (true);
	}
	else if (check_vector(data, vector, arr))
		return (true);
	free_nt_arr(arr);
	return (false);
}
