/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_utils2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 13:42:54 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 15:22:13 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"

void	suppress_quotes(char *str, int *has_quotes)
{
	int				i;
	int				j;
	t_quote_state	quote_state;
	char			c;

	i = 0;
	j = 0;
	quote_state = QUOTE_NONE;
	*has_quotes = 0;
	while (str[i])
	{
		c = str[i];
		if (update_quote_state(c, &quote_state))
		{
			*has_quotes = 1;
			i++;
			continue ;
		}
		str[j++] = str[i++];
	}
	str[j] = '\0';
}

int	wait_for_child_procs(int pids[], int size)
{
	int	i;
	int	status;

	if (!pids)
		return (EXIT_FAILURE);
	i = 0;
	while (i < size)
	{
		if (i == (size - 1))
			waitpid(pids[i], &status, 0);
		else
			waitpid(pids[i], NULL, 0);
		i++;
	}
	return (WEXITSTATUS(status));
}
