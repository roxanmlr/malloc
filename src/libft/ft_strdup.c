/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 14:53:01 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 21:11:29 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*ret;

	len = ft_strlen(s);
	ret = (char *) malloc((len + 1) * sizeof (char));
	if (ret == NULL)
		return (NULL);
	ft_bzero((void *)ret, len + 1);
	ft_strlcpy(ret, s, len + 1);
	return (ret);
}
