/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 20:11:05 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/11/30 17:04:28 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "light.h"
#include "render.h"
#include "minirt.h"
#include <math.h>
#include <stdlib.h>

t_color lightning(t_material m, t_light l, t_point p ,t_vec3 eyev, t_vec3 normal_v, bool shadowed)
{
    t_color diffuse;
    t_color specular;
    t_color   ambiant;
    t_color effective_color;
    effective_color = mult_color(m.color , l.intensity);
    t_vec3 lightv;
    lightv = normalize_vec3(sub_point(l.position, p));
    ambiant = mult_color_scalar(effective_color, m.ambiant);
    t_color new;

    int dot_normal = dot(lightv, normal_v);
    if (dot_normal < 0)
    {
        diffuse = create_color(1.0f, 1.0f, 1.0f);
        specular = create_color(1.0f, 1.0f, 1.0f);
    }
    else
    {
        diffuse = mult_color_scalar(mult_color_scalar(effective_color, m.diffuse), dot_normal); //meme chose
        t_vec3 reflectv;
        reflectv = reflect( mul_vec3_scalar(lightv, -1.0f), normal_v);
        int reflect_dot_eye = dot(reflectv, eyev);
        if(reflect_dot_eye <= 0)
            specular = create_color(1.0f, 1.0f, 1.0f);
        else
        {
            float factor = pow(reflect_dot_eye, m.shininess);
            specular = mult_color_scalar(mult_color_scalar(l.intensity, m.specular), factor); 
        }
    }
    t_color result = add_color(add_color(ambiant, diffuse), specular);
    return (result);     
}

t_color shade_hit(t_world w, t_comps comps)
{
    bool shadowed;
    shadowed = is_shadowed(w, comps.over_point);
    return (lightning(w.scene.materials[comps.obj.material_id], w.light, comps.point, comps.eyev, comps.normal_v, shadowed));
}


bool is_shadowed(t_world w, t_point p)
{
    t_vec3 v;
    t_intersection *h;

    v = sub_point(w.light.position, p);
    float distance = vec3_lenght(v);
    t_vec3 direction = normalize_vec3(v);
    t_ray r;
    r.origin = p;
    r.direction = direction;
    t_intersection *i = intersect_world(w, r);
    h = hit(i); //fonction a revoir
    if (h && (h->t < distance))
        return (true);
    return (false);
}

t_vec3  reflect(t_vec3 in, t_vec3 normal)
{
    return (mul_vec3_scalar(mul_vec3_scalar(sub_vec3(in, normal), 2), dot(in, normal))); //fonction sub_vec3 a faire
}