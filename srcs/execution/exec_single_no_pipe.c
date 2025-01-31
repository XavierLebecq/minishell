/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_single_no_pipe.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 19:27:36 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/31 19:28:46 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"

static int	handle_input_output(t_command *cmd)
{
	if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
		return (1);
	if (cmd->output_file && handle_output_file(cmd->output_file) < 0)
		return (1);
	return (0);
}

void	exec_single_no_pipe(t_command *cmd, t_shell *shell)
{
	int	save_stdin;
	int	save_stdout;
	int	builtin;
	int	error;

	save_stdin = dup(STDIN_FILENO);
	save_stdout = dup(STDOUT_FILENO);
	if (!cmd->cmd_name)
		return ;
	error = handle_input_output(cmd);
	if (!error)
	{
		builtin = try_execute_builtin(cmd, shell);
		if (!builtin)
			execute_command(cmd, shell);
	}
	else
		cmd->exit_status = 1;
	dup2(save_stdin, STDIN_FILENO);
	dup2(save_stdout, STDOUT_FILENO);
	close(save_stdin);
	close(save_stdout);
}
