/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_validate2.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oishchen <oishchen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 16:44:39 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/21 00:10:57 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <sys/stat.h>

int	is_forbidden_char(char c)
{
	return (ft_strchr("`!", c) != NULL);
}

int	is_valid_path_string(const char *path)
{
	int	i;

	if (!path || ft_strlen(path) == 0)
		return (0);
	if (ft_strncmp(path, "-", 1) == 0 || ft_strncmp(path, "--", 2) == 0)
		return (0);
	i = 0;
	while (path[i])
	{
		if (is_forbidden_char(path[i]))
			return (0);
		i++;
	}
	return (1);
}

// check if path is a valid directory, exclude . and .. dirs
int	is_directory(const char *path)
{
	struct stat	statbuf;

	if (stat(path, &statbuf) != 0)
		return (0);
	if (ft_strncmp(path, ".", 2) == 0 || ft_strncmp(path, "..", 3) == 0)
		return (0);
	return (S_ISDIR(statbuf.st_mode));
}

int	is_var_start_char(int c)
{
	return (ft_isalpha(c) || c == '_');
}

int	is_var_body_char(int c)
{
	return (ft_isalnum(c) || c == '_');
}
