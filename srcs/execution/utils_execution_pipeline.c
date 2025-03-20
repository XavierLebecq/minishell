/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_execution_pipeline.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 19:10:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/20 06:46:55 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	init_pipes(int nb_pipes, int ***pipes)
{
	int	i;

	*pipes = malloc(sizeof(int *) * nb_pipes);
	if (!*pipes)
		return (-1);
	i = 0;
	while (i < nb_pipes)
	{
		(*pipes)[i] = malloc(sizeof(int) * 2);
		if (!(*pipes)[i])
			return (close_all_pipes_and_free(*pipes, i));
		if (pipe((*pipes)[i]) == -1)
			return (close_all_pipes_and_free(*pipes, i));
		i++;
	}
	return (0);
}

int	handle_pipeline_execution(t_command *cmd_list, int **pipes, int nb_pipes, \
t_shell *shell)
{
	if (init_pipes_and_fork(cmd_list, pipes, nb_pipes, shell) == -1)
	{
		if (pipes)
			free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	return (0);
}

void	cleanup_pipes(int **pipes, int nb_pipes, int nb_cmds)
{
	close_all_pipes(pipes, nb_pipes);
	wait_all_children(nb_cmds);
	free_pipes_array(pipes, nb_pipes);
}

int	execute_pipeline(t_command *cmd_list, t_shell *shell)
{
	int	nb_cmds;
	int	nb_pipes;
	int	**pipes;

	nb_cmds = get_command_count(cmd_list);
	nb_pipes = nb_cmds - 1;
	if (nb_pipes < 0)
		nb_pipes = 0;
	if (init_pipes(nb_pipes, &pipes) == -1)
		return (-1);
	if (nb_pipes > 0)
	{
		if (init_pipes_and_fork(cmd_list, pipes, nb_pipes, shell) == -1)
		{
			free_pipes_array(pipes, nb_pipes);
			return (-1);
		}
		cleanup_pipes(pipes, nb_pipes, nb_cmds);
	}
	else
	{
		execute_command(cmd_list, shell);
		free_pipes_array(pipes, nb_pipes);
	}
	return (0);
}
