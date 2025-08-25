/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_single_cmd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 17:39:11 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/25 12:07:43 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	validate_and_setup_command(t_command command, t_mshell_data *data);
static void	try_builtin_execution(t_command command, t_mshell_data *data);
static void	execute_external_command(t_command command, t_mshell_data *data);
static void	validate_command_executable(char *cmd, int err_code, t_mshell_data *data);

void	run_single_cmd(t_command command, t_mshell_data *data)
{
	validate_and_setup_command(command, data);
	try_builtin_execution(command, data);
	execute_external_command(command, data);
}

static void	validate_and_setup_command(t_command command, t_mshell_data *data)
{
	if (handle_redirections(command.redirections, data) == -1)
		exit(1);
	if (!command.args || !command.args[0])
		exit(0);
	if ((*command.args)[0] == '\0')
	{
		ft_putendl_fd("command not found", 2);
		exit(127);
	}
}

static void	try_builtin_execution(t_command command, t_mshell_data *data)
{
	int	builtin_status;

	builtin_status = parse_builtin(command, data);
	if (builtin_status != CMD_NOT_FOUND)
	{
		clean_fork_exit(data, builtin_status);
	}
}

static void	execute_external_command(t_command command, t_mshell_data *data)
{
	char	*cmd;
	int		err_code;

	err_code = 0;
	cmd = get_exec_cmd(command.args[0], data->env, &err_code);
	validate_command_executable(cmd, err_code, data);
	execve(cmd, command.args, data->env);
	free(cmd);
	ft_putendl_fd("minishell: run_cmd: execve error", 2);
	clean_fork_exit(data, 127);
}

static void	validate_command_executable(char *cmd, int err_code, t_mshell_data *data)
{
	(void )err_code;
	// if (!cmd && err_code == ERROR_NO_FILE)
	// {
	// 	ft_putendl_fd("command not found", 2);
	// 	exit(127);
	// }
	if (!cmd)
	{
		ft_putendl_fd("minishell: run_cmd: command not found", 2);
		clean_fork_exit(data, 127);
	}
	if (access(cmd, F_OK) == 0 && access(cmd, X_OK) == -1)
	{
		free(cmd);
		ft_putendl_fd("minishell: run_cmd: permission denied", 2);
		clean_fork_exit(data, 126);
	}
	if (is_directory(cmd))
	{
		free(cmd);
		ft_putendl_fd("minishell: run_cmd: is a directory", 2);
		clean_fork_exit(data, 126);
	}
}

void	clean_fork_exit(t_mshell_data *data, int exit_status)
{
		free_commands(data->commands, data->n_cmds);
		int i = 0;
		while (i < data->n_cmds - 1)
		{
			close(data->pipes[i][READ_END]);
			close(data->pipes[i][WRITE_END]);
			free(data->pipes[i]);
			i++;
		}
		free (data->pipes);
		free (data->pids);
		free_split(data->cmd_lines);
		free_split(data->env);
		exit(exit_status);
}
