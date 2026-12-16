/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 20:11:05 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/16 15:37:14 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "light.h"
#include "render.h"
#include "minirt.h"
#include <math.h>

static t_color	ambient_term(const t_world *w, const t_material *m)
{
	t_color	a;

	a = mult_color(m->color, w->ambiant.color);
	return (mult_color_scalar(a, m->ambiant * w->ambiant.ratio));
}

static t_color	diffuse_term(const t_world *w, const t_material *m, float dn)
{
	t_color	light_color;
	t_color	effective;

	light_color = mult_color_scalar(w->light.intensity,
			w->light.brightness_ratio);
	effective = mult_color(m->color, light_color);
	return (mult_color_scalar(mult_color_scalar(effective, m->diffuse), dn));
}

static t_color	specular_term(const t_world *w, const t_comps *c,
		const t_material *m, t_vec3 lightv)
{
	t_color	light_color;
	t_vec3	reflectv;
	float	reflect_dot_eye;

	reflectv = reflect(mul_vec3_scalar(lightv, -1), c->normal_v);
	reflect_dot_eye = dot(reflectv, c->eyev);
	if (reflect_dot_eye <= 0)
		return (create_color(0, 0, 0));
	light_color = mult_color_scalar(w->light.intensity,
			w->light.brightness_ratio);
	return (mult_color_scalar(mult_color_scalar(light_color, m->specular),
			pow(reflect_dot_eye, m->shininess)));
}

t_color	lightning(const t_world *w, const t_comps *c, bool shadowed)
{
	const t_material	*m;
	t_vec3				lightv;
	float				dot_normal;
	t_color				res;

	m = &w->scene.materials[c->obj.material_id];
	res = ambient_term(w, m);
	if (shadowed)
		return (res);
	lightv = normalize_vec3(sub_point(w->light.position, c->point));
	dot_normal = dot(lightv, c->normal_v);
	if (dot_normal <= 0)
		return (res);
	res = add_color(res, diffuse_term(w, m, dot_normal));
	return (add_color(res, specular_term(w, c, m, lightv)));
}


t_color	shade_hit(const t_world *w, t_comps comps)
{
	bool	shadowed;

	shadowed = is_shadowed(w, comps.over_point);
	return (lightning(w, &comps, shadowed));
}