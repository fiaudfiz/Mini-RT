/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fiaudfiz <fiaudfiz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 23:23:03 by fiaudfiz          #+#    #+#             */
/*   Updated: 2026/12/16 18:47:50 by fiaudfiz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include <stdio.h>
#include "mlx.h"
#include "parser.h"

static void	box_merge(t_aabb *a, const t_aabb *b)
{
	a->min.x = fminf(a->min.x, b->min.x);
	a->min.y = fminf(a->min.y, b->min.y);
	a->min.z = fminf(a->min.z, b->min.z);
	a->max.x = fmaxf(a->max.x, b->max.x);
	a->max.y = fmaxf(a->max.y, b->max.y);
	a->max.z = fmaxf(a->max.z, b->max.z);
}

static t_aabb	pool_box(const t_scene *s, t_shape_type type)
{
	t_aabb		box;
	t_aabb		cur;
	uint32_t	i;

	box = (t_aabb){{INFINITY, INFINITY, INFINITY},
	{-INFINITY, -INFINITY, -INFINITY}};
	i = 0;
	while (i < s->pools[type].count)
	{
		cur = shape_box(s, type, i);
		box_merge(&box, &cur);
		i++;
	}
	return (box);
}

void	build_boxes(t_scene *s)
{
	s->sp_box = pool_box(s, SHAPE_SPHERE);
	s->tri_box = pool_box(s, SHAPE_TRIANGLE);
	s->cyl_box = pool_box(s, SHAPE_CYLINDER);
}

/* Звільняє все, що виділив парсер: пули фігур, список фігур, матеріали. */
static void	destroy_scene(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < SHAPE_TYPE_COUNT)
	{
		free(scene->pools[i].data);
		scene->pools[i].data = NULL;
		i++;
	}
	free(scene->shapes);
	scene->shapes = NULL;
	free(scene->materials);
	scene->materials = NULL;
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
		free(minirt->mlx);
	minirt->mlx = NULL;
}

static int	usage_error(void)
{
	ft_putstr_fd("Error\nusage: ./miniRT <scene.rt>\n", 2);
	return (1);
}

int	main(int argc, char **argv)
{
	t_minirt	minirt;

	if (argc != 2)
		return (usage_error());
	ft_memset(&minirt, 0, sizeof(t_minirt));
	if (!parse_scene_file(argv[1], &minirt))
		return (destroy_minirt(&minirt), 1);
	if (create_canva(&minirt))
	{
		ft_putstr_fd("Error\ncannot open window\n", 2);
		return (destroy_minirt(&minirt), 1);
	}
	render(&minirt);
	mlx_hook(minirt.win, 2, 1L << 0, key_handler, &minirt);
	mlx_hook(minirt.win, 17, 0, close_handler, &minirt);
	mlx_hook(minirt.win, 12, 0, handle_expose, &minirt);
	mlx_loop(minirt.mlx);
	destroy_minirt(&minirt);
	return (0);
}