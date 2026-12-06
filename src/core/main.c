/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:31:12 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/05 20:35:23 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ft_memory.h"
#include "render.h"
#include "mlx.h"
#include <stdlib.h>
#include <string.h>
#include "pool.h"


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
    if (minirt->pool)
    {
        pool_destroy(minirt->pool);
        minirt->pool = NULL;
    }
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
    *camera = new_camera(WIN_WIDTH, WIN_HEIGHT, 1.0472f);
    camera->position = (t_point){0.0f, 1.0f, 10.0f};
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
    if (!append_pool(scene, SHAPE_TRIANGLE,
            &triangle, sizeof(t_triangle)))
        return (false);
    return (add_shape_ref(scene, SHAPE_TRIANGLE, material_id));
}

static bool add_quad(t_scene *scene, t_point a,
        t_point b, t_point c, t_point d, int material)
{
    if (!add_triangle(scene, a, b, c, material))
        return (false);
    return (add_triangle(scene, a, c, d, material));
}

static bool add_box(t_scene *s, float x1, float x2,
        float y1, float y2, float z1, float z2, int mat)
{
    if (!add_quad(s, (t_point){x1,y1,z1}, (t_point){x2,y1,z1},
            (t_point){x2,y2,z1}, (t_point){x1,y2,z1}, mat))
        return (false);
    if (!add_quad(s, (t_point){x2,y1,z2}, (t_point){x1,y1,z2},
            (t_point){x1,y2,z2}, (t_point){x2,y2,z2}, mat))
        return (false);
    if (!add_quad(s, (t_point){x1,y1,z2}, (t_point){x1,y1,z1},
            (t_point){x1,y2,z1}, (t_point){x1,y2,z2}, mat))
        return (false);
    if (!add_quad(s, (t_point){x2,y1,z1}, (t_point){x2,y1,z2},
            (t_point){x2,y2,z2}, (t_point){x2,y2,z1}, mat))
        return (false);
    if (!add_quad(s, (t_point){x1,y2,z1}, (t_point){x2,y2,z1},
            (t_point){x2,y2,z2}, (t_point){x1,y2,z2}, mat))
        return (false);
    return (add_quad(s, (t_point){x1,y1,z2}, (t_point){x2,y1,z2},
            (t_point){x2,y1,z1}, (t_point){x1,y1,z1}, mat));
}

static bool add_window(t_scene *s, float x, float y,
        float z, int mat)
{
    if (!add_quad(s, (t_point){x,y,z}, (t_point){x + 0.55f,y,z},
            (t_point){x + 0.55f,y + 0.65f,z},
            (t_point){x,y + 0.65f,z}, 8))
        return (false);
    return (add_quad(s, (t_point){x + 0.06f,y + 0.06f,z + 0.01f},
            (t_point){x + 0.49f,y + 0.06f,z + 0.01f},
            (t_point){x + 0.49f,y + 0.59f,z + 0.01f},
            (t_point){x + 0.06f,y + 0.59f,z + 0.01f}, mat));
}

static bool add_windows(t_scene *s, float x, float y,
        float z, int columns, int rows)
{
    int i;
    int j;

    j = 0;
    while (j < rows)
    {
        i = 0;
        while (i < columns)
        {
            if (!add_window(s, x + i * 0.85f, y + j * 1.0f,
                    z, (i + j) % 3))
                return (false);
            i++;
        }
        j++;
    }
    return (true);
}

static bool add_building(t_scene *s, float x1, float x2,
        float height, float front, float depth, int mat)
{
    if (!add_box(s, x1, x2, -1.5f, height, front,
            front - depth, mat))
        return (false);
    if (!add_windows(s, x1 + 0.2f, -0.8f,
            front + 0.025f, (int)((x2 - x1) / 0.85f), 
            (int)((height + 0.5f) / 1.0f)))
        return (false);
    return (add_box(s, x1 - 0.08f, x2 + 0.08f,
            height, height + 0.18f, front + 0.08f,
            front - depth - 0.08f, 6));
}

