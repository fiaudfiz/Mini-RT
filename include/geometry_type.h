/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   geometry_type.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:29:32 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 10:53:04 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GEOMETRY_TYPES_H
# define GEOMETRY_TYPES_H

#include <math.h>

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

static inline t_vec3 cross(t_vec3 a, t_vec3 b)
{
    t_vec3 new;

    new.x = a.y * b.z - a.z * b.y;
    new.y = a.z * b.x - a.x * b.z;
    new.z = a.x * b.y - a.y * b.x;
    return (new);
}

static inline float dot(t_vec3 a, t_vec3 b)
{
    return (a.x * b.x + a.y * b.y + a.z * b.z);
}

static inline t_vec3 sub_point (t_point a , t_point b)
{
    t_vec3 new;

    new.x = a.x - b.x;
    new.y = a.y - b.y;
    new.z = a.z - b.z;
    return (new);
}

static inline float vec3_lenght(t_vec3 a)
{
    return (sqrtf((a.x * a.x) + (a.y * a.y) + (a.z * a.z)));
}

static inline t_vec3  normalize_vec3 (t_vec3 a)
{
    t_vec3 new;

    new.x  = a.x / vec3_lenght(a);
    new.y = a.y / vec3_lenght(a);
    new.z = a.z / vec3_lenght(a);
    return (new); 
}

static inline t_vec3 mul_vec3_scalar(t_vec3 v, float t)
{
    t_vec3 new;

    new.x = t * v.x;
    new.y = t * v.y;
    new.z = t * v.z;
    return (new);
}

static inline t_vec3 sub_vec3( t_vec3 a, t_vec3 b)
{
    t_vec3 new;

    new.x = a.x - b.x;
    new.y = a.y - b.y;
    new.z = a.z = b.z;
    return (new);
}

static inline t_point add_point (t_point a, t_point b)
{
    t_point new;

    new.x = a.x + b.x;
    new.y = a.y + b.y;
    new.z = a.z + b.z;
    return (new);
}

static inline t_point mul_point_by_nb ( t_point a, int b)
{
    a.x *= b;
    a.y *= b;
    a.z *= b;
    return (a);
}

static inline t_point div_point_by_nb (t_point a, int b)
{
    if ( b != 0)
    {
        a.x /= b;
        a.y /= b;
        a.z /= b;
    }
    return (a);
}

static inline t_point add_point_vec3(t_point p, t_vec3 v)
{
    t_point new;

    new.x = p.x + v.x;
    new.y = p.y + v.y;
    new.z = p.z + v.z;
    return (new);
}

static inline t_color create_color(float r, float g, float b)
{
    t_color new;

    new.r = r;
    new.g = g;
    new.b = b;
    return (new);
}

static inline t_color mult_color_scalar(t_color c, float t)
{
    t_color new;

    new.b = c.b * t;
    new.g = c.g * t;
    new.r = c.r * t;
    return (new);
}

static inline t_color add_color(t_color a, t_color b)
{
    t_color new;

    new.b = a.b + b.b;
    new.g = a.g + b.g;
    new.r = a.r + b.r;
    return (new);
}

static inline t_color mult_color(t_color a, t_color b)
{
    t_color new;

    new.b = a.b * b.b;
    new.g = a.g * b.g;
    new.r = a.r * b.r;
    return (new);
}

static inline int	color_to_int(float color)
{
	if (color < 0.0f)
		color = 0.0f;
	if (color > 1.0f)
		color = 1.0f;
	return ((int)(color * 255.0f));
}

/* ===================== POINTS ===================== */

t_point add_point (t_point a, t_point b);
t_vec3 sub_point (t_point a, t_point b);
t_point mul_point_by_nb ( t_point a, int b);
t_point div_point_by_nb (t_point a, int b);
t_point add_point_vec3(t_point p, t_vec3 v);

/* ===================== VECTOR ===================== */

float vec3_lenght(t_vec3 a);
t_vec3  normalize_vec3 (t_vec3 a);
float dot(t_vec3 a, t_vec3 b);
t_vec3  cross(t_vec3 a, t_vec3 b);
t_vec3 mul_vec3_scalar(t_vec3 v, float t);
t_vec3 sub_vec3( t_vec3 a, t_vec3 b);

/* ===================== COLOR  ===================== */

t_color create_color(float r, float g, float b);
t_color mult_color_scalar(t_color c, float t);
t_color mult_color(t_color a, t_color b);
t_color add_color(t_color a, t_color b);
int	color_to_int(float color);

#endif