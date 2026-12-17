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

void	ft_print_signed_int_fd(t_out *out, long long dec)
{
	unsigned long long	d;

	d = dec;
	if (dec < 0)
		d = -d;
	ft_print_unsigned_int_fd(out, d, 'u');
}

void	ft_print_unsigned_int_fd(t_out *out, unsigned long long dec, char conv)
{
	if (dec > 15 && conv != 'u')
		ft_print_unsigned_int_fd(out, dec / 16, conv);
	else if (dec > 9 && conv == 'u')
		ft_print_unsigned_int_fd(out, dec / 10, conv);
	if (conv == 'x' || conv == 'p')
		ft_print_n_fd(out, "0123456789abcdef"[dec % 16], 1);
	else if (conv == 'X')
		ft_print_n_fd(out, "0123456789ABCDEF"[dec % 16], 1);
	else if (conv == 'u')
		ft_print_n_fd(out, "0123456789"[dec % 10], 1);
}

void	ft_print_str_fd(t_out *out, const char *s, t_format *p_f)
{
	if (s == NULL && (!p_f->has_precision
			|| p_f->precision >= (int)ft_strlen("(null)")))
		ft_out_str(out, "(null)");
	else if (s != NULL && (!p_f->has_precision
			|| p_f->precision >= (int)ft_strlen(s)))
		ft_out_str(out, s);
	else if (s != NULL && p_f->precision > 0)
		ft_out_write(out, s, p_f->precision);
}
