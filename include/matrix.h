/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 12:35:11 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/06 21:39:44 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATRIX_H
# define MATRIX_H

#include <stdbool.h>
#include "geometry_type.h"

typedef struct s_matrix4
{
    float matrix[16];
}  t_matrix4;

typedef struct s_matrix3
{
    float   matrix[9];
} t_matrix3;

typedef struct matrix2
{
    float   matrix[4];
} t_matrix2;

static inline float	determinant2(t_matrix2 a)
{
	return (a.matrix[0] * a.matrix[3]
		- a.matrix[1] * a.matrix[2]);
}

static inline t_matrix4 mult_matrix4(const t_matrix4 *a, const t_matrix4 *b)
{
    t_matrix4 new;
    int i;

    i = 0;
    while (i < 16)
    {
        new.matrix[i] =
            a->matrix[(i / 4) * 4] * b->matrix[i % 4] +
            a->matrix[(i / 4) * 4 + 1] * b->matrix[4 + i % 4] +
            a->matrix[(i / 4) * 4 + 2] * b->matrix[8 + i % 4] +
            a->matrix[(i / 4) * 4 + 3] * b->matrix[12 + i % 4];
        i++;
    }
    return (new);
}

static inline t_point mult_matrix4_point(const t_matrix4 *a, const t_point *b)
{
    t_point new;

    new.x = a->matrix[0] * b->x
        + a->matrix[1] * b->y
        + a->matrix[2] * b->z
        + a->matrix[3];
    new.y = a->matrix[4] * b->x
        + a->matrix[5] * b->y
        + a->matrix[6] * b->z
        + a->matrix[7];
    new.z = a->matrix[8] * b->x
        + a->matrix[9] * b->y
        + a->matrix[10] * b->z
        + a->matrix[11];
    return (new);
}

static inline t_vec3 mult_matrix4_vec3(const t_matrix4 *a, const t_vec3 *vec)
{
    t_vec3 new;

    new.x = a->matrix[0] * vec->x
        + a->matrix[1] * vec->y
        + a->matrix[2] * vec->z;
    new.y = a->matrix[4] * vec->x
        + a->matrix[5] * vec->y
        + a->matrix[6] * vec->z;
    new.z = a->matrix[8] * vec->x
        + a->matrix[9] * vec->y
        + a->matrix[10] * vec->z;
    return (new);
}

t_matrix4 create_matrix4(float matrix[16]);
t_matrix3 create_matrix3(float matrix[9]);
t_matrix2 create_matrix2(float matrix[4]);
bool if_eq_matrix4(t_matrix4 a, t_matrix4 b);
t_matrix4 mult_matrix4(const t_matrix4 *a, const t_matrix4 *b);
t_point mult_matrix4_point(const t_matrix4 *a, const t_point *b);
t_vec3 mult_matrix4_vec3(const t_matrix4 *a, const t_vec3 *vec);
t_matrix4 transpose_matrix(t_matrix4 a);
float determinant4(t_matrix4 a);
t_matrix3 submatrix4(t_matrix4 a, int row, int col);
float minor(t_matrix4 a, int row, int col);
float cofactor(t_matrix4 a, int row, int col);
t_matrix4 inverse(t_matrix4 a);
t_matrix4   identity_matrix4(void);
t_matrix2	submatrix3(t_matrix3 a, int row, int col);
float		determinant2(t_matrix2 a);
float		determinant3(t_matrix3 a);

#endif