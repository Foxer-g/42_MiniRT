/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fxaa.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toespino <toespino@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:07:16 by toespino          #+#    #+#             */
/*   Updated: 2026/12/04 09:07:23 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static double	*to_luminance(t_data *scene)
{
	double		*res;
	mlx_color	tmp;
	int64_t		i;
	int64_t		j;

	res = ft_calloc(scene->width * scene->height, sizeof(double));
	if (!res)
		return (NULL);
	i = 0;
	while (i < scene->height)
	{
		j = 0;
		while (j < scene->width)
		{
			tmp = scene->img_c[i * scene->width + j];
			res[i * scene->width + j] = tmp.r * 0.299
				+ tmp.g * 0.587
				+ tmp.b * 0.114;
			j++;
		}
		i++;
	}
	return (res);
}

static mlx_color	update_pixel(double *set, int64_t y, int64_t x, t_data *scn)
{
	if (get_local_contrast(set, y, x, scn))
	{
		if (get_edge(set, y, x, scn))
			return ((mlx_color){.r = 0, .g = 0, .b = 255, .a = 255});
		return ((mlx_color){.r = 0, .g = 255, .b = 0, .a = 255});
	}
	return (scn->img_c[y * scn->width + x]);
}

bool	fxaa(t_data *scn)
{
	double	*luminance;
	int64_t	i;
	int64_t	j;

	luminance = to_luminance(scn);
	if (!luminance)
		return (false);
	i = 0;
	while (i < scn->height)
	{
		j = 0;
		while (j < scn->width)
		{
			scn->img_c[i * scn->width + j] = update_pixel(luminance, i, j, scn);
			j++;
		}
		i++;
	}
	free(luminance);
	return (true);
}
