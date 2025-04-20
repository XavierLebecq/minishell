/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline_dup.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 06:43:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/19 23:23:09 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_dup_pipes(int **pipes, int nb_pipes, int i)
{
	if (i > 0)
	{
		if (dup2(pipes[i - 1][0], STDIN_FILENO) < 0)
			perror("dup2 in");
	}
	if (i < nb_pipes)
	{
		if (dup2(pipes[i][1], STDOUT_FILENO) < 0)
			perror("dup2 out");
	}
	close_all_pipes(pipes, nb_pipes);
	free_pipes_array(pipes, nb_pipes);
}

int	redirects_and_heredoc(t_command *cmd)
{
	if (cmd->heredoc_delim && handle_heredoc(cmd->heredoc_delim) < 0)
		return (-1);
	if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
		return (-1);
	if (cmd->output_file
		&& handle_output_file(cmd->output_file, cmd->append_mode) < 0)
		return (-1);
	return (0);
}

void	child_procedure(t_command *cmd, t_shell *shell, t_command *cmd_list,
			char *input)
{
	int	status;

	status = cmd->exit_status;
	if (redirects_and_heredoc(cmd) < 0)
		exit(1);
	close_all_fd();
	if (!try_execute_builtin(cmd, shell))
		execute_child_process(cmd, shell->env_list, input);
	if (shell->last_input)
	{
		free(shell->last_input);
		shell->last_input = NULL;
	}
	free_env_list(&shell->env_list);
	free_command_list(cmd_list);
	exit(status);
}

int	init_pipes_and_fork(t_command *cmd_list, int **pipes, int nb_pipes,
	t_shell *shell, char *input, pid_t *last_pid)
{
	t_command	*current;
	pid_t		pid;
	int			i;

	current = cmd_list;
	i = 0;
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	while (current)
	{
		pid = fork();
		if (pid < 0)
		{
			perror("fork");
			return (close_all_pipes_and_free(pipes, nb_pipes));
		}
		if (pid == 0)
		{	
			signal(SIGINT, SIG_DFL);
			signal(SIGQUIT, SIG_DFL);
			handle_dup_pipes(pipes, nb_pipes, i);
			child_procedure(current, shell, cmd_list, input);
		}
		*last_pid = pid;
		current = current->next;
		i++;
	}
	return (0);
}
