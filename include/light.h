/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:48:46 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/09 09:30:10 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIGHT_H
# define LIGHT_H

#include "geometry_type.h"
#include "shape.h"

typedef struct s_light
{
    //t_vec3 lv;
    t_color intensity;
    t_point position;
    float   brightness_ratio;
}t_light;

t_color lightning(t_material m, t_light l, t_point p ,t_vec3 eyev, t_vec3 normal_v, bool shadowed);
t_vec3  reflect(t_vec3 in, t_vec3 normal);


#endif