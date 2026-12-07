/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtod.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 13:24:22 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/03 15:24:44 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static bool	reading(t_strtod *st, char **end, const char *line)
{
	read_digits(st, line, 0);
	if (line[st->i] == LOCAL)
	{
		st->i++;
		read_digits(st, line, 1);
	}
	if (st->digits == 0)
	{
		if (end)
			*end = (char *)line;
		return (true);
	}
	return (false);
}

static void	get_expo(const char *line, t_strtod *st)
{
	int	start;
	int	neg;

	start = st->i++;
	neg = 0;
	if (line[st->i] == '-' || line[st->i] == '+')
		neg = (line[st->i++] == '-');
	if (!ft_isdigit(line[st->i]))
	{
		st->i = start;
		return ;
	}
	while (ft_isdigit(line[st->i]))
	{
		if (st->expo < 1000000)
			st->expo = st->expo * 10 + (line[st->i] - '0');
		st->i++;
	}
	if (neg)
		st->expo = -st->expo;
}

static double	get_conv(const t_strtod *st)
{
	long double	r;
	long		expo;

	if (st->mant == 0)
		return (0.0);
	expo = st->expo + st->dropped - st->decimal;
	if (st->nsig + expo > 310)
	{
		errno = ERANGE;
		return (HUGE_VAL);
	}
	if (st->nsig + expo < -330)
	{
		errno = ERANGE;
		return (0.0);
	}
	r = (long double)st->mant * powl(10.0L, (long double)expo);
	if (r > DBL_MAX)
		return (errno = ERANGE, HUGE_VAL);
	if (r < DBL_MIN)
		errno = ERANGE;
	return ((double)r);
}

static int	get_special(const char *line, t_strtod *st, double *out)
{
	*out = HUGE_VAL;
	if (match_str(line + st->i, "infinity"))
		st->i += 8;
	else if (match_str(line + st->i, "inf"))
		st->i += 3;
	else if (match_str(line + st->i, "nan"))
	{
		st->i += 3;
		*out = NAN;
	}
	else
		return (0);
	return (1);
}

double	ft_strtod(const char *line, char **end)
{
	t_strtod	st;
	double		special;

	errno = 0;
	st = fill_strtod(line);
	if (get_special(line, &st, &special))
	{
		if (end)
			*end = (char *)line + st.i;
		return (copysign(special, (double)st.sign));
	}
	if (reading(&st, end, line))
		return (0.0);
	if (line[st.i] == 'e' || line[st.i] == 'E')
		get_expo(line, &st);
	if (end)
		*end = (char *)line + st.i;
	return (copysign(get_conv(&st), (double)st.sign));
}
