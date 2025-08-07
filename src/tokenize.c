/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 00:02:31 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/07 20:17:54 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

static int		parse_tokens(const char *input, int len, t_token *tokens);
static void		free_partial_tokens(t_token *tokens, int count);
static int		find_token_end(const char *input, int start, int len,
					t_quote_state *token_quote);
static t_token	create_token(const char *input, int start, int end,
					t_quote_state token_quote);

t_token	*tokenize(const char *input)
{
	int		len;
	t_token	*tokens;

	if (!input)
		return (NULL);
	len = ft_strlen(input);
	tokens = (t_token *)malloc(sizeof(t_token) * (len + 1));
	if (!tokens)
		return (NULL);
	ft_bzero(tokens, sizeof(t_token) * (len + 1));
	if (!parse_tokens(input, len, tokens))
	{
		free(tokens);
		return (NULL);
	}
	// int i = 0;
	// while (tokens[i].content)
	// {
	// 	printf("%s\n", tokens[i++].content);
	// }
	return (tokens);
}

static int	parse_tokens(const char *input, int len, t_token *tokens)
{
	int				i;
	int				end;
	int				token_count;
	t_quote_state	token_quote;

	token_count = 0;
	i = 0;
	while (i < len)
	{
		i = skip_whitespace(input, i, len);
		if (i >= len)
			break ;
		end = find_token_end(input, i, len, &token_quote);
		tokens[token_count] = create_token(input, i, end, token_quote);
		if (!tokens[token_count].content)
		{
			free_partial_tokens(tokens, token_count);
			return (0);
		}
		token_count++;
		i = end;
	}
	tokens[token_count].content = NULL;
	return (1);
}
int	len_redir_sign(const char *input)
{
	t_redir_type	redir;

	redir = get_redir_type(input);
	if (redir == REDIR_INPUT || redir == REDIR_OUTPUT)
		return (1);
	if (redir == REDIR_APPEND || redir == REDIR_HEREDOC)
		return (2);
	return (0);
}

t_quote_state	get_quote_state(char c)
{
	if (c == '\'')
		return (QUOTE_SINGLE);
	if (c == '"')
		return (QUOTE_DOUBLE);
	return (QUOTE_NONE);
}

static int	find_token_end(const char *input, int start, int len,
		t_quote_state *token_quote)
{
	int		i;
	char	c;

	*token_quote = get_quote_state(input[start]);
	if (input[start] == '|')
		return (start + 1);
	else if (get_redir_type(input + start))
		return (start + len_redir_sign(input + start));
	i = start + 1;
	while (i < len)
	{
		c = input[i];
		if (*token_quote == QUOTE_NONE)
		{
			if (c == ' ' || c == '\t' || c == '\'' || c == '"'
				|| c == '|' || c == '<' || c == '>')
				return (i);
		}
		else if ((*token_quote == QUOTE_SINGLE && c == '\'')
			|| (*token_quote == QUOTE_DOUBLE && c == '"'))
			return (i + 1);
		i++;
	}
	return (i);
}

static t_token	create_token(const char *input, int start, int end,
		t_quote_state token_quote)
{
	t_token	new_token;
	int		token_len;

	new_token.content = NULL;
	new_token.quote_state = token_quote;
	new_token.redir_type = REDIR_NONE;
	new_token.is_pipe = 0;
	new_token.ends_with_space = input[end] && ft_isspace(input[end]);
	if (token_quote != QUOTE_NONE)
	{
		start++;
		end--;
	}
	token_len = end - start;
	new_token.content = malloc(token_len + 1);
	if (!new_token.content)
		return (new_token);
	ft_strlcpy(new_token.content, input + start, token_len + 1);
	if (token_quote == QUOTE_NONE)
	{
		if (ft_strncmp(new_token.content, "|", 2) == 0)
			new_token.is_pipe = 1;
		new_token.redir_type = get_redir_type(new_token.content);
	}
	return (new_token);
}

// Frees allocated tokens on error
static void	free_partial_tokens(t_token *tokens, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(tokens[i].content);
		i++;
	}
	free(tokens);
}
