/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helper.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 05:23:39 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/27 17:44:21 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_out_write(t_out *out, const char *buf, size_t n)
{
	ssize_t	written;

	while (n > 0 && !out->error)
	{
		written = write(out->fd, buf, n);
		if (written <= 0)
			out->error = 1;
		else
		{
			buf += written;
			n -= written;
		}
	}
}

void	ft_out_str(t_out *out, const char *s)
{
	ft_out_write(out, s, ft_strlen(s));
}

int	ft_print_n_fd(t_out *out, char c, int n)
{
	int	d;

	d = n;
	if (n <= 0)
		return (0);
	while (n && !out->error)
	{
		ft_out_write(out, &c, 1);
		n--;
	}
	return (d);
}

void	ft_move_pos(const char *s, size_t *p_pos, char c)
{
	if (c == '%')
		(*p_pos)++;
	while (s[*p_pos] && s[*p_pos] != c)
		(*p_pos)++;
	if (s[*p_pos] == c)
		(*p_pos)++;
}
