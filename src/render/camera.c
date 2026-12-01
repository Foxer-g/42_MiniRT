/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:43:19 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/01 17:38:39 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

bool	update_camera(t_data *data)
{
	data->camera = data->initial_camera;
	return (camera_rotate(&data->camera, &data->initial_camera,
			data->ren, data->right));
}

// bool	camera_basis(t_cam *cam, t_vector *forward,
// 	t_vector *right, t_vector *up)
// {
// 	*forward = cam->orient_vector;
// 	if (!vector_normalize(forward))
// 		return (false);
// 	*right = vector_cross(cam->up_vector, *forward);
// 	//*right = vector_cross(*forward, cam->up_vector); //version inverser
// 	if (!vector_normalize(right))
// 		return (false);
// 	*up = vector_cross(*forward, *right);
// 	//*up = vector_cross(right, *forward); //version inverser
// 	if (!vector_normalize(up))
// 		return (false);
// 	return (true);
// }

bool	camera_basis(t_cam *cam, t_vector *forward,
	t_vector *right, t_vector *up)
{
	t_vector	reference_up;

	*forward = cam->orient_vector;
	if (!vector_normalize(forward))
		return (false);
	reference_up = cam->up_vector;
	if (!vector_normalize(&reference_up))
		return (false);
	*right = vector_cross(reference_up, *forward);
	if (!vector_normalize(right))
	{
		reference_up = (t_vector){0, 0, 1};
		*right = vector_cross(reference_up, *forward);
		if (!vector_normalize(right))
			return (false);
	}
	*up = vector_cross(*forward, *right);
	return (vector_normalize(up));
}

t_vector	rotate_vector(t_vector vec, t_vector axis, double angle)
{
	t_vector	result;
	double		dot;
	double		cos_a;
	double		sin_a;

	if (!vector_normalize(&axis))
		return (vec);
	cos_a = cos(angle);
	sin_a = sin(angle);
	dot = vector_dot(vec, axis);
	result = vector_add(vector_coordinate(vec, cos_a),
			vector_coordinate(vector_cross(axis, vec), sin_a));
	result = vector_add(result, vector_coordinate(axis, dot * (1.0 - cos_a)));
	return (result);
}

bool	camera_rotate(t_cam *cam, t_cam *initial, t_ren *ren, t_vector world_up)
{
	t_vector	vec[3]; //0 = forward, 1 = right, 2 = up

	*cam = *initial;
	if (!vector_normalize(&world_up))
		return (false);
	vec[0] = initial->orient_vector;
	vec[2] = initial->up_vector;
	if (!vector_normalize(&vec[0]))
		return (false);
	vec[0] = rotate_vector(vec[0], world_up, ren->beta);
	vec[2] = rotate_vector(vec[2], world_up, ren->beta);
	vec[1] = vector_cross(vec[2], vec[0]);
	if (!vector_normalize(&vec[1]))
		return (false);
	vec[0] = rotate_vector(vec[0], vec[1], ren->alpha);
	vec[2] = rotate_vector(vec[2], vec[1], ren->alpha);
	vec[2] = rotate_vector(vec[2], vec[0], ren->gamma);
	if (!vector_normalize(&vec[0]))
		return (false);
	vec[2] = vector_cross(vec[2], vec[0]);
	if (!vector_normalize(&vec[1]))
		return (false);
	vec[2] = vector_cross(vec[0], vec[1]);
	if (!vector_normalize(&vec[2]))
		return (false);
	cam->orient_vector = vec[0];
	cam->up_vector = vec[2];
	return (true);
}

// scene->camera = scene->initial_camera;
// void	camera_rotate(t_cam *cam, t_ren *ren, t_vector world_up)
// {
//     t_vector right;

// 	//yaw
// 	cam->orient_vector = rotate_vector(cam->orient_vector, world_up, ren->beta);
//     cam->up_vector = rotate_vector(cam->up_vector, world_up, ren->beta);
// 	//pitch
// 	right = vector_cross(cam->orient_vector, cam->up_vector);
//     vector_normalize(&right);
//     cam->orient_vector = rotate_vector(cam->orient_vector, right, ren->alpha);
//     cam->up_vector = rotate_vector(cam->up_vector, right, ren->alpha);
// 	//roll
// 	cam->up_vector = rotate_vector(cam->up_vector, cam->orient_vector, ren->gamma);
//     vector_normalize(&cam->orient_vector);
//     vector_normalize(&cam->up_vector);
// }
