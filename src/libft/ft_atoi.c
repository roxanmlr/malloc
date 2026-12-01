/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 14:25:22 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 11:15:35 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	long long	res;
	int			sign;
	size_t		i;

	sign = 1;
	i = 0;
	while (('\t' <= nptr[i] && nptr[i] <= '\r') || nptr[i] == ' ')
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	res = 0;
	while ('0' <= nptr[i] && nptr[i] <= '9')
	{
		res += nptr[i] - '0';
		if ('0' <= nptr[i + 1] && nptr[i + 1] <= '9')
			res *= 10;
		i++;
	}
	return ((int)res * sign);
}
