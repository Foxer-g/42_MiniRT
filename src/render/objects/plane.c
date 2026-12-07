/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 09:55:28 by toespino          #+#    #+#             */
/*   Updated: 2026/12/07 19:10:23 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	plane_distance(t_vector origin, t_vector ray, t_plane obj)
{
	double	denom;
	double	t;

	denom = vector_dot(obj.normal, ray);
	if (fabs(denom) < 0.000001)
		return (-1.0);
	t = vector_dot(vector_sub(obj.coordinate, origin),
			obj.normal) / denom;
	if (t < 0.0)
		return (-1.0);
	return (t);
}

bool	render_plane(t_vector p, int32_t i, t_data *scene, COLOR *pixel)
{
	*pixel = render_point(p, scene, i, ((t_plane **)(scene->objs))[i]->normal);
	return (true);
}
