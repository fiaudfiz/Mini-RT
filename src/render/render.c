/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:10:59 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/11/30 19:35:44 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "ray.h"
#include "mlx.h"

float *intersect_world(t_world w, t_ray r)
{
    int i;
    t_intersection *tab;

    i = 0;

    while (i < w.total_shapes)
    {
        tab = intersect_sphere(w.scene.pools[SHAPE_SPHERE].data[i], r); //should return every intersections in ascending order
        i++;
    }
    return (tab);
} //tableau de pointeur de fonction en fonction du type de la shape
// fontion qui va nous couter le plus du projet en cycle CPU

t_ray   ray_for_pixel (t_cam c, int px, int py)
{
    float world_x;
    float world_y;
    t_ray   new;
    t_point pixel;
    t_point p;

    int x_offset = (px + 0.5) * c.pixel_size;
    int y_offset = (py + 0.5) * c.pixel_size;
    world_x = c.half_width - x_offset;
    world_y = c.half_height - y_offset;
    p.x = world_x;
    p.y = world_y;
    p.z = -1.0f;
    pixel  = mult_matrix4_point(inverse(c.transformation), p);
    new.origin = mult_matrix4_point(inverse(c.transformation), c.position); //dans le livre cest 0 0 0
    new.direction = normalize_vec3(sub_point(pixel, new.origin));
    return (new);
}


void    render(t_minirt m)
{
    int i = 0;
    int j = 0;
    t_ray   r;
    int     *pixel_ptr;
    t_color c;

    pixel_ptr = (int *)m.addr;
    while (i < m.world.canva.height)
    {
        j = 0;
        while (j < m.world.canva.width)
        {
            r = ray_for_pixel(m.camera, i, j);
            c = color_at(m.world, r);
            write_pixel(m, i, j, c, &pixel_ptr);
            j++;
        }
        i++;
    }
    mlx_put_image_to_window(m.mlx, m.win, m.img, 0, 0);
    return ;
}