/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_add_var.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:05:40 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/26 18:08:29 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*create_var(char *keyvalue, char *old_var);
static int	ensure_env_capacity(t_mshell_data *data);
static char	*ft_strdup_skip_plus(const char *s1);

int	add_var(t_mshell_data *data, char *keyvalue)
{
	int		key_idx;
	char	*new_var;

	key_idx = find_env(keyvalue, data->env);
	if (key_idx == -1)
		return (1);
	new_var = create_var(keyvalue, data->env[key_idx]);
	if (!new_var)
		return (0);
	if ((unsigned int)key_idx >= data->env_len)
	{
		if (!ensure_env_capacity(data))
		{
			free(new_var);
			return (0);
		}
		data->env_len++;
		data->env[data->env_len] = NULL;
	}
	else
		free(data->env[key_idx]);
	data->env[key_idx] = new_var;
	return (1);
}

static int	ensure_env_capacity(t_mshell_data *data)
{
	char	**new_env;

	if (data->env_len + 1 >= data->max_env_len)
	{
		new_env = ft_realloc(data->env, &data->max_env_len);
		if (!new_env)
			return (0);
		data->env = new_env;
	}
	return (1);
}

static char	*create_var(char *keyvalue, char *old_var)
{
	char	*new_var;
	int		i;

	i = 0;
	while (keyvalue[i] && is_var_body_char(keyvalue[i]))
		i++;
	if (keyvalue[i] == '=' || !old_var)
		new_var = ft_strdup_skip_plus(keyvalue);
	else
		new_var = ft_strjoin(old_var, &keyvalue[i + 2]);
	if (!new_var)
	{
		print_malloc_error_msg("create_var");
		return (NULL);
	}
	return (new_var);
}

static char	*ft_strdup_skip_plus(const char *s1)
{
	char	*dst;
	int		size;
	int		i;
	int		j;

	size = ft_strlen(s1) + 1;
	dst = (char *)malloc(sizeof(char) * (size));
	if (dst == NULL)
		return (NULL);
	i = 0;
	j = 0;
	while (is_var_body_char(s1[j]))
		dst[i++] = s1[j++];
	if (s1[j] == '+')
		j++;
	while (s1[j])
		dst[i++] = s1[j++];
	dst[i] = '\0';
	return (dst);
}
