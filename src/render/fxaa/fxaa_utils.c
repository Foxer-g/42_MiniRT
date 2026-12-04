/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fxaa_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toespino <toespino@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:07:30 by toespino          #+#    #+#             */
/*   Updated: 2026/12/04 09:13:05 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static double	l_max(double *set)
{
	double	biggest;
	int32_t	i;

	biggest = set[0];
	i = 1;
	while (i < 5)
	{
		if (set[i] != -1.0 && set[i] > biggest)
			biggest = set[i];
		i++;
	}
	return (biggest);
}

static double	l_min(double *set)
{
	double	smallest;
	int32_t	i;

	smallest = set[0];
	i = 1;
	while (i < 5)
	{
		if (set[i] != -1.0 && set[i] < smallest)
			smallest = set[i];
		i++;
	}
	return (smallest);
}

bool	get_edge(double *set, int64_t y, int64_t x, t_data *scene)
{
	double	edge_v;
	double	edge_h;

	edge_v = fabs(0.25 * set[(y - (y > 0)) * scene->width + (x - (x > 0))] - 0.5
			* set[(y - (y > 0)) * scene->width + x] + 0.25 * set[(y - (y > 0))
			* scene->width + (x + (x < scene->width - 1))]) + fabs(0.5 * set[y
			* scene->width + (x - (x > 0))] - set[y * scene->width + x] + 0.5
			* set[y * scene->width + (x + (x < scene->width - 1))]) + fabs(0.25
			* set[(y + (y < scene->height - 1)) * scene->width + (x - (x > 0))]
			- 0.5 * set[(y + (y < scene->height - 1)) * scene->width + x] + 0.25
			* set[(y + (y < scene->height - 1)) * scene->width + (x
				+ (x < scene->width - 1))]);
	edge_h = fabs(0.25 * set[(y - (y > 0)) * scene->width + (x - (x > 0))] - 0.5
			* set[y * scene->width + (x - (x > 0))] + 0.25 * set[(y + (y
					< scene->height - 1)) * scene->width + (x - (x > 0))])
		+ fabs(0.5 * set[(y - (y > 0)) * scene->width + x] - set[y
			* scene->width + x] + 0.5 * set[(y + (y < scene->height - 1))
			* scene->width + x]) + fabs(0.25 * set[(y - (y > 0)) * scene->width
			+ (x + (x < scene->width - 1))] - 0.5 * set[y * scene->width + (x
				+ (x < scene->width - 1))] + 0.25 * set[(y + (y < scene->height
					- 1)) * scene->width +(x + (x < scene->width - 1))]);
	if (edge_h >= edge_v)
		return (true);
	return (false);
}

bool	get_local_contrast(double *set, int64_t y, int64_t x, t_data *scene)
{
	double	to_process[5];
	double	range;

	to_process[0] = set[(y - (y > 0)) * scene->width + x];
	to_process[1] = set[y * scene->width + (x - (x > 0))];
	to_process[2] = set[y * scene->width + x];
	to_process[3] = set[(y + (y < scene->height - 1)) * scene->width + x];
	to_process[4] = set[y * scene->width + (x + (x < scene->width - 1))];
	range = l_max(to_process) - l_min(to_process);
	if (l_max(to_process) * 0.125 > 15.9375)
		return (range >= l_max(to_process) * 0.125);
	return (range >= 15.9375);
}
