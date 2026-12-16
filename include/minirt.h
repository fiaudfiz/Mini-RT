/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 12:39:58 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 15:17:28 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# ifndef WIN_WIDTH
#  define WIN_WIDTH 600
# endif

# ifndef AA
#  define AA 2
# endif

# ifndef WIN_HEIGHT
#  define WIN_HEIGHT 600
# endif

# define EPSILON 0.0001f

# include <math.h>
# include <stdbool.h>
# include <stdint.h>
# include "shape.h"
# include "ray.h"
# include "light.h"
# include "render.h"

typedef struct s_ambiant
{
	t_color	color;
	float	ratio;
}	t_ambiant;

typedef struct s_pixel
{
    t_color color;
    int x;
    int y;
} t_pixel;

typedef struct s_canva
{
    t_pixel **tab_of_pixel;
    int width;
    int height;
} t_canva;

typedef struct s_world
{
    t_scene scene; //168
    t_canva canva; //16
    t_light light; //tavleau si plusieurs lumieres 28
    t_ambiant   ambiant; //16
    int     total_shapes; //4
} t_world;

typedef struct s_cam
{
    t_matrix4 transformation; //64
    t_matrix4 inverse_transformation; //64
    t_point position; //12
    t_color color; //12
    t_vec3  direction; //12
    int h_size; //4
    int v_size; //4
    int     aspect; //4 
    float view_angle; //4
    float   half_view; //4
    float   half_width; //4
    float   half_height; //4
    float   pixel_size; //4
} t_cam;

typedef struct s_minirt
{
    t_world world; //232
    t_cam   camera; //196
    void    *mlx; //8
    void    *win; //8
    void    *img; //8
    char    *addr; //8
    int     bits_per_pixel; //4
    int     line_lenght; //4 
    int     endian; //4
} t_minirt;


static inline bool	equal(float a, float b)
{
	return (fabsf(a - b) < EPSILON);
}

/* ===================== RENDU (pipeline principal) ===================== */
void	render(t_minirt *m);
t_ray	ray_for_pixel(t_cam c, int px, int py);
t_color	color_at(const t_world *w, t_ray r);
t_comps	prepare_computation(t_intersection *i, t_ray r, const t_world *world);
t_color	shade_hit(const t_world *w, t_comps comps);
void	write_pixel(t_minirt *m, int x, int y, t_color color);

/* ===================== CAMERA ===================== */
t_cam	new_camera(int h_size_new, int v_size_new, float new_angle,
			t_point position, t_vec3 direction);

/* ===================== INTERSECTIONS : rayon principal ===================== */
bool	closest_hit(const t_world *w, const t_ray *r, t_intersection *out);
void	closest_sphere(const t_world *w, const t_ray *ray,
			t_intersection *best);
void	closest_pool(const t_world *w, t_shape_type type,
			const t_ray *r, t_intersection *best);

/* ===================== INTERSECTIONS : tests par forme ===================== */
float	sphere_hit_slow(const t_sphere *s, const t_ray *ray);
float	plane_hit_t(const t_plane *p, const t_ray *r);
float	triangle_hit_t(const t_triangle *tr, const t_ray *r);
float	cylinder_hit_t(const t_cylinder *c, const t_ray *r);

/* ===================== OMBRES ===================== */
bool	is_shadowed(const t_world *w, t_point p);
bool	sphere_blocks(const t_world *w, const t_ray *ray, float dist);
bool	blocked_pool(const t_world *w, t_shape_type type,
			const t_ray *r, float dist);

/* ===================== BOITES ENGLOBANTES ===================== */
bool	hit_box(const t_aabb *b, const t_ray *ray, float max_t);
t_aabb	shape_box(const t_scene *s, t_shape_type type, uint32_t i);
void	build_boxes(t_scene *s);

/* ===================== FORMES / CACHE ===================== */
void	sphere_update_cache(t_sphere *s);
t_vec3	normal_at(const t_world *world, t_shape shape, t_point p);

/* ===================== FENETRE / EVENEMENTS (MiniLibX) ===================== */
int		create_canva(t_minirt *minirt);
int		key_handler(int key, void *param);
int		close_handler(void *param);
int		handle_expose(void *param);
void	destroy_minirt(t_minirt *minirt);

static inline float	sphere_hit_t(const t_sphere *s, const t_ray *ray)
{
	t_vec3	oc;
	float	h;
	float	disc;

	if (!s->uniform)
		return (sphere_hit_slow(s, ray));
	oc = sub_point(ray->origin, s->world_center);
	h = dot(oc, ray->direction);
	disc = h * h - (dot(oc, oc) - s->r2);
	if (disc < 0.0f)
		return (-1.0f);
	disc = sqrtf(disc);
	if (-h - disc > EPSILON)
		return (-h - disc);
	if (-h + disc > EPSILON)
		return (-h + disc);
	return (-1.0f);
}

#endif