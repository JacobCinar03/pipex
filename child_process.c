/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycinarog <ycinarog@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 00:24:04 by ycinarog          #+#    #+#             */
/*   Updated: 2025/12/15 00:24:05 by ycinarog         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	redirect_child_one(int *fd, int infile_fd)
{
	dup2(infile_fd, STDIN_FILENO);
	dup2(fd[1], STDOUT_FILENO);
	close(fd[0]);
	close(infile_fd);
	close(fd[1]);
}

static void	redirect_child_two(int *fd, int outfile_fd)
{
	dup2(fd[0], STDIN_FILENO);
	dup2(outfile_fd, STDOUT_FILENO);
	close(fd[1]);
	close(outfile_fd);
	close(fd[0]);
}

void	child_one(char **argv, char **envp, int *fd)
{
	int	infile_fd;

	infile_fd = open(argv[1], O_RDONLY);
	if (infile_fd < 0)
	{
		close(fd[0]);
		close(fd[1]);
		error_msg("infile");
	}
	redirect_child_one(fd, infile_fd);
	execute(argv[2], envp);
}

void	child_two(char **argv, char **envp, int *fd)
{
	int	outfile_fd;

	outfile_fd = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile_fd < 0)
	{
		close(fd[0]);
		close(fd[1]);
		error_msg("outfile");
	}
	redirect_child_two(fd, outfile_fd);
	execute(argv[3], envp);
}
