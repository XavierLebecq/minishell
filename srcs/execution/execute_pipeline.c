/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 12:10:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/13 21:41:55 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_single_command(t_command *cmd_list, t_shell *shell, char *input)
{
	execute_command(cmd_list, shell, input);
	return (0);
}

static int	handle_multi_command(t_command *cmd_list, t_shell *shell,
	int nb_cmds, char *input)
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
	ret = init_pipes_and_fork(cmd_list, pipes, nb_pipes, shell, input);
	if (ret == -1)
	{
		close_all_pipes(pipes, nb_pipes);
		free_pipes_array(pipes, nb_pipes);
		return (-1);
	}
	close_all_pipes(pipes, nb_pipes);
	wait_all_children(nb_cmds, cmd_list, shell);
	free_pipes_array(pipes, nb_pipes);
//	printf("%s %d\n", __PRETTY_FUNCTION__, shell->exit_status);
	return (0);
}

int	execute_pipeline(t_command *cmd_list, t_shell *shell, char *input)
{
	int	nb_cmds;

	nb_cmds = get_command_count(cmd_list);
	if (nb_cmds <= 1)
		return (handle_single_command(cmd_list, shell, input));
	return (handle_multi_command(cmd_list, shell, nb_cmds, input));
}
