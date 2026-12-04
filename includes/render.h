/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 10:47:17 by toespino          #+#    #+#             */
/*   Updated: 2026/12/04 10:01:14 by toespino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# define VEC t_vector
# define COLOR mlx_color

bool	render(t_data *scene);
COLOR	render_point(VEC point, t_data *scene, uint64_t index, VEC normal);

bool	ff_free(void *imput);
void	create_img(t_data *scene);
int64_t	get_ray_target(VEC ray, t_data *scene, double *distance);
t_nc	get_color(VEC point, t_data *scene, uint64_t index, VEC normal);

bool	render_sphere(VEC ray, int32_t i, t_data *scene, COLOR *pixel);
double	sphere_distance(VEC origin, VEC ray, t_sphere obj);

bool	render_cylinder(VEC ray, int32_t i, t_data *scene, COLOR *pixel);
double	cylinder_distance(VEC origin, VEC ray, t_cylinder obj);

bool	render_plane(VEC ray, int32_t i, t_data *scene, COLOR *pixel);
double	plane_distance(VEC origin, VEC ray, t_plane obj);

COLOR	color_incident(COLOR base, COLOR to_add, double r, double bright);
COLOR	color_cap(t_nc to_cap);
void	light_add(t_nc *base, COLOR to_add);

double	vector_norm(VEC vec);
void	vector_inv(VEC *vec);
bool	vector_normalize(VEC *vec);
VEC		vector_sub(VEC vec1, VEC vec2);
VEC		vector_add(VEC vec1, VEC vec2);
double	vector_dot(VEC vec1, VEC vec2);
VEC		vector_cross(VEC a, VEC b);
VEC		vector_coordinate(VEC vec, double t);

//===================//

bool	camera_basis(t_cam *cam, VEC *forward, VEC *right, VEC *up);
bool	camera_rotate(t_cam *cam, t_cam *initial, t_ren *ren);
void	normalize_angles(t_ren *ren);
bool	update_camera(t_data *data);
VEC		rotate_vector(VEC vec, VEC axis, double angle);
//==================//

bool	fxaa(t_data *scn);
bool	get_local_contrast(double *set, int64_t y, int64_t x, t_data *scene);
bool	get_edge(double *set, int64_t y, int64_t x, t_data *scene);
COLOR	process_vertical(double *set, int64_t y, int64_t x, t_data *scene);
COLOR	process_horizontal(double *set, int64_t y, int64_t x, t_data *scene);
COLOR	render_north(double *set, int64_t y, int64_t x, t_data *scene);
COLOR	render_south(double *set, int64_t y, int64_t x, t_data *scene);
COLOR	render_west(double *set, int64_t y, int64_t x, t_data *scene);
COLOR	render_east(double *set, int64_t y, int64_t x, t_data *scene);

//==================//

#endif
