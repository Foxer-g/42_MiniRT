/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 09:55:23 by toespino          #+#    #+#             */
/*   Updated: 2026/11/17 06:26:32 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_vector	cylinder_coeff(t_vector origin, t_vector ray, t_cylinder obj)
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

static bool	cylinder_height(t_vector origin, t_vector ray,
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

static double	cylinder_side(t_vector origin, t_vector ray, t_cylinder obj) 
{
	t_vector	coeff;
	double		delta;
	double		root;
	double		t;

	coeff = cylinder_coeff(origin, ray, obj);
	delta = coeff.y * coeff.y - coeff.x * coeff.z;
	if (delta < 0.0 || coeff.x == 0.0)
		return (-1.0);
	root = sqrt(delta);
	t = (-coeff.y - root) / coeff.x;
	if (t >= 0.0 && cylinder_height(origin, ray, obj, t))
		return (t);
	t = (-coeff.y + root) / coeff.x;
	if (t >= 0.0 && cylinder_height(origin, ray, obj, t))
		return (t);
	return (-1.0);
}

static double  cylinder_cap(t_vector origin, t_vector ray, t_cylinder obj, double side)
{
	t_vector	center;
	t_vector	hit;
	double		denom;
	double		t;

	denom = vector_dot(ray, obj.normal);
	if (fabs(denom) < 1e-9)
		return (-1.0);
	center = vector_add (obj.coordinate, vector_coordinate(obj.normal,
			side * obj.height / 2.0));
	t = vector_dot(vector_sub(center, origin), obj.normal) / denom;
	if (t < 0.0)
		return (-1.0);
	hit = vector_sub(vector_add(origin, vector_coordinate(ray, t)), center);
	if (vector_dot(hit, hit) > pow(obj.diameter / 2.0, 2))
		return (-1.0);
	return (t);
}

static double	closest_hit(double a, double b)
{
	if (a < 0.0)
		return (b);
	if (b < 0.0)
		return (a);
	if (a < b)
		return (a);
	return (b);
}

double	cylinder_distance(t_vector origin, t_vector ray, t_cylinder obj)
{
	double		t;

	t = cylinder_side(origin, ray, obj);
	t = closest_hit(t, cylinder_cap(origin, ray, obj, 1.0));
	t = closest_hit(t, cylinder_cap(origin, ray, obj, -1.0));
	return (t);
}

bool	render_cylinder(t_vector point, int32_t i, t_data *scene, COLOR *pixel)
{
	t_cylinder	*cyl;
	t_vector	offset;
	t_vector	normal;
	double		projection;

	cyl = ((t_cylinder **)scene->objs)[i];
	offset = vector_sub(point, cyl->coordinate);
	projection = vector_dot(offset, cyl->normal);
	if (fabs(projection) > cyl->height / 2.0 - 1e-6) 
	{
		normal = cyl->normal;
		if (projection < 0.0)
			vector_inv(&normal);
	}
	else
		normal = vector_sub(offset, vector_coordinate(cyl->normal, projection));
	*pixel = render_point(point, scene, i, normal);
	return (true);
}
