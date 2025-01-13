/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:07 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/09 19:02:25 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_cd(t_command *cmd)
{
	char	*dest;
	char	*oldpwd;
	char	*newpwd;

	if (!cmd->args[i])
	{
		dest = getenv("HOME");
		if (!dest)
		{
			ft_putstr_fd("cd: HOME not set\n", 2);
			return ;
		}
	}
	else
		dest = cmd->args[1];
	oldpwd = getcwd(NULL, 0);
	if (chdir(dest) == -1)
	{
		ft_putstr_fd("cd: ", 2);
		ft_putstr_fd(dest, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		free(oldpwd);
		return ;
	}
	newpwd = getcwd(NULL, 0);
	if (oldpwd && newpwd)
	{
		setenv("OLDPWD", oldpwd, 1);
		setenv("PWD", newpwd, 1);
	}
	free(oldpwd);
	free(newpwd);
}
