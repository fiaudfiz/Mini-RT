/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:16:23 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/07 16:45:06 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "geometry_type.h"
#include <stdlib.h>
#include "render.h"
#include "minirt.h"

t_color color_at(const t_world *world, t_ray ray)
{
    t_color         color;
    t_intersections xs;
    t_intersection  *intersection;
    t_comps         comps;

    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    xs.data = NULL;
    xs.count = 0;
    xs.capacity = 0;
    if (!intersect_world(world, ray, &xs, INFINITY))
    {
        free(xs.data);
        return (color);
    }
    sort_intersections(&xs);
    intersection = hit(&xs);
    if (!intersection)
    {
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
    }
    else
    {
        comps = prepare_computation(intersection, ray, world);
        color = shade_hit(world, comps);
    }
    free(xs.data);
    return (color);
}


void	write_pixel(t_minirt *m, int x, int y, t_color color)
{
	int		offset;
	int		bytes_per_pixel;
	int		r;
	int		g;
	int		b;

	if (!m || !m->addr || x < 0 || y < 0)
		return ;
	bytes_per_pixel = m->bits_per_pixel / 8;
	offset = y * m->line_lenght + x * bytes_per_pixel;
	r = color_to_int(color.r);
	g = color_to_int(color.g);
	b = color_to_int(color.b);
	if (m->endian == 0)
	{
		m->addr[offset] = (char)b;
		m->addr[offset + 1] = (char)g;
		m->addr[offset + 2] = (char)r;
	}
	else
	{
		m->addr[offset] = (char)r;
		m->addr[offset + 1] = (char)g;
		m->addr[offset + 2] = (char)b;
	}
}