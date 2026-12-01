/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 15:38:16 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/12 17:07:31 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static char	**ft_init_split(char ***p_ret, char const *s, char c, \
size_t *p_split)
{
	size_t	i;

	if (s == NULL)
		return (NULL);
	i = 0;
	*p_split = 0;
	while (s[i])
	{
		while (s[i] == c)
			i++;
		if (s[i] == 0)
			break ;
		(*p_split)++;
		while (s[i] && s[i] != c)
			i++;
	}
	*p_ret = (char **)ft_calloc(*p_split + 1, sizeof (char *));
	if (*p_ret == NULL)
		return (NULL);
	(*p_ret)[*p_split] = NULL;
	return (*p_ret);
}

static int	ft_free_split_if_ret_null(char **ret, size_t split)
{
	size_t	i;

	if (ret[split] != NULL)
		return (0);
	i = 0;
	while (i < split)
	{
		if (ret[i] != NULL)
			free(ret[i]);
		i++;
	}
	free(ret);
	return (1);
}

void	ft_after_c(char const *s, char c, size_t *p_i)
{
	while (s[*p_i] == c)
		(*p_i)++;
}

char	**ft_split(char const *s, char c)
{
	char	**ret;
	size_t	len;
	size_t	i;
	size_t	split;
	size_t	max_split;

	if (ft_init_split(&ret, s, c, &max_split) == NULL)
		return (NULL);
	i = 0;
	split = 0;
	while (split < max_split)
	{
		ft_after_c(s, c, &i);
		if (s[i] == 0)
			break ;
		len = 0;
		while (s[i + len] && s[i + len] != c)
			len++;
		ret[split] = ft_substr(s, (unsigned int) i, len);
		if (ft_free_split_if_ret_null(ret, split) == 1)
			return (NULL);
		i += len + 1;
		split++;
	}
	return (ret);
}
