/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shape_hit.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:08:15 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/10 22:30:00 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "shape.h"
#include "ray.h"
#include "minirt.h"
#include <math.h>

static float	sphere_hit_slow(const t_sphere *s, const t_ray *ray)
{
	t_ray	l;
	t_vec3	oc;
	float	a;
	float	h;
	float	disc;

	l = transform(ray, &s->inverse_transform);
	oc = sub_point(l.origin, s->center);
	a = dot(l.direction, l.direction);
	h = dot(l.direction, oc);
	disc = h * h - a * (dot(oc, oc) - s->radius * s->radius);
	if (disc < 0.0f)
		return (-1.0f);
	disc = sqrtf(disc);
	if ((-h - disc) / a > EPSILON)
		return ((-h - disc) / a);
	if ((-h + disc) / a > EPSILON)
		return ((-h + disc) / a);
	return (-1.0f);
}

float	sphere_hit_t(const t_sphere *s, const t_ray *ray)
{
	t_vec3	oc;
	float	h;
	float	disc;

	if (!s->uniform)
		return (sphere_hit_slow(s, ray));
	oc = sub_point(ray->origin, s->world_center);
	h = dot(oc, ray->direction);
	disc = h * h - (dot(oc, oc) - s->r2);
	if (disc < 0.0f)
		return (-1.0f);
	disc = sqrtf(disc);
	if (-h - disc > EPSILON)
		return (-h - disc);
	if (-h + disc > EPSILON)
		return (-h + disc);
	return (-1.0f);
}

float	plane_hit_t(const t_plane *p, const t_ray *r)
{
	float	denom;
	float	t;

	denom = dot(p->normal, r->direction);
	if (fabsf(denom) < EPSILON)
		return (-1.0f);
	t = dot(sub_point(p->position, r->origin), p->normal) / denom;
	if (t > EPSILON)
		return (t);
	return (-1.0f);
}

float	triangle_hit_t(const t_triangle *tr, const t_ray *r)
{
	t_vec3	h;
	t_vec3	s;
	t_vec3	q;
	float	det;
	float	u;
	float	v;

	h = cross(r->direction, tr->edge2);
	det = dot(tr->edge1, h);
	if (fabsf(det) < EPSILON)
		return (-1.0f);
	s = sub_point(r->origin, tr->p1);
	u = dot(s, h) / det;
	if (u < 0.0f || u > 1.0f)
		return (-1.0f);
	q = cross(s, tr->edge1);
	v = dot(r->direction, q) / det;
	if (v < 0.0f || u + v > 1.0f)
		return (-1.0f);
	u = dot(tr->edge2, q) / det;
	if (u > EPSILON)
		return (u);
	return (-1.0f);
}

static float	side_t(const t_cylinder *c, t_vec3 oc, const t_ray *r, float s)
{
	float	da;
	float	oa;
	float	a;
	float	h;
	float	disc;

	da = dot(r->direction, c->axis);
	oa = dot(oc, c->axis);
	a = dot(r->direction, r->direction) - da * da;
	h = dot(r->direction, oc) - da * oa;
	disc = h * h - a * (dot(oc, oc) - oa * oa - c->radius * c->radius);
	if (disc < 0.0f || a < EPSILON)
		return (-1.0f);
	disc = (-h + s * sqrtf(disc)) / a;
	if (disc > EPSILON && fabsf(oa + disc * da) <= c->height * 0.5f)
		return (disc);
	return (-1.0f);
}

static float	cap_t(const t_cylinder *c, t_vec3 oc, const t_ray *r, float s)
{
	float	da;
	float	t;
	float	p2;

	da = dot(r->direction, c->axis);
	if (fabsf(da) < EPSILON)
		return (-1.0f);
	t = (s * c->height * 0.5f - dot(oc, c->axis)) / da;
	if (t <= EPSILON)
		return (-1.0f);
	p2 = dot(oc, oc) + 2.0f * t * dot(oc, r->direction)
		+ t * t * dot(r->direction, r->direction);
	if (p2 - c->height * c->height * 0.25f <= c->radius * c->radius)
		return (t);
	return (-1.0f);
}

static float	min_valid(float a, float b)
{
	if (a < 0.0f)
		return (b);
	if (b < 0.0f || a < b)
		return (a);
	return (b);
}

float	cylinder_hit_t(const t_cylinder *c, const t_ray *r)
{
	t_vec3	oc;
	float	t;

	oc = sub_point(r->origin,
			(t_point){c->position.x, c->position.y, c->position.z});
	t = min_valid(side_t(c, oc, r, -1.0f), side_t(c, oc, r, 1.0f));
	t = min_valid(t, cap_t(c, oc, r, -1.0f));
	return (min_valid(t, cap_t(c, oc, r, 1.0f)));
}