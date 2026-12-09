/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_with_flags.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 17:32:09 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/28 19:41:49 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_no_minus_flag(char conv, size_t arg_len, t_format *p_f,
		t_value *p_val)
{
	size_t	max_len;
	int		siz_write;

	max_len = 0;
	siz_write = 0;
	if (ft_strchr("scduixXp", conv) != NULL && ft_has_flag(p_f, '-') == 0
		&& (ft_has_flag(p_f, '0') == 0 || p_f->has_precision))
	{
		max_len = arg_len;
		if (p_f->has_precision && p_f->precision > 0
			&& max_len > (size_t)p_f->precision && conv == 's')
			max_len = p_f->precision;
		else if (p_f->has_precision && p_f->precision > 0
			&& max_len < (size_t)p_f->precision && ft_strchr("duixXp",
				conv) != NULL)
			max_len = p_f->precision;
		if (ft_has_flag(p_f, '#') && ft_strchr("xX", conv) != NULL)
			max_len += ft_strlen("0X");
		if (conv == 'd' || conv == 'i')
			siz_write += ft_print_n(' ', p_f->width - max_len
					- (p_val->s_int < 0 || ft_has_flag(p_f, '+')));
		else
			siz_write += ft_print_n(' ', p_f->width - max_len);
	}
	return (siz_write);
}

void	ft_hashtag_flag(char conv, int *p_siz_write, t_value *p_val,
		t_format *p_f)
{
	if (ft_has_flag(p_f, '#') && ft_strchr("xX", conv) != NULL)
	{
		if (p_f->has_precision && p_f->precision == 0 && p_val->u_int == 0)
			;
		else if (p_val->u_int == 0)
			;
		else if (conv == 'x')
		{
			*p_siz_write += ft_strlen("0x");
			ft_putstr_fd("0x", 1);
		}
		else
		{
			*p_siz_write += ft_strlen("0x");
			ft_putstr_fd("0X", 1);
		}
	}
}

void	ft_plus_space_flag(char conv, int *p_siz_write, t_value *p_val,
		t_format *p_f)
{
	if ((conv == 'd' || conv == 'i') && (p_val->s_int < 0 || ft_has_flag(p_f,
				'+')))
		*p_siz_write += ft_print_n('-' * (p_val->s_int < 0) + '+'
				* (p_val->s_int >= 0), 1);
	else if ((conv == 'd' || conv == 'i') && ft_has_flag(p_f, '+') == 0
		&& ft_has_flag(p_f, ' '))
		*p_siz_write += ft_print_n(' ', p_val->s_int >= 0);
}

int	ft_zero_flag(char conv, t_format *p_f, size_t arg_len,
		t_value *p_val)
{
	if (ft_has_flag(p_f, '0') && ft_strchr("diuxXp", conv) != NULL
		&& ft_has_flag(p_f, '-') == 0 && p_f->has_precision == 0)
	{
		if (conv == 'd' || conv == 'i')
			return (ft_print_n('0', p_f->width - arg_len - (p_val->s_int < 0
						|| ft_has_flag(p_f, '+'))));
		else
			return (ft_print_n('0', p_f->width - arg_len));
	}
	return (0);
}

int	ft_print_precision(char conv, t_value *p_val, t_format *p_f,
		size_t arg_len)
{
	if (p_f->has_precision && p_f->precision >= 0 && ft_strchr("diuxXp",
			conv) != NULL)
	{
		if (conv == 'p' && !(p_f->precision == 0 && p_val->u_int == 0))
			ft_putstr_fd("Ox", 1);
		return (ft_print_n('0', p_f->precision - arg_len));
	}
	return (0);
}
