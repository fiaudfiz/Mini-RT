/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 12:39:58 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/05 20:32:28 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# ifndef WIN_WIDTH
#  define WIN_WIDTH 800
# endif

# ifndef TILE_SIZE
#  define TILE_SIZE 32
# endif

# ifndef WIN_HEIGHT
#  define WIN_HEIGHT 800
# endif

# define TILE_SIZE 32
# define TILES_X ((WIN_WIDTH + TILE_SIZE - 1) / TILE_SIZE)
# define TILES_Y ((WIN_HEIGHT + TILE_SIZE - 1) / TILE_SIZE)
# define NB_TILES (TILES_X * TILES_Y)

# define EPSILON 0.0001f

#include "shape.h"
#include "ray.h"
#include "light.h"
#include "render.h"
#include "pool.h"

typedef struct s_tile          t_tile;
typedef struct s_render_pool   t_render_pool;
typedef struct s_minirt        t_minirt;

typedef struct s_tile
{
	int x0;
	int	y0;
	int	xf;
	int	yf;
	int	index;
	t_render_pool *render;
}t_tile;

typedef struct s_render_pool
{
	t_tile tiles[NB_TILES];
	t_minirt *m;
	int pending;
	pthread_mutex_t mutex_render;
	pthread_cond_t	cond_pending;
}t_render_pool;


typedef struct  s_pixel
{
    int x;
    int y;
    t_color color;
} t_pixel;

typedef struct s_canva
{
    int width;
    int height;
    t_pixel **tab_of_pixel;
} t_canva;

typedef struct s_world
{
    t_light light; //tavleau si plusieurs lumieres
    t_scene scene;
    t_canva canva;
    int     total_shapes;
} t_world;

typedef struct  s_cam
{
    t_point position;
    t_matrix4 transformation;
    t_matrix4 inverse_transformation;
    t_color color;
    int h_size;
    int v_size;
    float view_angle;
    float   half_view;
    int     aspect;
    float   half_width;
    float   half_height;
    float   pixel_size;
} t_cam;

typedef struct s_minirt
{
    t_cam   camera;
    t_world world;
    void    *mlx;
    void    *win;
    void    *img;
    char    *addr;
    int     bits_per_pixel;
    int     line_lenght;
    int     endian;
    t_pool *pool;
    t_render_pool *render;
} t_minirt;


static inline bool    equal(float a, float b)
{
    if (fabsf(a - b) < EPSILON)
        return (true);
    return (false);
}


t_comps  prepare_computation(t_intersection *i, t_ray r,
            t_world world);
bool    intersect_world(t_world *world, t_ray r, t_intersections *xs);
t_color shade_hit(t_world w, t_comps comps);
bool    is_shadowed(t_world w, t_point p);
int	create_canva(t_minirt *minirt);
t_vec3 normal_at(t_world world, t_shape shape, t_point p);
t_vec3 normal_at_sphere(t_sphere s, t_point p);
t_color color_at(t_world w, t_ray r);
bool    intersect_world(t_world *world, t_ray ray, t_intersections *xs);
void    render(t_minirt *m);
t_ray   ray_for_pixel(t_cam c, int px, int py);
t_cam new_camera(int h_size_new, int v_size_new, float new_angle);
void	write_pixel(t_minirt *m, int x, int y, t_color color);
void	render_tile(void *arg);
void	render_frame(t_render_pool *render, t_pool *pool);
void	render_init(t_render_pool *render, t_minirt *minirt);
int	key_handler(int key, void *param);
int	close_handler(void *param);
int	handle_expose(void *param);
void    destroy_minirt(t_minirt *minirt);
bool    equal(float a, float b);

#endif