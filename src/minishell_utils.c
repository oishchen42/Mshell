/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 14:57:21 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 15:31:42 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenize.h"
#include <sys/stat.h>

int	update_quote_state(const char c, t_quote_state *quote_state)
{
	if (c == '"')
	{
		if (*quote_state == QUOTE_DOUBLE)
			*quote_state = QUOTE_NONE;
		else if (*quote_state == QUOTE_NONE)
			*quote_state = QUOTE_DOUBLE;
		else
			return (0);
		return (1);
	}
	if (c == '\'')
	{
		if (*quote_state == QUOTE_SINGLE)
			*quote_state = QUOTE_NONE;
		else if (*quote_state == QUOTE_NONE)
			*quote_state = QUOTE_SINGLE;
		else
			return (0);
		return (1);
	}
	return (0);
}

char	*ft_getenv(const char *name, char **envp)
{
	int		i;
	int		name_len;
	char	*env_entry;

	if (!name || !envp)
		return (NULL);
	name_len = ft_strlen(name);
	i = 0;
	while (envp[i])
	{
		env_entry = envp[i];
		if (ft_strncmp(env_entry, name, name_len) == 0
			&& env_entry[name_len] == '=')
			return (env_entry + name_len + 1);
		i++;
	}
	return (NULL);
}

char	*create_heredoc_filename(t_mshell_data *data)
{
	char			*filename;
	char			*counter_str;
	static int		counter = 0;
	struct stat		st;

	while (counter < 10000)
	{
		counter_str = ft_itoa(counter);
		if (!counter_str)
			return (malloc_error(data, "create_heredoc_filename"), NULL);
		filename = ft_strjoin(".heredoc_", counter_str);
		free(counter_str);
		if (!filename)
			return (malloc_error(data, "create_heredoc_filename (ft_strjoin)"),
				NULL);
		if (stat(filename, &st) == -1)
		{
			counter++;
			return (filename);
		}
		free(filename);
		counter++;
	}
	return (NULL);
}

char	*duplicate_buffer_size(char *buffer, size_t *buffer_size)
{
	size_t	new_size;
	char	*new_buffer;

	if (!buffer)
		return (NULL);
	new_size = *buffer_size * 2;
	new_buffer = (char *)malloc(sizeof(char) * new_size);
	if (!new_buffer)
	{
		free(buffer);
		return (NULL);
	}
	buffer[*buffer_size - 1] = '\0';
	ft_strlcpy(new_buffer, buffer, *buffer_size);
	free(buffer);
	*buffer_size = new_size;
	return (new_buffer);
}

void	free_split(char	**split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i++]);
	}
	free(split);
}
