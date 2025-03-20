/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/20 06:32:15 by xlebecq          ###   ########.fr       */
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

int	create_pipes(int **pipes, int nb_pipes)
{
	int	i;

	i = 0;
	while (i < nb_pipes)
	{
		pipes[i] = malloc(sizeof(int) * 2);
		if (!pipes[i] || pipe(pipes[i]) == -1)
		{
			perror("pipe");
			while (--i >= 0)
				free(pipes[i]);
			free(pipes);
			return (-1);
		}
		i++;
	}
	return (0);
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

void	wait_all_children(int nb_cmds)
{
	int	i;

	i = 0;
	while (i < nb_cmds)
	{
		waitpid(-1, NULL, 0);
		i++;
	}
}
