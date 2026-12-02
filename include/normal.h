/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:37:26 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/02 15:58:13 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef NORMAL_H
# define NORMAL_H

#include "geometry_type.h"
#include "shape.h"
#include "minirt.h"


t_vec3 normal_at_sphere(t_sphere s, t_point p);
t_vec3  normal_at_plane(t_plane pl, t_point p);
t_vec3  normal_at_cylinder(t_cylinder s, t_point p);
t_vec3  normal_at_triangle(t_triangle s, t_point p);
t_vec3  normal_at(t_world world, t_shape shape, t_point p);

#endif