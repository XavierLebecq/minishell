/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/01 18:17:06 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exec_in_child(t_command *cmd, t_shell *shell)
{
	int	ret;

	ret = handle_redirections(cmd);
	if (ret < 0)
		cleanup_and_exit(shell, cmd, 1);
	close_all_fd();
	execute_child_process(cmd, shell->env_list);
}

int	execute_command(t_command *cmd, t_shell *shell)
{
	pid_t	pid;
	int		status;

	if (cmd->cmd_name && !ft_strcmp(cmd->cmd_name, "exit") && cmd->pipe == 0)
	{
		ft_exit(cmd, shell);
		return (cmd->exit_status);
	}
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		cmd->exit_status = 1;
		return (-1);
	}
	if (pid == 0)
	{
		if (cmd->heredoc_delim && handle_heredoc(cmd->heredoc_delim) < 0)
			cleanup_child_and_exit(1);
		if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
			cleanup_child_and_exit(1);
		if (cmd->output_file && handle_output_file(cmd->output_file,
			cmd->append_mode) < 0)
			cleanup_child_and_exit(1);
		close_all_fd();
		if (!try_execute_builtin_with_pipeline(cmd, shell, 1))
			execute_child_process(cmd, shell->env_list);
		free_env_list(&shell->env_list);
		status = cmd->exit_status;
		free_command_list(cmd);
		exit(status);
	}
	waitpid(pid, &status, 0);
	cmd->exit_status = WEXITSTATUS(status);
	return (cmd->exit_status);
}
