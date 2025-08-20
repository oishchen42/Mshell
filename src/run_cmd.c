/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 16:42:03 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/20 23:52:10 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <sys/stat.h>

static int	handle_single_builtin(t_mshell_data *mshell_struct);
static int	execute_pipeline(t_mshell_data *mshell_struct);
static int	create_pipes_and_fork(int **pipes, pid_t *pids, int n_cmds,
				t_mshell_data *mshell_struct);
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
	builtin_status = parse_builtin(mshell_struct->commands[0], mshell_struct);
	restore_std_fds(saved_stdin, saved_stdout);
	return (builtin_status);
}

static int	execute_pipeline(t_mshell_data *mshell_struct)
{
	int		**pipes;
	pid_t	*pids;
	int		i;
	int		n_cmds;
	int		status;

	n_cmds = mshell_struct->n_cmds;
	pipes = malloc(sizeof(int *) * (n_cmds - 1));
	if (!pipes)
	{
		malloc_error(mshell_struct, "execute_pipeline (pipes)");
		return (EXIT_FAILURE);
	}
	pids = malloc(sizeof(pid_t) * n_cmds);
	if (!pipes)
	{
		malloc_error(mshell_struct, "execute_pipeline (pids)");
		return (EXIT_FAILURE);
	}
	if (create_pipes_and_fork(pipes, pids, n_cmds, mshell_struct) == -1)
	{	
		free(pipes);
		free(pids);
		return (EXIT_FAILURE);
	}
	i = 0;
	while (i < n_cmds - 1)
	{
		close(pipes[i][READ_END]);
		close(pipes[i][WRITE_END]);
		free(pipes[i]);
		i++;
	}
	free(pipes);
	status = wait_for_child_procs(pids, n_cmds);
	free(pids);
	return (status);
}

static int	create_pipes_and_fork(int **pipes, pid_t *pids, int n_cmds,
				t_mshell_data *mshell_struct)
{
	int	i;

	i = 0;
	while (i < n_cmds - 1)
	{
		pipes[i]=malloc(sizeof(int) * 2);
		if (pipe(pipes[i]) == -1)
		{
			int j = 0;
			while (j < i)
			{
				free(pipes[j]);
				j++;
			}
			malloc_error(mshell_struct, "create_pipes_and_fork");
			return (-1);
		}
		i++;
	}
	i = 0;
	while (i < n_cmds)
	{
		pids[i] = fork();
		if (pids[i] == 0)
		{
			setup_child_process(pipes, i, n_cmds);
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
