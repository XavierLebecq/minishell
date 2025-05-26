/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:27 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/30 01:38:39 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_unset(t_command *cmd, t_shell *shell)
{
	int	i;

	(void)shell;
	cmd->exit_status = 0;
	i = 1;
	while (cmd->args[i])
	{
		if (!cmd->args[i][0])
		{
			i++;
			continue ;
		}
		else
			remove_env_var(&shell->env_list, cmd->args[i]);
		i++;
	}
}
