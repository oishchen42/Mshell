/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_wildcards_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 17:32:34 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/21 18:55:08 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <dirent.h>
#include "tokenize.h"

static int	match_suffix_segment(const char *filename,
				const char *suffix_segment, int current_pos, int segment_len);
static int	wildcard_match_hidden(const char *filename, char **split_pattern,
				const char *pattern);
static int	wildcard_match(const char *filename, char **split_pattern,
				const char *pattern);
static int	add_matched_filename(const char *filename, t_buffer *result,
				t_mshell_data *data);

int	process_directory_entries(char **split_pattern, const char *pattern,
		t_buffer *result, t_mshell_data *data)
{
	DIR				*dir;
	struct dirent	*entry;
	int				pattern_found;

	dir = opendir(".");
	if (!dir)
	{
		perror("opendir");
		return (-1);
	}
	pattern_found = 0;
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (wildcard_match_hidden(entry->d_name, split_pattern, pattern))
		{
			if (!add_matched_filename(entry->d_name, result, data))
				return (closedir(dir), -1);
			pattern_found = 1;
		}
		entry = readdir(dir);
	}
	closedir(dir);
	return (pattern_found);
}

static int	add_matched_filename(const char *filename, t_buffer *result,
				t_mshell_data *data)
{
	int	filename_len;

	filename_len = ft_strlen(filename);
	if (!ensure_buffer_capacity(result, result->curr_pos + filename_len + 3,
			data))
	{
		ft_putendl_fd("expand_wildcards: memory allocation failed", 2);
		data->exit_code = 42;
		return (0);
	}
	result->str[result->curr_pos++] = '"';
	ft_strlcpy(result->str + result->curr_pos, filename, filename_len + 1);
	result->curr_pos += filename_len;
	result->str[result->curr_pos++] = '"';
	result->str[result->curr_pos++] = ' ';
	result->str[result->curr_pos] = '\0';
	return (1);
}

static int	wildcard_match_hidden(const char *filename, char **split_pattern,
				const char *pattern)
{
	if (split_pattern[0] && split_pattern[0][0] == '.' && pattern[0] != '*')
	{
		if (filename[0] != '.')
			return (0);
		return (wildcard_match(filename, split_pattern, pattern));
	}
	if (filename[0] == '.')
		return (0);
	if (!split_pattern[0])
		return (1);
	return (wildcard_match(filename, split_pattern, pattern));
}

static int	wildcard_match(const char *filename, char **split_pattern,
				const char *pattern)
{
	int	i;
	int	j;
	int	segment_len;

	i = 0;
	j = 0;
	if (pattern[0] != '*' && ft_strncmp(split_pattern[0], filename,
			ft_strlen(split_pattern[0])) != 0)
		return (0);
	while (filename[i] && split_pattern[j])
	{
		segment_len = ft_strlen(split_pattern[j]);
		if (!split_pattern[j + 1] && pattern[ft_strlen(pattern) - 1] != '*')
			return (match_suffix_segment(filename, split_pattern[j], i,
					segment_len));
		if (ft_strncmp(split_pattern[j], filename + i, segment_len) == 0)
		{
			j++;
			i += segment_len;
		}
		else
			i++;
	}
	return (!split_pattern[j]);
}

// Check if segment matches at end of filename
// There should be exact match if pattern does not end with *
static int	match_suffix_segment(const char *filename,
	const char *suffix_segment, int current_pos, int segment_len)
{
	int	remaining_chars;
	int	filename_len;

	remaining_chars = ft_strlen(filename + current_pos);
	if (remaining_chars < segment_len)
		return (0);
	filename_len = ft_strlen(filename);
	return (ft_strncmp(suffix_segment, filename + (filename_len - segment_len),
			segment_len) == 0);
}
