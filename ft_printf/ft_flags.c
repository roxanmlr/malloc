/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_flags.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 20:42:02 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/26 22:08:47 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "ft_utils.h"

int	ft_has_any_flags(t_format *t, char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (ft_has_flag(t, s[i]))
			return (1);
		i++;
	}
	return (0);
}

int	ft_has_flag(t_format *t, char c)
{
	return (ft_strchr(t->flag, c) != NULL);
}

int	ft_put_flag(t_format *t, char c)
{
	int	i;

	if (c == '\0' || ft_strchr("-0.# +", c) == NULL)
		return (0);
	if (ft_has_flag(t, c))
		return (-1);
	i = 0;
	while (t->flag[i])
		i++;
	t->flag[i] = c;
	return (1);
}
