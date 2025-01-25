/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:40 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 19:43:50 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_numeric_error(t_command *cmd)
{
	ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
	ft_putstr_fd(cmd->args[1], STDERR_FILENO);
	ft_putendl_fd(": numeric argument required", STDERR_FILENO);
	exit(2);
}

void	ft_exit(t_command *cmd, t_env **env_list)
{
	long long	exit_code;

	(void)env_list;
	ft_putstr_fd("exit\n", STDOUT_FILENO);
	if (!cmd->args[1])
		exit(0);
	if (!is_numeric(cmd->args[1]))
		print_numeric_error(cmd);
	exit_code = ft_atoll(cmd->args[1]);
	if (exit_code < LLONG_MIN || exit_code > LLONG_MAX)
		print_numeric_error(cmd);
	if (cmd->args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", STDOUT_FILENO);
		cmd->exit_status = 1;
		return ;
	}
	exit(exit_code % 256);
}
