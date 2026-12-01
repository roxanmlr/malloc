/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 14:39:33 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 17:12:13 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>
#include <stdint.h>

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*res;

	if (nmemb == 0 || size == 0)
	{
		res = malloc(0);
		if (res == NULL)
			return (NULL);
		return (ft_memset(res, 0, 1));
	}
	if (nmemb > SIZE_MAX / size)
		return (NULL);
	res = malloc (nmemb * size);
	if (res == NULL)
		return (NULL);
	return (ft_memset(res, 0, nmemb * size));
}
