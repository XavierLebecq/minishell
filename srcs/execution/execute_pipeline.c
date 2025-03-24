/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 14:08:05 by xlebecq          ###   ########.fr       */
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
}

static void	child_procedure(t_command *cmd, t_shell *shell)
{
	if (cmd->heredoc_delim)
	{
		if (handle_heredoc(cmd->heredoc_delim) < 0)
			exit(1);
	}
	if (cmd->input_file)
	{
		if (handle_input_file(cmd->input_file) < 0)
			exit(1);
	}
	if (cmd->output_file)
	{
		if (handle_output_file(cmd->output_file, cmd->append_mode) < 0)
			exit(1);
	}
	if (!try_execute_builtin(cmd, shell))
		execute_child_process(cmd, shell->env_list);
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
			return (close_all_pipes_and_free(pipes, nb_pipes));
		}
		if (pid == 0)
		{
			handle_dup_pipes(pipes, nb_pipes, i);
			child_procedure(current, shell);
		}
		current = current->next;
		i++;
	}
	return (0);
}

static int	do_no_pipe(t_command *cmd_list, t_shell *shell, int **pipes,
	int nb_pipes)
{
	execute_command(cmd_list, shell);
	free_pipes_array(pipes, nb_pipes);
	return (0);
}

int	execute_pipeline(t_command *cmd_list, t_shell *shell)
{
	int	nb_cmds;
	int	nb_pipes;
	int	**pipes;
	int	ret;

	nb_cmds = get_command_count(cmd_list);
	if (nb_cmds > 0)
		nb_pipes = nb_cmds - 1;
	else
		nb_pipes = 0;
	ret = init_pipes(nb_pipes, &pipes);
	if (ret == -1)
		return (-1);
	if (nb_pipes == 0)
		return (do_no_pipe(cmd_list, shell, pipes, nb_pipes));
	ret = init_pipes_and_fork(cmd_list, pipes, nb_pipes, shell);
	if (ret == -1)
	{
		free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	close_all_pipes(pipes, nb_pipes);
	wait_all_children(nb_cmds);
	free_pipes_array(pipes, nb_pipes);
	return (0);
}
