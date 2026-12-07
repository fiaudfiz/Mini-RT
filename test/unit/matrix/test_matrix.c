/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_matrix.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:53:28 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/07 12:09:22 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "matrix.h"
#include "ft_memory.h"

bool test_mult_matrix4(void)
{
    t_matrix4   test[16];

    test->matrix[0] = 0;
    test->matrix[1] = 0;
    test->matrix[2] = 0;
    test->matrix[3] = 0;
    test->matrix[4] = 0;
    test->matrix[5] = 0;
    test->matrix[6] = 0;
    test->matrix[7] = 0;
    test->matrix[8] = 0;
    test->matrix[9] = 0;
    test->matrix[10] = 0;
    test->matrix[11] = 0;
    test->matrix[12] = 0;
    test->matrix[13] = 0;
    test->matrix[14] = 0;
    test->matrix[15] = 0;
    test->matrix[16] = 0;
    t_matrix4 result1;
    t_matrix4   test1;
    t_matrix4   test2;

    result1 = mult_matrix4(&test1, &test2);
    if (ft_memcmp(&test, &result1, sizeof(t_matrix4)) != 0)
        return (1);
    return (0);
}

bool test_mult_matrix_point(void)
{
    t_point   test;

    test.x = 0;
    test.y = 0;
    test.z = 0;
    t_point result1;
    t_matrix4   test1;
    t_point   test2;

    result1 = mult_matrix4_point(&test1, &test2);
    if (ft_memcmp(&test, &result1,sizeof(t_point))!= 0)
        return (1);
    return (0);
}

bool    test_mult_matrix_vec3(void)
{
    t_vec3 test;

    test.x = 0;
    test.y = 0;
    test.z = 0;
    t_vec3 result1;
    t_matrix4 test1;
    t_vec3 test2;
    result1 = mult_matrix4_vec3(&test1, &test2);
    if (ft_memcmp(&result1, &test, sizeof(t_vec3)) != 0)
        return (1);
    return (0);
}