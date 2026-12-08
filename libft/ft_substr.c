/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 15:05:33 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 18:49:51 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static int	min(size_t a, size_t b)
{
	if (a < b)
		return (a);
	return (b);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*ret;
	size_t	siz;

	if (start > ft_strlen(s))
		return (ft_calloc(1, 1));
	siz = min(ft_strlen(s) - start, len) + 1;
	ret = (char *) ft_calloc(siz, sizeof (char));
	if (ret == NULL)
		return (NULL);
	ft_strlcpy(ret, s + start, siz);
	return (ret);
}
