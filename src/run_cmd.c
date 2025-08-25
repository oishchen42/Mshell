/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 16:42:03 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/25 10:53:48 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <sys/stat.h>

static int	handle_single_builtin(t_mshell_data *mshell_struct);
static int	execute_pipeline(t_mshell_data *mshell_struct);
static int	create_pipes_and_fork(t_mshell_data *mshell_struct);
static void	setup_child_process(int **pipes, int cmd_index, int n_cmds);

int	run_cmds(t_mshell_data *mshell_struct)
{
	if (!mshell_struct->n_cmds)
		return (EXIT_SUCCESS);
	if (mshell_struct->n_cmds == 1 && is_builtin(mshell_struct->commands[0]))
		return (handle_single_builtin(mshell_struct));
	return (execute_pipeline(mshell_struct));
}

static int	handle_single_builtin(t_mshell_data *mshell_struct)
{
	int	saved_stdin;
	int	saved_stdout;
	int	builtin_status;

	if (save_std_fds(&saved_stdin, &saved_stdout) == -1)
		return (EXIT_FAILURE);
	if (handle_redirections(mshell_struct->commands[0].redirections,
			mshell_struct) == -1)
	{
		restore_std_fds(saved_stdin, saved_stdout);
		return (EXIT_FAILURE);
	}
	if (ft_strncmp(mshell_struct->commands[0].args[0], "exit", 5) == 0)
		restore_std_fds(saved_stdin, saved_stdout);
	builtin_status = parse_builtin(mshell_struct->commands[0], mshell_struct);
	restore_std_fds(saved_stdin, saved_stdout);
	return (builtin_status);
}

static int	execute_pipeline(t_mshell_data *mshell_struct)
{
	int		i;
	int		n_cmds;
	int		status;

	n_cmds = mshell_struct->n_cmds;
	mshell_struct->pipes = malloc(sizeof(int *) * (n_cmds - 1));
	if (!mshell_struct->pipes)
	{
		malloc_error(mshell_struct, "execute_pipeline (pipes)");
		return (EXIT_FAILURE);
	}
	mshell_struct->pids = malloc(sizeof(pid_t) * n_cmds);
	if (!mshell_struct->pipes)
	{
		malloc_error(mshell_struct, "execute_pipeline (pids)");
		return (EXIT_FAILURE);
	}
	if (create_pipes_and_fork(mshell_struct ) == -1)
	{	
		free(mshell_struct->pipes);
		free(mshell_struct->pids);
		return (EXIT_FAILURE);
	}
	i = 0;
	while (i < n_cmds - 1)
	{
		close(mshell_struct->pipes[i][READ_END]);
		close(mshell_struct->pipes[i][WRITE_END]);
		free(mshell_struct->pipes[i]);
		i++;
	}
	free(mshell_struct->pipes);
	status = wait_for_child_procs(mshell_struct->pids, n_cmds);
	free(mshell_struct->pids);
	return (status);
}

static int	create_pipes_and_fork(t_mshell_data *mshell_struct)
{
	int	i;

	i = 0;
	while (i < mshell_struct->n_cmds - 1)
	{
		mshell_struct->pipes[i] = malloc(sizeof(int) * 2);
		if (pipe(mshell_struct->pipes[i]) == -1)
		{
			int j = 0;
			while (j < i)
			{
				free(mshell_struct->pipes[j]);
				j++;
			}
			malloc_error(mshell_struct, "create_pipes_and_fork");
			return (-1);
		}
		i++;
	}
	i = 0;
	while (i < mshell_struct->n_cmds)
	{
		mshell_struct->pids[i] = fork();
		if (mshell_struct->pids[i] == 0)
		{
			setup_child_process(mshell_struct->pipes, i, mshell_struct->n_cmds);
			run_single_cmd(mshell_struct->commands[i], mshell_struct);
			exit(EXIT_FAILURE);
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
