/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 13:34:42 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/25 12:08:16 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include "libft.h"
# include "tokenize.h"

# define FAIL 1
# define SUCCESS 0
# define CMD_NOT_FOUND -1

/* some helper functions to get environment vars and executable commands */
int		init_data_env(t_mshell_data *data, char **envp);
int		find_env(char *keyvalue, char **env);
int		find_env_by_key(char *key, char **env, int key_len);
int		add_var(t_mshell_data *data, char *keyvalue);
char	**ft_realloc(char **env, size_t *buffer_size);

/* builtins */
int		is_builtin(t_command cmd);
int		parse_builtin(t_command cmd, t_mshell_data *data);
int		minishell_pwd(void);
int		minishell_cd(char **split, t_mshell_data *data);
int		minishell_echo(char **split);
int		minishell_env(t_mshell_data *data);
int		minishell_export(char **split, t_mshell_data *data);
void	minishell_exit(char **cmd, t_mshell_data *data);
int		minishell_unset(char **split, t_mshell_data *data);

int		update_pwd_variable(t_mshell_data *data);
int		is_new_line_option(char *str);
int		is_numeric(char *str);

// signals
void	set_signals(void);

int		is_var_start_char(int c);
int		is_var_body_char(int c);
int		is_valid_key(char *key_value, int is_export);
int		should_add_to_history(const char *line);
int		has_forbidden_chars(const char *input);
int		is_directory(const char *path);

/* functions to initialize command struct */
int		parse_cmd(char *cmd, t_mshell_data *data);

/* functions to handle redirs */
int		handle_redirections(t_list *redirs, t_mshell_data *data);
void	handle_heredoc(char *heredoc_name, const char *delimiter,
			t_mshell_data *data, int should_expand);
int		save_std_fds(int *saved_stdin, int *saved_stdout);
void	restore_std_fds(int saved_stdin, int saved_stdout);

/* main logic to run commands */
int		run_cmds(t_mshell_data *mshell_struct);
void	run_single_cmd(t_command cmd, t_mshell_data *mshell_struct);
char	*get_exec_cmd(char *cmd, char **env, int *err_code);
int		wait_for_child_procs(int pids[], int size);
void	clean_fork_exit(t_mshell_data *data, int exit_status);

#endif