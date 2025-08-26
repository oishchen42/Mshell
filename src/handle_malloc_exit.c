/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_malloc_exit.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 17:56:00 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 15:26:09 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	malloc_error(t_mshell_data *data, char *context)
{
	data->is_malloc_fail = 1;
	data->failed_function = context;
	return (EXIT_FAILURE);
}

// void	malloc_error_exit(void)
// {
// 	ft_putendl_fd("minishell: error: memory allocation failed", 2);
// 	exit(1);
// }

void	malloc_error_exit_msg(t_mshell_data data)
{
	if (!data.is_malloc_fail)
		return ;
	ft_putstr_fd("minishell: error: memory allocation failed", 2);
	if (data.failed_function)
	{
		ft_putstr_fd(" in ", 2);
		ft_putendl_fd(data.failed_function, 2);
	}
}

void	print_malloc_error_msg(char *context)
{
	ft_putstr_fd("minishell: error: memory allocation failed", 2);
	if (context)
	{
		ft_putstr_fd(" in ", 2);
		ft_putendl_fd(context, 2);
	}
}

// void	malloc_error_cleanup_exit(t_mshell_data *data)
// {
// 	ft_putendl_fd("minishell: error: memory allocation failed", 2);
// 	if (data)
// 	{
// 		free_split(data->env);
// 		if (data->commands)
// 			free_commands(data->commands, data->n_cmds);
// 	}
// 	exit(1);
// }

char	*flush_stdin_until_newline(void)
{
	char	c;

	print_malloc_error_msg("read_line");
	while (read(STDIN_FILENO, &c, 1) > 0)
	{
		if (c == '\n')
			break ;
	}
	return (NULL);
}

void	clean_fork_exit(t_mshell_data *data, int exit_status)
{
	int	i;

	free_commands(data->commands, data->n_cmds);
	i = 0;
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
