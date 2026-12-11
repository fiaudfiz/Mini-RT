/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 10:16:23 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 10:58:21 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "geometry_type.h"
#include "render.h"
#include "minirt.h"

t_color	color_at(const t_world *world, t_ray ray)
{
	t_intersection	hit;
	t_comps			comps;

	if (!closest_hit(world, &ray, &hit))
		return ((t_color){1.0f, 1.0f, 1.0f});
	comps = prepare_computation(&hit, ray, world);
	return (shade_hit(world, comps));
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