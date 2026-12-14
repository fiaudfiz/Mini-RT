/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   closest.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:12:40 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 18:14:33 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include "minirt.h"

static float	shape_t(const t_world *w, t_shape_type type, uint32_t i,
		const t_ray *r)
{
	const void	*d;

	d = w->scene.pools[type].data;
	if (type == SHAPE_PLANE)
		return (plane_hit_t(&((const t_plane *)d)[i], r));
	if (type == SHAPE_TRIANGLE)
		return (triangle_hit_t(&((const t_triangle *)d)[i], r));
	if (type == SHAPE_CYLINDER)
		return (cylinder_hit_t(&((const t_cylinder *)d)[i], r));
	return (-1.0f);
}

static uint32_t	shape_mat(const t_world *w, t_shape_type type, uint32_t i)
{
	const void	*d;

	d = w->scene.pools[type].data;
	if (type == SHAPE_PLANE)
		return (((const t_plane *)d)[i].material_id);
	if (type == SHAPE_TRIANGLE)
		return (((const t_triangle *)d)[i].material_id);
	return (((const t_cylinder *)d)[i].material_id);
}

static bool	pool_skipped(const t_world *w, t_shape_type type,
		const t_ray *r, float max_t)
{
	if (!w->scene.pools[type].count)
		return (true);
	if (type == SHAPE_TRIANGLE)
		return (!hit_box(&w->scene.tri_box, r, max_t));
	if (type == SHAPE_CYLINDER)
		return (!hit_box(&w->scene.cyl_box, r, max_t));
	return (false);
}

void	closest_pool(const t_world *w, t_shape_type type,
		const t_ray *r, t_intersection *best)
{
	uint32_t	i;
	float		t;

	if (pool_skipped(w, type, r, best->t))
		return ;
	i = 0;
	while (i < w->scene.pools[type].count)
	{
			if (i + 28 < w->scene.pools[type].count)
    		__builtin_prefetch(&w->scene.pools->data + (i + 28), 0, 3);
		t = shape_t(w, type, i, r);
		if (t > 0.0f && t < best->t)
		{
			best->t = t;
			best->shape = (t_shape){type, i, shape_mat(w, type, i)};
		}
		i++;
	}
}

bool	blocked_pool(const t_world *w, t_shape_type type,
		const t_ray *r, float dist)
{
	uint32_t	i;
	float		t;

	if (pool_skipped(w, type, r, dist))
		return (false);
	i = 0;
	while (i < w->scene.pools[type].count)
	{
		t = shape_t(w, type, i, r);
		if (t > 0.0f && t < dist)
			return (true);
		i++;
	}
	return (false);
}

bool	closest_hit(const t_world *w, const t_ray *r, t_intersection *out)
{
	out->t = INFINITY;
	closest_sphere(w, r, out);
	if (w->scene.pools[SHAPE_PLANE].count)
		closest_pool(w, SHAPE_PLANE, r, out);
	if (w->scene.pools[SHAPE_TRIANGLE].count)
		closest_pool(w, SHAPE_TRIANGLE, r, out);
	if (w->scene.pools[SHAPE_CYLINDER].count)
		closest_pool(w, SHAPE_CYLINDER, r, out);
	return (out->t < INFINITY);
}
