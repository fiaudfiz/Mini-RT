/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:16:23 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/11/30 19:52:40 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ray.h"
#include "render.h"

t_color color_at(t_world w, t_ray r)
{
    t_color c;
    float   *intersect;
    
    intersect = intersect_world(w, r);
    intersect = hit(intersect);
    if (!intersect)
    {
        c.b = 1;
        c.g = 1;
        c.r = 1;
        return (c);
    }
    prepare_computations();
    shade_hit();
    return (c);
}

t_color create_color(float r, float g, float b)
{
    t_color new;

    new.r = r;
    new.g = g;
    new.b = b;
    return (new);
}

t_color mult_color_scalar(t_color c, float t)
{
    t_color new;

    new.b = c.b * t;
    new.g = c.g * t;
    new.r = c.r * t;
    return (new);
}

t_color add_color(t_color a, t_color b)
{
    t_color new;

    new.b = a.b + b.b;
    new.g = a.g + b.g;
    new.r = a.r + b.r;
    return (new);
}

t_color mult_color(t_color a, t_color b)
{
    t_color new;

    new.b = a.b * b.b;
    new.g = b.r * b.g;
    new.r = a.r * b.r;
    return (new);
}

void    write_pixel(t_minirt m, int x, int y, t_color c, int *pixel_ptr)
{
    uint32_t offset;

    offset = (y * WIN_WIDTH + x) * m.bits_per_pixel;
    *pixel_ptr = c.r;
    *pixel_ptr 
}