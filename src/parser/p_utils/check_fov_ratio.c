/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_fov_ratio.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 17:08:58 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static bool	check_fov(t_data *data, char **fov)
{
	int	i;
	int	value;

	i = 0;
	while (fov[0][i] && (fov[0][i] == '-' || fov[0][i] == '+'))
		i++;
	while (fov[0][i])
		if (!ft_isdigit(fov[0][i++]))
			return (err_gen_rt(&data->p, RT_INVALID_FOV, __func__, fov));
	value = ft_atoi(fov[0]);
	if (value < 0 || value > 180)
		return (err_gen_rt(&data->p, RT_INCORECT_FOV, __func__, fov));
	data->camera.fov = value;
	return (false);
}

bool	valid_fov(t_data *data, char *camera)
{
	char	**fov;

	fov = ft_split(camera, SEP);
	if (!fov)
		data_malloc_error_parse(data, __func__, true, NULL);
	else if (nb_arg(fov) != 1)
		return (err_gen_rt(&data->p, RT_FORMAT_FOV, __func__, fov));
	else if (check_fov(data, fov))
		return (true);
	free_nt_arr(fov);
	return (false);
}

bool	valid_ratio(t_data *data, char *str, t_type_test type)
{
	char	**ratio;
	char	*end;
	double	value;
	int		err;

	ratio = ft_split(str, SEP);
	if (!ratio)
		data_malloc_error_parse(data, __func__, true, NULL);
	if (nb_arg(ratio) != 1)
		return (err_gen_rt(&data->p, RT_FORMAT_RATIO, __func__, ratio));
	value = ft_strtod(str, &end);
	err = errno;
	if (*end && !ft_isspace(*end))
		return (err_gen_rt(&data->p, RT_INCORECT_RATIO, __func__, ratio));
	if (str == end)
		return (err_gen_rt(&data->p, RT_NO_RATIO, __func__, ratio));
	if (double_check(data, ratio, &value, err))
		return (err_gen_rt(&data->p, RT_INVALID_RATIO, __func__, ratio));
	if (check_obj_dvalue(&value, type))
		return (err_gen_rt(&data->p, RT_INCORECT_BRI, __func__, ratio));
	free_nt_arr(ratio);
	data->ambient.brightness = value;
	return (false);
}
