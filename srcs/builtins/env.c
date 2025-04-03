/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/03 16:34:29 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_env(t_command *cmd, t_shell *shell)
{
	t_env	*current;

	cmd->exit_status = 0;
	current = shell->env_list;
	if (!current)
	{
		ft_putstr_fd("env: environment list is empty.\n", STDERR_FILENO);
		cmd->exit_status = 1;
		return ;
	}
	while (current)
	{
		if (current->exported == 1 && current->aff_env)
		{
			ft_putstr_fd(current->key, STDOUT_FILENO);
			ft_putstr_fd("=", STDOUT_FILENO);
			ft_putstr_fd(current->value, STDOUT_FILENO);
			ft_putchar_fd('\n', STDOUT_FILENO);
		}
		current = current->next;
	}
}
