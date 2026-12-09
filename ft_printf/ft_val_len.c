/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_val_len.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:54:17 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/27 15:40:33 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

size_t	ft_signed_int_len(int dec)
{
	long	d;
	size_t	res;

	d = (long)dec;
	if (d < 0)
		d = -d;
	if (d == 0)
		return (1);
	res = 0;
	while (d)
	{
		d /= 10;
		res++;
	}
	return (res);
}

size_t	ft_unsigned_int_len(uintptr_t dec, char conv)
{
	uintptr_t	d;
	size_t		res;

	d = dec;
	if (d == 0)
		return (1);
	res = 0;
	while (d)
	{
		if (conv == 'u')
			d /= 10;
		else
			d /= 16;
		res++;
	}
	return (res);
}

size_t	ft_string_len(const char *s, t_format *p_f)
{
	if (s == NULL && (!p_f->has_precision
			|| p_f->precision >= (int)ft_strlen("(null)")))
		return (ft_strlen("(null)"));
	else if (s != NULL && (!p_f->has_precision
			|| p_f->precision >= (int)ft_strlen(s)))
		return (ft_strlen(s));
	else if (s != NULL && p_f->precision > 0)
		return (p_f->precision);
	return (0);
}

size_t	ft_ptr_len(uintptr_t p)
{
	if (p == 0)
		return (ft_strlen("(nil)"));
	return (ft_strlen("Ox") + ft_unsigned_int_len(p, 'x'));
}
