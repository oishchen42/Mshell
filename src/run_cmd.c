/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 16:42:03 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 10:38:54 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <sys/stat.h>

static int	execute_pipeline(t_mshell_data *data, int n_cmds);
static int	create_pipes_and_fork(t_mshell_data *data);
static int	create_pipes(t_mshell_data *data);
static void	setup_child_process(int **pipes, int cmd_index, int n_cmds);

int	run_cmds(t_mshell_data *data)
{
	if (!data->n_cmds)
		return (EXIT_SUCCESS);
	if (data->n_cmds == 1 && is_builtin(data->commands[0]))
		return (handle_single_builtin(data));
	return (execute_pipeline(data, data->n_cmds));
}

static int	execute_pipeline(t_mshell_data *data, int n_cmds)
{
	int		i;
	int		status;

	data->pipes = malloc(sizeof(int *) * (n_cmds - 1));
	if (!data->pipes)
		return (malloc_error(data, "execute_pipeline (pipes)"));
	data->pids = malloc(sizeof(pid_t) * n_cmds);
	if (!data->pids)
		return (free(data->pipes),
			malloc_error(data, "execute_pipeline (pids)"));
	if (create_pipes_and_fork(data) == -1)
		return (free(data->pipes), free(data->pids), EXIT_FAILURE);
	i = 0;
	while (i < n_cmds - 1)
	{
		close(data->pipes[i][READ_END]);
		close(data->pipes[i][WRITE_END]);
		free(data->pipes[i]);
		i++;
	}
	free(data->pipes);
	status = wait_for_child_procs(data->pids, n_cmds);
	free(data->pids);
	return (status);
}

static int	create_pipes_and_fork(t_mshell_data *data)
{
	int	i;

	if (create_pipes(data) == -1)
		return (-1);
	i = 0;
	while (i < data->n_cmds)
	{
		data->pids[i] = fork();
		if (data->pids[i] == 0)
		{
			setup_child_process(data->pipes, i, data->n_cmds);
			run_single_cmd(data->commands[i], data);
			exit(EXIT_FAILURE);
		}
		i++;
	}
	return (0);
}

static int	create_pipes(t_mshell_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->n_cmds - 1)
	{
		data->pipes[i] = malloc(sizeof(int) * 2);
		if (pipe(data->pipes[i]) == -1)
		{
			j = 0;
			while (j < i)
				free(data->pipes[j++]);
			malloc_error(data, "create_pipes_and_fork");
			return (-1);
		}
		i++;
	}
	return (0);
}

static void	setup_child_process(int **pipes, int cmd_index, int n_cmds)
{
	int	j;

	if (cmd_index > 0)
		dup2(pipes[cmd_index - 1][READ_END], STDIN_FILENO);
	if (cmd_index < n_cmds - 1)
		dup2(pipes[cmd_index][WRITE_END], STDOUT_FILENO);
	j = 0;
	while (j < n_cmds - 1)
	{
		close(pipes[j][READ_END]);
		close(pipes[j][WRITE_END]);
		j++;
	}
}
