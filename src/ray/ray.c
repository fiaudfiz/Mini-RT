/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 20:33:54 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/02 17:49:01 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ray.h"
#include "geometry_type.h"
#include "shape.h"
#include <stdio.h>
#include "math.h"
#include "ft_stdlib.h"
#include "minirt.h"

t_point position(t_ray r, float t)
{
    t_vec3 new_v;
    t_point new_p;

    new_v = mul_vec3_scalar(r.direction, t);
    new_p = add_point_vec3(r.origin, new_v);
    return (new_p);
}

t_intersection    *hit(t_intersections *xs)
{
    uint32_t i;

    i = 0;
    while (i < xs->count)
    {
        if (xs->data[i].t >= 0)
            return (&xs->data[i]);
        i++;
    }
    return (NULL);
}

bool    intersect_sphere(t_intersections *xs, t_sphere *sphere,
            t_shape shape, t_ray ray)
{
    t_matrix4  inv;
    t_ray      local_ray;
    float      discr;
    float      a;
    float      b;
    float      c;
    float      t1;
    float      t2;
    t_vec3     sphere_to_ray;

    inv = inverse(sphere->transform);
    local_ray = transform(ray, inv);
    sphere_to_ray = sub_point(local_ray.origin, sphere->center);
    a = dot(local_ray.direction, local_ray.direction);
    b = 2.0f * dot(local_ray.direction, sphere_to_ray);
    c = dot(sphere_to_ray, sphere_to_ray) - 1.0f;
    discr = b * b - 4.0f * a * c;
    if (discr < 0.0f)
        return (true);
    t1 = (-b - sqrtf(discr)) / (2.0f * a);
    t2 = (-b + sqrtf(discr)) / (2.0f * a);
    if (!add_intersection(xs, t1, shape))
        return (false);
    if (!add_intersection(xs, t2, shape))
        return (false);
    return (true);
}

bool	intersect_plane(t_intersections *xs, t_plane plane,
		t_shape shape, t_ray ray)
{
	t_vec3	origin_to_plane;
	float	denom;
	float	t;

	denom = dot(plane.normal, ray.direction);
	if (fabs(denom) < EPSILON)
		return (true);
	origin_to_plane = sub_point(plane.position, ray.origin);
	t = dot(origin_to_plane, plane.normal) / denom;
	if (!add_intersection(xs, t, shape))
		return (false);
	return (true);
}

bool    intersect_cylinder(t_intersections *xs, t_shape shape,
            t_ray ray)
{
    float   a;
    float   b;
    float   c;
    float   discr;
    float   t1;
    float   t2;

    a = ray.direction.x * ray.direction.x
        + ray.direction.z * ray.direction.z;
    if (fabs(a) < EPSILON)
        return (true);
    b = 2 * (ray.origin.x * ray.direction.x
            + ray.origin.z * ray.direction.z);
    c = ray.origin.x * ray.origin.x
        + ray.origin.z * ray.origin.z - 1;
    discr = b * b - 4 * a * c;
    if (discr < 0)
        return (true);
    t1 = (-b - sqrt(discr)) / (2 * a);
    t2 = (-b + sqrt(discr)) / (2 * a);
    if (!add_intersection(xs, t1, shape))
        return (false);
    if (discr > 0 && !add_intersection(xs, t2, shape))
        return (false);
    return (true);
}

bool    intersect_triangle(t_intersections *xs, t_triangle triangle,
            t_shape shape, t_ray ray)
{
    t_vec3  edge1;
    t_vec3  edge2;
    t_vec3  h;
    t_vec3  s;
    t_vec3  q;
    float   det;
    float   inv_det;
    float   u;
    float   v;
    float   t;

    edge1 = sub_point(triangle.p2, triangle.p1);
    edge2 = sub_point(triangle.p3, triangle.p1);
    h = cross(ray.direction, edge2);
    det = dot(edge1, h);
    if (fabs(det) < EPSILON)
        return (true);
    inv_det = 1.0f / det;
    s = sub_point(ray.origin, triangle.p1);
    u = inv_det * dot(s, h);
    if (u < 0.0f || u > 1.0f)
        return (true);
    q = cross(s, edge1);
    v = inv_det * dot(ray.direction, q);
    if (v < 0.0f || u + v > 1.0f)
        return (true);
    t = inv_det * dot(edge2, q);
    if (!add_intersection(xs, t, shape))
        return (false);
    return (true);
}

bool    add_intersection(t_intersections *xs, float t, t_shape shape)
{
    t_intersection *new_data;
    uint32_t       new_capacity;

    if (xs->count == xs->capacity)
    {
        new_capacity = xs->capacity * 2;
        if (new_capacity == 0)
            new_capacity = 2;
        new_data = realloc(xs->data,
                new_capacity * sizeof(t_intersection));
        if (!new_data)
            return (false);
        xs->data = new_data;
        xs->capacity = new_capacity;
    }
    xs->data[xs->count].shape = shape;
    xs->data[xs->count].t = t;
    xs->count++;
    return (true);
}

void    sort_intersections(t_intersections *xs)
{
    t_intersection   current;
    uint32_t         i;
    uint32_t         j;

    i = 1;
    while (i < xs->count)
    {
        current = xs->data[i];
        j = i;
        while (j > 0 && xs->data[j - 1].t > current.t)
        {
            xs->data[j] = xs->data[j - 1];
            j--;
        }
        xs->data[j] = current;
        i++;
    }
}
