/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 12:16:47 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 21:16:27 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	min(size_t a, size_t b)
{
	if (a < b)
		return (a);
	return (b);
}

size_t	ft_strlcat(char *dest, const char *src, size_t siz)
{
	size_t	dest_siz;

	if (dest == NULL && siz == 0)
		return (ft_strlen(src));
	dest_siz = ft_strlen(dest);
	if (siz == 0)
		return (ft_strlen(src) + min(siz, dest_siz));
	if (siz >= dest_siz)
		ft_strlcpy(dest + dest_siz, src, siz - dest_siz);
	return (ft_strlen(src) + min(siz, dest_siz));
}
