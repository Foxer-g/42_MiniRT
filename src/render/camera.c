/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:43:19 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 06:15:13 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

bool	camera_basis(t_cam *cam, t_vector *forward,
	t_vector *right, t_vector *up)
{
	t_vector	reference_up;

	*forward = cam->orient;
	reference_up = cam->up_vector;
	if (!vector_normalize(forward) || !vector_normalize(&reference_up))
		return (false);
	if (fabs(vector_dot(reference_up, *forward)) > 0.999)
		reference_up = (t_vector){0, 0, 1};
	*right = vector_cross(reference_up, *forward);
	if (!vector_normalize(right))
		return (false);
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

static void	look_around(t_vector *forward, t_vector *right, t_ren *ren)
{
	t_vector	world_up;

	world_up = (t_vector){0, 1, 0};
	*forward = rotate_vector(*forward, world_up, ren->beta);
	*right = rotate_vector(*right, world_up, ren->beta);
	*forward = rotate_vector(*forward, *right, -ren->alpha);
}

bool	camera_rotate(t_cam *cam, t_cam *initial, t_ren *ren)
{
	t_vector	forward;
	t_vector	right;
	t_vector	up;

	if (!camera_basis(initial, &forward, &right, &up))
		return (false);
	look_around(&forward, &right, ren);
	up = vector_cross(forward, right);
	up = rotate_vector(up, forward, -ren->gamma);
	if (!vector_normalize(&forward) || !vector_normalize(&up))
		return (false);
	cam->orient = forward;
	cam->up_vector = up;
	return (true);
}

bool	update_camera(t_data *data)
{
	return (camera_rotate(&data->camera, &data->initial_camera, data->ren));
}
