/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_matrix.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 11:04:21 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/11 11:06:13 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "matrix.h"
#include "ft_memory.h"

t_matrix4 create_matrix4(float matrix[16])
{
    t_matrix4 new;

    ft_memcpy(new.matrix, matrix, 16 * sizeof(float));
    return (new);
}

t_matrix2 create_matrix2(float matrix[4])
{
    t_matrix2 new;

    ft_memcpy(new.matrix, matrix, 4 * sizeof(float));
    return (new);
}

t_matrix3 create_matrix3(float matrix[9])
{
    t_matrix3 new;

    ft_memcpy(new.matrix, matrix, 9 * sizeof(float));
    return (new);
}