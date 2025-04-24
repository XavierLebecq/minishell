/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:07 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/20 02:48:52 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_target_path(t_command *cmd, t_shell *shell)
{
	char	*val;

	if (!cmd->args[1])
	{
		val = get_env_value(shell->env_list, "HOME");
		if (!val || !*val)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			return (NULL);
		}
		return (val);
	}
	if (cmd->args[1][0] == '\0')
	{
		val = get_env_value(shell->env_list, "HOME");
		if (!val || !*val)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			return (NULL);
		}
		return (val);
	}
	if (!ft_strcmp(cmd->args[1], "-"))
	{
		val = get_env_value(shell->env_list, "OLDPWD");
		if (!val || !*val)
		{
			ft_putstr_fd("minishell: cd: OLDPWD not set\n", STDERR_FILENO);
			return (NULL);
		}
		return (val);
	}
	return (cmd->args[1]);
}

static int	change_directory_and_display(t_command *cmd, const char *path)
{
	char	*tmp;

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
	if (!value)
		return ;
	remove_env_var(env_list, key);
	
	node = env_list_new_node(key, value);
	if (!node)
		return;
	node->exported = 1;
	env_list_add_back(env_list, env_list_new_node(key, value));
}

static void	update_pwd_and_oldpwd(t_shell *shell, char *oldpwd, const char *path)
{
	char	*newpwd;

	if (path && path[0] == '/')
		newpwd = ft_strdup(path);
	else
		newpwd = getcwd(NULL, 0);
	if (!newpwd)
	{
		perror("getcwd");
		free(oldpwd);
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

	if (cmd->args && cmd->args[1] && cmd->args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", STDERR_FILENO);
		cmd->exit_status = 1;
		return ;
	}
	path = get_target_path(cmd, shell);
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
	if (!change_directory_and_display(cmd, path))
	{
		free(oldpwd);
		cmd->exit_status = 1;
		return ;
	}
	update_pwd_and_oldpwd(shell, oldpwd, path);
	cmd->exit_status = 0;
}
