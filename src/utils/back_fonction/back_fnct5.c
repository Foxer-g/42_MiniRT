/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   back_fnct5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 16:40:39 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/03 14:50:22 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	add_digit(t_strtod *st, int d, int dec)
{
	st->digits++;
	if (st->mant == 0 && d == 0)
	{
		if (dec)
			st->decimal++;
		return ;
	}
	if (st->nsig < 19)
	{
		st->mant = st->mant * 10 + d;
		st->nsig++;
		if (dec)
			st->decimal++;
	}
	else if (!dec)
		st->dropped++;
}

bool	match_str(const char *str, const char *word)
{
	while (*word)
	{
		if (ft_tolower((unsigned char)*str) != *word)
			return (false);
		str++;
		word++;
	}
	return (true);
}

void	read_digits(t_strtod *st, const char *line, int dec)
{
	while (ft_isdigit(line[st->i]))
	{
		add_digit(st, line[st->i] - '0', dec);
		st->i++;
	}
}

t_strtod	fill_strtod(const char *line)
{
	t_strtod	st;

	st.i = leap_space((char *)line);
	st.sign = get_sign(line, &st.i);
	st.nsig = 0;
	st.digits = 0;
	st.mant = 0;
	st.dropped = 0;
	st.decimal = 0;
	st.expo = 0;
	return (st);
}
