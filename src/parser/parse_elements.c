#include "parser.h"

/*
** A <ratio 0..1> <R,G,B>
** Color and ratio are stored apart: lighting() multiplies them.
*/
int	parse_ambient(t_parser *ps)
{
	t_ambiant	*a;
	double		ratio;

	a = &ps->rt->world.ambiant;
	if (ps->count_a++)
		return (0);
	if (!(sep(&ps->p) && ft_atod(&ps->p, &ratio)
			&& sep(&ps->p) && parse_color(&ps->p, &a->color)
			&& end_of_line(&ps->p)))
		return (0);
	if (ratio < 0.0 || ratio > 1.0)
		return (0);
	a->ratio = (float)ratio;
	return (1);
}

/*
** L <x,y,z> <ratio 0..1> <R,G,B>
** light_part() uses intensity as is, so the ratio goes inside it here.
*/
int	parse_light(t_parser *ps)
{
	t_light	*l;
	double	ratio;
	t_color	c;

	l = &ps->rt->world.light;
	if (ps->count_l++)
		return (0);
	if (!(sep(&ps->p) && parse_point(&ps->p, &l->position)
			&& sep(&ps->p) && ft_atod(&ps->p, &ratio)
			&& sep(&ps->p) && parse_color(&ps->p, &c)
			&& end_of_line(&ps->p)))
		return (0);
	if (ratio < 0.0 || ratio > 1.0)
		return (0);
	l->brightness_ratio = (float)ratio;
	l->intensity.r = c.r * (float)ratio;
	l->intensity.g = c.g * (float)ratio;
	l->intensity.b = c.b * (float)ratio;
	return (1);
}

/*
** C <x,y,z> <direction> <FOV in degrees>
** new_camera() wants the FOV in radians.
*/
int	parse_camera(t_parser *ps)
{
	t_point	pos;
	t_vec3	dir;
	double	fov;

	if (ps->count_c++)
		return (0);
	if (!(sep(&ps->p) && parse_point(&ps->p, &pos)
			&& sep(&ps->p) && parse_dir(&ps->p, &dir)
			&& sep(&ps->p) && ft_atod(&ps->p, &fov)
			&& end_of_line(&ps->p)))
		return (0);
	if (fov <= 0.0 || fov >= 180.0)
		return (0);
	ps->rt->camera = new_camera(WIN_WIDTH, WIN_HEIGHT,
			(float)(fov * PARSE_PI / 180.0), pos, dir);
	return (1);
}