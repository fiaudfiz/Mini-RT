/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:09:31 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/08 17:27:26 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "matrix.h"
#include <math.h>
#include "render.h"
#include "geometry_type.h"

t_matrix4 view_transform(t_point from, t_point to, t_vec3 up)
{
    t_vec3      forward;
    t_vec3      upn;
    t_vec3      left;
    t_vec3      true_up;
    float       values[16];
    t_matrix4  orientation;
    t_matrix4  translation_matrix;

    forward = normalize_vec3(sub_point(to, from));
    upn = normalize_vec3(up);
    left = cross(forward, upn);
    if (dot(left, left) < EPSILON * EPSILON)
    {
        if (fabsf(forward.y) < 0.9f)
            upn = (t_vec3){0, 1, 0};
        else
            upn = (t_vec3){0, 0, 1};
        left = cross(forward, upn);
    }
    left = normalize_vec3(left);
    true_up = cross(left, forward);
    values[0] = left.x;
    values[1] = left.y;
    values[2] = left.z;
    values[3] = 0;
    values[4] = true_up.x;
    values[5] = true_up.y;
    values[6] = true_up.z;
    values[7] = 0;
    values[8] = -forward.x;
    values[9] = -forward.y;
    values[10] = -forward.z;
    values[11] = 0;
    values[12] = 0;
    values[13] = 0;
    values[14] = 0;
    values[15] = 1;
    orientation = create_matrix4(values);
    translation_matrix = translation(-from.x, -from.y, -from.z);
    return (mult_matrix4(&orientation, &translation_matrix));
}

t_cam new_camera(int h_size_new,int v_size_new,float new_angle,t_point position,t_vec3 direction)
{
    t_cam new;

    new.h_size = h_size_new;
    new.v_size = v_size_new;
    new.view_angle = new_angle;
    new.position = position;
    new.direction = normalize_vec3(direction);
    new.transformation = view_transform(position, add_point_vec3(position, new.direction), (t_vec3){0, 1, 0});
    new.inverse_transformation = inverse(new.transformation);
    new.half_view = tan(new.view_angle / 2);
    new.aspect = (float)new.h_size / (float)new.v_size;
    if (new.aspect >= 1)
    {
        new.half_height = new.half_view / new.aspect;
        new.half_width = new.half_view;
    }
    else
    {
        new.half_width = new.half_view * new.aspect;
        new.half_height = new.half_view;
    }
    new.pixel_size = (new.half_width * 2) / new.h_size;
    return (new);
}

