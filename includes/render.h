/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 10:47:17 by toespino          #+#    #+#             */
/*   Updated: 2026/12/01 16:23:55 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# define VEC t_vector
# define COLOR mlx_color

bool		render(t_data *scene);
COLOR		render_point(VEC point, t_data *scene, uint64_t index, VEC normal);

bool		ff_free(void *input);
int64_t		get_ray_target(VEC ray, t_data *scene, double *distance);
t_nc		get_color(t_vector point, t_data *scene,
				uint64_t index, t_vector normal);

bool		render_sphere(VEC ray, int32_t i, t_data *scene, COLOR *pixel);
bool		sphere_intersect(VEC ray, t_sphere obj);
double		sphere_distance(t_vector origin, t_vector ray, t_sphere obj);

bool		render_cylinder(VEC ray, int32_t i, t_data *scene, COLOR *pixel);
bool		cylinder_intersect(VEC ray, t_cylinder obj);
double		cylinder_distance(t_vector origin, t_vector ray, t_cylinder obj);

bool		render_plane(VEC ray, int32_t i, t_data *scene, COLOR *pixel);
bool		plane_intersect(VEC ray, t_plane obj);
double		plane_distance(t_vector origin, t_vector ray, t_plane obj);

COLOR		color_incident(COLOR base, COLOR to_add, double r, double bright);
COLOR		color_cap(t_nc to_cap);
void		light_add(t_nc *base, COLOR to_add);

double		vector_norm(VEC vec);
void		vector_inv(VEC *vec);
bool		vector_normalize(t_vector *vec);
VEC			vector_sub(VEC vec1, VEC vec2);
VEC			vector_add(VEC vec1, VEC vec2);
double		vector_dot(VEC vec1, VEC vec2);
t_vector	vector_cross(t_vector a, t_vector b);
VEC			vector_coordinate(VEC vec, double t);



//===================//

bool		camera_basis(t_cam *cam, t_vector *forward,
	t_vector *right, t_vector *up);
bool		camera_rotate(t_cam *cam, t_cam *initial,
	t_ren *ren, t_vector world_up);
bool		update_camera(t_data *data);
t_vector	rotate_vector(t_vector vec, t_vector axis, double angle);
//==================//

#endif
