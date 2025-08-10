/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nmikuka <nmikuka@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 12:02:33 by nmikuka           #+#    #+#             */
/*   Updated: 2025/08/11 00:03:26 by nmikuka          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "../get_next_line/get_next_line.h"

// static char	*get_promt(void);
// static char	*get_curr_dir(void);

int	main(int argc, char *argv[], char *envp[])
{
	char			*cmd;
	char			*curr_cmd;
	char			**cmd_split;
	t_mshell_data	data;

	(void) argc;
	(void) argv;
	(void) envp;
	if (init_data_env(&data, envp) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	data.exit_code = 0;
	set_signals();
	while (1)
	{
		if (isatty(fileno(stdin)))
			cmd = readline("Minishell-1.0$ ");
		else
		{
			char *line;
			line = get_next_line(fileno(stdin));
			if (!line)
				cmd = NULL;
			else
			{
				cmd = ft_strtrim(line, "\n");
				free(line);
			}
		}
		if (!cmd)
		{
			free_split(data.env);
			rl_clear_history();
			exit(data.exit_code);
		}
		cmd_split = ft_split(cmd, '\n');
		free(cmd);
		if (!cmd_split)
			continue ;
		int i = 0;
		while(cmd_split[i])
		{
			add_history(cmd_split[i]);
			curr_cmd = ft_strtrim(cmd_split[i], "\t\n ");
			if (!curr_cmd)
			{
				ft_putendl_fd("error: malloc in ft_strtrim", 2);
				i++;
				continue;
			}
			if (!check_quote_balance(curr_cmd))
			{
				ft_putendl_fd("error: unbalanced quotes", 2);
				free(curr_cmd);
				i++;
				continue ;
			}
			parse_cmd(curr_cmd, &data);
			free(curr_cmd);
			if (!data.commands)
			{
				i++;
				continue ;
			}
			data.exit_code = run_cmds(&data);
			free_commands(data.commands, data.n_cmds);
			i++;
		}
		free_split(cmd_split);
	}
	free_split(data.env);
	rl_clear_history();
	return (data.exit_code);
}

// static char	*get_promt(void)
// {
// 	char	*curr_dir;
// 	char	*promt_start;
// 	char	*promt_end;

// 	curr_dir = get_curr_dir();
// 	if (!curr_dir)
// 		return (ft_strjoin("minishell> ", ""));
// 	promt_start = ft_strjoin("minishell ", curr_dir);
// 	free(curr_dir);
// 	if (!promt_start)
// 		return (ft_strjoin("minishell> ", ""));
// 	promt_end = ft_strjoin(promt_start, "> ");
// 	free(promt_start);
// 	if (!promt_end)
// 		return (ft_strjoin("minishell> ", ""));
// 	return (promt_end);
// }

// static char	*get_curr_dir(void)
// {
// 	char	*cwd;
// 	char	*curr_dir;
// 	char	**split;
// 	int		i;

// 	cwd = getcwd(NULL, 0);
// 	if (!cwd)
// 		return (NULL);
// 	split = ft_split(cwd, '/');
// 	free(cwd);
// 	if (!split || !split[0])
// 		return (NULL);
// 	i = 0;
// 	while (split[i])
// 		i++;
// 	curr_dir = ft_strjoin(split[i - 1], "");
// 	free_split(split);
// 	return (curr_dir);
// }
