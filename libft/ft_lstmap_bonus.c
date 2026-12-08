/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 18:28:41 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 14:38:49 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_free_if_new_is_null(t_list *new, t_list **p_current, \
								void (*del)(void *), void *mod_content)
{
	if (new != NULL)
		return (new);
	del(mod_content);
	ft_lstclear(p_current, del);
	return (NULL);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*current;
	t_list	*lst_cur;
	t_list	*new;
	void	*mod_content;

	if (lst == NULL)
		return (NULL);
	lst_cur = lst;
	mod_content = f(lst_cur->content);
	current = ft_lstnew(mod_content);
	if (current == NULL)
	{
		del(mod_content);
		return (NULL);
	}
	while (lst_cur->next != NULL)
	{
		lst_cur = lst_cur->next;
		mod_content = f(lst_cur->content);
		new = ft_lstnew(mod_content);
		if (ft_free_if_new_is_null(new, &current, del, mod_content) == NULL)
			return (NULL);
		ft_lstadd_back(&current, new);
	}
	return (current);
}
