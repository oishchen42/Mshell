/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 16:45:55 by oishchen          #+#    #+#             */
/*   Updated: 2025/08/26 18:06:05 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	process_export_argument(char *arg, t_mshell_data *data);

int	minishell_export(char **args, t_mshell_data *data)
{
	int	status;
	int	exit_code;
	int	i;

	if (!args[1])
		return (minishell_env(data));
	exit_code = 0;
	i = 1;
	while (args[i])
	{
		status = process_export_argument(args[i], data);
		if (status != 0)
			exit_code = status;
		i++;
	}
	return (exit_code);
}

static int	process_export_argument(char *arg, t_mshell_data *data)
{
	if (arg[0] == '-')
	{
		ft_putendl_fd("minishell: export: options are not supported", 2);
		return (42);
	}
	if (!is_valid_key(arg, 1))
	{
		ft_putendl_fd("minishell: export: not valid in this context", 2);
		return (1);
	}
	if (!add_var(data, arg))
		return (1);
	return (0);
}
