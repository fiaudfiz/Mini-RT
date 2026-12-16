/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 18:17:04 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 11:29:43 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

#include "shape.h"
#include "ray.h"
#include <stdbool.h>


typedef struct s_comps
{
    t_shape         obj;
    t_point         point;
    t_vec3          eyev;
    t_vec3          normal_v;
    t_point         over_point;
    float           t;
    bool            inside;
} t_comps;

static inline t_ray transform(const t_ray *r, const t_matrix4 *t)
{
    t_ray new;

    new.direction = mult_matrix4_vec3(t, &r->direction);
    new.origin = mult_matrix4_point(t, &r->origin);
    return (new);
}


t_matrix4    translation(float x, float y, float z);
t_matrix4    scaling(float x, float y, float z);
t_matrix4    rotation_x(float angle);
t_matrix4    rotation_y(float angle);
t_matrix4    rotation_z(float angle);
t_matrix4 shearing(float x_y, float x_z, float y_x, float y_z, float z_x, float z_y);
t_ray transform(const t_ray *r, const t_matrix4 *t);

#endif