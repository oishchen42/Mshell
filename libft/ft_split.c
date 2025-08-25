/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:02:19 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/21 18:41:25 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

static int	extract_segments(char const *s, char c, char **result);
static int	count_splits(char const *s, char c);
static int	find_next_split(char const *s, char c);
static void	free_split(char	**split);

char	**ft_split(char const *s, char c)
{
	int		n_splits;
	char	**res;

	n_splits = count_splits(s, c);
	res = (char **)malloc(sizeof(char *) * (n_splits + 1));
	if (!res)
		return (NULL);
	if (!extract_segments(s, c, res))
	{
		free_split(res);
		return (NULL);
	}
	return (res);
}

static int	count_splits(char const *s, char c)
{
	int		n_splits;
	int		i;

	if (!(*s))
		return (0);
	n_splits = 0;
	i = 1;
	while (s[i])
	{
		if (s[i] == c && s[i - 1] != c)
			n_splits++;
		i++;
	}
	if (s[i - 1] != c)
		n_splits++;
	return (n_splits);
}

static int	extract_segments(char const *s, char c, char **res)
{
	int	i;
	int	j;
	int	length;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] == c)
			i++;
		if (!s[i])
			break ;
		length = find_next_split(&s[i], c);
		res[j] = ft_substr(s, i, length);
		if (!res[j])
			return (0);
		j++;
		i += length;
	}
	res[j] = NULL;
	return (1);
}

static int	find_next_split(char const *s, char c)
{
	int	length;

	length = 0;
	while (*s && *s != c)
	{
		length++;
		s++;
	}
	return (length);
}

static void	free_split(char	**split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i++]);
	}
	free(split);
}
