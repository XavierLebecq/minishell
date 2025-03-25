/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 14:25:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/25 01:48:28 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_colon(t_command *cmd, t_shell *shell)
{
	(void)cmd;
	(void)shell;
}

void	ft_exclamation(t_command *cmd, t_shell *shell)
{
	shell->exit_status = 1;
	cmd->exit_status = 1;
}

static void	fork_and_run_builtin(void (*func)(t_command *, t_shell *),
								t_command *cmd,
								t_shell *shell)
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
		if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
			exit(1);
		if (cmd->output_file
			&& handle_output_file(cmd->output_file, cmd->append_mode) < 0)
			exit(1);
		func(cmd, shell);
		free_env_list(&shell->env_list);
		free_command_list(cmd);
		exit(cmd->exit_status);
	}
	waitpid(pid, &status, 0);
	cmd->exit_status = WEXITSTATUS(status);
}

t_builtin	*get_builtins(void)
{
	static t_builtin	builtins[] = {
	{"pwd", &ft_pwd},
	{"exit", &ft_exit},
	{"echo", &ft_echo},
	{"unset", &ft_unset},
	{"env", &ft_env},
	{"cd", &ft_cd},
	{"export", &ft_export},
	{":", &ft_colon},
	{"!", &ft_exclamation},
	{NULL, NULL}
	};

	return (builtins);
}

int	try_execute_builtin_with_pipeline(t_command *cmd, t_shell *shell, int is_last)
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
		{
			if (ft_strcmp(builtins[i].name, "exit"))
			{
				if (is_last)
						ft_exit(cmd, shell);
				else
					cmd->exit_status = 0;
				return (1);
			}
			if (!ft_strcmp(builtins[i].name, "echo")
				|| !ft_strcmp(builtins[i].name, "pwd")
				|| !ft_strcmp(builtins[i].name, "env"))
				fork_and_run_builtin(builtins[i].func, cmd, shell);
			else
				builtins[i].func(cmd, shell);
			return (1);
		}
		i++;
	}
	return (0);
}

int	try_execute_builtin(t_command *cmd, t_shell *shell)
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
				fork_and_run_builtin(builtins[i].func, cmd, shell);
			else
				builtins[i].func(cmd, shell);
			return (1);
		}
		i++;
	}
	return (0);
}
