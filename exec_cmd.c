/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycinarog <ycinarog@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 00:23:57 by ycinarog          #+#    #+#             */
/*   Updated: 2025/12/15 01:24:39 by ycinarog         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	**parse_cmd(char *argv)
{
	char	**cmd;

	cmd = ft_split(argv);
	if (!cmd || !cmd[0])
	{
		if (cmd)
			free_tab(cmd);
		ft_putstr_fd("pipex: command parsing error\n", 2);
		exit(127);
	}
	return (cmd);
}

void	execute(char *argv, char **envp)
{
	char	**cmd;
	char	*path;

	cmd = parse_cmd(argv);
	path = find_path(cmd[0], envp);
	if (!path)
	{
		ft_putstr_fd("pipex: command not found: ", 2);
		ft_putendl_fd(cmd[0], 2);
		free_tab(cmd);
		exit(127);
	}
	if (execve(path, cmd, envp) == -1)
	{
		free_tab(cmd);
		free(path);
		error_msg("execve");
	}
}
