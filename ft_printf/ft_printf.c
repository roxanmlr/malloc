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

int	ft_print_val_fd(t_out *out, char conv, size_t arg_len, t_format *p_f, t_value *p_val)
{
	int	siz_write;

	siz_write = (int)arg_len;
	if (conv == 'c' || conv == '%')
		ft_print_n_fd(out, p_val->c, 1);
	else if (conv == 'i' || conv == 'd')
	{
		if (!p_f->has_precision || !(p_f->precision == 0 && p_val->s_int == 0))
			ft_print_signed_int_fd(out, p_val->s_int);
	}
	else if (conv == 'u' || conv == 'x' || conv == 'X')
	{
		if (!p_f->has_precision || !(p_f->precision == 0 && p_val->u_int == 0))
			ft_print_unsigned_int_fd(out, p_val->u_int, conv);
	}
	else if (conv == 's')
		ft_print_str_fd(out, p_val->str, p_f);
	return (siz_write);
}

int	ft_print_minus_flag_fd(t_out *out, char conv, size_t arg_len, t_format *p_f,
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
		max_len += ft_prefix_len(conv, p_val, p_f);
		if (conv == 'd' || conv == 'i')
			return (ft_print_n_fd(out, ' ', p_f->width - max_len - (p_val->s_int < 0
						|| ft_has_flag(p_f, '+'))));
		else
			return (ft_print_n_fd(out, ' ', p_f->width - max_len));
	}
	return (0);
}

/* %p is printed as %#x, or as the string "(nil)" for a null pointer */
static char	ft_convert_ptr(t_value *p_val, t_format *p_f)
{
	uintptr_t	ptr;

	ptr = p_val->ptr;
	if (ptr == 0)
	{
		p_val->str = "(nil)";
		p_f->has_precision = 1;
		p_f->precision = ft_strlen(p_val->str);
		return ('s');
	}
	p_val->u_int = ptr;
	ft_put_flag(p_f, '#');
	return ('x');
}

int	ft_print_with_format_fd(t_out *out, char conv, t_format *p_f, va_list *ap)
{
	int		siz_write;
	size_t	arg_len;
	t_value	val;

	ft_bzero(&val, sizeof(val));
	siz_write = 0;
	arg_len = 0;
	ft_init_val_conv(conv, &val, p_f, ap);
	if (conv == 'p')
		conv = ft_convert_ptr(&val, p_f);
	ft_get_arg_len(conv, &arg_len, &val, p_f);
	if (ft_strchr("uxXp", conv) != NULL && p_f->has_precision
		&& p_f->precision == 0 && val.u_int == 0)
		arg_len = 0;
	else if (ft_strchr("di", conv) != NULL && p_f->has_precision
		&& p_f->precision == 0 && val.s_int == 0)
		arg_len = 0;
	siz_write += ft_print_no_minus_flag_fd(out, conv, arg_len, p_f, &val);
	ft_print_plus_space_flag_fd(out, conv, &siz_write, &val, p_f);
	ft_print_hashtag_flag_fd(out, conv, &siz_write, &val, p_f);
	siz_write += ft_print_zero_flag_fd(out, conv, p_f, arg_len, &val);
	siz_write += ft_print_precision_fd(out, conv, p_f, arg_len);
	siz_write += ft_print_val_fd(out, conv, arg_len, p_f, &val);
	siz_write += ft_print_minus_flag_fd(out, conv, arg_len, p_f, &val);
	return (siz_write);
}

void	ft_print_on_format_fd(t_out *out, const char *s, int *p_siz_write, size_t *p_pos,
		va_list *ap)
{
	char		conv;
	t_format	f;

	conv = s[*p_pos + 1 + ft_first_car_pos(&s[*p_pos + 1], "cspdiuxX%")];
	if (conv == '\0')
	{
		*p_pos += ft_strlen(&s[*p_pos]);
		return ;
	}
	if (ft_init(s, p_pos, &f) == 0)
		return ;
	*p_siz_write += ft_print_with_format_fd(out, conv, &f, ap);
	ft_move_pos(s, p_pos, conv);
}

int	ft_vaprintf_fd(int fd, const char *s, va_list ap){
	int	siz_write = 0;
	size_t	temp = 0;
	size_t	pos = 0;
	t_out	out = {fd, 0};
	va_list	args;

	va_copy(args, ap);
	while (!out.error && pos < ft_strlen(s))
	{
		temp = ft_first_car_pos(&s[pos], "%");
		ft_out_write(&out, s + pos, temp);
		siz_write += temp;
		pos += temp;
		if (s[pos] != '%')
			continue ;
		ft_print_on_format_fd(&out, s, &siz_write, &pos, &args);
	}
	va_end(args);
	if (out.error)
		return -1;
	return siz_write;
}

int	ft_printf(const char *s, ...){
	va_list	ap;

	va_start(ap, s);
	int siz_write = ft_vaprintf_fd(STDOUT_FILENO, s, ap);
	va_end(ap);
	return siz_write;
}

int	ft_printf_fd(int fd, const char *s, ...)
{
	va_list	ap;

	va_start(ap, s);
	int siz_write = ft_vaprintf_fd(fd, s, ap);
	va_end(ap);
	return siz_write;
}
