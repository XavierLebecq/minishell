/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 14:25:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/20 08:27:32 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_colon(t_command *cmd , t_shell *shell)
{
	(void)cmd;
	(void)shell;
}

void	ft_exclamation(t_command *cmd, t_shell *shell)
{
	shell->exit_status = 1;
	cmd->exit_status = 1;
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
	{NULL, NULL}
	};

	return (builtins);
}

int	try_execute_builtin(t_command *cmd, t_shell *shell)
{
	int			i;
	t_builtin	*builtins;

	builtins = get_builtins();
	i = 0;
	while (builtins[i].name != NULL)
	{
		if (ft_strcmp(cmd->cmd_name, builtins[i].name) == 0)
		{
			builtins[i].func(cmd, shell);
			return (1);
		}
		i++;
	}
	return (0);
}
