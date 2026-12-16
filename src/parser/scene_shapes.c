#include "parser.h"

static t_material	default_material(void)
{
	t_material	m;

	m.color = (t_color){1.0f, 1.0f, 1.0f};
	m.ambiant = 1.0f;
	m.diffuse = 0.9f;
	m.specular = 0.8f;
	m.shininess = 100.0f;
	m.transparency = 0.0f;
	m.refractive_index = 1.0f;
	return (m);
}

/*
 sc->material_count ДО add_material = номер, який отримає новий матеріал.
 Записуємо його і в саму фігуру (для рендера через пули),
і в shapes[] (через add_shape_ref).
*/
int	add_sphere_line(const char **s, t_scene *sc)
{
	t_sphere	sp;
	t_material	m;

	ft_bzero(&sp, sizeof(sp));
	m = default_material();
	if (!parse_sphere(s, &sp, &m))
		return (0);
	sp.transform = identity_matrix4();
	sp.inverse_transform = identity_matrix4();
	sp.transpose_inverse_transform = identity_matrix4();
	sp.material_id = sc->material_count;
	return (add_material(sc, &m)
		&& append_pool(sc, SHAPE_SPHERE, &sp, sizeof(t_sphere))
		&& add_shape_ref(sc, SHAPE_SPHERE, sp.material_id));
}

int	add_plane_line(const char **s, t_scene *sc)
{
	t_plane		pl;
	t_material	m;

	ft_bzero(&pl, sizeof(pl));
	m = default_material();
	if (!parse_plane(s, &pl, &m))
		return (0);
	pl.transform = identity_matrix4();
	pl.material_id = sc->material_count;
	return (add_material(sc, &m)
		&& append_pool(sc, SHAPE_PLANE, &pl, sizeof(t_plane))
		&& add_shape_ref(sc, SHAPE_PLANE, pl.material_id));
}

int	add_cylinder_line(const char **s, t_scene *sc)
{
	t_cylinder	cy;
	t_material	m;

	ft_bzero(&cy, sizeof(cy));
	m = default_material();
	if (!parse_cylinder(s, &cy, &m))
		return (0);
	cy.transform = identity_matrix4();
	cy.material_id = sc->material_count;
	return (add_material(sc, &m)
		&& append_pool(sc, SHAPE_CYLINDER, &cy, sizeof(t_cylinder))
		&& add_shape_ref(sc, SHAPE_CYLINDER, cy.material_id));
}

int	add_triangle_line(const char **s, t_scene *sc)
{
	t_triangle	tr;
	t_material	m;

	ft_bzero(&tr, sizeof(tr));
	m = default_material();
	if (!parse_triangle(s, &tr, &m))
		return (0);
	tr.transform = identity_matrix4();
	tr.inverse_transform = identity_matrix4();
	tr.transpose_inverse_transform = identity_matrix4();
	tr.material_id = sc->material_count;
	return (add_material(sc, &m)
		&& append_pool(sc, SHAPE_TRIANGLE, &tr, sizeof(t_triangle))
		&& add_shape_ref(sc, SHAPE_TRIANGLE, tr.material_id));
}