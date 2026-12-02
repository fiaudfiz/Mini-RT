/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 10:35:30 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/02 18:05:31 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include <stdlib.h>
#include "ft_memory.h"
#include "render.h"
#include "mlx.h"
#include <stdio.h>

static void init_camera(t_cam *camera)
{
    *camera = new_camera(WIN_WIDTH, WIN_HEIGHT, 1.0472f);
    camera->position = (t_point){0.0f, 1.5f, 9.0f};
    camera->color = (t_color){1.0f, 1.0f, 1.0f};
}

static void init_light(t_light *light)
{
    light->position = (t_point){-5.0f, 8.0f, 5.0f};
    light->intensity = (t_color){1.0f, 1.0f, 1.0f};
}

static void set_material(t_material *m, t_color color,
        float diffuse, float specular, float shininess)
{
    m->color = color;
    m->ambiant = 0.1f;
    m->diffuse = diffuse;
    m->specular = specular;
    m->shininess = shininess;
    m->transparency = 0.0f;
    m->refractive_index = 1.0f;
}

static bool init_materials(t_scene *scene)
{
    scene->materials = malloc(5 * sizeof(t_material));
    if (!scene->materials)
        return (false);
    scene->material_count = 5;
    set_material(&scene->materials[0],
        (t_color){1.0f, 0.05f, 0.05f}, 0.9f, 0.9f, 200.0f);
    set_material(&scene->materials[1],
        (t_color){0.05f, 0.15f, 1.0f}, 0.8f, 0.9f, 150.0f);
    set_material(&scene->materials[2],
        (t_color){0.05f, 0.9f, 0.15f}, 0.8f, 0.5f, 80.0f);
    set_material(&scene->materials[3],
        (t_color){1.0f, 0.7f, 0.05f}, 0.8f, 0.8f, 120.0f);
    set_material(&scene->materials[4],
        (t_color){0.8f, 0.8f, 0.8f}, 0.9f, 0.2f, 20.0f);
    return (true);
}

static bool add_sphere(t_scene *scene, t_point center,
        float radius, int material_id)
{
    t_sphere *sphere;
    t_shape *new_shapes;

    sphere = malloc(sizeof(t_sphere));
    if (!sphere)
        return (false);
    sphere->center = center;
    sphere->position = (t_vec3){center.x, center.y, center.z};
    sphere->radius = radius;
    sphere->transform = identity_matrix4();
    if (radius != 1.0f)
        sphere->transform = scaling(radius, radius, radius);
    scene->pools[SHAPE_SPHERE].data = sphere;
    scene->pools[SHAPE_SPHERE].count++;
    scene->pools[SHAPE_SPHERE].capacity++;
    new_shapes = realloc(scene->shapes,
            (scene->shape_count + 1) * sizeof(t_shape));
    if (!new_shapes)
        return (false);
    scene->shapes = new_shapes;
    scene->shapes[scene->shape_count] = (t_shape){
        SHAPE_SPHERE,
        scene->pools[SHAPE_SPHERE].count - 1,
        material_id
    };
    scene->shape_count++;
    scene->shape_capacity = scene->shape_count;
    return (true);
}

static bool add_plane(t_scene *scene, t_point position,
        t_vec3 normal, int material_id)
{
    t_plane *plane;
    t_plane *planes;
    t_shape *shapes;

    plane = malloc(sizeof(t_plane));
    if (!plane)
        return (false);
    plane->position = position;
    plane->normal = normal;
    plane->transform = identity_matrix4();
    planes = realloc(scene->pools[SHAPE_PLANE].data,
            (scene->pools[SHAPE_PLANE].count + 1) * sizeof(t_plane));
    if (!planes)
        return (false);
    scene->pools[SHAPE_PLANE].data = planes;
    planes[scene->pools[SHAPE_PLANE].count] = *plane;
    free(plane);
    scene->pools[SHAPE_PLANE].count++;
    scene->pools[SHAPE_PLANE].capacity =
        scene->pools[SHAPE_PLANE].count;
    shapes = realloc(scene->shapes,
            (scene->shape_count + 1) * sizeof(t_shape));
    if (!shapes)
        return (false);
    scene->shapes = shapes;
    scene->shapes[scene->shape_count] = (t_shape){
        SHAPE_PLANE,
        scene->pools[SHAPE_PLANE].count - 1,
        material_id
    };
    scene->shape_count++;
    scene->shape_capacity = scene->shape_count;
    return (true);
}

static bool init_scene(t_minirt *m)
{
    t_scene *scene;

    scene = &m->world.scene;
    init_camera(&m->camera);
    init_light(&m->world.light);
    if (!init_materials(scene))
        return (false);
    if (!add_plane(scene, (t_point){0.0f, -1.0f, 0.0f},
            (t_vec3){0.0f, 1.0f, 0.0f}, 4))
        return (false);
    if (!add_plane(scene, (t_point){0.0f, 0.0f, -6.0f},
            (t_vec3){0.0f, 0.0f, 1.0f}, 4))
        return (false);
    if (!add_sphere(scene, (t_point){-2.5f, 0.0f, 0.0f}, 1.0f, 0))
        return (false);
    if (!add_sphere(scene, (t_point){0.0f, 0.0f, 0.0f}, 1.0f, 1))
        return (false);
    if (!add_sphere(scene, (t_point){2.5f, 0.0f, 0.0f}, 1.0f, 2))
        return (false);
    if (!add_sphere(scene, (t_point){-1.25f, 1.5f, -2.0f}, 0.5f, 3))
        return (false);
    if (!add_sphere(scene, (t_point){1.25f, 1.5f, -2.0f}, 0.5f, 0))
        return (false);
    return (true);
}

int main(void)
{
    t_minirt minirt;

    ft_memset(&minirt, 0, sizeof(t_minirt));
    if (!init_scene(&minirt))
        return (1);
    if (create_canva(&minirt))
        return (1);
    render(&minirt);
    mlx_loop(minirt.mlx);
    return (0);
}
