/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_wildcards.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:14:04 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/21 13:40:24 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include "tokenize.h"

static int	handle_expansion(const char *str, t_mshell_data *data,
				t_buffer *result, t_wildcard wildcard);
static int	wildcard_expansion(const char *str, t_mshell_data *data,
				t_buffer *result);
static char	**prepare_pattern_segments(const char *pattern_str);

int	copy_chars_to_buffer(t_buffer *result, const char *src, int char_count,
		t_mshell_data *data)
{
	if (!result || !src || char_count < 0)
		return (0);
	if (!ensure_buffer_capacity(result, result->curr_pos + char_count, data))
		return (0);
	ft_strlcpy(result->str + result->curr_pos, src, char_count + 1);
	result->curr_pos += char_count;
	result->str[result->curr_pos] = '\0';
	return (1);
}

char	*expand_wildcards(const char *str, t_mshell_data *data)
{
	t_buffer		result;
	int				i;
	t_wildcard		wildcard;

	result.size = ft_strlen(str) * 4;
	result.str = ft_calloc(result.size + 1, sizeof(char));
	if (!result.str)
	{
		malloc_error(data, "expand_wildcards (ft_calloc)");
		return (NULL);
	}
	result.curr_pos = 0;
	i = 0;
	while (str[i])
	{
		wildcard = find_next_wildcard(&str[i]);
		if (wildcard.pattern == NULL)
			break ;
		if (!handle_expansion(&str[i], data, &result, wildcard))
		{
			ft_putendl_fd("expand_wildcards: memory allocation failed", 2);
			data->exit_code = 42;
			return (result.str);
		}
		i += wildcard.pattern_end;
		free(wildcard.pattern);
	}
	copy_chars_to_buffer(&result, str + i, ft_strlen(str + i), data);
	return (result.str);
}

static int	handle_expansion(const char *str, t_mshell_data *data,
				t_buffer *result, t_wildcard wildcard)
{
	int		is_expanded;

	if (!copy_chars_to_buffer(result, str, wildcard.pattern_start, data))
		return (0);
	is_expanded = wildcard_expansion(wildcard.pattern, data, result);
	if (is_expanded == -1)
		return (0);
	if (!is_expanded)
		return (copy_chars_to_buffer(result, str + wildcard.pattern_start,
				wildcard.pattern_end, data));
	return (1);
}

static int	wildcard_expansion(const char *str, t_mshell_data *data,
				t_buffer *result)
{
	char	**split_pattern;
	int		matches_found;

	split_pattern = prepare_pattern_segments(str);
	if (!split_pattern)
	{
		malloc_error(data, "prepare_pattern_segmentss");
		return (0);
	}
	matches_found = process_directory_entries(split_pattern, str, result, data);
	free_split(split_pattern);
	return (matches_found);
}

static char	**prepare_pattern_segments(const char *pattern_str)
{
	char	**split_pattern;
	int		i;
	int		has_quotes;

	split_pattern = ft_split_quotes(pattern_str, '*');
	if (!split_pattern)
		return (NULL);
	i = 0;
	while (split_pattern[i])
	{
		suppress_quotes(split_pattern[i], &has_quotes);
		i++;
	}
	return (split_pattern);
}
