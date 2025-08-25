/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cmds.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 14:18:53 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/25 11:57:59 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

int	save_std_fds(int *saved_stdin, int *saved_stdout)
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

void	restore_std_fds(int saved_stdin, int saved_stdout)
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
