/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:51:34 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/28 19:15:14 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

size_t	ft_first_car_pos(const char *str, char *cars)
{
	size_t	pos;
	size_t	i;

	if (cars == NULL || cars[0] == 0)
		return (0);
	pos = 0;
	while (str[pos])
	{
		i = 0;
		while (cars[i] && str[pos] != cars[i])
			i++;
		if (str[pos] == cars[i])
			return (pos);
		pos++;
	}
	return (pos);
}

int	ft_init(const char *s, size_t *p_pos, t_format *p_f)
{
	size_t	pos;

	pos = 1;
	if (s[*p_pos] != '%')
		return (0);
	ft_bzero(p_f, sizeof(t_format));
	while (ft_put_flag(p_f, s[*p_pos + pos]))
		pos++;
	if (ft_has_any_flags(p_f, "+- .0") || ft_isdigit(s[*p_pos + pos]))
	{
		p_f->has_precision = ft_has_flag(p_f, '.');
		if (p_f->has_precision)
			p_f->precision = ft_atoi(&s[*p_pos + pos]);
		else
			p_f->width = ft_atoi(&s[*p_pos + pos]);
		while (ft_isdigit(s[*p_pos + pos]))
			pos++;
		if (!(p_f->has_precision))
			p_f->has_precision = s[*p_pos + pos] == '.';
		if (s[*p_pos + pos] == '.')
		{
			pos++;
			p_f->precision = ft_atoi(&s[*p_pos + pos]);
			while (ft_isdigit(s[*p_pos + pos]))
				pos++;
		}
	}
	while (s[*p_pos + pos] == 'l')
	{
		p_f->n_long++;
		pos++;
	}
	return (1);
}

void	ft_init_val_conv(char conv, t_value *p_val, t_format *p_f, va_list *ap)
{
	if (conv == '%')
		p_val->c = '%';
	else if (conv == 'c')
		p_val->c = (unsigned char)va_arg(*ap, int);
	else if (conv == 'i' || conv == 'd')
	{
		if (p_f->n_long >= 2)
			p_val->s_int = va_arg(*ap, long long);
		else if (p_f->n_long == 1)
			p_val->s_int = va_arg(*ap, long);
		else
			p_val->s_int = va_arg(*ap, int);
	}
	else if (conv == 'u' || conv == 'x' || conv == 'X')
	{
		if (p_f->n_long >= 2)
			p_val->u_int = va_arg(*ap, unsigned long long);
		else if (p_f->n_long == 1)
			p_val->u_int = va_arg(*ap, unsigned long);
		else
			p_val->u_int = va_arg(*ap, unsigned int);
	}
	else if (conv == 's')
		p_val->str = (const char *)va_arg(*ap, const char *);
	else if (conv == 'p')
		p_val->ptr = va_arg(*ap, uintptr_t);
	return ;
}

void	ft_get_arg_len(char conv, size_t *p_arg_len, t_value *p_val,
		t_format *p_f)
{
	if (conv == 'c' || conv == '%')
		*p_arg_len = 1;
	else if (conv == 'i' || conv == 'd')
		*p_arg_len = ft_signed_int_len(p_val->s_int);
	else if (conv == 'u' || conv == 'x' || conv == 'X')
		*p_arg_len = ft_unsigned_int_len(p_val->u_int, conv);
	else if (conv == 's')
		*p_arg_len = ft_string_len(p_val->str, p_f);
	if (ft_strchr("uxXp", conv) != NULL && p_f->has_precision
		&& p_f->precision == 0 && p_val->u_int == 0)
		*p_arg_len = 0;
	else if (ft_strchr("di", conv) != NULL && p_f->has_precision
		&& p_f->precision == 0 && p_val->s_int == 0)
		p_arg_len = 0;
}
