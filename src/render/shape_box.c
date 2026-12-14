/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shape_box.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:10:31 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 15:58:57 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_aabb	box_sphere(const t_sphere *s)
{
	float	r;

	if (__builtin_expect(!s->uniform, 0))
		return ((t_aabb){{-INFINITY, -INFINITY, -INFINITY},
			{INFINITY, INFINITY, INFINITY}});
	r = sqrtf(s->r2);
	return ((t_aabb){
		{s->world_center.x - r, s->world_center.y - r, s->world_center.z - r},
		{s->world_center.x + r, s->world_center.y + r, s->world_center.z + r}});
}

static t_aabb	box_cylinder(const t_cylinder *c)
{
	float	r;

	r = sqrtf(c->radius * c->radius + c->height * c->height * 0.25f);
	return ((t_aabb){
		{c->position.x - r, c->position.y - r, c->position.z - r},
		{c->position.x + r, c->position.y + r, c->position.z + r}});
}

static t_aabb	box_triangle(const t_triangle *t)
{
	return ((t_aabb){
		{fminf(t->p1.x, fminf(t->p2.x, t->p3.x)),
			fminf(t->p1.y, fminf(t->p2.y, t->p3.y)),
			fminf(t->p1.z, fminf(t->p2.z, t->p3.z))},
		{fmaxf(t->p1.x, fmaxf(t->p2.x, t->p3.x)),
			fmaxf(t->p1.y, fmaxf(t->p2.y, t->p3.y)),
			fmaxf(t->p1.z, fmaxf(t->p2.z, t->p3.z))}});
}

t_aabb	shape_box(const t_scene *s, t_shape_type type, uint32_t i)
{
	const void	*d;

	d = s->pools[type].data;
	if (type == SHAPE_SPHERE)
		return (box_sphere(&((const t_sphere *)d)[i]));
	if (type == SHAPE_CYLINDER)
		return (box_cylinder(&((const t_cylinder *)d)[i]));
	if (type == SHAPE_TRIANGLE)
		return (box_triangle(&((const t_triangle *)d)[i]));
	return ((t_aabb){{-INFINITY, -INFINITY, -INFINITY},
		{INFINITY, INFINITY, INFINITY}});
}