static bool init_buildings(t_scene *s)
{
    if (!add_building(s, -9.0f, -4.0f, 5.5f, 2.0f, 3.0f, 3))
        return (false);
    if (!add_building(s, -9.0f, -4.0f, 7.0f, -3.0f, 3.0f, 4))
        return (false);
    if (!add_building(s, -8.0f, -4.0f, 4.0f, -9.0f, 3.0f, 5))
        return (false);
    if (!add_building(s, 4.0f, 9.0f, 6.0f, 1.0f, 3.0f, 3))
        return (false);
    if (!add_building(s, 4.0f, 9.0f, 8.0f, -4.0f, 3.0f, 4))
        return (false);
    return (add_building(s, 4.0f, 8.0f, 5.0f, -10.0f, 3.0f, 5));
}


static bool init_sidewalks(t_scene *s)
{
    if (!add_box(s, -4.0f, -3.0f, -1.5f, -1.25f,
            5.0f, -18.0f, 6))
        return (false);
    return (add_box(s, 3.0f, 4.0f, -1.5f, -1.25f,
            5.0f, -18.0f, 6));
}

static bool add_road_line(t_scene *s, float z)
{
    return (add_quad(s,
        (t_point){-0.07f, -1.47f, z},
        (t_point){0.07f, -1.47f, z},
        (t_point){0.07f, -1.47f, z - 1.0f},
        (t_point){-0.07f, -1.47f, z - 1.0f}, 2));
}

static bool init_road(t_scene *s)
{
    float z;

    if (!add_plane(s, (t_point){0.0f, -1.5f, 0.0f},
            (t_vec3){0.0f, 1.0f, 0.0f}, 8))
        return (false);
    z = 4.0f;
    while (z > -18.0f)
    {
        if (!add_road_line(s, z))
            return (false);
        z -= 2.5f;
    }
    return (true);
}


static bool add_lamp(t_scene *s, float x, float z)
{
    if (!add_box(s, x - 0.06f, x + 0.06f, -1.25f, 2.7f,
            z, z - 0.12f, 9))
        return (false);
    if (!add_box(s, x, x + 0.9f, 2.55f, 2.67f,
            z, z - 0.12f, 9))
        return (false);
    return (add_box(s, x + 0.65f, x + 1.0f, 2.4f, 2.55f,
            z + 0.05f, z - 0.2f, 2));
}

static bool init_lamps(t_scene *s)
{
    if (!add_lamp(s, -3.3f, 3.0f))
        return (false);
    if (!add_lamp(s, 2.5f, 0.0f))
        return (false);
    if (!add_lamp(s, -3.3f, -5.0f))
        return (false);
    return (add_lamp(s, 2.5f, -9.0f));
}


static bool add_car(t_scene *s, float x, float z, int color)
{
    if (!add_box(s, x - 0.9f, x + 0.9f, -1.25f, -0.65f,
            z, z - 2.8f, color))
        return (false);
    if (!add_box(s, x - 0.65f, x + 0.65f, -0.65f, 0.05f,
            z - 0.45f, z - 2.1f, 9))
        return (false);
    if (!add_quad(s, (t_point){x - 0.58f,-0.6f,z - 0.42f},
            (t_point){x + 0.58f,-0.6f,z - 0.42f},
            (t_point){x + 0.58f,-0.05f,z - 0.85f},
            (t_point){x - 0.58f,-0.05f,z - 0.85f}, 10))
        return (false);
    if (!add_quad(s, (t_point){x - 0.58f,-0.6f,z - 1.7f},
            (t_point){x + 0.58f,-0.6f,z - 1.7f},
            (t_point){x + 0.58f,-0.05f,z - 2.05f},
            (t_point){x - 0.58f,-0.05f,z - 2.05f}, 10))
        return (false);
    return (true);
}

