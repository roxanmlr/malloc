/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 17:02:01 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 15:39:06 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_putnbr_fd_helper(int64_t n, int fd)
{
	if (n > 9)
		ft_putnbr_fd_helper((int)(n / 10), fd);
	ft_putchar_fd((char)(n % 10) + '0', fd);
}

void	ft_puthex_fd(int64_t n, int fd)
{
	long long	lnb;

	lnb = n;
	if (lnb < 0)
	{
		lnb = -lnb;
		ft_putchar_fd('-', fd);
	}
	if (lnb > 9)
		ft_putnbr_fd_helper((int)(lnb / 10), fd);
	ft_putchar_fd((char)(lnb % 10) + '0', fd);
}
/*
#include <stdio.h>

int	main(int argc, char **argv)
{
	(void) argc;
	(void) argv;
	ft_putnbr_fd(333, 1);		
}*/
