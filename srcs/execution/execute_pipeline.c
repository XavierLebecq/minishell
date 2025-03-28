/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/28 04:53:00 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_dup_pipes(int **pipes, int nb_pipes, int i)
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

static int	redirects_and_heredoc(t_command *cmd)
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

static void	child_procedure(t_command *cmd, t_shell *shell, int is_last)
{
	if (redirects_and_heredoc(cmd) < 0)
		exit(1);
	close_all_fd();
	if (!try_execute_builtin_with_pipeline(cmd, shell, is_last))
		execute_child_process(cmd, shell->env_list);
	if (shell->last_input)
	{
		free(shell->last_input);
		shell->last_input = NULL;
	}
	free_env_list(&shell->env_list);
	free_command_list(cmd);
	exit(cmd->exit_status);
}

int	init_pipes_and_fork(t_command *cmd_list,
							int **pipes,
							int nb_pipes,
							t_shell *shell)
{
	t_command	*current;
	pid_t		pid;
	int			i;

	current = cmd_list;
	i = 0;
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
			handle_dup_pipes(pipes, nb_pipes, i);
			child_procedure(current, shell, (i == nb_pipes));
		}
		current = current->next;
		i++;
	}
	return (0);
}

static int	handle_single_command(t_command *cmd_list, t_shell *shell)
{
	execute_command(cmd_list, shell);
	return (0);
}

static int	handle_multi_command(t_command *cmd_list, t_shell *shell,
	int nb_cmds)
{
	int	nb_pipes;
	int	**pipes;
	int	ret;

	nb_pipes = nb_cmds - 1;
	ret = init_pipes(nb_pipes, &pipes);
	if (ret == -1)
	{
		free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	ret = init_pipes_and_fork(cmd_list, pipes, nb_pipes, shell);
	if (ret == -1)
	{
		close_all_pipes(pipes, nb_pipes);
		free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	close_all_pipes(pipes, nb_pipes);
	wait_all_children(nb_cmds);
	free_pipes_array(pipes, nb_pipes);
	return (0);
}

int	execute_pipeline(t_command *cmd_list, t_shell *shell)
{
	int	nb_cmds;

	nb_cmds = get_command_count(cmd_list);
	if (nb_cmds <= 1)
		return (handle_single_command(cmd_list, shell));
	return (handle_multi_command(cmd_list, shell, nb_cmds));
}
