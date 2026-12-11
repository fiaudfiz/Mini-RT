/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere_cache.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 20:57:57 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/10 20:58:01 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "shape.h"
#include <math.h>

static bool	sphere_is_uniform(t_vec3 x, t_vec3 y, t_vec3 z)
{
	float	lx;
	float	ly;
	float	lz;

	lx = vec3_lenght(x);
	ly = vec3_lenght(y);
	lz = vec3_lenght(z);
	if (fabsf(lx - ly) > 1e-4f || fabsf(lx - lz) > 1e-4f)
		return (false);
	if (fabsf(dot(x, y)) > 1e-4f * lx * ly)
		return (false);
	if (fabsf(dot(x, z)) > 1e-4f * lx * lz)
		return (false);
	if (fabsf(dot(y, z)) > 1e-4f * ly * lz)
		return (false);
	return (true);
}

void	sphere_update_cache(t_sphere *s)
{
	t_vec3	x;
	t_vec3	y;
	t_vec3	z;
	float	scale;

	x = (t_vec3){1.0f, 0.0f, 0.0f};
	y = (t_vec3){0.0f, 1.0f, 0.0f};
	z = (t_vec3){0.0f, 0.0f, 1.0f};
	s->world_center = mult_matrix4_point(&s->transform, &s->center);
	x = mult_matrix4_vec3(&s->transform, &x);
	y = mult_matrix4_vec3(&s->transform, &y);
	z = mult_matrix4_vec3(&s->transform, &z);
	s->uniform = sphere_is_uniform(x, y, z);
	scale = vec3_lenght(x) * s->radius;
	s->r2 = scale * scale;
}

void	sphere_build_cache(t_scene *scene)
{
	t_sphere	*sp;
	uint32_t	i;

	sp = scene->pools[SHAPE_SPHERE].data;
	i = 0;
	while (i < scene->pools[SHAPE_SPHERE].count)
		sphere_update_cache(&sp[i++]);
}