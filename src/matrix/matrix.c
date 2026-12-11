/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 23:16:28 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 11:06:01 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "matrix.h"

t_matrix4 identity_matrix4(void)
{
    t_matrix4 new;
    int         i;

    i = 0;
    while (i < 16)
    {
        new.matrix[i] = 0;
        if (i % 5 == 0)
            new.matrix[i] = 1;
        i++;
    }
    return (new);
}

float determinant4(t_matrix4 a)
{
    float det;
    int i;

    det = 0;
    i = 0;
    while (i < 4)
    {
        det += a.matrix[i] * cofactor(a, 0, i);
        i++;
    }
    return (det);
}

t_matrix3 submatrix4(t_matrix4 a, int row, int col)
{
    t_matrix3 new;
    int i;
    int dst;

    i = 0;
    dst = 0;
    while (i < 16)
    {
        if (i / 4 != row && i % 4 != col)
        {
            new.matrix[dst] = a.matrix[i];
            dst++;
        }
        i++;
    }
    return (new);
}

t_matrix2	submatrix3(t_matrix3 a, int row, int col)
{
	t_matrix2	new;
	int			i;
	int			j;
	int			k;

	i = 0;
	k = 0;
	while (i < 3)
	{
		j = 0;
		while (j < 3)
		{
			if (i != row && j != col)
			{
				new.matrix[k] = a.matrix[i * 3 + j];
				k++;
			}
			j++;
		}
		i++;
	}
	return (new);
}

float	determinant3(t_matrix3 a)
{
	t_matrix2	sub;
	float		det;
	int			col;

	det = 0.0f;
	col = 0;
	while (col < 3)
	{
		sub = submatrix3(a, 0, col);
		if (col % 2 == 0)
			det += a.matrix[col] * determinant2(sub);
		else
			det -= a.matrix[col] * determinant2(sub);
		col++;
	}
	return (det);
}
