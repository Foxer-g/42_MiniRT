#include "miniRT.h"

mlx_color	blend_color(mlx_color a, mlx_color b, double offset)
{
	mlx_color	res;

	res.r = a.r * (1.0 - offset) + b.r * offset;
	res.g = a.g * (1.0 - offset) + b.g * offset;
	res.b = a.b * (1.0 - offset) + b.b * offset;
	res.a = a.a;
	return (res);
}

static double	l_max(double *set)
{
	double	biggest;
	int32_t	i;

	biggest = set[0];
	i = 1;
	while (i < 5)
	{
		if (set[i] != -1.0 && set[i] > biggest)
			biggest = set[i];
		i++;
	}
	return (biggest);
}

static double	l_min(double *set)
{
	double	smallest;
	int32_t	i;

	smallest = set[0];
	i = 1;
	while (i < 5)
	{
		if (set[i] != -1.0 && set[i] < smallest)
			smallest = set[i];
		i++;
	}
	return (smallest);
}

bool	get_edge(t_fxaa *data)
{
	double	edge_v;
	double	edge_h;

	edge_v = fabs(0.25 * data->set[data->pos_nw] - 0.5 * data->set[data->pos_n]
		+ 0.25 * data->set[data->pos_ne]) + fabs(0.5 * data->set[data->pos_w]
		- data->set[data->pos_m] + 0.5 * data->set[data->pos_w])
		+ fabs(0.25 * data->set[data->pos_sw] - 0.5 * data->set[data->pos_s]
		+ 0.25 * data->set[data->pos_se]);
	edge_h = fabs(0.25 * data->set[data->pos_nw] - 0.5 * data->set[data->pos_w]
		+ 0.25 * data->set[data->pos_sw]) + fabs(0.5 * data->set[data->pos_n]
		- data->set[data->pos_m] + 0.5 * data->set[data->pos_s])
		+ fabs(0.25 * data->set[data->pos_ne] - 0.5 * data->set[data->pos_s]
		+ 0.25 * data->set[data->pos_se]);
	if (edge_h >= edge_v)
		return (true);
	return (false);
}

bool	get_local_contrast(t_fxaa *data)
{
	double	to_process[5];
	double	range;

	to_process[0] = data->set[data->pos_n];
	to_process[1] = data->set[data->pos_w];
	to_process[2] = data->set[data->pos_m];
	to_process[3] = data->set[data->pos_s];
	to_process[4] = data->set[data->pos_e];
	range = l_max(to_process) - l_min(to_process);
	if (l_max(to_process) * 0.125 > 15.9375)
		return (range >= l_max(to_process) * 0.125);
	return (range >= 15.9375);
}
