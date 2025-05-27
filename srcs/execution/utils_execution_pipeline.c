/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_execution_pipeline.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 19:10:54 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/27 17:03:40 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *name)
{
	t_builtin	*builtins;
	int			i;

	if (!name)
		return (0);
	builtins = get_builtins();
	i = 0;
	while (builtins[i].name)
	{
		if (ft_strcmp(name, builtins[i].name) == 0)
			return (1);
		i++;
	}
	return (0);
}

void	cleanup_child_close_fd_exit(int exit_code, t_shell *shell)
{
	if (shell->env_list)
		free_env_list(&shell->env_list);
	if (shell->commands)
		free_command_list(shell->commands);
	if (shell->input)
	{
		free(shell->input);
		shell->input = NULL;
	}
	close_all_fd();
	exit(exit_code);
}

void	cleanup_child_exit(int exit_code, t_shell *shell)
{
	if (shell->env_list)
		free_env_list(&shell->env_list);
	if (shell->commands)
		free_command_list(shell->commands);
	if (shell->input)
	{
		free(shell->input);
		shell->input = NULL;
	}
	exit(exit_code);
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

static void	handle_signal_status(int status, pid_t pid, t_command *cmd, \
				t_wait_flags *flags)
{
	int	sig;

	sig = WTERMSIG(status);
	if (sig == SIGINT)
		*(flags->sigint_occurred) = true;
	if (pid == flags->last_pid)
	{
		cmd->exit_status = 128 + sig;
		if (sig == SIGQUIT)
		{
			ft_putstr_fd("Quit", STDERR_FILENO);
			if (WCOREDUMP(status))
				ft_putstr_fd(" (core dumped)", STDERR_FILENO);
			ft_putchar_fd('\n', STDERR_FILENO);
		}
	}
}

void	wait_all_children(int nb_cmds, t_command *cmd_list, pid_t last_pid)
{
	int				i;
	int				status;
	pid_t			pid;
	bool			sigint_occurred;
	t_wait_flags	flags;

	i = 0;
	status = 0;
	sigint_occurred = false;
	flags.last_pid = last_pid;
	flags.sigint_occurred = &sigint_occurred;
	while (i < nb_cmds)
	{
		pid = wait(&status);
		if (WIFSIGNALED(status))
			handle_signal_status(status, pid, cmd_list, &flags);
		else if (WIFEXITED(status) && pid == last_pid)
			cmd_list->exit_status = WEXITSTATUS(status);
		i++;
	}
	if (sigint_occurred)
		ft_putchar_fd('\n', STDERR_FILENO);
	setup_signals();
}
