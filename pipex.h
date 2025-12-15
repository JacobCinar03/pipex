/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycinarog <ycinarog@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:10:58 by ycinarog          #+#    #+#             */
/*   Updated: 2025/12/15 11:10:59 by ycinarog         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <sys/types.h>
# include <sys/uio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <string.h>
# include <stdio.h>
# include "libft/libft.h"

char	*find_path(char *cmd, char **envp);
void	free_tab(char **tab);
void	execute(char *argv, char **envp);
void	error_msg(char *msg);
void	child_one(char **argv, char **envp, int *fd);
void	child_two(char **argv, char **envp, int *fd);

#endif
