/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline_dup.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 06:43:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/28 16:28:54 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	child_procedure(t_command *cmd, t_shell *shell, t_command *cmd_list)
{
	int	status;

	status = cmd->exit_status;
	if (!try_execute_builtin(cmd, shell))
		execute_child_process(cmd, shell->env_list, shell);
	if (shell->input)
	{
		free(shell->input);
		shell->input = NULL;
	}
	free_env_list(&shell->env_list);
	free_command_list(cmd_list);
	exit(status);
}

static void	run_child_process(t_command *cmd, t_shell *shell, t_redir *redir, \
								t_pipe *pipes_s)
{
	if (redir->stdin != -1)
		dup2(redir->stdin, STDIN_FILENO);
	if (redir->stdout != -1)
		dup2(redir->stdout, STDOUT_FILENO);
	if (redir->stdin != -1)
		close(redir->stdin);
	if (redir->stdout != -1)
		close(redir->stdout);
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	handle_dup_pipes(pipes_s->pipes, pipes_s->nb_pipes, pipes_s->index, cmd);
	child_procedure(cmd, shell, shell->commands);
}

static int	fork_all_children(t_shell *shell, t_pipe *pipe_s, pid_t *last_pid)
{
	t_command	*current;
	t_redir		redir;
	pid_t		pid;

	current = shell->commands;
	while (current)
	{
		if (setup_redirections(current, &redir, shell) < 0)
		{
			current = current->next;
			continue ;
		}
		pid = fork();
		if (pid < 0)
		{
			perror("fork");
			return (close_all_pipes_and_free(pipe_s->pipes, pipe_s->nb_pipes));
		}
		if (pid == 0)
			run_child_process(current, shell, &redir, pipe_s);
		if (redir.stdin != -1)
			close(redir.stdin);
		if (redir.stdout != -1)
			close(redir.stdout);
		*last_pid = pid;
		current = current->next;
		pipe_s->index++;
	}
	return (0);
}

int	init_pipes_and_fork(int **pipes, int nb_pipes,
	t_shell *shell, pid_t *last_pid)
{
	t_pipe		pipe_s;

	pipe_s.index = 0;
	pipe_s.pipes = pipes;
	pipe_s.nb_pipes = nb_pipes;
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	return (fork_all_children(shell, &pipe_s, last_pid));
}
