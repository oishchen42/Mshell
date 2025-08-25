/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_stdin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 09:00:09 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/25 21:01:00 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_input_redirection(t_redir *redir)
{
	int	fd;

	fd = open(redir->filename, O_RDONLY);
	if (fd < 0)
	{
		perror("open");
		return (-1);
	}
	if (redir->is_last_redir)
	{
		if (dup2(fd, STDIN_FILENO) < 0)
		{
			perror("dup2");
			close(fd);
			if (redir->type == REDIR_HEREDOC)
				unlink(redir->filename);
			return (-1);
		}
	}
	close(fd);
	if (redir->type == REDIR_HEREDOC)
		unlink(redir->filename);
	return (0);
}

int	handle_heredoc_redirection(t_redir *redir, t_mshell_data *data)
{
	// char	*filename;

	redir->filename = create_heredoc_filename();
	if (!redir->filename)
	{
		ft_putendl_fd("minishell: create_heredoc_filename: failed to "
			"create a filename", 2);
		return (-1);
	}
	handle_heredoc(redir->filename, redir->delimiter, data, !redir->has_quotes);
	// if (redir->is_last_redir)
	// 	return (redirect_heredoc_to_stdin(filename));
	// unlink(filename);
	// free(filename);
	return (0);
}

int	redirect_heredoc_to_stdin(char *filename)
{
	int	fd;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		perror("open");
		unlink(filename);
		free (filename);
		return (-1);
	}
	if (dup2(fd, STDIN_FILENO) < 0)
	{
		perror("dup2");
		close(fd);
		unlink(filename);
		free (filename);
		return (-1);
	}
	close(fd);
	unlink(filename);
	free (filename);
	return (0);
}
