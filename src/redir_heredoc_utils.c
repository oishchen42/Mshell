/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_heredoc_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oishchen <oishchen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 16:45:05 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/30 13:20:09 by oishchen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <termios.h>

static char	*ft_getline(void);
static void	process_heredoc_lines(int fd, const char *delimiter,
				t_mshell_data *data, int should_expand);
static char	*read_line(char *buffer, size_t buffer_size);
static char	*free_buffer(char *buffer);

int	handle_heredoc_redirection(t_redir *redir, t_mshell_data *data)
{
	int		fd;

	redir->filename = create_heredoc_filename(data);
	if (!redir->filename)
	{
		ft_putendl_fd("minishell: failed to create heredoc filename", 2);
		return (-1);
	}
	fd = open(redir->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("minishell: creating heredoc file");
		free(redir->filename);
		redir->filename = NULL;
		return (-1);
	}
	process_heredoc_lines(fd, redir->delimiter, data, !redir->has_quotes);
	close(fd);
	if (g_exit_status)
	{
		unlink(redir->filename);
		data->exit_code = g_exit_status;
		return (free(redir->filename), -1);
	}
	return (0);
}

static void	process_heredoc_lines(int fd, const char *delimiter,
		t_mshell_data *data, int should_expand)
{
	char	*next_line;
	char	*line_expanded;

	while (1)
	{
		next_line = ft_getline();
		if (!next_line)
			break ;
		if (ft_strncmp(next_line, delimiter, ft_strlen(delimiter)) == 0
			&& next_line[ft_strlen(delimiter)] == '\n')
			break ;
		if (should_expand)
		{
			line_expanded = expand_variables(next_line, data);
			free(next_line);
			if (!line_expanded)
				return ;
		}
		else
			line_expanded = next_line;
		write(fd, line_expanded, ft_strlen(line_expanded));
		free(line_expanded);
	}
	if (next_line)
		free(next_line);
}

static char	*ft_getline(void)
{
	char	*buffer;
	int		buffer_size;

	// write(STDOUT_FILENO, "> ", 2);
	buffer_size = 1 << 4;
	buffer = (char *)malloc(sizeof(char) * buffer_size);
	if (!buffer)
	{
		print_malloc_error_msg("ft_getline");
		return (NULL);
	}
	buffer = read_line(buffer, buffer_size);
	return (buffer);
}

static char	*read_line(char *buffer, size_t buffer_size)
{
	char	c;
	ssize_t	read_bytes;
	size_t	i;

	read_bytes = read(STDIN_FILENO, &c, 1);
	i = 0;
	while (read_bytes > 0)
	{
		if (i >= (buffer_size - 1))
		{
			buffer = duplicate_buffer_size(buffer, &buffer_size);
			if (!buffer)
				return (flush_stdin_until_newline());
		}
		buffer[i++] = c;
		if (c == '\n')
			break ;
		read_bytes = read(STDIN_FILENO, &c, 1);
	}
	if (read_bytes <= 0 && i == 0)
		return (free_buffer(buffer));
	buffer[i] = '\0';
	return (buffer);
}

static char	*free_buffer(char *buffer)
{
	if (buffer)
		free(buffer);
	return (NULL);
}
