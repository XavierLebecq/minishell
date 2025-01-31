/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/31 15:47:42 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "minishell.h"

int	execute_command(t_command *cmd, t_shell *shell)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0)
		return (perror("fork"), -1);
	else if (pid == 0)
	{
		if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
			exit(1);
		if (cmd->output_file && handle_output_file(cmd->output_file) < 0)
			exit(1);
		if (try_execute_builtin(cmd, shell))
			exit(cmd->exit_status);
		execute_child_process(cmd, shell->env_list);
		exit(cmd->exit_status);
	}
	else
	{
		waitpid(pid, &status, 0);
		cmd->exit_status = WEXITSTATUS(status);
	}
	return (cmd->exit_status);
}
