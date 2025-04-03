/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:40 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/03 14:38:49 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exit_with_code(t_command *cmd, t_shell *shell, int code)
{
	if (shell->env_list != NULL)
		free_env_list(&shell->env_list);
	if (shell->last_input)
	{
		free(shell->last_input);
		shell->last_input = 0;
	}
	if (cmd != NULL)
		free_command_list(cmd);
	close_all_fd();
	exit(code);
}

static void	print_numeric_error(t_command *cmd, t_shell *shell)
{
	ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
	ft_putstr_fd(cmd->args[1], STDERR_FILENO);
	ft_putendl_fd(": numeric argument required", STDERR_FILENO);
	exit_with_code(cmd, shell, 2);
}

static void	exit_checks(t_command *cmd, t_shell *shell, long long *exit_code)
{
	int	out_range;

	if (!cmd->args && cmd->pipe == 0)
	{
		ft_putstr_fd("exit\n", STDERR_FILENO);
		exit_with_code(cmd, shell, 1);
	}
	if (!cmd->args[1])
		exit_with_code(cmd, shell, 0);
	if (is_valid_number(cmd->args[1]) == 0)
		print_numeric_error(cmd, shell);
	out_range = is_out_of_range(cmd->args[1]);
	if (out_range == 1)
		print_numeric_error(cmd, shell);
	*exit_code = ft_atoll(cmd->args[1]);
	if (*exit_code < LLONG_MIN || *exit_code > LLONG_MAX)
		print_numeric_error(cmd, shell);
	if (cmd->args[2] != NULL)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", STDOUT_FILENO);
		cmd->exit_status = 1;
	}
}

void	ft_exit(t_command *cmd, t_shell *shell)
{
	long long	exit_code;

	ft_putstr_fd("exit\n", STDOUT_FILENO);
	exit_checks(cmd, shell, &exit_code);
	if (cmd->args[2] == NULL)
	{
		exit_code = exit_code % 256;
		exit_with_code(cmd, shell, (int)exit_code);
	}
}
