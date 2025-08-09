/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_utills.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 00:02:35 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/09 00:48:52 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

void	free_command(t_command *cmd);
void	free_commands(t_command *commands, int n_cmds);
/**
 * Counts tokens until next pipe or end
 */
int	count_tokens_until_pipe(t_token *tokens, int start)
{
	int	i;

	i = start;
	while (tokens[i].content && !tokens[i].is_pipe)
		i++;
	return (i - start);
}


// Function to handle dollar sign suppression logic
void suppress_trailing_dollar(char *str, t_token *current_token, t_token *next_token)
{
	int len;

	if (!next_token)
		return ;
	if (str && !current_token->ends_with_space && next_token->content && 
		current_token->quote_state == QUOTE_NONE)
	{
		len = ft_strlen(str);
		if (str[len - 1] == '$')
			str[len - 1] = '\0';
	}
}

// New function to handle token expansion and processing
char *process_token_content(t_token *token, t_token *next_token, t_mshell_data *data)
{
    char *str;
    
    if (token->quote_state == QUOTE_NONE && (ft_strncmp(token->content, "~", 2) == 0
            || ft_strncmp(token->content, "~/", 2) == 0))
        str = ft_strjoin(ft_getenv("HOME", data->env), &(token->content)[1]);
    else if (token->quote_state != QUOTE_SINGLE && ft_strchr(token->content, '$'))
    {
        str = expand_variables(token->content, data);
		suppress_trailing_dollar(str, token, next_token);
    }
    else
        str = ft_strdup(token->content);
    return (str);
}

char	*add_or_concat_arg(char *cmd, char *curr_token)
{
	char	*res;

	res = NULL;
    if (cmd)
    {
        res = ft_strjoin(cmd, curr_token);
        free(cmd);
		if (curr_token)
	        free(curr_token); 
		if (!res)
		{
			ft_putendl_fd("minishell: ft_srtjoin: command creation failed", 2);
			return (NULL);
		}
	}
    else
        res = curr_token;
	// printf("%s\n", res);
    return (res);
}

// Function that parses tokens, connects them if no space, and expands variables
char *parse_and_expand_tokens(t_token *tokens, int *start_index, t_mshell_data *data)
{
	int		i;
	char	*res;
	char	*curr_token;

	res = NULL;
	i = *start_index;
	while (tokens[i].content)
	{
		curr_token = process_token_content(&tokens[i], &tokens[i+1], data);
		res = add_or_concat_arg(res, curr_token);
		if (!res)
			return (NULL);
		if (tokens[i].ends_with_space || !tokens[i + 1].content
			|| tokens[i + 1].is_pipe || tokens[i + 1].redir_type)
			break ;
		i++;
	}
	*start_index = i + 1;
	return (res);
}

/**
 * Creates a command array from tokens (until pipe or end)
 */
t_command	create_command_from_tokens(t_token *tokens, int start, t_mshell_data *data)
{
	t_command	cmd;
	int			i;
	int			arg_index;
	int			token_count;
	char		*path;
	
	cmd.args = NULL;
	if (tokens[start].is_pipe)
	{
		ft_putendl_fd("minishell: syntax error near unexpected token `|'", 2);
		data->exit_code = 2;
		return (cmd);
	}
	token_count = count_tokens_until_pipe(tokens, start);
	if (token_count == 0)
		return (cmd);

	cmd.args = malloc(sizeof(char *) * (token_count + 1));
	ft_bzero(cmd.args, sizeof(char *) * (token_count + 1));
	cmd.redirections = NULL;
	if (!cmd.args)
	{
		perror("minishell: malloc");
		return (cmd);
	}
	i = start;
	arg_index = 0;
	while (tokens[i].content && !tokens[i].is_pipe)
	{
		if (tokens[i].redir_type != REDIR_NONE)
		{
			int j = i;
			i++;
			path = parse_and_expand_tokens(tokens, &i, data);
			if (add_redirection(&(cmd.redirections), tokens, j, path))
			{
				ft_lstclear(&(cmd).redirections, free_redir_content);
				free_command(&cmd);
				ft_putendl_fd("minishell: create command: syntax error", 2);
				data->exit_code = 2;
				return (cmd);
			}
			// i += 2;
			continue ;
		}
		cmd.args[arg_index] = parse_and_expand_tokens(tokens, &i, data);
		if (!cmd.args[arg_index])
		{
			ft_lstclear(&(cmd).redirections, free_redir_content);
			free_command(&cmd);
			return (cmd);
		}
		arg_index++;
	}
	cmd.args[arg_index] = NULL;
	return (cmd);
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

/**
 * Creates commands array from tokens and returns number of commands
 * Returns NULL on error, sets n_cmds to 0
 */
t_command	*create_commands_from_tokens(t_token *tokens, int *n_cmds, t_mshell_data *data)
{
	int			token_index;
	int			cmd_index;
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
		perror("minishell: malloc");
		*n_cmds = 0;
		return (NULL);
	}
	token_index = 0;
	cmd_index = 0;
	while (tokens[token_index].content && cmd_index < *n_cmds)
	{
		commands[cmd_index] = create_command_from_tokens(tokens, token_index, data);
		if (!commands[cmd_index].args)
		{
			free_commands(commands, cmd_index);
			*n_cmds = 0;
			return (NULL);
		}
		while (tokens[token_index].content && !tokens[token_index].is_pipe)
			token_index++;
		if (tokens[token_index].content && tokens[token_index].is_pipe)
			token_index++;
		cmd_index++;
	}
	return (commands);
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
		// print_redirections(cmds[i].redirections);
		ft_lstclear(&(cmds[i]).redirections, free_redir_content);
		free_command(&cmds[i]);
		i++;
	}
	free(cmds);
}
