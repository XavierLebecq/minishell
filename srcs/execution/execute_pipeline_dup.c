/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline_dup.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 06:43:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/11 03:57:40 by xlebecq          ###   ########.fr       */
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

int	redirects_and_heredoc(t_command *cmd, t_redir *fd)
{
	if (cmd->heredoc_delim && handle_heredoc(cmd->heredoc_delim, fd, cmd) < 0)
		return (-1);
	if (cmd->input_file && handle_input_file(cmd->input_file, fd) < 0)
		return (-1);
	if (cmd->output_file
		&& handle_output_file(cmd->output_file, cmd->append_mode, fd) < 0)
		return (-1);
	return (0);
}

void	child_procedure(t_command *cmd, t_shell *shell, t_command *cmd_list)
{
	int	status;

	status = cmd->exit_status;
	close_all_fd();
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

static int	setup_redirections(t_command *cmd, t_redir *redir)
{
	redir->stdin = -1;
	redir->stdout = -1;
	if (redirects_and_heredoc(cmd, redir) < 0)
	{
		if (redir->stdin != -1)
			close(redir->stdin);
		if (redir->stdout != -1)
			close(redir->stdout);
		return (-1);
	}
	return (0);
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
	handle_dup_pipes(pipes_s->pipes, pipes_s->nb_pipes, pipes_s->index);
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
		if (setup_redirections(current, &redir) < 0)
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
