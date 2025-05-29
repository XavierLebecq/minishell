/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 14:25:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/30 00:58:48 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_colon(t_command *cmd, t_shell *shell)
{
	(void)cmd;
	(void)shell;
}

void	ft_exclamation(t_command *cmd, t_shell *shell)
{
	shell->exit_status = 1;
	cmd->exit_status = 1;
}

void	ft_dot(t_command *cmd, t_shell *shell)
{
	if (!cmd->args[1])
	{
		ft_putstr_fd("minishell: .: filename argument required\n",
			STDERR_FILENO);
		ft_putstr_fd(".: usage: . filename [arguments]\n", STDERR_FILENO);
		cmd->exit_status = 2;
		return ;
	}
	ft_putstr_fd("minishell: .: this feature is not implemented\n",
		STDERR_FILENO);
	cmd->exit_status = 1;
	shell->exit_status = 1;
}

t_builtin	*get_builtins(void)
{
	static t_builtin	builtins[] = {
	{"pwd", &ft_pwd},
	{"exit", &ft_exit},
	{"echo", &ft_echo},
	{"unset", &ft_unset},
	{"env", &ft_env},
	{"cd", &ft_cd},
	{"export", &ft_export},
	{":", &ft_colon},
	{"!", &ft_exclamation},
	{".", &ft_dot},
	{NULL, NULL}
	};

	return (builtins);
}
