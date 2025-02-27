/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/02/27 16:12:38 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "minishell.h"

static int	handle_in_out(t_command *cmd)
{
	if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
	{
		cmd->exit_status = 1;
		return (1);
	}
	if (cmd->output_file && handle_output_file(cmd->output_file) < 0)
	{
		cmd->exit_status = 1;
		return (1);
	}
	return (0);
}

int	execute_command(t_command *cmd, t_shell *shell)
{
	pid_t	pid;
	int		status;

	if (handle_in_out(cmd))
		return (cmd->exit_status = 1, 1);
	if (try_execute_builtin(cmd, shell))
		return (cmd->exit_status);
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		return (cmd->exit_status = 1, -1);
	}
	else if (pid == 0)
	{
		execute_child_process(cmd, shell->env_list);
		exit(cmd->exit_status);
	}
	waitpid(pid, &status, 0);
	cmd->exit_status = WEXITSTATUS(status);
	return (cmd->exit_status);
}
