/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:40 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 15:46:08 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_valid_number(const char *str)
{
	int	i;

	i = 0;
	if (!str[i])
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (!ft_isdigit((unsigned char)str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	is_out_of_range(const char *str)
{
	int	len;

	len = ft_strlen(str);
	if (str[0] == '+' || str[0] == '-')
		len--;
	if (len > 19)
		return (1);
	return (0);
}

static void	print_numeric_error(t_command *cmd)
{
	ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
	ft_putstr_fd(cmd->args[1], STDERR_FILENO);
	ft_putendl_fd(": numeric argument required", STDERR_FILENO);
	exit(2);
}

void	ft_exit(t_command *cmd, t_shell *shell)
{
	long long	exit_code;

	free_env_list(&shell->env_list);
	(void)shell;
	if (!cmd->args)
	{
		ft_putstr_fd("exit\n", STDERR_FILENO);
		exit(1);
	}
	ft_putstr_fd("exit\n", STDOUT_FILENO);
	if (!cmd->args[1])
		exit(0);
	if (!is_valid_number(cmd->args[1]) || is_out_of_range(cmd->args[1]))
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
