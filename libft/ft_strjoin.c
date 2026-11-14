/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 15:10:41 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 17:01:46 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*ret;
	size_t	siz;

	if (s1 == NULL || s2 == NULL)
		return (NULL);
	siz = ft_strlen(s1) + ft_strlen(s2) + 1;
	ret = (char *)ft_calloc(siz, sizeof (char));
	if (ret == NULL)
		return (NULL);
	ft_strlcat(ret, s1, siz);
	ft_strlcat(ret, s2, siz);
	return (ret);
}
