/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_validate.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 13:43:18 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/18 21:23:04 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

int	check_quote_balance(const char *input)
{
	char			c;
	t_quote_state	state;

	if (!input)
		return (1);
	state = QUOTE_NONE;
	while (*input)
	{
		c = *input;
		if (state == QUOTE_NONE)
		{
			if (c == '\'')
				state = QUOTE_SINGLE;
			else if (c == '"')
				state = QUOTE_DOUBLE;
		}
		else if (state == QUOTE_SINGLE && c == '\'')
			state = QUOTE_NONE;
		else if (state == QUOTE_DOUBLE && c == '"')
			state = QUOTE_NONE;
		input++;
	}
	return (state == QUOTE_NONE);
}

int	has_forbidden_chars(const char *input)
{
	char			c;
	t_quote_state	state;

	if (!input)
		return (1);
	state = QUOTE_NONE;
	while (*input)
	{
		c = *input;
		update_quote_state(c, &state);
		if (state == QUOTE_NONE && ft_strchr("\\;~", c))
			return (1);
		input++;
	}
	return (0);
}

int	has_unquoted_wildcards(const char *str)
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
			return (1);
		i++;
	}
	return (0);
}

int	should_add_to_history(const char *line)
{
	if (!line)
		return (0);
	while (*line)
	{
		if (!ft_isspace((unsigned char)*line))
			return (1);
		line++;
	}
	return (0);
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t');
}
