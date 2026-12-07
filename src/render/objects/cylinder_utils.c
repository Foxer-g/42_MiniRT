/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toespino <toespino@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:31:04 by toespino          #+#    #+#             */
/*   Updated: 2026/12/07 19:35:42 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

t_vector	cylinder_coeff(t_vector origin, t_vector ray, t_cylinder obj)
{
	t_vector	axis;
	t_vector	oc;
	t_vector	rd_perp;
	t_vector	oc_perp;

	axis = obj.normal;
	oc = vector_sub(origin, obj.coordinate);
	rd_perp = vector_sub(ray, vector_coordinate(axis,
				vector_dot(ray, axis)));
	oc_perp = vector_sub(oc, vector_coordinate(axis,
				vector_dot(oc, axis)));
	return ((t_vector){vector_dot(rd_perp, rd_perp),
		vector_dot(rd_perp, oc_perp),
		vector_dot(oc_perp, oc_perp) - pow(obj.diameter / 2.0, 2)});
}

bool	cylinder_height(t_vector origin, t_vector ray,
	t_cylinder obj, double t)
{
	t_vector	oc;
	t_vector	hit;
	double		projection;

	oc = vector_sub(origin, obj.coordinate);
	hit = vector_add(oc, vector_coordinate(ray, t));
	projection = vector_dot(hit, obj.normal);
	return (fabs(projection) <= obj.height / 2.0);
}
