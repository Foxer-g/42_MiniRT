/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_vec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:43:31 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/03 07:22:06 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	check_normal(t_data *data, t_vector *vector, char **arr)
{
	char	*end;
	double	value[3];
	int		i;

	i = -1;
	while (arr[++i])
	{
		if (!arr[i][0])
			return (error_generic_rt(&data->p,
					ERR_RT_VOID_VECTOR, __func__, arr));
		value[i] = ft_strtod(arr[i], &end);
		if (*end && !ft_isspace(*end))
			return (error_generic_rt(&data->p,
					ERR_RT_INCORECT_VECTOR, __func__, arr));
		if (value[i] < -1 || value[i] > 1)
			return (error_generic_rt(&data->p,
					ERR_RT_INVALID_ORIENT, __func__, arr));
	}
	vector->x = value[0];
	vector->y = value[1];
	vector->z = value[2];
	if (vector->x == 0 && vector->y == 0 && vector->z == 0)
		return (error_generic_rt(&data->p,
				ERR_RT_NULL_VECTOR, __func__, arr));
	else if (vector->x < 1e-6 && vector->y < 1e-6 && vector->z < 1e-6)
		return (error_generic_rt(&data->p,
				ERR_RT_PRECISION_VECTOR, __func__, arr));
	return (false);
}

static bool	check_vector(t_data *data, t_vector *vector, char **arr)
{
	char	*end;
	double	value[3];
	int		i;

	i = -1;
	while (arr[++i])
	{
		if (!arr[i][0])
			return (error_generic_rt(&data->p,
					ERR_RT_VOID_VECTOR, __func__, arr));
		value[i] = ft_strtod(arr[i], &end);
		if (*end && !ft_isspace(*end))
			return (error_generic_rt(&data->p,
					ERR_RT_INCORECT_VECTOR, __func__, arr));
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
	{
		free_nt_arr(arr);
		return (error_generic_rt(&data->p,
				ERR_RT_FORMAT_VECTOR, __func__, NULL));
	}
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
