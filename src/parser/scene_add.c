#include "parser.h"
#include "unistd.h"

bool	add_material(t_scene *sc, const t_material *m)
{
	t_material	*data;
	uint32_t	new_cap;

	if (sc->material_count == sc->material_capacity)
	{
		new_cap = sc->material_capacity * 2;
		if (new_cap == 0)
			new_cap = 4;
		data = ft_realloc(sc->materials,
				sc->material_capacity * sizeof(t_material),
				new_cap * sizeof(t_material));
		if (!data)
			return (false);
		sc->materials = data;
		sc->material_capacity = new_cap;
	}
	sc->materials[sc->material_count] = *m;
	sc->material_count++;
	return (true);
}

static bool	grow_pool(t_shape_pool *pool, size_t size)
{
	uint32_t	new_cap;
	void		*data;

	new_cap = pool->capacity * 2;
	if (new_cap == 0)
		new_cap = 4;
	data = ft_realloc(pool->data, pool->capacity * size, new_cap * size);
	if (!data)
		return (false);
	pool->data = data;
	pool->capacity = new_cap;
	return (true);
}

bool	append_pool(t_scene *sc, t_shape_type type,
		const void *object, size_t size)
{
	t_shape_pool	*pool;

	pool = &sc->pools[type];
	if (pool->count == pool->capacity && !grow_pool(pool, size))
		return (false);
	ft_memcpy((char *)pool->data + pool->count * size, object, size);
	pool->count++;
	return (true);
}


bool	add_shape_ref(t_scene *sc, t_shape_type type, uint32_t material_id)
{
	t_shape		*data;
	uint32_t	new_cap;

	if (sc->shape_count == sc->shape_capacity)
	{
		new_cap = sc->shape_capacity * 2;
		if (new_cap == 0)
			new_cap = 4;
		data = ft_realloc(sc->shapes, sc->shape_capacity * sizeof(t_shape),
				new_cap * sizeof(t_shape));
		if (!data)
			return (false);
		sc->shapes = data;
		sc->shape_capacity = new_cap;
	}
	sc->shapes[sc->shape_count] = (t_shape){type,
		sc->pools[type].count - 1, material_id};
	sc->shape_count++;
	return (true);
}