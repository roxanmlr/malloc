/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helper.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 06:16:37 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/27 13:18:44 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_HELPER_H
# define FT_HELPER_H
# include <stddef.h>
# include <unistd.h>

void	ft_move_pos(const char *s, size_t *p_pos, char c);
int		ft_print_n(char c, int n);
#endif