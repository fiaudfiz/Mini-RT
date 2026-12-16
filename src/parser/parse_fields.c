#include "parser.h"
#include <math.h>

/* number "," number "," number  — read in double, stored as float */
int	parse_vec3(const char **s, t_vec3 *v)
{
	double	d[3];

	if (!(ft_atod(s, &d[0]) && eat(s, ',')
			&& ft_atod(s, &d[1]) && eat(s, ',')
			&& ft_atod(s, &d[2])))
		return (0);
	v->x = (float)d[0];
	v->y = (float)d[1];
	v->z = (float)d[2];
	return (1);
}

/* Same as parse_vec3, for a point: t_point is its own struct type. */
int	parse_point(const char **s, t_point *pt)
{
	t_vec3	v;

	if (!parse_vec3(s, &v))
		return (0);
	pt->x = v.x;
	pt->y = v.y;
	pt->z = v.z;
	return (1);
}

/* One color channel: integer 0..255, stored directly as 0..1. */
static int	parse_channel(const char **s, float *out)
{
	const char	*p;
	int			v;
	int			n;

	p = *s;
	v = 0;
	n = 0;
	while (char_class(*p) == K_DIGIT && n < 4)
	{
		v = v * 10 + (*p - '0');
		p++;
		n++;
	}
	if (n == 0 || n > 3 || v > 255)
		return (0);
	*out = v / 255.0f;
	*s = p;
	return (1);
}

/* channel "," channel "," channel */
int	parse_color(const char **s, t_color *c)
{
	return (parse_channel(s, &c->r) && eat(s, ',')
		&& parse_channel(s, &c->g) && eat(s, ',')
		&& parse_channel(s, &c->b));
}

/* Direction: each axis in [-1, 1], not zero, then normalized. */
int	parse_dir(const char **s, t_vec3 *v)
{
	float	len;

	if (!parse_vec3(s, v))
		return (0);
	if (v->x < -1 || v->x > 1 || v->y < -1 || v->y > 1
		|| v->z < -1 || v->z > 1)
		return (0);
	len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
	if (len < PARSE_EPS)
		return (0);
	v->x /= len;
	v->y /= len;
	v->z /= len;
	return (1);
}