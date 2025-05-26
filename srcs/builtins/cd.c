/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:07 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/26 09:35:54 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*combine_logical_path(const char *oldpwd, const char *path)
{
	char	*temp;
	char	*res;

	temp = NULL;
	res = NULL;
	temp = ft_strjoin(oldpwd, "/");
	if (!temp)
		return (NULL);
	res = ft_strjoin(temp, path);
	free(temp);
	return (res);
}

int	change_directory_and_display(t_command *cmd, const char *path)
{
	char	*tmp;

	tmp = NULL;
	if (chdir(path) != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd((char *)path, STDERR_FILENO);
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
		return (0);
	}
	if (cmd->args[1] && !ft_strcmp(cmd->args[1], "-"))
	{
		tmp = getcwd(NULL, 0);
		if (tmp)
		{
			ft_putendl_fd(tmp, STDOUT_FILENO);
			free(tmp);
		}
	}
	return (1);
}

static void	update_env_var(t_env **env_list, const char *key, const char *value)
{
	t_env	*node;

	node = NULL;
	if (!value)
		return ;
	remove_env_var(env_list, key);
	node = env_list_new_node(key, value);
	if (!node)
		return ;
	node->exported = 1;
	env_list_add_back(env_list, node);
}

static void	update_pwd_and_oldpwd(t_shell *shell, char *oldpwd,
		const char *path)
{
	char	*newpwd;
	char	*temp;

	newpwd = NULL;
	temp = NULL;
	newpwd = getcwd(NULL, 0);
	if (!newpwd)
	{
		ft_putstr_fd("cd: error retrieving current directory: getcwd: "
			"cannot access parent directories: No such file or "
			"directory\n", STDERR_FILENO);
		temp = get_env_value(shell->env_list, "PWD");
		if (!temp)
			temp = "";
		newpwd = combine_logical_path(temp, path);
		update_env_var(&shell->env_list, "OLDPWD", oldpwd);
		update_env_var(&shell->env_list, "PWD", newpwd);
		free(oldpwd);
		free(newpwd);
		return ;
	}
	update_env_var(&shell->env_list, "OLDPWD", oldpwd);
	update_env_var(&shell->env_list, "PWD", newpwd);
	free(oldpwd);
	free(newpwd);
}

void	ft_cd(t_command *cmd, t_shell *shell)
{
	char	*path;
	char	*oldpwd;
	bool	path_needs_free;

	path_needs_free = false;
	if (cd_too_many_args(cmd))
		return ;
	path = get_target_path(cmd, shell);
	if (path && ft_strcmp(path, ".") == 0)
		path_needs_free = true;
	if (!path)
	{
		cmd->exit_status = 1;
		return ;
	}
	oldpwd = cd_get_oldpwd(shell);
	if (!cd_execute(cmd, path, oldpwd))
		return ;
	update_pwd_and_oldpwd(shell, oldpwd, path);
	if (path_needs_free)
		free(path);
	cmd->exit_status = 0;
}
