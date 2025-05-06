/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 10:38:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/06 07:54:13 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>

static void	free_and_exit(t_shell *shell, char *full_path, char **env_array, \
	int exit_code)
{
	free_str_array(env_array);
	free(full_path);
	free_env_list(&shell->env_list);
	free(shell->input);
	free_command_list(shell->commands);
	exit(exit_code);
}

static void	handle_no_cmd_name(t_shell *shell)
{
	int		exit_code;
	t_redir	redir;

	redir.stdin = -1;
	redir.stdout = -1;
	exit_code = 0;
	if (shell->commands->heredoc_delim && handle_heredoc \
		(shell->commands->heredoc_delim, &redir, shell->commands) < 0)
		exit_code = 1;
	if (shell->commands->input_file && handle_input_file \
		(shell->commands->input_file, &redir) < 0)
		exit_code = 1;
	if (shell->commands->output_file && handle_output_file \
		(shell->commands->output_file, shell->commands->append_mode, &redir) \
		< 0)
		exit_code = 1;
	if (redir.stdin != -1)
		close(redir.stdin);
	if (redir.stdout != -1)
		close(redir.stdout);
	free_env_list(&shell->env_list);
	free(shell->input);
	free_command_list(shell->commands);
	exit(exit_code);
}

static void	handle_command_not_found(t_shell *shell)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(shell->commands->cmd_name, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	free_env_list(&shell->env_list);
	free(shell->input);
	free_command_list(shell->commands);
	exit(127);
}

static void	handle_no_path(t_shell *shell)
{
	char	*path_env;

	path_env = get_env_value(shell->env_list, "PATH");
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(shell->commands->cmd_name, STDERR_FILENO);
	if ((!path_env || !*path_env) || (shell->commands->cmd_name && \
		ft_strchr(shell->commands->cmd_name, '/')))
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
	else
		ft_putstr_fd(": command_not_found\n", STDERR_FILENO);
	free_env_list(&shell->env_list);
	free(shell->input);
	free_command_list(shell->commands);
	exit(127);
}

static void	check_if_directory(t_shell *shell, char *full_path, \
	char **env_array)
{
	struct stat	st;

	if (stat(full_path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": Is a directory", STDERR_FILENO);
		free(full_path);
		free_str_array(env_array);
		free_env_list(&shell->env_list);
		free(shell->input);
		free_command_list(shell->commands);
		exit(126);
	}
}

static void	check_stat_and_access(t_shell *shell, char *full_path, \
	char **env_array)
{
	struct stat	st;

	if (stat(full_path, &st) < 0)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": No such file or directory", STDERR_FILENO);
		free_str_array(env_array);
		free(full_path);
		free_env_list(&shell->env_list);
		free(shell->input);
		free_command_list(shell->commands);
		exit(127);
	}
	else if (access(full_path, X_OK) != 0)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": Permission denied", STDERR_FILENO);
		free_and_exit(shell, full_path, env_array, 126);
	}
}

static void	do_execve(char *full_path, t_command *cmd,
	char **env_array, t_env **env_list)
{
	rl_clear_history();
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	execve(full_path, cmd->args, env_array);
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(full_path, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	perror("");
	free(full_path);
	free_str_array(env_array);
	free_env_list(env_list);
	free_command_list(cmd);
	exit(126);
}

void	execute_child_process(t_shell *shell)
{
	char		**env_array;
	char		*full_path;

	if (!shell->commands->cmd_name)
		handle_no_cmd_name(shell);
	if (!ft_strcmp(shell->commands->cmd_name, ".."))
		handle_command_not_found(shell);
	full_path = find_executable(shell->env_list, shell->commands->cmd_name);
	if (!full_path)
		handle_no_path(shell);
	env_array = convert_env_list_to_array(shell->env_list);
	check_if_directory(shell, full_path, env_array);
	check_stat_and_access(shell, full_path, env_array);
	do_execve(full_path, shell->commands, env_array, &shell->env_list);
}
