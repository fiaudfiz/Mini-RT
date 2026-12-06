/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 18:36:15 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/05 20:22:08 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H
# define RAY_H

#include "geometry_type.h"
#include "shape.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct s_intersection
{
    t_shape shape;
    float   t;
}   t_intersection;

typedef struct s_intersections
{
    t_intersection *data;
    uint32_t        count;
    uint32_t        capacity;
}   t_intersections;

typedef struct s_ray
{
    t_point origin;
    t_vec3 direction;
} t_ray;

static inline t_point position(t_ray r, float t)
{
    t_vec3 new_v;
    t_point new_p;

    new_v = mul_vec3_scalar(r.direction, t);
    new_p = add_point_vec3(r.origin, new_v);
    return (new_p);
}

t_point position(t_ray r, float t);
t_intersection *intersection(t_shape s, t_ray r);
bool    add_intersection(t_intersections *xs, float t, t_shape shape);
void    sort_intersections(t_intersections *xs);
t_intersection *hit(t_intersections *xs);
void    sort_intersections(t_intersections *xs);

#endif