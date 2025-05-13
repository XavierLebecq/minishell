/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/13 02:15:15 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_single_command(t_shell *shell)
{
	execute_command(shell);
	return (0);
}

static int	handle_multi_command(t_shell *shell, int nb_cmds)
{
	int		nb_pipes;
	int		**pipes;
	int		ret;
	pid_t	last_pid;

	last_pid = 1;
	nb_pipes = nb_cmds - 1;
	ret = init_pipes(nb_pipes, &pipes);
	if (ret == -1)
	{
		free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	ret = init_pipes_and_fork(pipes, nb_pipes, shell, &last_pid);
	if (ret == -1)
	{
		close_all_pipes(pipes, nb_pipes);
		free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	close_all_pipes(pipes, nb_pipes);
	wait_all_children(nb_cmds, shell->commands, shell, last_pid);
	free_pipes_array(pipes, nb_pipes);
	return (0);
}

int	execute_pipeline(t_shell *shell)
{
	int	nb_cmds;

	nb_cmds = get_command_count(shell->commands);
	if (nb_cmds <= 1)
		return (handle_single_command(shell));
	return (handle_multi_command(shell, nb_cmds));
}
