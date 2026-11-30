/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 18:36:15 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/11/30 19:03:19 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H
# define RAY_H

#include "point.h"
#include "vec3.h"
#include "shape.h"

typedef struct s_intersection
{
    void  *shape;
    float   t;
}t_intersection;

typedef struct s_ray
{
    t_point origin;
    t_vec3 direction;
} t_ray;

t_point position(t_ray r, float t);
t_intersection *intersection(t_shape s, t_ray r);
t_intersection *hit(t_intersection *i);
t_intersection  *intersect_sphere(const t_sphere sphere, t_ray r);


#endif