/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:24:48 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/08 17:31:27 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ft_memory.h"
#include "render.h"
#include "mlx.h"
#include <stdlib.h>
#include <string.h>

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
        //mlx_destroy_display(minirt->mlx);
        free(minirt->mlx);
    }
}
static void init_camera(t_cam *camera)
{
    *camera = new_camera(
        WIN_WIDTH,
        WIN_HEIGHT,
        1.0472f,
        (t_point){10, 0, 0},
(t_vec3){-1, 0, 0}
    );
    camera->color = (t_color){1.0f, 1.0f, 1.0f};
}

static void init_light(t_light *light)
{
    light->position = (t_point){-4.0f, 8.0f, 5.0f};
    light->intensity = (t_color){1.0f, 1.0f, 1.0f};
}

static void set_material(t_material *m, t_color color)
{
    m->color = color;
    m->ambiant = 0.1f;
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

static bool add_shape_ref(t_scene *scene, t_shape_type type, int material_id)
{
    t_shape     *shapes;
    uint32_t    index;

    index = scene->pools[type].count - 1;
    shapes = realloc(scene->shapes,
        (scene->shape_count + 1) * sizeof(t_shape));
    if (!shapes)
        return (false);
    scene->shapes = shapes;
    scene->shapes[scene->shape_count] = (t_shape){type, index, material_id};
    scene->shape_count++;
    scene->shape_capacity = scene->shape_count;
    return (true);
}

static bool add_sphere(t_scene *scene, t_point center, int material_id)
{
    t_sphere sphere;

    sphere.center = center;
    sphere.position = (t_vec3){center.x, center.y, center.z};
    sphere.radius = 1.0;
    sphere.normal = (t_vec3){0.0f, 0.0f, 0.0f};
    sphere.transform = identity_matrix4();
    sphere.inverse_transform = inverse(sphere.transform);
    sphere.transpose_inverse_transform =
        transpose_matrix(sphere.inverse_transform);
    if (!append_pool(scene, SHAPE_SPHERE, &sphere, sizeof(t_sphere)))
        return (false);
    return (add_shape_ref(scene, SHAPE_SPHERE, material_id));
}

static bool add_plane(t_scene *scene, t_point position,
        t_vec3 normal, int material_id)
{
    t_plane plane;

    plane.position = position;
    plane.normal = normal;
    plane.transform = identity_matrix4();
    if (!append_pool(scene, SHAPE_PLANE, &plane, sizeof(t_plane)))
        return (false);
    return (add_shape_ref(scene, SHAPE_PLANE, material_id));
}

static bool add_triangle(t_scene *scene, t_point a,
        t_point b, t_point c, int material_id)
{
    t_triangle triangle;

    triangle.p1 = a;
    triangle.p2 = b;
    triangle.p3 = c;
    triangle.edge1 = sub_point(triangle.p2, triangle.p1);
    triangle.edge2 = sub_point(triangle.p3, triangle.p1);
    triangle.transform = identity_matrix4();
    triangle.inverse_transform = inverse(triangle.transform);
    triangle.transpose_inverse_transform =
        transpose_matrix(triangle.inverse_transform);
    if (!append_pool(scene, SHAPE_TRIANGLE, &triangle, sizeof(t_triangle)))
        return (false);
    return (add_shape_ref(scene, SHAPE_TRIANGLE, material_id));
}

static bool init_spheres(t_scene *scene)
{
    int     layer;
    int     row;
    int     col;
    t_point center;

    layer = 0;
    while (layer < 10)
    {
        row = 0;
        while (row < 10)
        {
            col = 0;
            while (col < 10)
            {
                center.x = (col - 4.5f) * 2.5f;
                center.y = 1.0f + (row - 4.5f) * 2.5f;
                center.z = 5.0f - layer * 2.5f;
                if (!add_sphere(scene, center,
                        (layer * 100 + row * 10 + col) % 12))
                    return (false);
                col++;
            }
            row++;
        }
        layer++;
    }
    return (true);
}

static bool init_triangles(t_scene *s)
{
    int     i;
    t_point c;

    i = 0;
    while (i < 1000)
    {
        c.x = (i % 10 - 4.5f) * 2.5f + 1.25f;
        c.y = 1.0f + (i / 10 % 10 - 4.5f) * 2.5f + 1.25f;
        c.z = 5.0f - (i / 100) * 2.5f - 1.25f;
        if (!add_triangle(s, c, (t_point){c.x + 0.5f, c.y, c.z},
                (t_point){c.x, c.y + 0.5f, c.z}, i % 12))
            return (false);
        i++;
    }
    return (true);
}

static bool init_planes(t_scene *s)
{
    static const t_vec3 n[5] = {{0, 1, 0}, {0, 0, 1}, {1, 0, 0},
        {-1, 0, 0}, {0, -1, 0}};
    static const t_point p[5] = {{0, -14, 0}, {0, 0, -40}, {-30, 0, 0},
        {30, 0, 0}, {0, 30, 0}};
    int i;
    int k;

    i = 0;
    while (i < 5)
    {
        k = 0;
        while (k < 4)
        {
            if (!add_plane(s, (t_point){p[i].x + n[i].x * -k * 5.0f,
                    p[i].y + n[i].y * -k * 5.0f,
                    p[i].z + n[i].z * -k * 5.0f}, n[i], (i * 4 + k) % 12))
                return (false);
            k++;
        }
        i++;
    }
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
    if (!init_spheres(scene))
        return (false);
    if (!init_triangles(scene))
        return (false);
    return (init_planes(scene));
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
    mlx_hook(minirt.win, 2, 1L << 0, key_handler, &minirt);
    mlx_hook(minirt.win, 17, 0, close_handler, &minirt);
    mlx_hook(minirt.win, 12, 0, handle_expose, &minirt);
    mlx_loop(minirt.mlx);
    return (0);
}