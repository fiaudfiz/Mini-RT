/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:14:45 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/10 23:15:04 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

bool	sphere_blocks(const t_world *w, const t_ray *ray, float dist)
{
	const t_sphere	*sp;
	uint32_t		i;
	uint32_t		n;
	float			t;

	if (!hit_box(&w->scene.big_boite, ray, dist))
		return (false);
	sp = w->scene.pools[SHAPE_SPHERE].data;
	n = w->scene.pools[SHAPE_SPHERE].count;
	i = 0;
	while (i < n)
	{
		t = sphere_hit_t(&sp[i], ray);
		if (t > 0.0f && t < dist)
			return (true);
		i++;
	}
	return (false);
}

bool	is_shadowed(const t_world *w, t_point p)
{
	t_vec3	v;
	float	dist;
	t_ray	r;

	v = sub_point(w->light.position, p);
	dist = vec3_lenght(v);
	r.origin = p;
	r.direction = normalize_vec3(v);
	if (sphere_blocks(w, &r, dist))
		return (true);
	if (w->scene.pools[SHAPE_PLANE].count
		&& blocked_pool(w, SHAPE_PLANE, &r, dist))
		return (true);
	if (w->scene.pools[SHAPE_TRIANGLE].count
		&& blocked_pool(w, SHAPE_TRIANGLE, &r, dist))
		return (true);
	return (w->scene.pools[SHAPE_CYLINDER].count
		&& blocked_pool(w, SHAPE_CYLINDER, &r, dist));
}

t_vec3	reflect(t_vec3 in, t_vec3 normal)
{
	return (sub_vec3(in, mul_vec3_scalar(normal, 2.0f * dot(in, normal))));
}