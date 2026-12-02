/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:10:59 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/02 18:01:13 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ray.h"
#include "mlx.h"
#include <stdio.h>
#include <time.h>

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
					*shape, ray))
				return (false);
		}
		else if (shape->type == SHAPE_PLANE)
		{
			planes = world->scene.pools[SHAPE_PLANE].data;
			if (!intersect_plane(xs, planes[shape->index],
					*shape, ray))
				return (false);
		}
		else if (shape->type == SHAPE_CYLINDER)
		{
			if (!intersect_cylinder(xs, *shape, ray))
				return (false);
		}
		else if (shape->type == SHAPE_TRIANGLE)
		{
			triangles = world->scene.pools[SHAPE_TRIANGLE].data;
			if (!intersect_triangle(xs, triangles[shape->index], *shape, ray))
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
    t_matrix4  inv;

    x_offset = (px + 0.5f) * c.pixel_size;
    y_offset = (py + 0.5f) * c.pixel_size;
    world_x = c.half_width - x_offset;
    world_y = c.half_height - y_offset;
    pixel.x = world_x;
    pixel.y = world_y;
    pixel.z = -1.0f;
    inv = inverse(c.transformation);
    pixel = mult_matrix4_point(inv, pixel);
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