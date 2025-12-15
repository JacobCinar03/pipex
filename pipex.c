/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycinarog <ycinarog@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 00:23:49 by ycinarog          #+#    #+#             */
/*   Updated: 2025/12/15 01:07:09 by ycinarog         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	check_args(int argc)
{
	if (argc != 5)
	{
		ft_putstr_fd("Usage: ./pipex infile cmd1 cmd2 outfile\n", 2);
		exit(1);
	}
}

static void	open_pipe(int *fd)
{
	if (pipe(fd) == -1)
		error_msg("Pipe");
}

static pid_t	spawn_child(void (*fn)(char **, char **, int *),
		char **argv, char **envp, int *fd)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		close(fd[0]);
		close(fd[1]);
		error_msg("Fork Error");
	}
	if (pid == 0)
		fn(argv, envp, fd);
	return (pid);
}

int	main(int argc, char **argv, char **envp)
{
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;

	check_args(argc);
	open_pipe(fd);
	pid1 = spawn_child(child_one, argv, envp, fd);
	pid2 = spawn_child(child_two, argv, envp, fd);
	close(fd[0]);
	close(fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
	return (0);
}
