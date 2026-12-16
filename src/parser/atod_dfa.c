#include "parser.h"

/*
** 10^k : on divise n par 10^k pour remettre le point a sa place.
** k <= 0 : pas de point -> on divise par 1.
** k > 15 : securite, renvoie 0.0 -> donne inf, le bug est visible.
*/
static double	pow10_of(int k)
{
	static const double	table[] = {1e0, 1e1, 1e2, 1e3, 1e4, 1e5,
		1e6, 1e7, 1e8, 1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15};

	if (k <= 0)
		return (1.0);
	if (k > 15)
		return (0.0);
	return (table[k]);
}

/*
** Lit un nombre en UN passage : l'automate verifie, Horner calcule.
** Succes : *out = nombre, *s sur le separateur apres le nombre, return 1.
** Erreur : *s et *out ne bougent pas, return 0.
*/
int	ft_atod(const char **s, double *out)
{
	const char	*p;
	t_num		nb;
	int			state;
	int			k;

	p = *s;
	nb = (t_num){0, 0, 0};
	state = S_START;
	while (state < S_ERR)
	{
		k = char_class(*p);
		state = dfa_table(state, k);
		if (k == K_DIGIT)
		{
			if (nb.digits < 16)
				nb.n = nb.n * 10 + (*p - '0');
			nb.digits++;
			if (state == S_FRC)
				nb.frac++;
		}
		if (state < S_ERR)
			p++;
	}
	if (state == S_ERR || nb.digits > 15)
		return (0);
	*out = (double)nb.n / pow10_of(nb.frac);
	if (**s == '-')
		*out = -*out;
	*s = p;
	return (1);
}