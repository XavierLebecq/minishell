/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_exec.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 03:34:20 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/29 18:21:55 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	child_run_builtin(void (*func)(t_command *, t_shell *),
	t_command *cmd, t_shell *shell, t_command *cmd_list)
{
	int	exit_code;

	func(cmd, shell);
	if (shell->last_input)
	{
		free(shell->last_input);
		shell->last_input = 0;
	}
	free_env_list(&shell->env_list);
	exit_code = cmd->exit_status;
	free_command_list(cmd_list);
	exit(exit_code);
}

static void	fork_and_run_builtin(void (*func)(t_command *, t_shell *), t_command *cmd, t_shell *shell, t_command *cmd_list)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		perror("fork builtin");
		cmd->exit_status = 1;
		return ;
	}
	if (pid == 0)
	{
		handle_child_redirects(cmd);
		close_all_fd();
		child_run_builtin(func, cmd, shell, cmd_list);
	}
	waitpid(pid, &status, 0);
	cmd->exit_status = WEXITSTATUS(status);
}

static int	handle_found_builtin_pipeline(t_builtin built, t_command *cmd,
	t_shell *shell, int is_last, t_command *cmd_list)
{
	if (ft_strcmp(built.name, "exit") == 0)
	{
		if (is_last)
			ft_exit(cmd, shell);
		else
			cmd->exit_status = 0;
		return (1);
	}
	if (!ft_strcmp(built.name, "echo")
		|| !ft_strcmp(built.name, "pwd")
		|| !ft_strcmp(built.name, "env"))
	{
		fork_and_run_builtin(built.func, cmd, shell, cmd_list);
	}
	else
		built.func(cmd, shell);
	return (1);
}

int	try_execute_builtin_with_pipeline(t_command *cmd, t_shell *shell,
	int is_last, t_command *cmd_list)
{
	t_builtin	*builtins;
	int			i;

	if (!cmd->cmd_name)
		return (0);
	builtins = get_builtins();
	i = 0;
	while (builtins[i].name)
	{
		if (ft_strcmp(cmd->cmd_name, builtins[i].name) == 0)
			return (handle_found_builtin_pipeline(builtins[i],
					cmd, shell, is_last, cmd_list));
		i++;
	}
	return (0);
}

int	try_execute_builtin(t_command *cmd, t_shell *shell, t_command *cmd_list)
{
	int			i;
	t_builtin	*builtins;

	if (!cmd->cmd_name)
		return (0);
	builtins = get_builtins();
	i = 0;
	while (builtins[i].name)
	{
		if (ft_strcmp(cmd->cmd_name, builtins[i].name) == 0)
		{
			if (!ft_strcmp(builtins[i].name, "echo")
				|| !ft_strcmp(builtins[i].name, "pwd")
				|| !ft_strcmp(builtins[i].name, "env"))
			{
				handle_child_redirects(cmd);
				fork_and_run_builtin(builtins[i].func, cmd, shell, cmd_list);
			}
			else
				builtins[i].func(cmd, shell);
			return (1);
		}
		i++;
	}
	return (0);
}
