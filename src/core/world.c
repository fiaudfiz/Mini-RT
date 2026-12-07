/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   world.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 10:35:47 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/07 16:43:23 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

/*t_world create_world()
{
    t_world new;
    return (new);
}*/

//light source -10 -10 -10

t_comps prepare_computation(t_intersection *i, t_ray r,
        const t_world *world)
{
    t_comps comps;

    comps.t = i->t;
    comps.obj = i->shape;
    comps.point = position(r, comps.t);
    comps.eyev = mul_vec3_scalar(r.direction, -1.0f);
    comps.normal_v = normal_at(world, i->shape, comps.point);
    comps.over_point = add_point_vec3(comps.point,
            mul_vec3_scalar(comps.normal_v, EPSILON));
    if (dot(comps.normal_v, comps.eyev) < 0)
    {
        comps.inside = true;
        comps.normal_v = mul_vec3_scalar(comps.normal_v, -1.0f);
    }
    else
        comps.inside = false;
    return (comps);
}

