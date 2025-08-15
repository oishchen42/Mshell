/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 19:53:08 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/15 20:02:39 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	update_pwd_variable(t_mshell_data *data)
{
	char	*current_dir;
	char	*pwd_variable;
	int		result;

	current_dir = getcwd(NULL, 0);
	if (!current_dir)
	{
		ft_putendl_fd("minishell: cd: getcwd failed", 2);
		return (1);
	}
	pwd_variable = ft_strjoin("PWD=", current_dir);
	free(current_dir);
	if (!pwd_variable)
	{
		ft_putendl_fd("minishell: cd: memory allocation failed", 2);
		return (42);
	}
	result = add_var(data, pwd_variable);
	free(pwd_variable);
	if (!result)
	{
		ft_putendl_fd("minishell: cd: failed to update PWD variable", 2);
		return (42);
	}
	return (0);
}

int	is_new_line_option(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	if (str[i] == '-')
		i++;
	while (str[i] == 'n')
		i++;
	if (str[i] == '\0' && i >= 2)
		return (1);
	return (0);
}

int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (!str[i])
		return (0);
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}
