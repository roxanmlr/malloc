/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 18:01:54 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/11 16:36:10 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*current;

	if (lst == NULL || new == NULL)
		return ;
	current = *lst;
	if (current == NULL)
	{
		*lst = new;
		return ;
	}
	while (1)
	{
		if (current->next != NULL)
			current = current->next;
		else
			break ;
	}
	current->next = new;
}
