/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_ignore_quotes.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:02:19 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/18 23:48:18 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

static int		count_segments(const char *s, char c);
static char		**create_segments(const char *s, char c, char **result,
					int num_segments);
static int		find_segment_end(const char *s, int start, char c);

char	**ft_split_quotes(const char *s, char c)
{
	int		num_segments;
	char	**result;

	if (!s)
		return (NULL);
	num_segments = count_segments(s, c);
	result = malloc(sizeof(char *) * (num_segments + 1));
	if (!result)
	{
		ft_putendl_fd("malloc failed", 2);
		return (NULL);
	}
	result = create_segments(s, c, result, num_segments);
	if (!result)
	{
		ft_putendl_fd("malloc failed", 2);
	}
	return (result);
}

static int	count_segments(const char *s, char c)
{
	int	i;
	int	segments;

	if (!s || !*s)
		return (0);
	i = 0;
	segments = 0;
	while (s[i])
	{
		if (s[i] == c && !is_inside_quotes(s, i))
			segments++;
		i++;
	}
	segments++;
	return (segments);
}

static char	**create_segments(const char *s, char c, char **result,
				int num_segments)
{
	int		i;
	int		segment_idx;
	int		end;

	i = 0;
	segment_idx = 0;
	while (s[i] && segment_idx < num_segments)
	{
		while (s[i] == c && !is_inside_quotes(s, i))
			i++;
		if (!s[i])
			break ;
		end = find_segment_end(s, i, c);
		result[segment_idx] = ft_substr(s, i, end - i);
		if (!result[segment_idx])
		{
			free_split(result);
			return (NULL);
		}
		segment_idx++;
		i = end;
	}
	result[segment_idx] = NULL;
	return (result);
}

static int	find_segment_end(const char *s, int start, char c)
{
	int	i;

	i = start;
	while (s[i])
	{
		if (s[i] == c && !is_inside_quotes(s, i))
			break ;
		i++;
	}
	return (i);
}

int	is_inside_quotes(const char *s, int pos)
{
	int				i;
	t_quote_state	quote_state;

	i = 0;
	quote_state = QUOTE_NONE;
	while (i < pos && s[i])
	{
		update_quote_state(s[i], &quote_state);
		i++;
	}
	return (quote_state != QUOTE_NONE);
}
