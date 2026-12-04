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

/*
** Camera basis: forward (view direction), right and up, all unit length.
** When the camera looks (almost) straight along its reference up vector,
** (0, 0, 1) is used instead so the basis never degenerates.
*/
bool	camera_basis(t_cam *cam, t_vector *forward,
	t_vector *right, t_vector *up)
{
	t_vector	reference_up;

	*forward = cam->orient_vector;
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

/*
** Yaw (beta) turns around the world vertical, pitch (alpha) around the
** camera right axis. Positive beta looks right, positive alpha looks up.
*/
static void	look_around(t_vector *forward, t_vector *right, t_ren *ren)
{
	t_vector	world_up;

	world_up = (t_vector){0, 1, 0};
	*forward = rotate_vector(*forward, world_up, ren->beta);
	*right = rotate_vector(*right, world_up, ren->beta);
	*forward = rotate_vector(*forward, *right, -ren->alpha);
}

/*
** The camera is always rebuilt from the orientation read in the scene file:
** yaw, then pitch, then roll (gamma) around the final view direction.
** Positive gamma rolls the camera clockwise. Only orient_vector and
** up_vector are written, so the position and the fov are left untouched.
*/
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
	cam->orient_vector = forward;
	cam->up_vector = up;
	return (true);
}

bool	update_camera(t_data *data)
{
	return (camera_rotate(&data->camera, &data->initial_camera, data->ren));
}

void	normalize_angles(t_ren *ren)
{
	ren->alpha = fmod(ren->alpha, 2.0 * M_PI);
	ren->beta = fmod(ren->beta, 2.0 * M_PI);
	ren->gamma = fmod(ren->gamma, 2.0 * M_PI);
}
