/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 20:32:06 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/28 19:41:10 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_val(char conv, size_t arg_len, t_format *p_f, t_value *p_val)
{
	int	siz_write;

	siz_write = (int)arg_len;
	if (conv == 'c' || conv == '%')
		ft_putchar_fd(p_val->c, 1);
	else if (conv == 'i' || conv == 'd')
	{
		if (!p_f->has_precision || !(p_f->precision == 0 && p_val->s_int == 0))
			ft_print_signed_int(p_val->s_int);
	}
	else if (conv == 'u' || conv == 'x' || conv == 'X' || (conv == 'p'
			&& p_f->precision > 0))
	{
		if (!p_f->has_precision || !(p_f->precision == 0 && p_val->u_int == 0))
			ft_print_unsigned_int(p_val->u_int, conv);
	}
	else if (conv == 's')
		ft_print_str(p_val->str, p_f);
	else if (conv == 'p' && p_f->has_precision == 0)
		ft_print_ptr(p_val->ptr);
	return (siz_write);
}

int	ft_minus_flag(char conv, size_t arg_len, t_format *p_f,
		t_value *p_val)
{
	size_t	max_len;

	if (ft_has_flag(p_f, '-') && conv != '%')
	{
		max_len = arg_len;
		if (p_f->has_precision && p_f->precision > 0
			&& max_len > (size_t)p_f->precision && conv == 's')
			max_len = p_f->precision;
		else if (p_f->has_precision && p_f->precision > 0
			&& max_len < (size_t)p_f->precision && ft_strchr("duixXp",
				conv) != NULL)
			max_len = p_f->precision;
		if (conv == 'd' || conv == 'i')
			return (ft_print_n(' ', p_f->width - max_len - (p_val->s_int < 0
						|| ft_has_flag(p_f, '+'))));
		else
			return (ft_print_n(' ', p_f->width - max_len));
	}
	return (0);
}

int	ft_print_with_format(char conv, t_format *p_f, va_list ap)
{
	int		siz_write;
	size_t	arg_len;
	t_value	val;

	siz_write = 0;
	arg_len = 0;
	ft_init_val_conv(conv, &val, ap);
	ft_get_arg_len(conv, &arg_len, &val, p_f);
	if (ft_strchr("uxXp", conv) != NULL && p_f->has_precision
		&& p_f->precision == 0 && val.u_int == 0)
		arg_len = 0;
	else if (ft_strchr("di", conv) != NULL && p_f->has_precision
		&& p_f->precision == 0 && val.s_int == 0)
		arg_len = 0;
	siz_write += ft_no_minus_flag(conv, arg_len, p_f, &val);
	ft_plus_space_flag(conv, &siz_write, &val, p_f);
	ft_hashtag_flag(conv, &siz_write, &val, p_f);
	siz_write += ft_zero_flag(conv, p_f, arg_len, &val);
	siz_write += ft_print_precision(conv, &val, p_f, arg_len);
	siz_write += ft_print_val(conv, arg_len, p_f, &val);
	siz_write += ft_minus_flag(conv, arg_len, p_f, &val);
	return (siz_write);
}

void	ft_print_on_format(const char *s, int *p_siz_write, size_t *p_pos,
		va_list ap)
{
	char		conv;
	t_format	f;

	conv = s[*p_pos + 1 + ft_first_car_pos(&s[*p_pos + 1], "cspdiuxX%")];
	if (ft_init(s, p_pos, &f) == 0)
		return ;
	*p_siz_write += ft_print_with_format(conv, &f, ap);
	ft_move_pos(s, p_pos, conv);
}

int	ft_printf(const char *s, ...)
{
	int		siz_write;
	size_t	pos;
	size_t	temp;
	va_list	ap;

	siz_write = 0;
	pos = 0;
	va_start(ap, s);
	while (pos < ft_strlen(s))
	{
		temp = ft_first_car_pos(&s[pos], "%");
		if (temp != 0)
			siz_write += write(1, s + pos, temp);
		pos += temp;
		if (s[pos] != '%')
			continue ;
		ft_print_on_format(s, &siz_write, &pos, ap);
	}
	va_end(ap);
	return (siz_write);
}
