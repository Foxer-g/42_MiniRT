/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   back_fnct3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 14:05:09 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/09 07:17:03 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static uint16_t	get_size_st(t_kind type)
{
	if (type == OBJ_SPHERE)
		return (sizeof(t_sphere));
	if (type == OBJ_PLANE)
		return (sizeof(t_plane));
	if (type == OBJ_CYLINDER)
		return (sizeof(t_cylinder));
	return (UINT16_MAX);
}

bool	ad_data_scene_objects(void **arr, void *value, t_kind type)
{
	t_header	*header;
	void		*new_value;
	size_t		size;

	size = get_size_st(type);
	new_value = ft_calloc(size, 1);
	if (!new_value)
		return (true);
	ft_memcpy(new_value, value, size);
	header = (t_header *)*arr - 1;
	if (extend_fail(header, arr, new_value))
		return (true);
	header = (t_header *)*arr - 1;
	((void **)*arr)[header->count] = new_value;
	header->count++;
	return (false);
}

int	get_sign(const char *line, int *index)
{
	int	sign;

	sign = 1;
	while (line[*index] == '+' || line[*index] == '-')
	{
		if (line[*index] == '-')
			sign *= -1;
		(*index)++;
	}
	return (sign);
}

char	*objs_str(void **objs, int32_t index)
{
	if (((t_plane *)objs[index])->type == OBJ_PLANE)
		return ("Plane    :");
	else if (((t_plane *)objs[index])->type == OBJ_SPHERE)
		return ("Sphere   :");
	else if (((t_plane *)objs[index])->type == OBJ_CYLINDER)
		return ("Cylinder :");
	else
		return ("Uknown object : ");
}
