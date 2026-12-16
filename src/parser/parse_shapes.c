#include "parser.h"
#include <math.h>

/* sp <center> <diameter> <R,G,B> */
int	parse_sphere(const char **s, t_sphere *sp, t_material *m)
{
	double	d;

	if (!(sep(s) && parse_point(s, &sp->center)
			&& sep(s) && ft_atod(s, &d)
			&& sep(s) && parse_color(s, &m->color)
			&& end_of_line(s)))
		return (0);
	if (d <= 0.0)
		return (0);
	sp->position = (t_vec3){sp->center.x, sp->center.y, sp->center.z};
	sp->radius = d / 2.0;
	return (1);
}

/* pl <point> <normal> <R,G,B> */
int	parse_plane(const char **s, t_plane *pl, t_material *m)
{
	return (sep(s) && parse_point(s, &pl->position)
		&& sep(s) && parse_dir(s, &pl->normal)
		&& sep(s) && parse_color(s, &m->color)
		&& end_of_line(s));
}

/* cy <center> <axis> <diameter> <height> <R,G,B> */
int	parse_cylinder(const char **s, t_cylinder *cy, t_material *m)
{
	double	d;
	double	h;

	if (!(sep(s) && parse_vec3(s, &cy->position)
			&& sep(s) && parse_dir(s, &cy->axis)
			&& sep(s) && ft_atod(s, &d)
			&& sep(s) && ft_atod(s, &h)
			&& sep(s) && parse_color(s, &m->color)
			&& end_of_line(s)))
		return (0);
	if (d <= 0.0 || h <= 0.0)
		return (0);
	cy->radius = d / 2.0;
	cy->height = h;
	return (1);
}

/* Length of cross(a, b): 0 when the three points are on one line. */
static float	cross_len(t_vec3 a, t_vec3 b)
{
	float	x;
	float	y;
	float	z;

	x = a.y * b.z - a.z * b.y;
	y = a.z * b.x - a.x * b.z;
	z = a.x * b.y - a.y * b.x;
	return (sqrtf(x * x + y * y + z * z));
}

/* tr <p1> <p2> <p3> <R,G,B>  (our own format, not in the subject) */
int	parse_triangle(const char **s, t_triangle *tr, t_material *m)
{
	if (!(sep(s) && parse_point(s, &tr->p1)
			&& sep(s) && parse_point(s, &tr->p2)
			&& sep(s) && parse_point(s, &tr->p3)
			&& sep(s) && parse_color(s, &m->color)
			&& end_of_line(s)))
		return (0);
	tr->edge1 = (t_vec3){tr->p2.x - tr->p1.x, tr->p2.y - tr->p1.y,
		tr->p2.z - tr->p1.z};
	tr->edge2 = (t_vec3){tr->p3.x - tr->p1.x, tr->p3.y - tr->p1.y,
		tr->p3.z - tr->p1.z};
	if (cross_len(tr->edge1, tr->edge2) < PARSE_EPS)
		return (0);
	return (1);
}