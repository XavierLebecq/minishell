/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_execution_pipeline.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 19:10:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 22:09:52 by xlebecq          ###   ########.fr       */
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

static void	handle_status(t_waitinfo *winfo, pid_t last_pid, t_shell *shell)
{
	int	sig;

	if (WIFSIGNALED(winfo->status))
	{
		sig = WTERMSIG(winfo->status);
		if (sig == SIGINT)
			winfo->sigint_occurred = true;
		if (winfo->pid == last_pid)
			shell->commands->exit_status = 128 + sig;
		if (sig == SIGQUIT && winfo->pid == last_pid)
		{
			ft_putstr_fd("^\\Quit", STDERR_FILENO);
			if (WCOREDUMP(winfo->status))
				ft_putstr_fd(" (core dumped)", STDERR_FILENO);
			ft_putchar_fd('\n', STDERR_FILENO);
		}
	}
	else if (WIFEXITED(winfo->status) && winfo->pid == last_pid)
		shell->commands->exit_status = WEXITSTATUS(winfo->status);
}

void	wait_all_children(int nb_cmds, t_shell *shell, pid_t last_pid)
{
	t_waitinfo	winfo;
	int			i;

	ft_bzero(&winfo, sizeof(t_waitinfo));
	i = 0;
	while (i < nb_cmds)
	{
		winfo.pid = wait(&winfo.status);
		handle_status(&winfo, last_pid, shell);
		i++;
	}
	if (winfo.sigint_occurred)
		ft_putchar_fd('\n', STDERR_FILENO);
	setup_signals();
}
