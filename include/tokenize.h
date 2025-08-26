/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 00:09:10 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 20:33:22 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOKENIZE_H
# define TOKENIZE_H

# include <stdlib.h>
# include <stdio.h>
# include <sys/wait.h>
# include "struct.h"

# ifdef __linux__
#  define ERR_NUM_ARG_REQUIRED 2
# elif defined(__APPLE__)
#  define ERR_NUM_ARG_REQUIRED 255
# else
#  define ERR_NUM_ARG_REQUIRED 1
# endif
# define ERROR_NO_CMD 10
# define ERROR_NO_FILE 20

# define READ_END 0
# define WRITE_END 1

char			*duplicate_buffer_size(char *buffer, size_t *buffer_size);
int				ensure_buffer_capacity(t_buffer *buffer, size_t needed,
					t_mshell_data *data);

t_token			*split_pipes_and_redirs(const char *input, t_mshell_data *data);
int				check_quote_balance(const char *input);
int				update_quote_state(const char c, t_quote_state *quote_state);
t_command		*create_commands_from_tokens(t_token *tokens, int *n_cmds,
					t_mshell_data *data);
char			*expand_variables(const char *str, t_mshell_data *data);
char			*ft_getenv(const char *name, char **envp);

t_token			*split_args_by_space(t_token *tokens, t_mshell_data *data);
void			free_tokens(t_token *tokens);

t_command		create_single_command(t_token *tokens, int start,
					t_mshell_data *data);
void			free_command(t_command *cmd);
void			free_commands(t_command *commands, int n_cmds);

/* redirections */
int				add_redirection(t_list **redirections, t_token *tokens, int i,
					t_mshell_data *data);
t_redir_type	get_redir_type(const char *token);
void			print_redirections(t_list *redirections);
void			free_redir_content(void *content);

int				handle_input_redirection(t_redir *redir);
int				redirect_heredoc_to_stdin(char *filename);
int				handle_heredoc_redirection(t_redir *redir, t_mshell_data *data);
char			*create_heredoc_filename(t_mshell_data *datas);
int				ft_isspace(char c);

int				is_valid_path_string(const char *path);

char			*expand_wildcards(const char *str, t_mshell_data *data);
int				has_unquoted_wildcards(const char *str);
t_wildcard		find_next_wildcard(const char *str);

// Main split function - splits by 'c' while ignoring 'c' inside quotes
char			**ft_split_quotes(const char *s, char c);
void			suppress_quotes(char *str, int *has_quotes);
int				is_inside_quotes(const char *s, int pos);
int				process_directory_entries(char **split_pattern,
					const char *pattern, t_buffer *result, t_mshell_data *data);

//clean functions
void			free_split(char	**split);

void			print_malloc_error_msg(char *context);
int				malloc_error(t_mshell_data *data, char *context);
void			malloc_error_exit_msg(t_mshell_data data);

char			*flush_stdin_until_newline(void);

#endif
