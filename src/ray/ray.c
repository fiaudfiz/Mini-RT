/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 20:33:54 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 18:39:53 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ray.h"
#include "shape.h"
#include "minirt.h"

void	closest_sphere(const t_world *w, const t_ray *ray,
		t_intersection *best)
{
	const t_sphere	*sp;
	uint32_t		i;
	uint32_t		n;
	float			t;

	if (!hit_box(&w->scene.sp_box, ray, best->t))
		return ;
	sp = w->scene.pools[SHAPE_SPHERE].data;
	n = w->scene.pools[SHAPE_SPHERE].count;
	i = 0;
	while (i < n)
	{
		if (i + 40 < n)
    		__builtin_prefetch(&sp[i + 40], 0, 3);
		t = sphere_hit_t(&sp[i], ray);
		if (t > 0.0f && t < best->t)
		{
			best->t = t;
			best->shape = (t_shape){SHAPE_SPHERE, i, sp[i].material_id};
		}
		i++;
	}
}