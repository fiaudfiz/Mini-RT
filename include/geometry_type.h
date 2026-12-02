/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   geometry_type.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:29:32 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/02 16:32:43 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GEOMETRY_TYPES_H
# define GEOMETRY_TYPES_H

#include <stdbool.h>

typedef struct s_point
{
    float x;
    float y;
    float z;
} t_point;

typedef struct s_vec3
{
    float x;
    float y;
    float z;
} t_vec3;

typedef struct s_color
{
    float r;
    float g;
    float b;
} t_color;

t_point add_point (t_point a, t_point b);
t_vec3 sub_point (t_point a, t_point b);
t_point mul_point_by_nb ( t_point a, int b);
t_point div_point_by_nb (t_point a, int b);
t_point add_point_vec3(t_point p, t_vec3 v);
bool    equal(float a, float b);
float vec3_lenght(t_vec3 a);
t_vec3  normalize_vec3 (t_vec3 a);
float dot(t_vec3 a, t_vec3 b);
t_vec3  cross(t_vec3 a, t_vec3 b);
t_vec3 div_vec3_scalar(t_vec3 v, float t);
t_vec3 mul_vec3_scalar(t_vec3 v, float t);
t_vec3 sub_vec3( t_vec3 a, t_vec3 b);
t_color create_color(float r, float g, float b);
t_color mult_color_scalar(t_color c, float t);
t_color mult_color(t_color a, t_color b);
t_color add_color(t_color a, t_color b);



#endif