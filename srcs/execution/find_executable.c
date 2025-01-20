/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_executable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 13:06:28 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/20 16:26:37 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*join_path(const char *dir, const char *cmd)
{
	char	*path;
	size_t	len_dir;
	size_t	len_cmd;

	len_dir = ft_strlen(dir);
	len_cmd = ft_strlen(cmd);
	path = malloc(len_dir + len_cmd + 2);
	if (!path)
		return (NULL);
	ft_strlcpy(path, dir, len_dir + 1);
	ft_strlcat(path, "/", len_dir + 2);
	ft_strlcat(path, cmd, len_dir + len_cmd + 2);
	return (path);
}

char	*find_executable(t_env *env_list, const char *cmd_name)
{
	char	*path_env;
	char	**paths;
	char	*full_path;
	int		i;

	if (strchr(cmd_name, '/'))
	{
		if (access(cmd_name, X_OK) == 0)
			return (ft_strdup(cmd_name));
		return (NULL);
	}
	path_env = get_env_value(env_list, "PATH");
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		full_path = join_path(paths[i], cmd_name);
		if (!full_path)
		{
			free_partial_env_array(paths, i);
			return (NULL);
		}
		if (access(full_path, X_OK) == 0)
		{
			free_partial_env_array(paths, i + 1);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_partial_env_array(paths, i);
	return (NULL);
}

