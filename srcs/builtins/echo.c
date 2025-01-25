/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:08:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 19:11:39 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "minishell.h"

static int	has_only_n_flag(const char *arg)
{
	int	i;

	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (0);
	i = 1;
	while (arg[++i])
	{
		if (arg[i] != 'n')
			return (0);
	}
	return (1);
}

static void	print_arg(const char *arg, t_shell *shell)
{
	char	*tmp;

	if (ft_strcmp(arg, "$?") == 0)
	{
		tmp = ft_itoa(shell ->exit_status);
		ft_putstr_fd(tmp, STDOUT_FILENO);
		free(tmp);
	}
	else
		ft_putstr_fd((char *)arg, STDOUT_FILENO);
}

static void	echo_print_args(t_command *cmd, int i, int newline, t_shell *shell)
{
	while (cmd->args[i])
	{
		print_arg(cmd->args[i], shell);
		if (cmd->args[i + 1])
			ft_putstr_fd(" ", STDOUT_FILENO);
		i++;
	}
	if (newline)
		ft_putstr_fd("\n", STDOUT_FILENO);
}

void	ft_echo(t_command *cmd, t_shell *shell)
{
	int		newline;
	int		i;

	newline = 1;
	i = 1;
	while (cmd->args[i] && has_only_n_flag(cmd->args[i]))
	{
		newline = 0;
		i++;
	}
	echo_print_args(cmd, i, newline, shell);
	cmd->exit_status = 0;
}
