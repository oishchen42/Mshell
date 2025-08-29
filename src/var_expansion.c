/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_expansion.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oishchen <oishchen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 23:43:39 by zirael            #+#    #+#             */
/*   Updated: 2025/08/29 15:22:11 by oishchen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_expansion(const char *str, t_mshell_data *data,
				t_buffer *result, t_quote_state quote_state);
static int	expand_single_variable(const char *str, t_mshell_data *data,
				t_buffer *buffer);
static int	expand_exit_code(int exit_code, t_buffer *result,
				t_mshell_data *data);

char	*expand_variables(const char *str, t_mshell_data *data)
{
	t_buffer		result;
	int				i;
	int				chars_copied;
	t_quote_state	quote_state;

	result.size = ft_strlen(str) * 4;
	result.str = ft_calloc(result.size + 1, sizeof(char));
	if (!result.str)
		return (malloc_error(data, "expand_variables (ft_calloc)"), NULL);
	result.curr_pos = 0;
	i = 0;
	quote_state = QUOTE_NONE;
	while (str[i])
	{
		update_quote_state(str[i], &quote_state);
		chars_copied = handle_expansion(&str[i], data, &result, quote_state);
		if (chars_copied == 0)
			return (free(result.str), NULL);
		i += chars_copied;
	}
	result.str[result.curr_pos] = '\0';
	return (result.str);
}

static int	handle_expansion(const char *str, t_mshell_data *data,
				t_buffer *result, t_quote_state quote_state)
{
	int	i;

	i = 0;
	if (quote_state != QUOTE_SINGLE
		&& str[i] == '$' && str[i + 1] && is_var_start_char(str[i + 1]))
		return (expand_single_variable(str, data, result));
	if (quote_state != QUOTE_SINGLE && str[i] == '$' && str[i + 1] == '?')
		return (expand_exit_code(data->exit_code, result, data));
	if (quote_state == QUOTE_NONE && str[i] == '$' && (str[i + 1] == '"'
			|| str[i + 1] == '\''))
		return (1);
	if (!ensure_buffer_capacity(result, result->curr_pos + 1, data))
		return (0);
	result->str[result->curr_pos++] = str[i];
	return (1);
}

static int	expand_exit_code(int exit_code, t_buffer *result,
				t_mshell_data *data)
{
	char	*status_str;
	int		var_len;

	if (g_exit_status)
	{
		exit_code = g_exit_status;
		g_exit_status = 0;
	}
	status_str = ft_itoa(exit_code);
	if (!status_str)
	{
		print_malloc_error_msg("expand_exit_code");
		return (0);
	}
	var_len = ft_strlen(status_str);
	if (!ensure_buffer_capacity(result, result->curr_pos + var_len, data))
	{
		free(status_str);
		return (0);
	}
	ft_strlcpy(result->str + result->curr_pos, status_str, var_len + 1);
	free(status_str);
	result->curr_pos += var_len;
	return (2);
}

static int	expand_single_variable(const char *str, t_mshell_data *data,
				t_buffer *result)
{
	char	*var_name;
	char	*var_value;
	int		end;
	size_t	var_len;

	end = 1;
	while (is_var_body_char(str[end]))
		end++;
	var_name = ft_substr(str, 1, end - 1);
	if (!var_name)
		return (0);
	var_value = ft_getenv(var_name, data->env);
	if (var_value)
	{
		var_len = ft_strlen(var_value);
		if (!ensure_buffer_capacity(result, result->curr_pos + var_len, data))
		{
			free(var_name);
			return (0);
		}
		ft_strlcpy(result->str + result->curr_pos, var_value, var_len + 1);
		result->curr_pos += var_len;
	}
	free(var_name);
	return (end);
}

int	ensure_buffer_capacity(t_buffer *buffer, size_t needed, t_mshell_data *data)
{
	while (needed >= (buffer->size - 1))
	{
		buffer->str = duplicate_buffer_size(buffer->str, &buffer->size);
		if (!buffer->str)
		{
			malloc_error(data, "ensure_buffer_capacity");
			return (0);
		}
	}
	return (1);
}
