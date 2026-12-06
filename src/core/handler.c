/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:45:15 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/05 17:48:39 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "mlx.h"
#include <stdlib.h>

int	key_handler(int key, void *param)
{
	t_minirt	*minirt;

	minirt = (t_minirt *)param;
	if (key == 65307)
		close_handler(minirt);
	return (0);
}

int	close_handler(void *param)
{
	t_minirt	*minirt;

	minirt = (t_minirt *)param;
	destroy_minirt(minirt);
	exit(0);
	return (0);
}

int	handle_expose(void *param)
{
	t_minirt	*minirt;

	minirt = (t_minirt *)param;
	mlx_put_image_to_window(minirt->mlx, minirt->win,
		minirt->img, 0, 0);
	return (0);
}