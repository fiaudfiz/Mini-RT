/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   world.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 10:35:47 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/10 22:55:06 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

t_comps prepare_computation(t_intersection *i, t_ray r,
        const t_world *world)
{
    t_comps comps;

    comps.t = i->t;
    comps.obj = i->shape;
    comps.point = position(r, comps.t);
    comps.eyev = mul_vec3_scalar(r.direction, -1.0f);
    comps.normal_v = normal_at(world, i->shape, comps.point);
    comps.over_point = add_point_vec3(comps.point,
            mul_vec3_scalar(comps.normal_v, EPSILON));
    if (dot(comps.normal_v, comps.eyev) < 0)
    {
        comps.inside = true;
        comps.normal_v = mul_vec3_scalar(comps.normal_v, -1.0f);
    }
    else
        comps.inside = false;
    return (comps);
}

bool	hit_box(const t_aabb *b, const t_ray *ray, float max_t)
{
	float	t0;
	float	t1;
	float	inv;
	float	a;
	float	c;

	t0 = EPSILON;
	t1 = max_t;
	inv = 1.0f / ray->direction.x;
	a = (b->min.x - ray->origin.x) * inv;
	c = (b->max.x - ray->origin.x) * inv;
	t0 = fmaxf(t0, fminf(a, c));
	t1 = fminf(t1, fmaxf(a, c));
	inv = 1.0f / ray->direction.y;
	a = (b->min.y - ray->origin.y) * inv;
	c = (b->max.y - ray->origin.y) * inv;
	t0 = fmaxf(t0, fminf(a, c));
	t1 = fminf(t1, fmaxf(a, c));
	inv = 1.0f / ray->direction.z;
	a = (b->min.z - ray->origin.z) * inv;
	c = (b->max.z - ray->origin.z) * inv;
	t0 = fmaxf(t0, fminf(a, c));
	t1 = fminf(t1, fmaxf(a, c));
	return (t0 <= t1);
}
