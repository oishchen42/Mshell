/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:11:02 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/10 15:37:02 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <sys/wait.h>

int	parse_cmd(char *cmd, t_mshell_data *data)
{
	t_token	*tokens;
	t_token	*tokens_split;
	int		i;

	data->commands = NULL;
	data->n_cmds = 0;
	tokens = tokenize(cmd);
	i = 0;
	while (tokens[i].content)
	{
		tokens[i].content = expand_variables(tokens[i].content, data);
		i++;
	}
	tokens_split = split_tokens(cmd, tokens);
	free_tokens(tokens);
	i = 0;
	while (tokens_split[i].content)
	{
		suppress_quotes(tokens_split[i].content);
		i++;
	}
	if (!tokens_split)
		return (0);
	data->commands = create_commands_from_tokens(tokens_split, &data->n_cmds, data);
	i = 0;
	while (data->commands[i].args)
	{
		printf("%s\n", data->commands[i].args[0]);
		i++;
	}
	free_tokens(tokens_split);
	if (!data->commands)
		return (0);
	return (1);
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
