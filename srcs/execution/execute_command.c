/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/29 18:25:14 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_redirections(t_command *cmd)
{
	int	ret;

	ret = 0;
	if (cmd->heredoc_delim)
	{
		ret = handle_heredoc(cmd->heredoc_delim);
		if (ret < 0)
			return (-1);
	}
	if (cmd->input_file)
	{
		ret = handle_input_file(cmd->input_file);
		if (ret < 0)
			return (-1);
	}
	if (cmd->output_file)
	{
		ret = handle_output_file(cmd->output_file, cmd->append_mode);
		if (ret < 0)
			return (-1);
	}
	return (0);
}

static void	cleanup_and_exit(t_shell *shell, t_command *cmd, int exit_code)
{
	if (shell->env_list)
		free_env_list(&shell->env_list);
	if (cmd)
		free_command_list(cmd);
	exit(exit_code);
}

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

	if (try_execute_builtin(cmd, shell, cmd))
		return (cmd->exit_status);
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		cmd->exit_status = 1;
		return (-1);
	}
	if (pid == 0)
		exec_in_child(cmd, shell);
	waitpid(pid, &status, 0);
	cmd->exit_status = WEXITSTATUS(status);
	return (cmd->exit_status);
}

int	wait_for_child(pid_t pid)
{
	int	status;

	status = 0;
	if (waitpid(pid, &status, 0) == -1)
	{
		perror("waitpid");
		return (-1);
	}
	return (status);
}
