/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 14:25:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/21 17:09:37 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
	{NULL, NULL}
	};

	return (builtins);
}

int	try_execute_builtin(t_command *cmd, t_env **env_list)
{
	int			i;
	t_builtin	*builtins;

	builtins = get_builtins();
	i = 0;
	while (builtins[i].name != NULL)
	{
		if (ft_strcmp(cmd->cmd_name, builtins[i].name) == 0)
		{
			builtins[i].func(cmd, env_list);
			return (1);
		}
		i++;
	}
	return (0);
}
