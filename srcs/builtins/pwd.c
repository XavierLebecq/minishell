/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:16 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/24 22:19:12 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// DEBUG lorsque j efface le dir sur un autre bash et ensuite ls et avec cd
void	ft_pwd(t_command *cmd, t_env **env_list)
{
	char	*cwd;

	(void)env_list;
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
