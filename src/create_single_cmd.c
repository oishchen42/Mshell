/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_single_cmd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 14:24:52 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/15 14:30:23 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

static int	count_tokens_until_pipe(t_token *tokens, int start);
static int	initialize_command(t_command *cmd, t_token *tokens, int start,
				t_mshell_data *data);
static int	process_command_tokens(t_command *cmd, t_token *tokens, int start,
				t_mshell_data *data);

t_command	create_single_command(t_token *tokens, int start,
				t_mshell_data *data)
{
	t_command	cmd;

	cmd.args = NULL;
	cmd.redirections = NULL;
	if (!initialize_command(&cmd, tokens, start, data))
		return (cmd);
	if (!process_command_tokens(&cmd, tokens, start, data))
	{
		ft_lstclear(&cmd.redirections, free_redir_content);
		free_command(&cmd);
		cmd.args = NULL;
		return (cmd);
	}
	return (cmd);
}

static int	initialize_command(t_command *cmd, t_token *tokens, int start,
				t_mshell_data *data)
{
	int	token_count;

	if (tokens[start].is_pipe)
	{
		ft_putendl_fd("minishell: syntax error near unexpected token `|'", 2);
		data->exit_code = 2;
		return (0);
	}
	token_count = count_tokens_until_pipe(tokens, start);
	if (token_count == 0)
		return (0);
	cmd->args = malloc(sizeof(char *) * (token_count + 1));
	if (!cmd->args)
	{
		perror("minishell: malloc");
		return (0);
	}
	ft_bzero(cmd->args, sizeof(char *) * (token_count + 1));
	return (1);
}

static int	count_tokens_until_pipe(t_token *tokens, int start)
{
	int	i;

	i = start;
	while (tokens[i].content && !tokens[i].is_pipe)
		i++;
	return (i - start);
}

static int	process_command_tokens(t_command *cmd, t_token *tokens, int start,
				t_mshell_data *data)
{
	int	arg_index;

	arg_index = 0;
	while (tokens[start].content && !tokens[start].is_pipe)
	{
		if (tokens[start].redir_type != REDIR_NONE)
		{
			if (add_redirection(&(cmd->redirections), tokens, start))
			{
				ft_putendl_fd("minishell: create command: syntax error", 2);
				data->exit_code = 2;
				return (0);
			}
			start += 2;
			continue ;
		}
		cmd->args[arg_index] = ft_strdup(tokens[start].content);
		if (!cmd->args[arg_index])
			return (0);
		start++;
		arg_index++;
	}
	cmd->args[arg_index] = NULL;
	return (1);
}
