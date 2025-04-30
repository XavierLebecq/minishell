/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_execution_pipeline.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 19:10:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/30 01:38:31 by xlebecq          ###   ########.fr       */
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

void	wait_all_children(int nb_cmds, t_command *cmd_list, t_shell *shell,
	pid_t last_pid)
{
	int		i;
	int		status;
	pid_t	pid;
	int		sig;
	bool	sigint_occurred;

	sigint_occurred = false;
	(void)shell;
	i = 0;
	status = 0;
	while (i < nb_cmds)
	{
		pid = wait(&status);
		if (WIFSIGNALED(status))
		{
			sig = WTERMSIG(status);
			if (sig == SIGINT)
				sigint_occurred = true;
			if (pid == last_pid)
				cmd_list->exit_status = 128 + sig;
			if (sig == SIGQUIT && pid == last_pid)
			{
				ft_putstr_fd("^\\Quit", STDERR_FILENO);
				if (WCOREDUMP(status))
					ft_putstr_fd(" (core dumped)", STDERR_FILENO);
				ft_putchar_fd('\n', STDERR_FILENO);
			}
		}
		else if (WIFEXITED(status) && pid == last_pid)
			cmd_list->exit_status = WEXITSTATUS(status);
		i++;
	}
	if (sigint_occurred)
		ft_putchar_fd('\n', STDERR_FILENO);
	setup_signals();
}
