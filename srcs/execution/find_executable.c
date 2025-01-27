/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_executable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 13:06:28 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/26 01:08:06 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*join_path(const char *dir, const char *cmd)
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

static char	*check_direct_path(const char *cmd_name)
{
	if (ft_strchr(cmd_name, '/'))
	{
		if (access(cmd_name, X_OK) == 0)
			return (ft_strdup(cmd_name));
		return (NULL);
	}
	return (NULL);
}

static char	**get_paths(t_env *env_list)
{
	char	*path_env;

	path_env = get_env_value(env_list, "PATH");
	if (!path_env)
		return (ft_split("/usr/bin:/bin", ':'));
	return (ft_split(path_env, ':'));
}

static char	*find_in_paths(char **paths, const char *cmd_name)
{
	char	*full_path;
	int		i;

	i = 0;
	while (paths[i])
	{
		full_path = join_path(paths[i], cmd_name);
		if (!full_path)
		{
			free_str_array(paths);
			return (NULL);
		}
		if (access(full_path, X_OK) == 0)
		{
			free_partial_env_array(paths, i +1);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	return (NULL);
}

char	*find_executable(t_env *env_list, const char *cmd_name)
{
	char	**paths;
	char	*result;

	result = check_direct_path(cmd_name);
	if (result)
		return (result);
	paths = get_paths(env_list);
	if (!paths)
		return (NULL);
	result = find_in_paths(paths, cmd_name);
	if (!result)
		free_str_array(paths);
	return (result);
}
