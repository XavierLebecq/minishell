/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_executable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 13:06:28 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/24 21:00:00 by xlebecq          ###   ########.fr       */
/*   Updated: 2025/04/20 01:58:45 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*join_path(const char *dir, const char *cmd)
{
	char	*res;
	size_t	len_d;
	size_t	len_c;

	len_d = ft_strlen(dir);
	len_c = ft_strlen(cmd);
	res = malloc(len_d + len_c + 2);
	if (!res)
		return (NULL);
	ft_strlcpy(res, dir, len_d + 1);
	ft_strlcat(res, "/", len_d + 2);
	ft_strlcat(res, cmd, len_d + len_c + 2);
	return (res);
}

static char	*check_direct_path(const char *cmd)
{
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	return (NULL);
}

static char	**get_paths_env(t_env *env_list)
{
	char	*path_env;

	path_env = get_env_value(env_list, "PATH");
	if (!path_env)
		return (NULL);
		//return (ft_split("/usr/bin:/bin", ':'));
	return (ft_split(path_env, ':'));
}

static char	*search_in_paths(char **paths, const char *cmd)
{
	int		i;
	char	*try_path;

	i = 0;
	while (paths && paths[i])
	{
		try_path = join_path(paths[i], cmd);
		if (!try_path)
		{
			free_str_array(paths);
			return (NULL);
		}
		if (access(try_path, X_OK) == 0)
		{
			free_str_array(paths);
			return (try_path);
		}
		free(try_path);
		i++;
	}
	return (NULL);
}

char	*find_executable(t_env *env_list, const char *cmd_name)
{
	char	**paths;
	char	*direct;
	char	*found;

	if (!cmd_name || !*cmd_name)
		return (NULL);
	direct = check_direct_path(cmd_name);
	if (direct)
		return (direct);
	paths = get_paths_env(env_list);
	if (!paths)
		return (NULL);
	found = search_in_paths(paths, cmd_name);
	if (!found)
		free_str_array(paths);
	return (found);
}
