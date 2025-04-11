/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_execution_pipeline.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 19:10:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/11 23:42:01 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static const char    *ft_strsignal(int sig)
{
    const char    *signals[] = {
        "Unknown signal", "Hangup", "Interrupt", "Quit", "Illegal instruction",
        "Trace/breakpoint trap", "Aborted", "Bus error",
        "Floating point exception", "Killed", "User defined signal 1",
        "Segmentation fault", "User defined signal 2", "Broken pipe",
        "Alarm clock", "Terminated", "Stack fault", "Child exited",
        "Continued", "Stopped (signal)", "Stopped", "Stopped (tty input)",
        "Stopped (tty output)", "Urgent I/O condition",
        "CPU time limit exceeded", "File size limit exceeded",
        "Virtual timer expired", "Profiling timer expired", "Window changed",
        "I/O possible", "Power failure", "Bad system call",
        "Unknown signal 32", "Unknown signal 33",
    };
    const char    *real_time_str = "Real-time signal";

    if (sig >= 1 && sig <= 33)
        return (signals[sig]);
    else if (sig >= 34 && sig <= 64)
        return (real_time_str);
    else
        return (signals[0]);
}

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

void	wait_all_children(int nb_cmds, t_command *cmd_list, t_shell *shell)
{
	int	i;
	int	status;

	(void)shell;
	i = 0;
	status = 0;
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	while (i < nb_cmds && !WIFSIGNALED(status)) 
	{
		wait(&status);
		if (WIFSIGNALED(status))
		{
			int sig = WTERMSIG(status);
			ft_putstr_fd((char *)ft_strsignal(sig), STDERR_FILENO);
			if (WCOREDUMP(status))
				ft_putstr_fd(" (core dumped)", STDERR_FILENO);
			ft_putchar_fd('\n', STDERR_FILENO);
		}
		i++;
	}
	cmd_list->exit_status = 128 + WTERMSIG(status);
	setup_signals();
}


