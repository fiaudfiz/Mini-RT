#include "parser.h"
static int	dispatch_shape(t_parser *ps)
{
	t_scene	*sc;

	sc = &ps->rt->world.scene;
	if (id_is(&ps->p, "sp"))
		return (add_sphere_line(&ps->p, sc));
	if (id_is(&ps->p, "pl"))
		return (add_plane_line(&ps->p, sc));
	if (id_is(&ps->p, "cy"))
		return (add_cylinder_line(&ps->p, sc));
	if (id_is(&ps->p, "tr"))
		return (add_triangle_line(&ps->p, sc));
	return (0);
}

static int	dispatch(t_parser *ps)
{
	if (id_is(&ps->p, "A"))
		return (parse_ambient(ps));
	if (id_is(&ps->p, "C"))
		return (parse_camera(ps));
	if (id_is(&ps->p, "L"))
		return (parse_light(ps));
	return (dispatch_shape(ps));
}

int	parse_lines(t_parser *ps)
{
	while (*ps->p)
	{
		if (!end_of_line(&ps->p) && !dispatch(ps))
			return (0);
		if (*ps->p == '\n')
		{
			ps->p++;
			ps->line++;
		}
	}
	return (1);
}