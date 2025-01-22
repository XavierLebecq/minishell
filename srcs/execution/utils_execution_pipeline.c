/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_execution_pipeline.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 19:10:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/20 19:21:17 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	init_pipes(int nb_pipes, int ***pipes)
{
	*pipes = malloc(sizeof(int *) * nb_pipes);
	if (!*pipes || (nb_pipes > 0 && create_pipes(*pipes, nb_pipes) == 1))
		return (-1);
	return (0);
}

int	handle_pipeline_exexcution(t_command *cmd_list, int **pipes, int nb_pipes, \
t_env *env_list)
{
	if (init_pipes_and_fork(cmd_list, pipes, nb_pipes, env_list) == -1)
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

int	execute_pipeline(t_command *cmd_list, t_env *env_list)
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
		cleanup_pipes(pipes, nb_pipes, nb_cmds);
	else
		execute_command(cmd_list, env_list);
	return (0);
}
