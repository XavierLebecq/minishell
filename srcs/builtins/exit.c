/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:40 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/21 15:31:55 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit(t_command *cmd, t_env **env_list)
{
	long long	exit_code;

	(void)env_list;
	printf("exit\n");
	if (!cmd->args[1])
		exit(0);
	if (!is_numeric(cmd->args[1]))
	{
		printf("minishell: exit: %s: numeric argument required\n",
			cmd->args[1]);
		exit(255);
	}
	exit_code = ft_atoll(cmd->args[1]);
	if (exit_code < LLONG_MIN || exit_code > LLONG_MAX)
	{
		printf("minishell: exit: %s: numeric argument required\n",
			cmd->args[1]);
		exit(255);
	}
	if (cmd->args[2])
	{
		printf("minishell: exit: too many arguments\n");
		return ;
	}
	exit(exit_code % 256);
}
