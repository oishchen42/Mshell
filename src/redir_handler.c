/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 20:32:40 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/25 20:51:52 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_output_redirection(t_redir *redir);
static int	handle_append_redirection(t_redir *redir);
void		mark_last_redirections(t_list *redirs);
static void	apply_redirection_flags(t_list *last_stdin, t_list *last_stdout);

int	handle_redirections(t_list *redirs, t_mshell_data *data)
{
	t_list	*current;
	t_redir	*redir;
	int		status;

	(void ) data;
	mark_last_redirections(redirs);
	current = redirs;
	status = 0;
	while (current)
	{
		redir = (t_redir *)current->content;
		if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
			status = handle_input_redirection(redir);
		else if (redir->type == REDIR_OUTPUT)
			status = handle_output_redirection(redir);
		else if (redir->type == REDIR_APPEND)
			status = handle_append_redirection(redir);
		// else if (redir->type == REDIR_HEREDOC && redir->is_last_redir)
		// 	status = redirect_heredoc_to_stdin(redir->filename);
		else
			status = -1;
		if (status == -1)
			return (-1);
		current = current->next;
	}
	return (status);
}

void	mark_last_redirections(t_list *redirs)
{
	t_list	*current;
	t_redir	*redir;
	t_list	*last_stdin;
	t_list	*last_stdout;

	if (!redirs)
		return ;
	last_stdin = NULL;
	last_stdout = NULL;
	current = redirs;
	while (current)
	{
		redir = (t_redir *)current->content;
		if (redir)
		{
			redir->is_last_redir = 0;
			if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
				last_stdin = current;
			else if (redir->type == REDIR_OUTPUT || redir->type == REDIR_APPEND)
				last_stdout = current;
		}
		current = current->next;
	}
	apply_redirection_flags(last_stdin, last_stdout);
}

static void	apply_redirection_flags(t_list *last_stdin, t_list *last_stdout)
{
	t_redir	*redir;

	if (last_stdin)
	{
		redir = (t_redir *)last_stdin->content;
		redir->is_last_redir = 1;
	}
	if (last_stdout)
	{
		redir = (t_redir *)last_stdout->content;
		redir->is_last_redir = 1;
	}
}

static int	handle_output_redirection(t_redir *redir)
{
	int	fd;

	fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("open");
		return (-1);
	}
	if (redir->is_last_redir)
	{
		if (dup2(fd, STDOUT_FILENO) < 0)
		{
			perror("dup2");
			close(fd);
			return (-1);
		}
	}
	close(fd);
	return (0);
}

static int	handle_append_redirection(t_redir *redir)
{
	int	fd;

	fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd < 0)
	{
		perror("open");
		return (-1);
	}
	if (redir->is_last_redir)
	{
		if (dup2(fd, STDOUT_FILENO) < 0)
		{
			perror("dup2");
			close(fd);
			return (-1);
		}
	}
	close(fd);
	return (0);
}
