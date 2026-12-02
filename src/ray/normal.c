/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:37:57 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/02 17:46:07 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "normal.h"
#include "minirt.h"
#include "shape.h"
#include "matrix.h"

t_vec3 normal_at_sphere(t_sphere s, t_point p)
{
    t_point     object_point;
    t_vec3      object_normal;
    t_vec3      world_normal;
    t_matrix4   inv;

    inv = inverse(s.transform);
    object_point = mult_matrix4_point(inv, p);
    object_normal = sub_point(object_point, s.center);
    world_normal = mult_matrix4_vec3(
            transpose_matrix(inv), object_normal);
    return (normalize_vec3(world_normal));
}

t_vec3  normal_at_plane(t_plane pl, t_point p)
{
    t_matrix4   inv;
    t_vec3      world_normal;

    (void)p;
    inv = inverse(pl.transform);
    world_normal = mult_matrix4_vec3(
            transpose_matrix(inv), pl.normal);
    return (normalize_vec3(world_normal));
}

t_vec3  normal_at_cylinder(t_cylinder s, t_point p)
{
    t_matrix4   inv;
    t_point     object_point;
    t_vec3      object_normal;
    t_vec3      world_normal;

    inv = inverse(s.transform);
    object_point = mult_matrix4_point(inv, p);
    object_normal.x = object_point.x;
    object_normal.y = 0.0f;
    object_normal.z = object_point.z;
    world_normal = mult_matrix4_vec3(
            transpose_matrix(inv), object_normal);
    return (normalize_vec3(world_normal));
}

t_vec3  normal_at_triangle(t_triangle s, t_point p)
{
    t_matrix4   inv;
    t_vec3      edge1;
    t_vec3      edge2;
    t_vec3      object_normal;
    t_vec3      world_normal;

    (void)p;
    edge1 = sub_point(s.p2, s.p1);
    edge2 = sub_point(s.p3, s.p1);
    object_normal = cross(edge1, edge2);
    inv = inverse(s.transform);
    world_normal = mult_matrix4_vec3(
            transpose_matrix(inv), object_normal);
    return (normalize_vec3(world_normal));
}

t_vec3  normal_at(t_world world, t_shape shape, t_point p)
{
    t_sphere    *spheres;
    t_plane     *planes;
    t_cylinder  *cylinders;
    t_triangle  *triangles;

    switch (shape.type)
    {
        case SHAPE_SPHERE:
            spheres = world.scene.pools[SHAPE_SPHERE].data;
            return (normal_at_sphere(spheres[shape.index], p));
        case SHAPE_PLANE:
            planes = world.scene.pools[SHAPE_PLANE].data;
            return (normal_at_plane(planes[shape.index], p));
        case SHAPE_CYLINDER:
            cylinders = world.scene.pools[SHAPE_CYLINDER].data;
            return (normal_at_cylinder(cylinders[shape.index], p));
        case SHAPE_TRIANGLE:
            triangles = world.scene.pools[SHAPE_TRIANGLE].data;
            return (normal_at_triangle(triangles[shape.index], p));
        default:
            return ((t_vec3){0.0f, 0.0f, 0.0f});
    }
}