/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   back_fnct4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ethutin- <ethutin-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 16:11:01 by ethutin-          #+#    #+#             */
/*   Updated: 2026/12/03 14:42:14 by ethutin-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

bool	is_k_arrow(int64_t key)
{
	return (key == K_RIGHT || key == K_LEFT || key == K_UP
		|| key == K_DOWN || key == K_KP_4 || key == K_KP_5
		|| key == K_KP_6 || key == K_KP_8);
}

bool	is_rotate(int64_t key)
{
	return ((key == K_W || key == K_S || key == K_A
			|| key == K_D || key == K_Q || key == K_E));
}

void	ft_rev(char *str, uintmax_t isnegative)
{
	uintmax_t	j;
	char		tmp;

	j = ft_strlen(str) - 1;
	while (j > isnegative)
	{
		tmp = str[isnegative];
		str[isnegative] = str[j];
		str[j] = tmp;
		j--;
		isnegative++;
	}
}

int32_t	get_10_pow(uint64_t value)
{
	int32_t	i;

	i = 0;
	while (value > 0)
	{
		++i;
		value /= 10;
	}
	return (i - 1);
}

char	*ft_utoa(uint64_t n)
{
	int32_t	i;
	char	*result;

	if (n == 0)
		return (ft_strdup("0"));
	result = ft_calloc(sizeof(char), get_10_pow(n) + 2);
	if (!result)
		return (NULL);
	i = 0;
	while (n > 0)
	{
		result[i++] = (n % 10) + '0';
		n /= 10;
	}
	ft_rev(result, 0);
	return (result);
}
