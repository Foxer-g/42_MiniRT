#ifndef FXAA_H
# define FXAA_H

# include "miniRT.h"

typedef struct	s_fxaa
{
	double	*set;
	int64_t	x;
	int64_t	y;
	int64_t pos_m;
	int64_t	pos_n;
	int64_t	pos_s;
	int64_t	pos_e;
	int64_t	pos_w;
	int64_t	pos_ne;
	int64_t	pos_nw;
	int64_t	pos_se;
	int64_t	pos_sw;
} t_fxaa;

bool		fxaa(t_data *scn);
bool		get_local_contrast(t_fxaa *data);
bool		get_edge(t_fxaa *data);
mlx_color	blend_color(mlx_color a, mlx_color b, double offset);
mlx_color	process_vertical(t_fxaa *data, t_data *scene);
mlx_color	process_horizontal(t_fxaa *data, t_data *scene);

#endif
