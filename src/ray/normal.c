/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:37:57 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/10 23:00:34 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "normal.h"
#include "minirt.h"
#include "shape.h"
#include "matrix.h"

t_vec3 normal_at_sphere(const t_sphere *s, t_point p)
{
    t_point     object_point;
    t_vec3      object_normal;
    t_vec3      world_normal;
    
    object_point = mult_matrix4_point(&s->inverse_transform, &p);
    object_normal = sub_point(object_point, s->center);
    world_normal = mult_matrix4_vec3(
        &s->transpose_inverse_transform, &object_normal);
    return (normalize_vec3(world_normal));
}

t_vec3	normal_at_plane(const t_plane *pl, t_point p)
{
	(void)p;
	return (normalize_vec3(pl->normal));
}

t_vec3	normal_at_cylinder(const t_cylinder *c, t_point p)
{
	t_vec3	w;
	float	k;

	w = sub_point(p, (t_point){c->position.x, c->position.y,
			c->position.z});
	k = dot(w, c->axis);
	if (fabsf(k) >= c->height * 0.5f - 1e-3f)
	{
		if (k < 0.0f)
			return (mul_vec3_scalar(c->axis, -1.0f));
		return (c->axis);
	}
	return (normalize_vec3(sub_vec3(w, mul_vec3_scalar(c->axis, k))));
}

t_vec3  normal_at_triangle(const t_triangle *s, t_point p)
{
    t_vec3      object_normal;
    t_vec3      world_normal;

    (void)p;
    object_normal = cross(s->edge1, s->edge2);
    world_normal = mult_matrix4_vec3(
            &s->transpose_inverse_transform, &object_normal);
    return (normalize_vec3(world_normal));
}

t_vec3  normal_at(const t_world *world, t_shape shape, t_point p)
{
    t_sphere    *spheres;
    t_plane     *planes;
    t_cylinder  *cylinders;
    t_triangle  *triangles;

    switch (shape.type)
    {
        case SHAPE_SPHERE:
            spheres = world->scene.pools[SHAPE_SPHERE].data;
            return (normal_at_sphere(&spheres[shape.index], p));
        case SHAPE_PLANE:
            planes = world->scene.pools[SHAPE_PLANE].data;
            return (normal_at_plane(&planes[shape.index], p));
        case SHAPE_CYLINDER:
            cylinders = world->scene.pools[SHAPE_CYLINDER].data;
            return (normal_at_cylinder(&cylinders[shape.index], p));
        case SHAPE_TRIANGLE:
            triangles = world->scene.pools[SHAPE_TRIANGLE].data;
            return (normal_at_triangle(&triangles[shape.index], p));
        default:
            return ((t_vec3){0.0f, 0.0f, 0.0f});
    }
}