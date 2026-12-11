/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix_operations.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 10:59:46 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 11:06:23 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "matrix.h"
#include "minirt.h"
#include <math.h>

bool if_eq_matrix4(t_matrix4 a, t_matrix4 b)
{
    int i;
    
    i = 0;
    while (i < 16)
    {
        if (fabsf(a.matrix[i] - b.matrix[i]) > EPSILON)
            return (1);
        i++;
    }
    return (0);
}

float minor(t_matrix4 a, int row, int col)
{
    t_matrix3 new;
    float det;

    new = submatrix4(a, row, col);
    det = determinant3(new);
    return (det);
}

float cofactor(t_matrix4 a, int row, int col)
{
    float det;

    det = minor(a, row, col);
    if ((row + col) % 2 != 0)
        det *= -1;
    return (det);
}

t_matrix4 transpose_matrix(t_matrix4 a)
{
    t_matrix4 new;
    int i;

    i = 0;
    while (i < 16)
    {
        new.matrix[i] = a.matrix[(i % 4) * 4 + (i / 4)];
        i++;
    }
    return (new);
}

t_matrix4 inverse(t_matrix4 a)
{
    t_matrix4 new;
    float det;
    int i;
    int j;

    det = determinant4(a);
    if (fabs(det) < EPSILON)
        return (identity_matrix4());
    i = 0;
    while (i < 4)
    {
        j = 0;
        while (j < 4)
        {
            new.matrix[j * 4 + i] = cofactor(a, i, j) / det;
            j++;
        }
        i++;
    }
    return (new);
}