/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 20:11:05 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/07 16:48:53 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "light.h"
#include "render.h"
#include "minirt.h"
#include <math.h>
#include <stdlib.h>


t_color	lightning(t_material m, t_light l, t_point p,
		t_vec3 eyev, t_vec3 normal_v, bool shadowed)
{
	t_color	diffuse;
	t_color	specular;
	t_color	ambiant;
	t_color	effective_color;
	t_vec3	lightv;
	t_vec3	reflectv;
	float	dot_normal;
	float	reflect_dot_eye;
	float	factor;

	effective_color = mult_color(m.color, l.intensity);
	lightv = normalize_vec3(sub_point(l.position, p));
	ambiant = mult_color_scalar(effective_color, m.ambiant);
	diffuse = create_color(0, 0, 0);
	specular = create_color(0, 0, 0);
	if (!shadowed)
	{
		dot_normal = dot(lightv, normal_v);
		if (dot_normal > 0)
		{
			diffuse = mult_color_scalar(
					mult_color_scalar(effective_color, m.diffuse),
					dot_normal);
			reflectv = reflect(mul_vec3_scalar(lightv, -1), normal_v);
			reflect_dot_eye = dot(reflectv, eyev);
			if (reflect_dot_eye > 0)
			{
				factor = pow(reflect_dot_eye, m.shininess);
				specular = mult_color_scalar(
						mult_color_scalar(l.intensity, m.specular),
						factor);
			}
		}
	}
	return (add_color(add_color(ambiant, diffuse), specular));
}


t_color shade_hit(const t_world *w, t_comps comps)
{
    bool shadowed;
    shadowed = is_shadowed(w, comps.over_point);
    return (lightning(w->scene.materials[comps.obj.material_id], w->light, comps.point, comps.eyev, comps.normal_v, shadowed));
}

bool	shadow_hit(t_intersections *xs, uint32_t from, float max_dist)
{
	while (from < xs->count)
	{
		if (xs->data[from].t > 0.0f && xs->data[from].t < max_dist)
			return (true);
		from++;
	}
	return (false);
}

bool	is_shadowed(const t_world *w, t_point p)
{
	t_vec3			v;
	float			distance;
	t_ray			ray;
	t_intersections	xs;
	bool			shadowed;

	v = sub_point(w->light.position, p);
	distance = vec3_lenght(v);
	ray.origin = p;
	ray.direction = normalize_vec3(v);
	xs = (t_intersections){NULL, 0, 0};
	if (!intersect_world(w, ray, &xs, distance))
	{
		free(xs.data);
		return (false);
	}
	shadowed = shadow_hit(&xs, 0, distance);
	free(xs.data);
	return (shadowed);
}

t_vec3 reflect(t_vec3 in, t_vec3 normal)
{
    t_vec3 result;

    result = sub_vec3(in,
            mul_vec3_scalar(normal, 2.0f * dot(in, normal)));
    return (result);
}