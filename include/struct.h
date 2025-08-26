/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 12:47:52 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 21:32:11 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include <unistd.h>
# include "libft.h"

typedef enum quote_state
{
	QUOTE_NONE,
	QUOTE_SINGLE,
	QUOTE_DOUBLE
}	t_quote_state;

// Redirection types
typedef enum redir_type
{
	REDIR_NONE,
	REDIR_INPUT,
	REDIR_OUTPUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}	t_redir_type;

typedef struct s_token
{
	char	*content;
	int		redir_type;
	int		is_pipe;
	int		has_quotes;
}	t_token;

typedef struct s_redir
{
	t_redir_type	type;
	int				is_last_redir;
	char			*filename;
	char			*delimiter;
	int				has_quotes;
}	t_redir;

typedef struct s_command
{
	char	**args;
	t_list	*redirections;
}	t_command;

typedef struct s_buffer
{
	char	*str;
	size_t	curr_pos;
	size_t	size;
}	t_buffer;

typedef struct s_mshell_data
{
	char		**env;
	size_t		max_env_len;
	size_t		env_len;
	char		**cmd_lines;
	t_command	*commands;
	int			n_cmds;
	int			**pipes;
	pid_t		*pids;
	int			exit_code;
	int			is_malloc_fail;
	char		*failed_function;
}	t_mshell_data;

typedef struct s_heredoc_fd
{
	int		fd;
	int		is_heredoc;
	char	*filename;
}	t_heredoc_fd;

// Structure to hold wildcard pattern boundaries
typedef struct s_wildcard
{
	int		pattern_start;
	int		pattern_end;
	int		asterisk;
	char	*pattern;
}	t_wildcard;

#endif