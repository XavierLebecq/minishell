/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/14 02:37:26 by xlebecq          ###   ########.fr       */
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

static void	cleanup_child_and_exit(int exit_code, t_shell *shell)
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

static void	execute_in_child(t_shell *shell, t_redir *redir)
{
	int	status;

	if (shell->commands->heredoc_delim && \
			handle_heredoc(shell->commands->heredoc_delim, redir,
			shell->commands) < 0)
		cleanup_child_and_exit(1, shell);
	if (shell->commands->input_file && handle_input_file \
		(shell->commands->input_file, redir) < 0)
		cleanup_child_and_exit(1, shell);
	if (shell->commands->output_file && \
		handle_output_file(shell->commands->output_file,
			shell->commands->append_mode, redir) < 0)
		cleanup_child_and_exit(1, shell);
	if (redir->stdin != -1)
		dup2(redir->stdin, STDIN_FILENO);
	if (redir->stdout != -1)
		dup2(redir->stdout, STDOUT_FILENO);
	close_all_fd();
	if (!try_execute_builtin(shell->commands, shell))
		execute_child_process(shell->commands, shell->env_list, shell);
	free_env_list(&shell->env_list);
	status = shell->commands->exit_status;
	free_command_list(shell->commands);
	exit(status);
}

static void	handle_child_status(int status, t_command *cmd)
{
	int	sig;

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
}

static bool	is_single_exit(t_command *cmd)
{
	return (cmd->cmd_name && !ft_strcmp(cmd->cmd_name, "exit") && \
				cmd->next == NULL);
}

static bool	is_builtin_simple(t_command *cmd)
{
	return (cmd->cmd_name
		&& is_builtin(cmd->cmd_name)
		&& cmd->pipe == 0
		&& !cmd->input_file
		&& !cmd->output_file
		&& !cmd->heredoc_delim);
}

int	execute_command(t_shell *shell)
{
	pid_t	pid;
	int		status;
	t_redir	redir;

	redir.stdin = -1;
	redir.stdout = -1;
	if (is_single_exit(shell->commands))
		return (ft_exit(shell->commands, shell), shell->commands->exit_status);
	if (is_builtin_simple(shell->commands))
		return (try_execute_builtin(shell->commands, shell),
			shell->commands->exit_status);
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		shell->commands->exit_status = 1;
		return (-1);
	}
	if (pid == 0)
		execute_in_child(shell, &redir);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	waitpid(pid, &status, 0);
	handle_child_status(status, shell->commands);
	return (shell->commands->exit_status);
}
