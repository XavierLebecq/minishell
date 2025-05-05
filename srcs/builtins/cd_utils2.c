/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 14:12:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 14:46:41 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	cd_too_many_args(t_command *cmd)
{
	if (cmd->args && cmd->args[1] && cmd->args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", STDERR_FILENO);
		cmd->exit_status = 1;
		return (1);
	}
	return (0);
}

char	*cd_get_oldpwd(t_shell *shell)
{
	char	*oldpwd;

	oldpwd = getcwd(NULL, 0);
	if (!oldpwd)
	{
		oldpwd = ft_strdup(get_env_value(shell->env_list, "PWD"));
		if (!oldpwd)
			oldpwd = ft_strdup("");
	}
	return (oldpwd);
}

int	cd_execute(t_command *cmd, const char *path, char *oldpwd)
{
	if (!change_directory_and_display(cmd, path))
	{
		free(oldpwd);
		cmd->exit_status = 1;
		return (0);
	}
	return (1);
}
