/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main3.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10                                     #+#    #+#             */
/*   Updated: 2026/12/10                                     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ft_memory.h"
#include "render.h"
#include "mlx.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#define SPHERE_COUNT 1000
#define GRID_SIZE 10
#define SPHERE_RADIUS 1.0f
#define SPHERE_SPACING 2.0f

static void	box_merge(t_aabb *a, const t_aabb *b)
{
	a->min.x = fminf(a->min.x, b->min.x);
	a->min.y = fminf(a->min.y, b->min.y);
	a->min.z = fminf(a->min.z, b->min.z);
	a->max.x = fmaxf(a->max.x, b->max.x);
	a->max.y = fmaxf(a->max.y, b->max.y);
	a->max.z = fmaxf(a->max.z, b->max.z);
}

static t_aabb	pool_box(const t_scene *s, t_shape_type type)
{
	t_aabb		box;
	t_aabb		cur;
	uint32_t	i;

	box = (t_aabb){{INFINITY, INFINITY, INFINITY},
	{-INFINITY, -INFINITY, -INFINITY}};
	i = 0;
	while (i < s->pools[type].count)
	{
		cur = shape_box(s, type, i);
		box_merge(&box, &cur);
		i++;
	}
	return (box);
}

void	build_boxes(t_scene *s)
{
	s->sp_box = pool_box(s, SHAPE_SPHERE);
	s->tri_box = pool_box(s, SHAPE_TRIANGLE);
	s->cyl_box = pool_box(s, SHAPE_CYLINDER);
}

static void destroy_scene(t_scene *scene)
{
    int i;

    i = 0;
    while (i < SHAPE_TYPE_COUNT)
    {
        free(scene->pools[i].data);
        i++;
    }
    free(scene->shapes);
    free(scene->materials);
}

void    destroy_minirt(t_minirt *minirt)
{
    if (!minirt)
        return ;
    destroy_scene(&minirt->world.scene);
    if (minirt->mlx && minirt->img)
        mlx_destroy_image(minirt->mlx, minirt->img);
    if (minirt->mlx && minirt->win)
        mlx_destroy_window(minirt->mlx, minirt->win);
    if (minirt->mlx)
    {
        mlx_destroy_display(minirt->mlx);
        free(minirt->mlx);
    }
}

static void init_camera(t_cam *camera)
{
    *camera = new_camera(
        WIN_WIDTH,
        WIN_HEIGHT,
        1.0472f,
        (t_point){14.0f, 12.0f, 18.0f},
        (t_vec3){-14.0f, -12.0f, -18.0f}
    );
    camera->color = (t_color){1.0f, 1.0f, 1.0f};
}

static void init_ambient(t_ambiant *ambient)
{
    ambient->color = (t_color){1.0f, 1.0f, 1.0f};
    ambient->ratio = 1.5f;
}

static void init_light(t_light *light)
{
    light->position = (t_point){-4.0f, 8.0f, 5.0f};
    light->intensity = (t_color){1.0f, 1.0f, 1.0f};
    light->brightness_ratio = 0.7f;
}

static void set_material(t_material *m, t_color color)
{
    m->color = color;
    m->ambiant = 0.3f;
    m->diffuse = 0.9f;
    m->specular = 0.8f;
    m->shininess = 100.0f;
    m->transparency = 0.0f;
    m->refractive_index = 1.0f;
}

static bool init_materials(t_scene *scene)
{
    scene->materials = malloc(12 * sizeof(t_material));
    if (!scene->materials)
        return (false);
    scene->material_count = 12;
    set_material(&scene->materials[0], (t_color){0.0f, 0.9f, 1.0f});
    set_material(&scene->materials[1], (t_color){1.0f, 0.0f, 0.55f});
    set_material(&scene->materials[2], (t_color){1.0f, 0.65f, 0.05f});
    set_material(&scene->materials[3], (t_color){0.035f, 0.035f, 0.09f});
    set_material(&scene->materials[4], (t_color){0.12f, 0.07f, 0.2f});
    set_material(&scene->materials[5], (t_color){0.08f, 0.18f, 0.35f});
    set_material(&scene->materials[6], (t_color){0.3f, 0.3f, 0.34f});
    set_material(&scene->materials[7], (t_color){1.0f, 0.15f, 0.05f});
    set_material(&scene->materials[8], (t_color){0.025f, 0.025f, 0.035f});
    set_material(&scene->materials[9], (t_color){0.15f, 0.16f, 0.2f});
    set_material(&scene->materials[10], (t_color){0.0f, 0.35f, 0.55f});
    set_material(&scene->materials[11], (t_color){0.65f, 0.05f, 0.25f});
    return (true);
}

static bool append_pool(t_scene *scene, t_shape_type type,
        const void *object, size_t size)
{
    void        *data;
    uint32_t    count;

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

static bool add_shape_ref(t_scene *scene, t_shape_type type,
        int material_id)
{
    t_shape     *shapes;
    uint32_t    index;

    index = scene->pools[type].count - 1;
    shapes = realloc(scene->shapes,
        (scene->shape_count + 1) * sizeof(t_shape));
    if (!shapes)
        return (false);
    scene->shapes = shapes;
    scene->shapes[scene->shape_count] = (t_shape){
        type, index, material_id
    };
    scene->shape_count++;
    scene->shape_capacity = scene->shape_count;
    return (true);
}

static bool add_sphere(t_scene *scene, t_point center, int material_id)
{
    t_sphere sphere;

    sphere.center = center;
    sphere.position = (t_vec3){center.x, center.y, center.z};
    sphere.radius = SPHERE_RADIUS;
    sphere.normal = (t_vec3){0.0f, 0.0f, 0.0f};
    sphere.transform = identity_matrix4();
    sphere.inverse_transform = inverse(sphere.transform);
    sphere.transpose_inverse_transform =
        transpose_matrix(sphere.inverse_transform);
    sphere.material_id = material_id;
    sphere_update_cache(&sphere);
    if (!append_pool(scene, SHAPE_SPHERE, &sphere, sizeof(t_sphere)))
        return (false);
    return (add_shape_ref(scene, SHAPE_SPHERE, material_id));
}

static bool init_spheres(t_scene *scene)
{
    int     layer;
    int     row;
    int     col;
    int     count;
    int     material;
    t_point center;

    count = 0;
    layer = 0;
    while (layer < GRID_SIZE)
    {
        row = 0;
        while (row < GRID_SIZE)
        {
            col = 0;
            while (col < GRID_SIZE)
            {
                center.x = (col - (GRID_SIZE - 1) / 2.0f)
                    * SPHERE_SPACING;
                center.y = ((GRID_SIZE - 1) / 2.0f - row)
                    * SPHERE_SPACING;
                center.z = ((GRID_SIZE - 1) / 2.0f - layer)
                    * SPHERE_SPACING;
                material = count % 12;
                if (!add_sphere(scene, center, material))
                    return (false);
                count++;
                col++;
            }
            row++;
        }
        layer++;
    }
    return (count == SPHERE_COUNT);
}

static bool init_scene(t_minirt *minirt)
{
    t_scene *scene;

    scene = &minirt->world.scene;
    init_camera(&minirt->camera);
    init_light(&minirt->world.light);
    init_ambient(&minirt->world.ambiant);
    if (!init_materials(scene))
        return (false);
     if (!init_spheres(scene))
        return (false);
    build_boxes(scene);
    return (true);
    return (true);
}

int main(void)
{
    t_minirt minirt;

    ft_memset(&minirt, 0, sizeof(t_minirt));
    if (__builtin_expect(!init_scene(&minirt), 0))
        return (1);
    if (__builtin_expect(create_canva(&minirt), 0))
        return (1);
    printf("sphere: %zu\n", sizeof(t_sphere));
    printf("shape: %zu\n", sizeof(t_shape));
    printf("cam : %zu\n",sizeof(t_cam));
    printf("minirt : %zu\n",sizeof(t_minirt));
    printf("world : %zu\n",sizeof(t_world));
    printf("scene : %zu\n",sizeof(t_scene));
    printf("triangle : %zu\n",sizeof(t_triangle));
    printf("point : %zu\n",sizeof(t_point));
    printf("matrix4 : %zu\n",sizeof(t_matrix4));
    printf("color : %zu\n",sizeof(t_color));
    printf("vec3 : %zu\n",sizeof(t_vec3));
    printf("light : %zu\n",sizeof(t_light));
    printf("canva : %zu\n",sizeof(t_canva));
    printf("ambiant : %zu\n",sizeof(t_ambiant));
    render(&minirt);
    mlx_hook(minirt.win, 2, 1L << 0, key_handler, &minirt);
    mlx_hook(minirt.win, 17, 0, close_handler, &minirt);
    mlx_hook(minirt.win, 12, 0, handle_expose, &minirt);
    mlx_loop(minirt.mlx);
    return (0);
}
