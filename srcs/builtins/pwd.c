/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:16 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/26 03:44:55 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_pwd(t_command *cmd, t_shell *shell)
{
	char	*pwd_env;
	char	*cwd;

	pwd_env = get_env_value(shell->env_list, "PWD");
	if (pwd_env && *pwd_env)
	{
		ft_putendl_fd(pwd_env, STDOUT_FILENO);
		cmd->exit_status = 0;
		return ;
	}
	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		perror("pwd");
		cmd->exit_status = 1;
		return ;
	}
	ft_putendl_fd(cwd, STDOUT_FILENO);
	cmd->exit_status = 0;
	free(cwd);
}
