/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 19:18:16 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "minishell.h"

static void	exec_child(t_command *cmd, t_pipe_info *pipe_info, t_shell *shell)
{
	if (pipe_info->current_index > 0
		&& dup2(pipe_info->pipes[pipe_info->current_index -1][0],
		STDIN_FILENO) < 0)
		perror("dup2");
	if (pipe_info->current_index < pipe_info->total_pipes
		&& dup2(pipe_info->pipes[pipe_info->current_index][1],
		STDOUT_FILENO) < 0)
		perror("dup2");
	close_all_pipes(pipe_info->pipes, pipe_info->total_pipes);
	if (cmd->input_file && handle_input_file(cmd->input_file) == -1)
		exit(EXIT_FAILURE);
	if (cmd->output_file && handle_output_file(cmd->output_file) == -1)
		exit(EXIT_FAILURE);
	if (!try_execute_builtin(cmd, shell))
		execute_child_process(cmd, shell->env_list);
	exit(EXIT_SUCCESS);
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
	t_pipe_info	pipe_info;

	i = 0;
	current = cmd_list;
	while (current)
	{
		pid = fork();
		if (pid < 0)
			return (close_all_pipes_and_free(pipes, nb_pipes));
		if (pid == 0)
		{
			pipe_info.pipes = pipes;
			pipe_info.current_index = i;
			pipe_info.total_pipes = nb_pipes;
			exec_child(current, &pipe_info, shell);
		}
		close_unused_pipes(pipes, nb_pipes, i);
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
