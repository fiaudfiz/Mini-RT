#include "parser.h"

/*
** Клас символу за O(1): один доступ до таблиці.
** (unsigned char) — щоб символи > 127 не дали від'ємний індекс.
** Усе, що не вказано явно, = 0 = K_ELSE.
*/
int	char_class(char c)
{
	static const unsigned char	cls[256] = {
	[0] = K_EOS,
	[' '] = K_SPACE, ['\t'] = K_SPACE, ['\r'] = K_SPACE,
	['\v'] = K_SPACE, ['\f'] = K_SPACE,
	['\n'] = K_ENDL,
	['#'] = K_HASH,
	[','] = K_COMMA,
	['.'] = K_DOT,
	['+'] = K_SIGNE, ['-'] = K_SIGNE,
	['0'] = K_DIGIT, ['1'] = K_DIGIT, ['2'] = K_DIGIT, ['3'] = K_DIGIT,
	['4'] = K_DIGIT, ['5'] = K_DIGIT, ['6'] = K_DIGIT, ['7'] = K_DIGIT,
	['8'] = K_DIGIT, ['9'] = K_DIGIT,
	};

	return (cls[(unsigned char)c]);
}

/*
** Наступний стан автомата = next[стан][клас символу].
** Рядки: S_START, S_INT, S_SGN, S_DOT, S_FRC.
** Колонки: ELSE SPACE ENDL HASH COMMA DOT EOS DIGIT SIGNE.
*/
int	dfa_table(int state, int tok)
{
	static const unsigned char	next[S_ERR][K_COUNT] = {
	{S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_INT, S_SGN},
	{S_ERR, S_ACC, S_ACC, S_ACC, S_ACC, S_DOT, S_ACC, S_INT, S_ERR},
	{S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_INT, S_ERR},
	{S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_ERR, S_FRC, S_ERR},
	{S_ERR, S_ACC, S_ACC, S_ACC, S_ACC, S_ERR, S_ACC, S_FRC, S_ERR},
	};

	return (next[state][tok]);
}