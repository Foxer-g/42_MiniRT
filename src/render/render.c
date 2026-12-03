/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 12:59:48 by toespino          #+#    #+#             */
/*   Updated: 2026/12/02 18:05:58 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

// static t_vector	generate_ray(int32_t x, int32_t y, t_data *scene)
// {
// 	t_vector	forward;
// 	t_vector	up;
// 	t_vector	ray;
// 	double		fov;

// 	forward = scene->camera.orient_vector;
// 	up = vector_cross(forward, scene->right);
// 	fov = tan(scene->camera.fov * M_PI / 360.0);
// 	ray = vector_add(forward,
// 			vector_coordinate(scene->right,
// 				(2.0 * (x + 0.5 + scene->ren->offset_x)
// 					/ scene->width - 1.0) * fov));
// 	ray = vector_add(ray,
// 			vector_coordinate(up, (1.0 - 2.0
// 					* (y + 0.5 + scene->ren->offset_y) / scene->height)
// 				* fov * scene->height / scene->width));
// 	return (ray);
// }

static t_vector	generate_ray(int32_t x, int32_t y, t_data *scene)
{
	t_vector	forward;
	t_vector	right;
	t_vector	ray;
	double		fov;

	forward = scene->camera.orient_vector;
	right = vector_cross(forward, scene->right);
	fov = tan(scene->camera.fov * M_PI / 360.0);
	ray = vector_add(forward,
			vector_coordinate(scene->right,
				(2.0 * (x + 0.5 + scene->ren->offset_x)
					/ scene->width - 1.0) * fov));
	ray = vector_add(ray,
			vector_coordinate(right, (1.0 - 2.0
					* (y + 0.5 + scene->ren->offset_y) / scene->height)
				* fov * scene->height / scene->width));
	return (ray);
}

// static t_vector generate_ray(int32_t x, int32_t y, t_data *scene)
// {
//     t_vector forward;
//     t_vector right;
//     t_vector up;
//     t_vector ray;
// 	double param[3];

// 	if (!camera_basis(&scene->camera, &forward, &right, &up))
//         return ((t_vector){0});
//     param[0] = tan(scene->camera.fov * M_PI / 360.0);
//     param[1] = (2.0 * (x + 0.5 + scene->ren->offset_x)
//         / scene->width - 1.0) * param[0];
//     param[2] = (1.0 - 2.0 * (y + 0.5 + scene->ren->offset_y)
//         / scene->height) * param[0] * scene->height / scene->width;
//     ray = vector_add(forward, vector_coordinate(right, param[1]));
//     ray = vector_add(ray, vector_coordinate(up, param[2]));
//     return (ray);
// }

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
	if (!vector_normalize(&ray))
		return (false);
	to_render = get_ray_target(ray, scene, &distance);
	scene->img_c[index] = (mlx_color){.rgba = 0xFFFFFF};
	scene->img_c[index] = (mlx_color){.rgba = RGBA_MAG};
	if (to_render == -1)
	{
		scene->img_c[index] = (mlx_color){0};
		return (true);
	}
	point = vector_add(scene->camera.coordinate,
			vector_coordinate(ray, distance));
	if (!process_pixel(point, to_render, scene, &(scene->img_c[index])))
		return (false);
	return (true);
}

bool	render(t_data *data)
{
	t_vector	up;
	int64_t		i;
	int64_t		j;

	up = (t_vector){0, 1, 0};
	if (fabs(data->camera.orient_vector.y) > 0.999)
		up = (t_vector){0, 0, 1};
	data->right = vector_cross(up, data->camera.orient_vector);
	vector_normalize(&data->right);
	i = -1;
	if (!data->ren->stor.ctrl)
	{
		while (++i < data->height)
		{
			j = -1;
			while (++j < data->width)
				if (!calculate_pixel(j, i, i * data->width + j, data))
					return (error_generic(ERR_CALCUL_INCORECT, __func__, true));
		}
	}
	if (generate_img(data))
		return (true);
	return (false);
}
