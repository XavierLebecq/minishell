/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 21:36:31 by xlebecq          ###   ########.fr       */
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
	t_pipe_data	p;
	int			ret;

	p.last_pid = 1;
	p.nb_pipes = nb_cmds - 1;
	ret = init_pipes(p.nb_pipes, &p.pipes);
	if (ret == -1)
	{
		free_pipes_array(p.pipes, p.nb_pipes);
		return (-1);
	}
	ret = init_pipes_and_fork(&p, shell);
	if (ret == -1)
	{
		close_all_pipes(p.pipes, p.nb_pipes);
		free_pipes_array(p.pipes, p.nb_pipes);
		return (-1);
	}
	close_all_pipes(p.pipes, p.nb_pipes);
	wait_all_children(nb_cmds, shell, p.last_pid);
	free_pipes_array(p.pipes, p.nb_pipes);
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
