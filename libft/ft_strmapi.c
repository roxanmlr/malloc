/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 16:43:13 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 17:03:35 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	unsigned int	i;
	char			*ret;

	if (s == NULL)
		return (NULL);
	ret = ft_strdup(s);
	if (ret == NULL)
		return (NULL);
	i = 0;
	while (ret[i])
	{
		ret[i] = f(i, s[i]);
		i++;
	}
	return (ret);
}
