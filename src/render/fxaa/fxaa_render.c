#include "miniRT.h"

mlx_color	render_north(double *set, int64_t y, int64_t x, t_data *scene)
{
	(void) set;
	(void) y;
	(void) x;
	(void) scene;
	return ((mlx_color){.r = 6, .g = 148, .b = 148, .a = 255});
}

mlx_color	render_south(double *set, int64_t y, int64_t x, t_data *scene)
{
	(void) set;
	(void) y;
	(void) x;
	(void) scene;
	return ((mlx_color){.r = 255, .g = 192, .b = 103, .a = 255});
}

mlx_color	render_west(double *set, int64_t y, int64_t x, t_data *scene)
{
	(void) set;
	(void) y;
	(void) x;
	(void) scene;
	return ((mlx_color){.r = 228, .g = 0, .b = 120, .a = 255});
}

mlx_color	render_east(double *set, int64_t y, int64_t x, t_data *scene)
{
	(void) set;
	(void) y;
	(void) x;
	(void) scene;
	return ((mlx_color){.r = 0, .g = 255, .b = 255, .a = 255});
}
