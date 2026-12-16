/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shape.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 15:25:24 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 18:37:22 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHAPE_H
# define SHAPE_H

#include "geometry_type.h"
#include "matrix.h"
#include <stdint.h>

typedef enum e_shape_type
{
    SHAPE_SPHERE,
    SHAPE_PLANE,
    SHAPE_CYLINDER,
    SHAPE_TRIANGLE,
    SHAPE_TYPE_COUNT
}   t_shape_type;

typedef struct s_shape //tableau qui dit quel sphere a quel endroit
{
    t_shape_type  type; //type of shape
    uint32_t      index; //index dans le sous tableau
    uint32_t      material_id; //id du tableau material*
}   t_shape;

typedef struct s_shape_pool //case du tableau pour un seul type ex sphere
{
    void        *data; //tableau de type de shape ex sphere.
    uint32_t    count; //combien de shape de ce type
    uint32_t    capacity; //capacity total of the tab 
}   t_shape_pool;

typedef struct s_material
{
    t_color color;
    float   ambiant;
    float   diffuse;
    float   specular;
    float   shininess;
    float   transparency;
    float   refractive_index;
}   t_material;

typedef struct s_sphere
{
    t_point     world_center;
    float       r2;
    bool        uniform;
    uint32_t    material_id;
    t_vec3      position;
    float      radius;
    t_vec3      normal;
    t_point     center;
    t_matrix4   transform;
    t_matrix4   inverse_transform;
    t_matrix4   transpose_inverse_transform;
}   t_sphere;

typedef struct s_plane
{
    t_matrix4    transform;
    t_point      position;
    t_vec3      normal;
    uint32_t    material_id;
}   t_plane;

typedef struct s_cylinder
{
    t_matrix4    transform;
    t_vec3      position;
    t_vec3      axis;
    t_vec3      normal;
    uint32_t    material_id;
    float      radius;
    float      height;
}   t_cylinder;

typedef struct s_triangle
{
    t_matrix4  transform;
    t_matrix4   inverse_transform;
    t_matrix4   transpose_inverse_transform;
    t_point     p1;
    t_point     p2;
    t_point     p3;
    t_vec3     edge1;
    t_vec3     edge2;
    uint32_t    material_id;
}   t_triangle;

typedef struct s_aabb
{
    t_point min;
    t_point max;
}   t_aabb;

typedef struct s_scene
{
    t_shape_pool    pools[SHAPE_TYPE_COUNT]; //tableau de type de shape
    t_shape         *shapes; //tableau de shape pour recuperer l'index
    t_material     *materials; //tableau de materials avec un id
    t_aabb          sp_box;
    t_aabb          tri_box;
    t_aabb          cyl_box;
    uint32_t        shape_count; //nombre total de shape
    uint32_t        shape_capacity; //????
    uint32_t        material_count; //nombre total de material differents
    uint32_t        material_capacity;
}   t_scene;


#endif