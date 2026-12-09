/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/25 13:52:35 by toespino          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

#define PL t_plane
#define CY t_cylinder
#define SP t_sphere
#define PL_D plane_distance
#define CY_D cylinder_distance
#define SP_D sphere_distance

bool	ff_free(void *input)
{
	free(input);
	return (false);
}

int64_t	get_ray_target(t_vector ray, t_data *s, double *distance)
{
	double	closest;
	double	res;
	int64_t	i;
	int64_t	index;

	closest = DBL_MAX;
	i = -1;
	index = -1;
	while (((void **)s->objs)[++i])
	{
		res = -1.0;
		if (((PL *)((void **)s->objs)[i])->type == OBJ_SPHERE)
			res = SP_D(s->camera.coordinate, ray, *(SP *)((void **)s->objs)[i]);
		else if (((PL *)((void **)s->objs)[i])->type == OBJ_CYLINDER)
			res = CY_D(s->camera.coordinate, ray, *(CY *)((void **)s->objs)[i]);
		else if (((PL *)((void **)s->objs)[i])->type == OBJ_PLANE)
			res = PL_D(s->camera.coordinate, ray, *(PL *)((void **)s->objs)[i]);
		if (res > 0.0 && res < closest)
		{
			closest = res;
			index = i;
		}
	}
	*distance = closest;
	return (index);
}

static bool	intersect_ray(t_vector origin, t_vector ray,
		uint64_t index, t_data *scene)
{
	uint64_t	i;
	double		t;

	i = 0;
	while (((void **)scene->objs)[i])
	{
		t = -1.0;
		if (i != index)
		{
			if (((t_plane *)((void **)scene->objs)[i])->type == OBJ_SPHERE)
				t = sphere_distance(origin, ray,
						*(t_sphere *)((void **)scene->objs)[i]);
			else if (((t_plane *)((void **)scene->objs)[i])->type ==
					OBJ_CYLINDER)
				t = cylinder_distance(origin, ray,
						*(t_cylinder *)((void **)scene->objs)[i]);
			else if (((t_plane *)((void **)scene->objs)[i])->type == OBJ_PLANE)
				t = plane_distance(origin, ray,
						*(t_plane *)((void **)scene->objs)[i]);
		}
		if (t > 0.000001 && t < 1.0)
			return (true);
		i++;
	}
	return (false);
}

static t_vector	face_viewer(t_vector point, t_data *scene, t_vector normal)
{
	t_vector	view;

	view = vector_sub(point, scene->camera.coordinate);
	if (vector_dot(normal, view) > 0.0)
		vector_inv(&normal);
	return (normal);
}

t_nc	get_color(t_vector point, t_data *scene, uint64_t index,
	t_vector normal)
{
	double		incidence;
	double		denom;
	t_vector	light_ray;
	t_nc		res;

	res = (t_nc){0};
	light_add(&res, color_incident(((t_plane **)scene->objs)[index]->color,
			scene->ambient.color, 1.0, scene->ambient.brightness));
	normal = face_viewer(point, scene, normal);
	light_ray = vector_sub(scene->lights.coordinate, point);
	incidence = vector_dot(normal, light_ray);
	if (incidence <= 0.0 || intersect_ray(point, light_ray, index, scene))
		return (res);
	denom = sqrt(vector_dot(normal, normal) * vector_dot(light_ray, light_ray));
	if (denom == 0.0)
		return (res);
	incidence /= denom;
	light_add(&res, color_incident(((t_plane **)scene->objs)[index]->color,
			scene->lights.color, incidence, scene->lights.brightness));
	return (res);
}
