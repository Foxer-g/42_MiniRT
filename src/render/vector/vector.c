/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 04:55:00 by toespino          #+#    #+#             */
/*   Updated: 2026/12/01 17:39:41 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	vector_norm(t_vector vec)
{
	return (sqrt(pow(vec.x, 2) + pow(vec.y, 2) + pow(vec.z, 2)));
}

bool	vector_normalize(t_vector *vec)
{
	double	norm;

	norm = vector_norm(*vec);
	if (norm < 1e-12) // pour eviter division par 0
		return (false);
	vec->x /= norm;
	vec->y /= norm;
	vec->z /= norm;
	return (true);
}

void	vector_inv(t_vector *vec)
{
	vec->x = -vec->x;
	vec->y = -vec->y;
	vec->z = -vec->z;
}

t_vector	vector_coordinate(t_vector vec, double t)
{
	t_vector	res;

	res.x = vec.x * t;
	res.y = vec.y * t;
	res.z = vec.z * t;
	return (res);
}
