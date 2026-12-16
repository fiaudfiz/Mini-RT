/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:10:59 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 11:11:46 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ray.h"
#include "mlx.h"

static bool	intersect_one(const t_world *w, const t_shape *sh, t_ray *ray,
		t_intersections *xs)
{
	void	*data;

	data = w->scene.pools[sh->type].data;
	if (sh->type == SHAPE_SPHERE)
		return (intersect_sphere(xs,
				&((t_sphere *)data)[sh->index], *sh, ray));
	if (sh->type == SHAPE_PLANE)
		return (intersect_plane(xs,
				&((t_plane *)data)[sh->index], *sh, ray));
	if (sh->type == SHAPE_TRIANGLE)
		return (intersect_triangle(xs,
				&((t_triangle *)data)[sh->index], *sh, ray));
	return (true);
}

bool	intersect_world(const t_world *world, t_ray ray, t_intersections *xs,
		float max_dist)
{
	uint32_t	i;
	uint32_t	start;

	i = 0;
	while (i < world->scene.shape_count)
	{
		start = xs->count;
		if (!intersect_one(world, &world->scene.shapes[i], &ray, xs))
			return (false);
		if (max_dist < INFINITY && shadow_hit(xs, start, max_dist))
			return (true);
		i++;
	}
	return (true);
}

t_ray	ray_for_pixel(t_cam c, int px, int py)
{
	t_ray	new;
	t_point	pixel;

	pixel.x = c.half_width - (px + 0.5f) * c.pixel_size;
	pixel.y = c.half_height - (py + 0.5f) * c.pixel_size;
	pixel.z = -1.0f;
	pixel = mult_matrix4_point(&c.inverse_transformation, &pixel);
	new.origin = c.position;
	new.direction = normalize_vec3(sub_point(pixel, new.origin));
	return (new);
}

void	render(t_minirt *m)
{
	int		x;
	int		y;
	t_ray	ray;

	y = 0;
	while (y < m->world.canva.height)
	{
		x = 0;
		while (x < m->world.canva.width)
		{
			ray = ray_for_pixel(m->camera, x, y);
			write_pixel(m, x, y, color_at(&m->world, ray));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(m->mlx, m->win, m->img, 0, 0);
}