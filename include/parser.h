#ifndef PARSER_H
# define PARSER_H

# include <stdbool.h>
# include <stdint.h>
# include "minirt.h"
# include "ft_memory.h"
# include "ft_stdlib.h"
# include "ft_io.h"
# include "ft_strings.h"

# define PARSE_EPS 1e-6f
# define PARSE_PI 3.14159265358979323846

/*
** Character classes (columns of the automaton table).
** K_ELSE MUST be first (= 0): every char not in the table gets 0.
** K_COUNT MUST be last: it equals the number of classes.
*/
typedef enum e_typesigne
{
	K_ELSE,
	K_SPACE,
	K_ENDL,
	K_HASH,
	K_COMMA,
	K_DOT,
	K_EOS,
	K_DIGIT,
	K_SIGNE,
	K_COUNT
}	t_typesigne;

/*
** Automaton states (rows of the automaton table).
** Active states first. S_ERR and S_ACC are final and MUST be last.
*/
typedef enum e_state
{
	S_START,
	S_INT,
	S_SGN,
	S_DOT,
	S_FRC,
	S_ERR,
	S_ACC
}	t_state;

/* What ft_atod builds while reading one number. */
typedef struct s_num
{
	long	n;
	int		digits;
	int		frac;
}	t_num;

/* Lives only while the file is parsed. */
typedef struct s_parser
{
	const char	*p;
	int			line;
	int			count_a;
	int			count_c;
	int			count_l;
	t_minirt	*rt;
}	t_parser;

/* parser.c */
int		char_class(char c);
int		dfa_table(int state, int tok);

/* ft_atod.c */
int		ft_atod(const char **s, double *out);

/* parse_utils.c */
int		eat(const char **s, char c);
int		sep(const char **s);
int		end_of_line(const char **s);
int		id_is(const char **s, const char *id);

/* parse_fields.c */
int		parse_vec3(const char **s, t_vec3 *v);
int		parse_point(const char **s, t_point *pt);
int		parse_color(const char **s, t_color *c);
int		parse_dir(const char **s, t_vec3 *v);

/* parse_elements.c */
int		parse_ambient(t_parser *ps);
int		parse_light(t_parser *ps);
int		parse_camera(t_parser *ps);

/* parse_shapes.c */
int		parse_sphere(const char **s, t_sphere *sp, t_material *m);
int		parse_plane(const char **s, t_plane *pl, t_material *m);
int		parse_cylinder(const char **s, t_cylinder *cy, t_material *m);
int		parse_triangle(const char **s, t_triangle *tr, t_material *m);

/* scene_add.c */
bool	add_material(t_scene *sc, const t_material *m);
bool	append_pool(t_scene *sc, t_shape_type type,
			const void *object, size_t size);
bool	add_shape_ref(t_scene *sc, t_shape_type type, uint32_t material_id);

/* scene_shapes.c */
int		add_sphere_line(const char **s, t_scene *sc);
int		add_plane_line(const char **s, t_scene *sc);
int		add_cylinder_line(const char **s, t_scene *sc);
int		add_triangle_line(const char **s, t_scene *sc);

/* parse_scene.c */
int		parse_lines(t_parser *ps);

/* parse_file.c */
bool	parse_scene_file(const char *path, t_minirt *rt);

#endif