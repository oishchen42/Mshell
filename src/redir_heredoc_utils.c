/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_heredoc_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 16:45:05 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/20 21:52:02 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*ft_getline(void);
static void	process_heredoc_lines(int fd, const char *delimiter,
				t_mshell_data *data, int should_expand);
static char	*read_line(char *buffer, size_t buffer_size);
static char	*free_buffer(char *buffer);
void flush_stdin_until_newline(void);

void	handle_heredoc(char *heredoc_name, const char *delimiter,
			t_mshell_data *data, int should_expand)
{
	int		fd;

	fd = open(heredoc_name, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
	{
		ft_putendl_fd("Error creating heredoc file", 2);
		exit (1);
	}
	process_heredoc_lines(fd, delimiter, data, should_expand);
	close(fd);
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
			{
				flush_stdin_until_newline();
				print_malloc_error_msg("read_line");
				return (NULL);
			}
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

void flush_stdin_until_newline(void)
{
	char c;

	while (read(STDIN_FILENO, &c, 1) > 0)
	{
		if (c == '\n')
			break ;
	}
}
