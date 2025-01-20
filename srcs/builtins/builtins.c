/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 14:25:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/19 12:46:32 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_builtin	*get_builtins(void)
{
	static t_builtin	builtins[] = {
	{"pwd", &ft_pwd},
	{"exit", &ft_exit},
	{"echo", &ft_echo},
	{NULL, NULL}
	};

	return (builtins);
}

int	try_execute_builtin(t_command *cmd)
{
	int	i;
	t_builtin	*builtins;

	builtins = get_builtins();
	i = 0;
	while (builtins[i].name != NULL)
	{
		if (ft_strcmp(cmd->cmd_name, builtins[i].name) == 0)
		{
			builtins[i].func(cmd);
			return (1);
		}
		i++;
	}
	return (0);
}
