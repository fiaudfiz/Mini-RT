/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:10:59 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/05 20:39:13 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ray.h"
#include "mlx.h"
#include <stdio.h>
#include <time.h>
#include "pool.h"

void	render_init(t_render_pool *render, t_minirt *minirt)
{
	int	i;
	int	x;
	int	y;

	render->m = minirt;
	render->pending = 0;
	pthread_mutex_init(&render->mutex_render, NULL);
	pthread_cond_init(&render->cond_pending, NULL);
	i = 0;
	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
            render->tiles[i].render = render;
            render->tiles[i].index = i;
			render->tiles[i].x0 = x;
			render->tiles[i].y0 = y;
			render->tiles[i].xf = x + TILE_SIZE;
			render->tiles[i].yf = y + TILE_SIZE;
			if (render->tiles[i].xf > WIN_WIDTH)
				render->tiles[i].xf = WIN_WIDTH;
			if (render->tiles[i].yf > WIN_HEIGHT)
				render->tiles[i].yf = WIN_HEIGHT;
			x += TILE_SIZE;
			i++;
		}
		y += TILE_SIZE;
	}
}

void	render_frame(t_render_pool *render, t_pool *pool)
{
	int	i;
	struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
	pthread_mutex_lock(&render->mutex_render);
	render->pending = NB_TILES;
	pthread_mutex_unlock(&render->mutex_render);
	i = 0;
	while (i < NB_TILES)
	{
		pool_submit(pool, render_tile, &render->tiles[i]);
		i++;
	}
	pthread_mutex_lock(&render->mutex_render);
	while (render->pending > 0)
		pthread_cond_wait(&render->cond_pending, &render->mutex_render);
	pthread_mutex_unlock(&render->mutex_render);
	clock_gettime(CLOCK_MONOTONIC, &end);
    printf("Render time: %.3f seconds\n",
        (end.tv_sec - start.tv_sec)
        + (end.tv_nsec - start.tv_nsec) / 1000000000.0);
}


void	render_tile(void *arg)
{
	t_tile		*tile;
	t_render_pool	*render;
	t_minirt	*minirt;
	int			x;
	int			y;
    t_color     color;
    t_ray       ray;

	tile = (t_tile *)arg;
	render = tile->render;
	minirt = render->m;
	y = tile->y0;
	while (y < tile->yf)
	{
		x = tile->x0;
		while (x < tile->xf)
		{
			ray = ray_for_pixel(minirt->camera, x, y);
            color = color_at(minirt->world, ray);
            write_pixel(minirt, x, y, color);
			x++;
		}
		y++;
	}
	pthread_mutex_lock(&render->mutex_render);
	render->pending--;
	if (render->pending == 0)
		pthread_cond_signal(&render->cond_pending);
	pthread_mutex_unlock(&render->mutex_render);
}

bool	intersect_world(t_world *world, t_ray ray, t_intersections *xs)
{
	t_shape		*shape;
	t_sphere	*spheres;
	t_plane		*planes;
	t_triangle	*triangles;
	uint32_t	i;

	i = 0;
	while (i < world->scene.shape_count)
	{
		shape = &world->scene.shapes[i];
		if (shape->type == SHAPE_SPHERE)
		{
			spheres = world->scene.pools[SHAPE_SPHERE].data;
			if (!intersect_sphere(xs, &spheres[shape->index],
					*shape, &ray))
				return (false);
		}
		else if (shape->type == SHAPE_PLANE)
		{
			planes = world->scene.pools[SHAPE_PLANE].data;
			if (!intersect_plane(xs, &planes[shape->index],
					*shape, &ray))
				return (false);
		}
		/*else if (shape->type == SHAPE_CYLINDER)
		{
			if (!intersect_cylinder(xs, *shape, ray))
				return (false);
		}*/
		else if (shape->type == SHAPE_TRIANGLE)
		{
			triangles = world->scene.pools[SHAPE_TRIANGLE].data;
			if (!intersect_triangle(xs, &triangles[shape->index], *shape, &ray))
				return (false);
		}
		else
			return (false);
		i++;
	}
	return (true);
}

t_ray   ray_for_pixel(t_cam c, int px, int py)
{
    float       world_x;
    float       world_y;
    float       x_offset;
    float       y_offset;
    t_ray       new;
    t_point     pixel;

    x_offset = (px + 0.5f) * c.pixel_size;
    y_offset = (py + 0.5f) * c.pixel_size;
    world_x = c.half_width - x_offset;
    world_y = c.half_height - y_offset;
    pixel.x = world_x;
    pixel.y = world_y;
    pixel.z = -1.0f;
    pixel = mult_matrix4_point(c.inverse_transformation, pixel);
    pixel.x += c.position.x;
    pixel.y += c.position.y;
    pixel.z += c.position.z;
    new.origin = c.position;
    new.direction = normalize_vec3(sub_point(pixel, new.origin));
    return (new);
}

void    render(t_minirt *m)
{
    int     x;
    int     y;
    t_ray   ray;
    t_color color;
    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    y = 0;
    while (y < m->world.canva.height)
    {
        x = 0;
        while (x < m->world.canva.width)
        {
            ray = ray_for_pixel(m->camera, x, y);
            if ((x == 0 && y == 0) || (x == 500 && y == 500))
            {
                printf("Pixel: %d %d\n", x, y);
                printf("Origin: %f %f %f\n",
                    ray.origin.x, ray.origin.y, ray.origin.z);
                printf("Direction: %f %f %f\n",
                ray.direction.x, ray.direction.y, ray.direction.z);
            }
            color = color_at(m->world, ray);
            write_pixel(m, x, y, color);
            x++;
        }
        y++;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("Render time: %.3f seconds\n",
        (end.tv_sec - start.tv_sec)
        + (end.tv_nsec - start.tv_nsec) / 1000000000.0);
    mlx_put_image_to_window(m->mlx, m->win, m->img, 0, 0);
}