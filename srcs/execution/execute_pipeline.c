/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/19 14:17:15 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_child(t_command *cmd, int **pipes, int i, int nb_pipes, t_env *env_list)
{
	if (i > 0 && dup2(pipes[i - 1][0], STDIN_FILENO) < 0)
		perror("dup2");
	if (i < nb_pipes && dup2(pipes[i][1], STDOUT_FILENO) < 0)
		perror("dup2");
	close_all_pipes(pipes, nb_pipes);
	if (cmd->input_file && handle_input_file(cmd->input_file) == -1)
		exit(EXIT_FAILURE);
	if (cmd->output_file && handle_output_file(cmd->output_file) == -1)
		exit(EXIT_FAILURE);
	if (!try_execute_builtin(cmd))
		execute_child_process(cmd, env_list);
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

int	init_pipes_and_fork(t_command *cmd_list, int **pipes, int nb_pipes, t_env *env_list)
{
	t_command	*current;
	pid_t		pid;
	int			i;

	i = 0;
	current = cmd_list;
	while (current)
	{
		pid = fork();
		if (pid < 0)
			return (close_all_pipes_and_free(pipes, nb_pipes));
		if (pid == 0)
			exec_child(current, pipes, i, nb_pipes, env_list);
		close_unused_pipes(pipes, nb_pipes, i);
		current = current->next;
		i++;
	}
	return (0);
}

int	execute_pipeline(t_command *cmd_list, t_env *env_list)
{
	int	nb_cmds;
	int	nb_pipes;
	int	**pipes;

	(void)env_list;
	nb_cmds = get_command_count(cmd_list);
	nb_pipes = nb_cmds - 1;
	pipes = malloc(sizeof(int *) * nb_pipes);
	if (!pipes || create_pipes(pipes, nb_pipes) == -1)
		return (-1);
	if (init_pipes_and_fork(cmd_list, pipes, nb_pipes, env_list) == -1)
		return (-1);
	close_all_pipes(pipes, nb_pipes);
	wait_all_children(nb_cmds);
	free_pipes_array(pipes, nb_pipes);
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
