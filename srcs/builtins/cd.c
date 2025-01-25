/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:07 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/24 23:34:02 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	*get_target_path(t_command *cmd, t_env *env_list)
{
	char	*home;

	if (!cmd->args[1])
	{
		home = get_env_value(env_list, "HOME");
		if (!home || !*home)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			return (NULL);
		}
		return (home);
	}
	return (cmd->args[1]);
}

static int	change_directory(const char *path)
{
	if (chdir(path) != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd((char *)path, STDERR_FILENO);
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
		return (0);
	}
	return (1);
}

static void	update_env_var(t_env **env_list, const char *key, const char *value)
{
	if (value)
	{
		remove_env_var(env_list, key);
		env_list_add_back(env_list, env_list_new_node(key, value));
	}
}

static void	update_pwd_and_oldpwd(t_env **env_list, char *oldpwd)
{
	char	*newpwd;

	newpwd = getcwd(NULL, 0);
	if (!newpwd)
	{
		perror("getcwd");
		free(oldpwd);
		return ;
	}
	update_env_var(env_list, "OLDPWD", oldpwd);
	update_env_var(env_list, "PWD", newpwd);
	free(oldpwd);
	free(newpwd);
}

void	ft_cd(t_command *cmd, t_env **env_list)
{
	char	*path;
	char	*oldpwd;

	path = get_target_path(cmd, *env_list);
	if (!path)
	{
		cmd->exit_status = 1;
		return ;
	}
	oldpwd = getcwd(NULL, 0);
	if (!oldpwd)
	{
		perror("getcwd");
		cmd->exit_status = 1;
		return ;
	}
	if (!change_directory(path))
	{
		free(oldpwd);
		cmd->exit_status = 1;
		return ;
	}
	update_pwd_and_oldpwd(env_list, oldpwd);
	cmd->exit_status = 0;
}
