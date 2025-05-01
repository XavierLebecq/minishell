/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 05:15:57 by xlebecq          ###   ########.fr       */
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

static void	cleanup_child_and_exit(int exit_code)
{
	close_all_fd();
	exit(exit_code);
}

int	execute_command(t_command *cmd, t_shell *shell, char *input)
{
	pid_t	pid;
	int		status;
	int		sig;
	t_redir	redir;

	redir.stdin = -1;
	redir.stdout = -1;
	if (cmd->cmd_name && !ft_strcmp(cmd->cmd_name, "exit") && cmd->next == NULL)
	{
		ft_exit(cmd, shell);
		return (cmd->exit_status);
	}
	if (cmd->cmd_name
		&& is_builtin(cmd->cmd_name)
		&& cmd->pipe == 0
		&& !cmd->input_file
		&& !cmd->output_file
		&& !cmd->heredoc_delim)
	{
		try_execute_builtin(cmd, shell);
		return (cmd->exit_status);
	}
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		cmd->exit_status = 1;
		return (-1);
	}
	if (pid == 0)
	{
		if (cmd->heredoc_delim && \
				handle_heredoc(cmd->heredoc_delim, &redir, cmd) < 0)
			cleanup_child_and_exit(1);
		if (cmd->input_file && handle_input_file(cmd->input_file, &redir) < 0)
			cleanup_child_and_exit(1);
		if (cmd->output_file && handle_output_file(cmd->output_file,
				cmd->append_mode, &redir) < 0)
			cleanup_child_and_exit(1);
		if (redir.stdin != -1)
			dup2(redir.stdin, STDIN_FILENO);
		if (redir.stdout != -1)
			dup2(redir.stdout, STDOUT_FILENO);
		close_all_fd();
		if (!try_execute_builtin(cmd, shell))
			execute_child_process(cmd, shell->env_list, input);
		free_env_list(&shell->env_list);
		status = cmd->exit_status;
		free_command_list(cmd);
		exit(status);
	}
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		cmd->exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		cmd->exit_status = 128 + sig;
		if (sig == SIGQUIT)
		{
			ft_putstr_fd("^\\Quit", STDERR_FILENO);
			if (WCOREDUMP(status))
				ft_putstr_fd(" (core dumped)", STDERR_FILENO);
			ft_putchar_fd('\n', STDERR_FILENO);
		}
		else
			ft_putchar_fd('\n', STDERR_FILENO);
	}
	setup_signals();
	return (cmd->exit_status);
}
