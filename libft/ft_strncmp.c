/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 12:47:13 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 19:13:39 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	min(size_t a, size_t b)
{
	if (a < b)
		return (a);
	return (b);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	min_siz;

	min_siz = min(min(ft_strlen(s1), ft_strlen(s2)), n);
	if (min_siz < n)
		min_siz = min_siz + 1;
	return (ft_memcmp(s1, s2, min_siz));
}
