/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycinarog <ycinarog@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 00:23:19 by ycinarog          #+#    #+#             */
/*   Updated: 2025/12/15 11:26:15 by ycinarog         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*extract_path(char *str, int *pos)
{
	int		start;
	int		len;
	int		i;
	char	*path;

	start = *pos;
	len = 0;
	i = *pos;
	while (str[i] && str[i] != ':')
	{
		i++;
		len++;
	}
	path = (char *)malloc(sizeof(char) * (len + 1));
	if (!path)
		return (NULL);
	ft_strlcpy(path, str + start, len + 1);
	if (str[i] == ':')
		i++;
	*pos = i;
	return (path);
}

static char	**split_path(char *path_env)
{
	char	**paths;
	int		count;
	int		i;
	int		j;

	count = 1;
	i = -1;
	while (path_env[++i])
		if (path_env[i] == ':')
			count++;
	paths = (char **)malloc(sizeof(char *) * (count + 1));
	if (!paths)
		return (NULL);
	i = 0;
	j = 0;
	while (j < count)
	{
		paths[j] = extract_path(path_env, &i);
		if (!paths[j])
			return (free_tab(paths), NULL);
		j++;
	}
	paths[j] = NULL;
	return (paths);
}

static char	*check_access(char *dir, char *cmd)
{
	char	*path_part;
	char	*full_path;

	path_part = ft_strjoin(dir, "/");
	if (!path_part)
		return (NULL);
	full_path = ft_strjoin(path_part, cmd);
	free(path_part);
	if (!full_path)
		return (NULL);
	if (access(full_path, F_OK | X_OK) == 0)
		return (full_path);
	free(full_path);
	return (NULL);
}

static char	*search_paths(char **paths, char *cmd)
{
	char	*final_path;
	int		i;

	i = -1;
	while (paths[++i])
	{
		final_path = check_access(paths[i], cmd);
		if (final_path)
			return (free_tab(paths), final_path);
	}
	return (free_tab(paths), NULL);
}

char	*find_path(char *cmd, char **envp)
{
	char	**paths;
	int		i;

	if (cmd[0] == '/' || cmd[0] == '.')
	{
		if (access(cmd, F_OK | X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	i = 0;
	while (envp[i] && ft_strncmp(envp[i], "PATH=", 5) != 0)
		i++;
	if (!envp[i])
	{
		ft_putstr_fd("pipex: PATH not found in environment\n", 2);
		return (NULL);
	}
	paths = split_path(envp[i] + 5);
	if (!paths)
		return (NULL);
	return (search_paths(paths, cmd));
}
