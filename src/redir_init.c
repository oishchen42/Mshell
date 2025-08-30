/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oishchen <oishchen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 21:22:57 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/30 13:13:24 by oishchen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"
#include "minishell.h"

static	t_redir	*create_redir(t_redir_type type, t_token filename,
					t_mshell_data *data);

t_redir_type	get_redir_type(const char *token)
{
	if (!token)
		return (-1);
	if (ft_strncmp(token, ">>", 2) == 0)
		return (REDIR_APPEND);
	if (ft_strncmp(token, "<<", 2) == 0)
		return (REDIR_HEREDOC);
	if (ft_strncmp(token, "<", 1) == 0)
		return (REDIR_INPUT);
	if (ft_strncmp(token, ">", 1) == 0)
		return (REDIR_OUTPUT);
	return (REDIR_NONE);
}

int	add_redirection(t_list **redirections, t_token *tokens, int i,
		t_mshell_data *data)
{
	t_redir	*redir_data;
	t_list	*new_node;

	if (!redirections || !tokens || !tokens[i].content ||!tokens[i + 1].content)
	{
		data->exit_code = 2;
		ft_putendl_fd("minishell: create command: syntax error", 2);
		return (1);
	}
	if (tokens[i + 1].redir_type != REDIR_NONE || tokens[i + 1].is_pipe
		|| !is_valid_path_string(tokens[i + 1].content))
	{
		data->exit_code = 2;
		ft_putendl_fd("minishell: create command: syntax error", 2);
		return (1);
	}
	redir_data = create_redir(tokens[i].redir_type, tokens[i + 1], data);
	if (!redir_data)
		return (1);
	new_node = ft_lstnew((void *)redir_data);
	if (!new_node)
		return (free_redir_content((void *)redir_data),
			malloc_error(data, "add_redirection (ft_lstnew)"));
	ft_lstadd_back(redirections, new_node);
	return (0);
}

static t_redir	*create_redir(t_redir_type type, t_token filename,
					t_mshell_data *data)
{
	t_redir	*redir;
	char	*strdup;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (malloc_error(data, "create_redir"), NULL);
	redir->type = type;
	strdup = ft_strdup(filename.content);
	if (!strdup)
		return (free(redir), malloc_error(data, "create_redir (ft_strdup)"),
			NULL);
	redir->has_quotes = filename.has_quotes;
	if (type == REDIR_HEREDOC)
	{
		redir->delimiter = strdup;
		if (g_exit_status)
		{
			data->exit_code = g_exit_status;
			g_exit_status = 0;
		}
		if (handle_heredoc_redirection(redir, data) == -1)
			return (free(redir), free(strdup), NULL);
	}
	else
		redir->filename = strdup;
	return (redir);
}

void	free_redir_content(void *content)
{
	t_redir	*redir;

	if (!content)
		return ;
	redir = (t_redir *)content;
	if (redir->type == REDIR_HEREDOC)
	{
		unlink(redir->filename);
		free(redir->delimiter);
	}
	free(redir->filename);
	free(redir);
}

// TODO: delete this for the final version
// void	print_redirections(t_list *redirections)
// {
// 	t_list	*current;
// 	t_redir	*redir_data;
// 	char	*type_names[] = {"NONE", "INPUT(<)", "OUTPUT(>)",
// 		"APPEND(>>)", "HEREDOC(<<)"};

// 	printf("print list \n");
// 	current = redirections;
// 	while (current)
// 	{
// 		redir_data = (t_redir *)current->content;
// 		printf("  Redirection: %s %i %s\n",
// 			type_names[redir_data->type],
// 			redir_data->type,
// 			redir_data->filename);
// 		current = current->next;
// 	}
// }
