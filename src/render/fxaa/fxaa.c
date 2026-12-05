#include "miniRT.h"

static t_fxaa	*fxaa_init(double *set, int64_t x, int64_t y, t_data *scene)
{
	t_fxaa	*res;

	res = ft_calloc(1, sizeof(t_fxaa));
	if (!res)
		return (NULL);
	res->set = set;
	res->x = x;
	res->y = y;
	res->pos_m = y * scene->width + x;
	res->pos_n = (y - (y > 0)) * scene->width + x;
	res->pos_s = (y + (y < scene->height - 1)) * scene->width + x;
	res->pos_e = y * scene->width + (x + (x < scene->width - 1));
	res->pos_w = y * scene->width + (x - (x > 0));
	res->pos_ne = (y - (y > 0)) * scene->width + (x + (x < scene->width - 1));
	res->pos_nw = (y - (y > 0)) * scene->width + (x - (x > 0));
	res->pos_se = (y + (y < scene->height - 1)) * scene->width +
		(x + (x < scene->width - 1));
	res->pos_sw = (y + (y < scene->height - 1)) * scene->width + (x - (x > 0));
	return (res);
}

static double	*to_luminance(t_data *scene)
{
	double		*res;
	mlx_color	tmp;
	int64_t		i;
	int64_t		j;

	res = ft_calloc(scene->width * scene->height, sizeof(double));
	if (!res)
		return (NULL);
	i = 0;
	while (i < scene->height)
	{
		j = 0;
		while (j < scene->width)
		{
			tmp = scene->img_c[i * scene->width + j];
			res[i * scene->width + j] = tmp.r * 0.299
				+ tmp.g * 0.587
				+ tmp.b * 0.114;
			j++;
		}
		i++;
	}
	return (res);
}

static mlx_color	update_pixel(t_fxaa *data, t_data *scene)
{
	if (get_local_contrast(data))
	{
		if (get_edge(data))
			return (process_horizontal(data, scene));
		return (process_vertical(data, scene));
	}
	return (scene->img_c[data->pos_m]);
}

bool	fxaa(t_data *scene)
{
	double	*set;
	t_fxaa	*data;
	int64_t	i;
	int64_t	j;

	set = to_luminance(scene);
	if (!set)
		return (false);
	i = -1;
	while (++i < scene->height)
	{
		j = -1;
		while (++j < scene->width)
		{
			data = fxaa_init(set, j, i, scene);
			if (!data)
				free(set);
			if (!data)
				return (false);
			scene->img_c[data->pos_m] = update_pixel(data, scene);
			free(data);
		}
	}
	free(set);
	return (true);
}
