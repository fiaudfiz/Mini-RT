/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:23:03 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/10 23:23:12 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	destroy_scene(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < SHAPE_TYPE_COUNT)
		free(scene->pools[i++].data);
	free(scene->shapes);
	free(scene->materials);
}

void	destroy_minirt(t_minirt *minirt)
{
	if (!minirt)
		return ;
	destroy_scene(&minirt->world.scene);
	if (minirt->mlx && minirt->img)
		mlx_destroy_image(minirt->mlx, minirt->img);
	if (minirt->mlx && minirt->win)
		mlx_destroy_window(minirt->mlx, minirt->win);
	if (minirt->mlx)
	{
		mlx_destroy_display(minirt->mlx);
		free(minirt->mlx);
	}
}

int	main(int argc, char **argv)
{
	t_minirt	minirt;

	if (argc != 2)
		return (fprintf(stderr, "Error\nusage: ./miniRT scene.rt\n"), 1);
	ft_memset(&minirt, 0, sizeof(t_minirt));
	if (!parse_scene(argv[1], &minirt))
		return (destroy_minirt(&minirt), 1);
	build_boxes(&minirt.world.scene);
	if (create_canva(&minirt))
		return (destroy_minirt(&minirt), 1);
	render(&minirt);
	mlx_hook(minirt.win, 2, 1L << 0, key_handler, &minirt);
	mlx_hook(minirt.win, 17, 0, close_handler, &minirt);
	mlx_hook(minirt.win, 12, 0, handle_expose, &minirt);
	mlx_loop(minirt.mlx);
	return (0);
}