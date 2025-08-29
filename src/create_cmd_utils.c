/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 00:02:35 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/29 14:12:20 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

int			count_pipes(t_token *tokens);
static int	build_commands_from_tokens(t_token *tokens, t_command *commands,
				int n_cmds, t_mshell_data *data);

/**
 * Creates commands array from tokens and returns number of commands
 * Returns NULL on error, sets n_cmds to 0
 */
t_command	*create_commands_from_tokens(t_token *tokens, int *n_cmds,
				t_mshell_data *data)
{
	t_command	*commands;

	if (!tokens || !n_cmds)
	{
		*n_cmds = 0;
		return (NULL);
	}
	*n_cmds = count_pipes(tokens) + 1;
	commands = malloc(sizeof(t_command) * (*n_cmds));
	if (!commands)
	{
		*n_cmds = 0;
		malloc_error(data, "create_commands_from_tokens");
		return (NULL);
	}
	if (!build_commands_from_tokens(tokens, commands, *n_cmds, data))
	{
		*n_cmds = 0;
		return (NULL);
	}
	return (commands);
}

int	count_pipes(t_token *tokens)
{
	int	i;
	int	pipe_count;

	i = 0;
	pipe_count = 0;
	while (tokens[i].content)
	{
		if (tokens[i].is_pipe)
			pipe_count++;
		i++;
	}
	return (pipe_count);
}

static int	build_commands_from_tokens(t_token *tokens, t_command *commands,
				int n_cmds, t_mshell_data *data)
{
	int	token_index;
	int	cmd_index;

	token_index = 0;
	cmd_index = 0;
	while (tokens[token_index].content && cmd_index < n_cmds)
	{
		commands[cmd_index] = create_single_command(tokens, token_index, data);
		if (!commands[cmd_index].args)
		{
			free_commands(commands, cmd_index);
			return (0);
		}
		while (tokens[token_index].content && !tokens[token_index].is_pipe)
			token_index++;
		if (tokens[token_index].content && tokens[token_index].is_pipe)
			token_index++;
		cmd_index++;
	}
	if (cmd_index == 0)
	{
		free_commands(commands, cmd_index);
		return (0);
	}
	return (1);
}

void	free_command(t_command *cmd)
{
	int	i;

	if (!cmd || !cmd->args)
		return ;
	i = 0;
	while (cmd->args[i])
	{
		free(cmd->args[i]);
		i++;
	}
	free(cmd->args);
	cmd->args = NULL;
}

void	free_commands(t_command *cmds, int n_cmds)
{
	int	i;

	if (!cmds)
		return ;
	i = 0;
	while (i < n_cmds)
	{
		ft_lstclear(&(cmds[i]).redirections, free_redir_content);
		free_command(&cmds[i]);
		i++;
	}
	free(cmds);
}
