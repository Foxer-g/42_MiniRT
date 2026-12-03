#include "miniRT.h"

double	*to_luminance(t_data *scene) {
	int64_t		i = 0, j;
	mlx_color	tmp;
	double		*res;

	res = ft_calloc(scene->width * scene->height, sizeof(double));
	if (!res)
		return (NULL);
	while (i < scene->height) {
		j = 0;
		while (j < scene->width) {
			tmp = scene->img_c[i * scene->width + j];
			res[i * scene->width + j] = tmp.r * 0.299 + tmp.g * 0.587 + tmp.b * 0.114;
			j++;
		}
		i++;
	}
	return (res);
}
