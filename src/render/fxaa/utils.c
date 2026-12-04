#include "miniRT.h"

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

bool    get_local_contrast(double *set, int64_t y, int64_t x, t_data *scene)
{
        double  to_process[5];
        double  range;

        to_process[0] = set[(y - (y > 0)) * scene->width + x];
        to_process[1] = set[y * scene->width + (x - (x > 0))];
        to_process[2] = set[y * scene->width + x];
        to_process[3] = set[(y + (y < scene->height - 1)) * scene->width + x];
        to_process[4] = set[y * scene->width + (x + (x < scene->width - 1))];
		range = l_max(to_process) - l_min(to_process);
		if (l_max(to_process) * 0.125 > 15.9375)
			return (range >= l_max(to_process) * 0.125);
		return (range >= 15.9375);
}
