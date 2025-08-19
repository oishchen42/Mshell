/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_wildcards_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 19:53:51 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/18 21:25:16 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

static int	get_unquoted_wildcard_pos(const char *str);
static int	is_word_boundary(char c);
static int	get_pattern_start(const char *str, int asterisk_pos);
static int	get_pattern_end(const char *str, int asterisk_pos);

// Find the boundaries of a wildcard pattern in a string
t_wildcard	find_next_wildcard(const char *str)
{
	t_wildcard		wildcard;
	int				len;

	wildcard.pattern_start = -1;
	wildcard.pattern_end = -1;
	wildcard.asterisk = -1;
	wildcard.pattern = NULL;
	if (!str)
		return (wildcard);
	wildcard.asterisk = get_unquoted_wildcard_pos(str);
	if (wildcard.asterisk == -1)
		return (wildcard);
	wildcard.pattern_start = get_pattern_start(str, wildcard.asterisk);
	wildcard.pattern_end = get_pattern_end(str, wildcard.asterisk);
	if (wildcard.pattern_start != -1 && wildcard.pattern_end != -1)
	{
		len = wildcard.pattern_end - wildcard.pattern_start;
		wildcard.pattern = ft_substr(str, wildcard.pattern_start, len);
	}
	return (wildcard);
}

static int	get_unquoted_wildcard_pos(const char *str)
{
	int				i;
	t_quote_state	quote_state;

	if (!str)
		return (0);
	i = 0;
	quote_state = QUOTE_NONE;
	while (str[i])
	{
		update_quote_state(str[i], &quote_state);
		if (quote_state == QUOTE_NONE && str[i] == '*')
			return (i);
		i++;
	}
	return (-1);
}

static int	get_pattern_start(const char *str, int asterisk_pos)
{
	int	i;
	int	pattern_start;

	pattern_start = 0;
	i = asterisk_pos;
	while (i > 0)
	{
		if (is_word_boundary(str[i - 1]) && !is_inside_quotes(str, i - 1))
		{
			pattern_start = i;
			break ;
		}
		i--;
	}
	return (pattern_start);
}

static int	get_pattern_end(const char *str, int asterisk_pos)
{
	int	len;
	int	i;
	int	pattern_end;

	len = ft_strlen(str);
	pattern_end = len;
	i = asterisk_pos;
	while (i < len)
	{
		if (is_word_boundary(str[i]) && !is_inside_quotes(str, i))
		{
			pattern_end = i;
			break ;
		}
		i++;
	}
	return (pattern_end);
}

// In shell context, these characters separate wildcard patterns
static int	is_word_boundary(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '|' || c == '<'
		|| c == '>' || c == ';' || c == '&' || c == '(' || c == ')');
}
