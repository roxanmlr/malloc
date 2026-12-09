/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_val.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:56:13 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/27 17:42:09 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_print_signed_int(int dec)
{
	long	d;

	d = (long)dec;
	if (d < 0)
		d = -d;
	if ((int)d == INT_MIN)
		ft_putstr_fd("2147483648", 1);
	else
		ft_putnbr_fd((int)d, 1);
}

void	ft_print_unsigned_int(uintptr_t dec, char conv)
{
	if (dec > 15 && conv != 'u')
		ft_print_unsigned_int(dec / 16, conv);
	else if (dec > 9 && conv == 'u')
		ft_print_unsigned_int(dec / 10, conv);
	if (conv == 'x' || conv == 'p')
		ft_putchar_fd("0123456789abcdef"[dec % 16], 1);
	else if (conv == 'X')
		ft_putchar_fd("0123456789ABCDEF"[dec % 16], 1);
	else if (conv == 'u')
		ft_putchar_fd("0123456789"[dec % 10], 1);
}

void	ft_print_str(const char *s, t_format *p_f)
{
	if (s == NULL && (!p_f->has_precision
			|| p_f->precision >= (int)ft_strlen("(null)")))
		ft_putstr_fd("(null)", 1);
	else if (s != NULL && (!p_f->has_precision
			|| p_f->precision >= (int)ft_strlen(s)))
		ft_putstr_fd((char *)s, 1);
	else if (s != NULL && p_f->precision > 0)
		write(1, s, p_f->precision);
}

void	ft_print_ptr(uintptr_t p)
{
	if (p == 0)
		ft_putstr_fd("(nil)", 1);
	else
	{
		ft_putstr_fd("0x", 1);
		ft_print_unsigned_int(p, 'x');
	}
}
