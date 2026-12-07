#include "miniRT.h"

static int64_t	find_v_endpoint(t_fxaa *data, double reference,
		double threshold, int dir, t_data *scene)
{
	int64_t	i;
	double	diff;

	i = 1;
	while (i <= 8 && data->y + i * dir >= 0
		&& data->y + i * dir < scene->height)
	{
		diff = fabs(data->set[data->pos_m + i * dir] - reference);
		if (diff >= threshold)
			break ;
		i++;
	}
	return (i);
}

static int64_t	find_h_endpoint(t_fxaa *data, double reference,
		double threshold, int dir, t_data *scene)
{
	int64_t	i;
	double	diff;

	i = 1;
	while (i <= 8 && data->x + i * dir >= 0
		&& data->x + i * dir < scene->width)
	{
		diff = fabs(data->set[data->pos_m + i * dir] - reference);
		if (diff >= threshold)
			break ;
		i++;
	}
	return (i);
}

mlx_color	process_vertical(t_fxaa *data, t_data *scene)
{
	double	gradient_w;
	double	gradient_e;
	double	threshold;
	double	reference;
	double	offset;
	int64_t	dist[2];
	int		direction;
	mlx_color	result;
	int64_t	index;

	gradient_w = fabs(data->set[data->pos_m] - data->set[data->pos_w]);
	gradient_e = fabs(data->set[data->pos_m] - data->set[data->pos_e]);
	reference = data->set[data->pos_w];
	direction = -1;
	if (gradient_e > gradient_w)
	{
		reference = data->set[data->pos_e];
		direction = 1;
	}
	threshold = gradient_w;
	if (gradient_e > threshold)
		threshold = gradient_e;
	threshold *= 0.25;
	dist[0] = find_v_endpoint(data, reference, threshold, -1, scene);
	dist[1] = find_v_endpoint(data, reference, threshold, 1, scene);
	offset = 0.5 - (double)dist[0] / (dist[0] + dist[1]);
	offset *= direction;
	index = data->pos_m + direction;
	if (index < 0 || index >= scene->width * scene->height)
		return (scene->img_c[data->pos_m]);
	result.r = scene->img_c[data->pos_m].r * (1.0 - fabs(offset))
		+ scene->img_c[index].r * fabs(offset);
	result.g = scene->img_c[data->pos_m].g * (1.0 - fabs(offset))
		+ scene->img_c[index].g * fabs(offset);
	result.b = scene->img_c[data->pos_m].b * (1.0 - fabs(offset))
		+ scene->img_c[index].b * fabs(offset);
	result.a = scene->img_c[data->pos_m].a;
	return (result);
}

mlx_color	process_horizontal(t_fxaa *data, t_data *scene)
{
	double	gradient_n;
	double	gradient_s;
	double	threshold;
	double	reference;
	double	offset;
	int64_t	dist[2];
	int		direction;
	int64_t	index;
	mlx_color	result;

	gradient_n = fabs(data->set[data->pos_m] - data->set[data->pos_n]);
	gradient_s = fabs(data->set[data->pos_m] - data->set[data->pos_s]);
	reference = data->set[data->pos_n];
	direction = -1;
	if (gradient_s > gradient_n)
	{
		reference = data->set[data->pos_s];
		direction = 1;
	}
	threshold = gradient_n;
	if (gradient_s > threshold)
		threshold = gradient_s;
	threshold *= 0.25;
	dist[0] = find_h_endpoint(data, reference, threshold, -1, scene);
	dist[1] = find_h_endpoint(data, reference, threshold, 1, scene);
	offset = 0.5 - (double)dist[0] / (dist[0] + dist[1]);
	offset *= direction;
	index = data->pos_m + direction * scene->width;
	if (data->y + direction < 0 || data->y + direction >= scene->height)
		return (scene->img_c[data->pos_m]);
	result.r = scene->img_c[data->pos_m].r * (1.0 - fabs(offset))
		+ scene->img_c[index].r * fabs(offset);
	result.g = scene->img_c[data->pos_m].g * (1.0 - fabs(offset))
		+ scene->img_c[index].g * fabs(offset);
	result.b = scene->img_c[data->pos_m].b * (1.0 - fabs(offset))
		+ scene->img_c[index].b * fabs(offset);
	result.a = scene->img_c[data->pos_m].a;
	return (result);
}
