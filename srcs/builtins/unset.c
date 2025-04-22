/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:27 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/21 18:29:53 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
/*
static void	display_unset_error(const char *arg)
{
	ft_putstr_fd("unset: '", STDERR_FILENO);
	ft_putstr_fd((char *)arg, STDERR_FILENO);
	ft_putstr_fd("': not a valid indentifier\n", STDERR_FILENO);
}
*/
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
			continue;
		}
/*		if (!is_valid_identifier(cmd->args[i]))
		{
			display_unset_error(cmd->args[i]);
			cmd->exit_status = 1;
		}*/
		else
			remove_env_var(&shell->env_list, cmd->args[i]);
		i++;
	}
}
