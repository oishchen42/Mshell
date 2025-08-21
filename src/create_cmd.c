/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:11:02 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/21 13:28:34 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <sys/wait.h>

static int	process_variable_expansion(t_token *tokens, t_mshell_data *data);
static void	remove_quote_characters(t_token *tokens);

int	parse_cmd(char *cmd, t_mshell_data *data)
{
	t_token	*tokens;
	t_token	*tokens_split;

	data->commands = NULL;
	data->n_cmds = 0;
	tokens = split_pipes_and_redirs(cmd, data);
	if (!tokens)
		return (0);
	if (!process_variable_expansion(tokens, data))
	{
		free_tokens(tokens);
		return (0);
	}
	tokens_split = split_args_by_space(tokens, data);
	free_tokens(tokens);
	if (!tokens_split)
		return (0);
	remove_quote_characters(tokens_split);
	data->commands = create_commands_from_tokens(tokens_split, &data->n_cmds,
			data);
	free_tokens(tokens_split);
	return (data->commands != NULL);
}

static int	process_variable_expansion(t_token *tokens, t_mshell_data *data)
{
	char	*expand_vars;
	int		i;

	i = 0;
	while (tokens[i].content)
	{
		if ((i == 0 || tokens[i - 1].redir_type != REDIR_HEREDOC)
			&& ft_strchr(tokens[i].content, '$'))
		{
			expand_vars = expand_variables(tokens[i].content, data);
			if (!expand_vars)
				return (0);
			free(tokens[i].content);
			tokens[i].content = expand_vars;
		}
		i++;
	}
	i = 0;
	while (tokens[i].content)
	{
		if (has_unquoted_wildcards(tokens[i].content))
		{
			expand_vars = expand_wildcards(tokens[i].content, data);
			if (!expand_vars)
				return (0);
			free(tokens[i].content);
			tokens[i].content = expand_vars;
		}
		i++;
	}
	return (1);
}

static void	remove_quote_characters(t_token *tokens)
{
	int	i;

	i = 0;
	while (tokens[i].content)
	{
		suppress_quotes(tokens[i].content, &tokens[i].has_quotes);
		i++;
	}
}

void	suppress_quotes(char *str, int *has_quotes)
{
	int				i;
	int				j;
	t_quote_state	quote_state;
	char			c;

	i = 0;
	j = 0;
	quote_state = QUOTE_NONE;
	*has_quotes = 0;
	while (str[i])
	{
		c = str[i];
		if (update_quote_state(c, &quote_state))
		{
			*has_quotes = 1;
			i++;
			continue ;
		}
		str[j++] = str[i++];
	}
	str[j] = '\0';
}

int	wait_for_child_procs(int pids[], int size)
{
	int	i;
	int	status;

	if (!pids)
		return (EXIT_FAILURE);
	i = 0;
	while (i < size)
	{
		if (i == (size - 1))
			waitpid(pids[i], &status, 0);
		else
			waitpid(pids[i], NULL, 0);
		i++;
	}
	return (WEXITSTATUS(status));
}
