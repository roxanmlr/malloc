/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 16:18:36 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 15:24:55 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_save_sign(int *p_sign, long *p_n)
{
	size_t	siz;
	int		dup;

	*p_sign = 1;
	siz = 0;
	if (*p_n < 0)
	{
		*p_sign = -1;
		*p_n = -*p_n;
		siz++;
	}
	dup = *p_n;
	while (dup != 0)
	{
		dup /= 10;
		siz++;
	}
	return (siz);
}

char	*ft_itoa(int n)
{
	size_t	len;
	int		sign;
	size_t	siz;
	char	*ret;
	long	nb;

	if (n == 0)
		return (ft_strdup("0"));
	nb = n;
	siz = ft_save_sign(&sign, &nb);
	ret = (char *)ft_calloc(siz + 1, sizeof(char));
	if (ret == NULL)
		return (NULL);
	if (sign == -1)
		ret[0] = '-';
	len = siz - 1;
	while (1)
	{
		ret[len] = '0' + nb % 10;
		nb /= 10;
		if (len == 0 || (len == 1 && sign == -1))
			break ;
		len--;
	}
	return (ret);
}