static bool init_cars(t_scene *s)
{
    if (!add_car(s, -1.5f, 3.0f, 7))
        return (false);
    if (!add_car(s, 1.3f, -3.0f, 11))
        return (false);
    return (add_car(s, -1.3f, -9.0f, 5));
}

static bool init_signs(t_scene *s)
{
    if (!add_box(s, -8.0f, -7.0f, 1.0f, 2.8f,
            2.1f, 1.9f, 1))
        return (false);
    if (!add_box(s, 5.0f, 7.5f, 3.0f, 3.8f,
            1.1f, 0.9f, 0))
        return (false);
    if (!add_box(s, -8.0f, -7.0f, -0.5f, 0.8f,
            -3.0f, -3.2f, 2))
        return (false);
    return (add_box(s, 5.0f, 8.0f, 1.0f, 1.8f,
            -4.0f, -4.2f, 1));
}

static bool init_decoration(t_scene *s)
{
    if (!add_sphere(s, (t_point){-3.0f, 2.5f, -3.0f}, 0))
        return (false);
    if (!add_sphere(s, (t_point){0.0f, 3.0f, -4.0f}, 1))
        return (false);
    return (add_sphere(s, (t_point){3.0f, 2.5f, -3.0f}, 2));
}

static bool init_scene(t_minirt *m)
{
    t_scene *scene;

    scene = &m->world.scene;
    init_camera(&m->camera);
    init_light(&m->world.light);
    if (!init_materials(scene))
        return (false);
    if (!init_road(scene))
        return (false);
    if (!init_sidewalks(scene))
        return (false);
    if (!init_buildings(scene))
        return (false);
    if (!init_lamps(scene))
        return (false);
    if (!init_cars(scene))
        return (false);
    if (!init_signs(scene))
        return (false);
    return (init_decoration(scene));
}
/*
int main(void)
{
    t_minirt minirt;
    t_pool  *pool;
    t_render_pool render;

    pool = pool_create(get_nb_threads(), 1);
    if (!pool)
		return (1);
    ft_memset(&minirt, 0, sizeof(t_minirt));
    if (!init_scene(&minirt))
        return (1);
    if (create_canva(&minirt))
        return (1);
    render_init(&render, &minirt);
	minirt.render = &render;
	minirt.pool = pool;
    //render(&minirt);//	render_frame(&render, pool);
    render_frame(&render, pool);
    mlx_put_image_to_window(minirt.mlx, minirt.win, minirt.img, 0, 0);
    mlx_loop(minirt.mlx);
    pool_destroy(pool);
    return (0);
}*/


int main(void)
{
    t_minirt minirt;
    //t_pool  *pool;
    //t_render_pool render;

    //pool = pool_create(get_nb_threads(), 1);
    //if (!pool)
		//return (1);
    ft_memset(&minirt, 0, sizeof(t_minirt));
    if (!init_scene(&minirt))
        return (1);
    if (create_canva(&minirt))
        return (1);
    //render_init(&render, &minirt);
	//minirt.render = &render;
	//minirt.pool = pool;
    render(&minirt);//	render_frame(&render, pool);
    //render_frame(&render, pool);
    //mlx_put_image_to_window(minirt.mlx, minirt.win, minirt.img, 0, 0);
    //pool_destroy(pool);
    mlx_hook(minirt.win, 2, 1L << 0, key_handler, &minirt);
    mlx_hook(minirt.win, 17, 0, close_handler, &minirt);
    mlx_hook(minirt.win, 12, 0, handle_expose, &minirt);
    mlx_loop(minirt.mlx);
    return (0);
}

/*

static bool init_spheres(t_scene *scene)
{
    int layer;
    int row;
    int col;
    t_point center;
    int material;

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
                material = (layer * 100 + row * 10 + col) % 12;
                if (!add_sphere(scene, center, material))
                    return (false);
                col++;
            }
            row++;
        }
        layer++;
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
    return (init_spheres(scene));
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
*/