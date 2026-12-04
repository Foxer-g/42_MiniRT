/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fxaa_process.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: toespino <toespino@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:32:37 by toespino          #+#    #+#             */
/*   Updated: 2026/12/04 10:09:33 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

mlx_color	process_vertical(double *set, int64_t y, int64_t x, t_data *scene)
{
	if (fabs(set[y * scene->width + x] - set[y * scene->width + (x - (x > 0))])
			> fabs(set[y * scene->width + x] - set[y * scene->width
			+ (x + (x < scene->width - 1))]))
		return (render_west(set, y, x, scene));
	return(render_east(set, y, x, scene));
}

mlx_color	process_horizontal(double *set, int64_t y, int64_t x, t_data *scene)
{
	if (fabs(set[y * scene->width + x] - set[(y - (y > 0)) * scene->width + x])
			> fabs(set[y * scene->width + x] - set[(y + (y < scene->height - 1))
				* scene->width + x]))
		return (render_north(set, y, x, scene));
	return(render_south(set, y, x, scene));
}
