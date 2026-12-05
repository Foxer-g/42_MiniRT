#include "miniRT.h"

static	int64_t	find_v_endpoint(t_fxaa *data, double end, int dir, t_data *scene)
{
	int64_t	i;
	double	diff;

	i = 1;
	while (i <= 8 && data->y + i * dir >= 0 && data->y + i * dir < scene->width)
	{
		diff = fabs(data->set[data->pos_m + i * dir] - data->set[data->pos_m]);
		if (diff >= end)
			break ;
		i++;
	}
	return (i);
}

mlx_color	process_vertical(t_fxaa *data, t_data *scene)
{
	double	gradient_w;
	double	gradient_e;
	double	treshold;
	double	offset;
	int64_t	dist[2];

	gradient_w = fabs(data->set[data->pos_m] - data->set[data->pos_w]);
	gradient_e = fabs(data->set[data->pos_m] - data->set[data->pos_e]);
	treshold = gradient_w;
	if (gradient_e > treshold)
		treshold = gradient_e;
	treshold *= 0.25;
	dist[0] = find_v_endpoint(data, treshold, -1, scene);
	dist[1] = find_v_endpoint(data, treshold, 1, scene);
	offset = 0.5 - (double)dist[0] / (dist[0] + dist[1]);
	if (offset > 0)
		return (blend_color(scene->img_c[data->pos_m],
					scene->img_c[data->pos_m + 1], offset));
	return (blend_color(scene->img_c[data->pos_m],
				scene->img_c[data->pos_m - 1], -offset));
}

mlx_color	process_horizontal(t_fxaa *data, t_data *scene)
{
	double	gradient_n;
	double	gradient_s;

	gradient_n = fabs(data->set[data->pos_m] - data->set[data->pos_n]);
	gradient_s = fabs(data->set[data->pos_m] - data->set[data->pos_s]);
	(void)gradient_n;
	(void)gradient_s;
	return (scene->img_c[data->pos_m]);
}
