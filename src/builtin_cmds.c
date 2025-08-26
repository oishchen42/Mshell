/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cmds.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 14:18:53 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 10:39:43 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	save_std_fds(int *saved_stdin, int *saved_stdout);
static void	restore_std_fds(int saved_stdin, int saved_stdout);

int	is_builtin(t_command cmd)
{
	if (!cmd.args || !cmd.args[0])
		return (0);
	if (ft_strncmp(cmd.args[0], "cd", 3) == 0)
		return (1);
	else if (ft_strncmp(cmd.args[0], "pwd", 4) == 0)
		return (1);
	else if (ft_strncmp(cmd.args[0], "env", 4) == 0)
		return (1);
	else if (ft_strncmp(cmd.args[0], "echo", 5) == 0)
		return (1);
	if (ft_strncmp(cmd.args[0], "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd.args[0], "unset", 6) == 0)
		return (1);
	if (ft_strncmp(cmd.args[0], "exit", 5) == 0)
		return (1);
	return (0);
}

int	parse_builtin(t_command cmd, t_mshell_data *data)
{
	if (!cmd.args)
		return (FAIL);
	if (ft_strncmp(cmd.args[0], "cd", 3) == 0)
		data->exit_code = minishell_cd(cmd.args, data);
	else if (ft_strncmp(cmd.args[0], "pwd", 4) == 0)
		data->exit_code = minishell_pwd();
	else if (ft_strncmp(cmd.args[0], "env", 4) == 0)
		data->exit_code = minishell_env(data);
	else if (ft_strncmp(cmd.args[0], "echo", 5) == 0)
		data->exit_code = minishell_echo(cmd.args);
	else if (ft_strncmp(cmd.args[0], "export", 7) == 0)
		data->exit_code = minishell_export(cmd.args, data);
	else if (ft_strncmp(cmd.args[0], "unset", 6) == 0)
		data->exit_code = minishell_unset(cmd.args, data);
	else if (ft_strncmp(cmd.args[0], "exit", 5) == 0)
		minishell_exit(cmd.args, data);
	else
		return (CMD_NOT_FOUND);
	return (data->exit_code);
}

int	handle_single_builtin(t_mshell_data *data)
{
	int	saved_stdin;
	int	saved_stdout;
	int	builtin_status;

	if (save_std_fds(&saved_stdin, &saved_stdout) == -1)
		return (EXIT_FAILURE);
	if (handle_redirections(data->commands[0].redirections,
			data) == -1)
	{
		restore_std_fds(saved_stdin, saved_stdout);
		return (EXIT_FAILURE);
	}
	if (ft_strncmp(data->commands[0].args[0], "exit", 5) == 0)
		restore_std_fds(saved_stdin, saved_stdout);
	builtin_status = parse_builtin(data->commands[0], data);
	restore_std_fds(saved_stdin, saved_stdout);
	return (builtin_status);
}

static int	save_std_fds(int *saved_stdin, int *saved_stdout)
{
	*saved_stdin = dup(STDIN_FILENO);
	*saved_stdout = dup(STDOUT_FILENO);
	if (*saved_stdin == -1 || *saved_stdout == -1)
	{
		perror("minishell: dup");
		if (*saved_stdin != -1)
			close(*saved_stdin);
		if (*saved_stdout != -1)
			close(*saved_stdout);
		return (-1);
	}
	return (0);
}

static void	restore_std_fds(int saved_stdin, int saved_stdout)
{
	if (saved_stdin != -1)
	{
		if (dup2(saved_stdin, STDIN_FILENO) == -1)
			perror("minishell: dup2 stdin");
		close(saved_stdin);
	}
	if (saved_stdout != -1)
	{
		if (dup2(saved_stdout, STDOUT_FILENO) == -1)
			perror("minishell: dup2 stdout");
		close(saved_stdout);
	}
}
