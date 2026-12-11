/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_build.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:24:49 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 10:58:45 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "shape.h"
#include <stdlib.h>
#include <string.h>

bool	append_pool(t_scene *scene, t_shape_type type,
		const void *object, size_t size)
{
	void		*data;
	uint32_t	count;

	count = scene->pools[type].count;
	data = realloc(scene->pools[type].data, (count + 1) * size);
	if (!data)
		return (false);
	scene->pools[type].data = data;
	memcpy((char *)data + count * size, object, size);
	scene->pools[type].count++;
	scene->pools[type].capacity = count + 1;
	return (true);
}

bool	add_shape_ref(t_scene *scene, t_shape_type type, int material_id)
{
	t_shape		*shapes;
	uint32_t	index;

	index = scene->pools[type].count - 1;
	shapes = realloc(scene->shapes,
			(scene->shape_count + 1) * sizeof(t_shape));
	if (!shapes)
		return (false);
	scene->shapes = shapes;
	scene->shapes[scene->shape_count] = (t_shape){type, index, material_id};
	scene->shape_count++;
	scene->shape_capacity = scene->shape_count;
	return (true);
}

bool	add_material(t_scene *scene, t_color color, uint32_t *id)
{
	t_material	*mats;
	t_material	*m;

	mats = realloc(scene->materials,
			(scene->material_count + 1) * sizeof(t_material));
	if (!mats)
		return (false);
	scene->materials = mats;
	m = &mats[scene->material_count];
	m->color = color;
	m->ambiant = 1.0f;
	m->diffuse = 0.9f;
	m->specular = 0.8f;
	m->shininess = 100.0f;
	m->transparency = 0.0f;
	m->refractive_index = 1.0f;
	*id = scene->material_count++;
	return (true);
}

bool	add_sphere(t_scene *s, t_point c, float radius, t_color col)
{
	t_sphere	sp;
	uint32_t	mat;

	if (!add_material(s, col, &mat))
		return (false);
	memset(&sp, 0, sizeof(sp));
	sp.center = c;
	sp.position = (t_vec3){c.x, c.y, c.z};
	sp.radius = radius;
	sp.transform = identity_matrix4();
	sp.inverse_transform = inverse(sp.transform);
	sp.transpose_inverse_transform = transpose_matrix(sp.inverse_transform);
	sp.material_id = mat;
	sphere_update_cache(&sp);
	if (!append_pool(s, SHAPE_SPHERE, &sp, sizeof(sp)))
		return (false);
	return (add_shape_ref(s, SHAPE_SPHERE, mat));
}

bool	add_plane(t_scene *s, t_point p, t_vec3 n, t_color col)
{
	t_plane		pl;
	uint32_t	mat;

	if (!add_material(s, col, &mat))
		return (false);
	memset(&pl, 0, sizeof(pl));
	pl.position = p;
	pl.normal = normalize_vec3(n);
	pl.transform = identity_matrix4();
	pl.material_id = mat;
	if (!append_pool(s, SHAPE_PLANE, &pl, sizeof(pl)))
		return (false);
	return (add_shape_ref(s, SHAPE_PLANE, mat));
}

bool	add_cylinder(t_scene *s, t_cylinder cy, t_color col)
{
	uint32_t	mat;

	if (!add_material(s, col, &mat))
		return (false);
	cy.normal = (t_vec3){0.0f, 0.0f, 0.0f};
	cy.transform = identity_matrix4();
	cy.material_id = mat;
	if (!append_pool(s, SHAPE_CYLINDER, &cy, sizeof(cy)))
		return (false);
	return (add_shape_ref(s, SHAPE_CYLINDER, mat));
}

bool	add_triangle(t_scene *s, t_point p[3], t_color col)
{
	t_triangle	tr;
	uint32_t	mat;

	if (!add_material(s, col, &mat))
		return (false);
	memset(&tr, 0, sizeof(tr));
	tr.p1 = p[0];
	tr.p2 = p[1];
	tr.p3 = p[2];
	tr.edge1 = sub_point(p[1], p[0]);
	tr.edge2 = sub_point(p[2], p[0]);
	tr.transform = identity_matrix4();
	tr.inverse_transform = inverse(tr.transform);
	tr.transpose_inverse_transform = transpose_matrix(tr.inverse_transform);
	tr.material_id = mat;
	if (!append_pool(s, SHAPE_TRIANGLE, &tr, sizeof(tr)))
		return (false);
	return (add_shape_ref(s, SHAPE_TRIANGLE, mat));
}