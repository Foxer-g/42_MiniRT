/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:59:48 by toespino          #+#    #+#             */
/*   Updated: 2026/11/28 17:28:47 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_vector	generate_ray(int32_t x, int32_t y, t_data *scene)
{
	t_vector	forward;
	t_vector	up;
	t_vector	ray;
	double		fov;

	forward = scene->camera.orient_vector;
	up = vector_cross(forward, scene->reference);
	fov = tan(scene->camera.fov * M_PI / 360.0);
	ray = vector_add(forward,
			vector_coordinate(scene->reference,
				(2.0 * (x + 0.5 + scene->ren->offset_x)
					/ scene->width - 1.0) * fov));
	ray = vector_add(ray,
			vector_coordinate(up, (1.0 - 2.0
					* (y + 0.5 + scene->ren->offset_y) / scene->height)
				* fov * scene->height / scene->width));
	return (ray);
}

COLOR	render_point(VEC point, t_data *scene, uint64_t index, VEC normal)
{
	mlx_color	res;
	t_nc		no_cap;

	no_cap = get_color(point, scene, index, normal);
	res = color_cap(no_cap);
	return (res);
}

static bool	process_pixel(t_vector point, int32_t index, t_data *scene,
		mlx_color *pixel)
{
	if (((t_plane **)(scene->objs))[index]->type == OBJ_SPHERE)
		return (render_sphere(point, index, scene, pixel));
	else if (((t_plane **)(scene->objs))[index]->type == OBJ_CYLINDER)
		return (render_cylinder(point, index, scene, pixel));
	else if (((t_plane **)(scene->objs))[index]->type == OBJ_PLANE)
		return (render_plane(point, index, scene, pixel));
	return (false);
}

static bool	calculate_pixel(int32_t x, int32_t y, int64_t index, t_data *scene)
{
	t_vector	ray;
	t_vector	point;
	int64_t		to_render;
	double		distance;

	ray = generate_ray(x, y, scene);
	vector_normalize(&ray);
	to_render = get_ray_target(ray, scene, &distance);
	scene->img_c[index] = (mlx_color){.rgba = 0xFFFFFF};
	if (to_render == -1)
	{
		scene->img_c[index] = (mlx_color){0};
		return (true);
	}
	point = vector_coordinate(ray, distance);
	if (!process_pixel(point, to_render, scene, &(scene->img_c[index])))
		return (false);
	return (true);
}

bool	render(t_data *data)
{
	t_vector	up;
	int32_t		i[2];

	fix_data(data);
	up = (t_vector){0, 1, 0};
	if (fabs(data->camera.orient_vector.y) > 0.999)
		up = (t_vector){0, 0, 1};
	data->reference = vector_cross(up, data->camera.orient_vector);
	vector_normalize(&data->reference);
	i[0] = -1;
	if (!data->ren->stor.ctrl)
	{
		while (++i[0] < data->height)
		{
			i[1] = -1;
			while (++i[1] < data->width)
				if (!calculate_pixel(i[1], i[0],
						i[0] * data->width + i[1], data))
					return (error_generic(ERR_UNKNOW_OBJECT, __func__, true));
		}
	}
	if (generate_img(data))
		return (true);
	return (false);
}
