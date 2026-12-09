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

#include "ft_helper.h"

int	ft_print_n(char c, int n)
{
	int	d;

	d = n;
	if (n <= 0)
		return (0);
	while (n)
	{
		write(1, &c, 1);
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
