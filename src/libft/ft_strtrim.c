/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 15:15:43 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 17:20:08 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isin(char c, char const *set)
{
	size_t	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*ret;
	size_t	begin;
	size_t	end;
	size_t	siz;

	if (s1 == NULL || set == NULL)
		return (NULL);
	if (ft_strlen(s1) == 0)
		return ((char *)ft_calloc(1, sizeof (char)));
	begin = 0;
	while (ft_isin(s1[begin], set))
		begin++;
	end = ft_strlen(s1) - 1;
	while (ft_isin(s1[end], set) && end > begin)
		end--;
	if (begin == end && ft_isin(begin, set))
		return ((char *)ft_calloc(0, sizeof (char)));
	siz = (ft_strlen(s1) - begin) - (ft_strlen(s1) - end) + 2;
	ret = (char *)ft_calloc(siz, sizeof(char));
	if (ret == NULL)
		return (NULL);
	ft_strlcpy(ret, (char *)s1 + begin, siz);
	return (ret);
}
