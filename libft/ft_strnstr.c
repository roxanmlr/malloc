/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 14:13:40 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 21:02:05 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	l_pos;
	size_t	b_pos;

	if (big == NULL && len == 0)
		return (NULL);
	if (little[0] == 0)
		return ((char *)big);
	if (big[0] == 0 && little[0] != 0)
		return (NULL);
	b_pos = 0;
	while (big[b_pos] && b_pos < len)
	{
		l_pos = 0;
		while (big[l_pos + b_pos] && little[l_pos] && \
				(l_pos + b_pos < len) && \
				little[l_pos] == big[l_pos + b_pos])
			l_pos++;
		if (little[l_pos] == 0)
			return ((char *)big + b_pos);
		b_pos++;
	}
	return (NULL);
}
