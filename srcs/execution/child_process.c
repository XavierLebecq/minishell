/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 10:38:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/13 02:32:58 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>

static int	check_if_directory(char *full_path, char **env_array)
{
	struct stat	st;

	if (stat(full_path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": Is a directory", STDERR_FILENO);
		free(full_path);
		free_str_array(env_array);
		return (1);
	}
	return (0);
}

static void	handle_command_not_found(t_command *cmd, t_env **env_list,
	t_shell *shell)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd->cmd_name, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	free_env_list(env_list);
	free(shell->input);
	free_command_list(cmd);
	exit(127);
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

static void	handle_empty_cmd_name(t_command *cmd, t_env *env_list, \
									t_shell *shell)
{
	t_redir	redir;
	int		exit_code;

	exit_code = 0;
	redir.stdin = -1;
	redir.stdout = -1;
	if (cmd->heredoc_delim && handle_heredoc(cmd->heredoc_delim,
			&redir, cmd) < 0)
		exit_code = 1;
	if (cmd->input_file && handle_input_file(cmd->input_file,
			&redir) < 0)
		exit_code = 1;
	if (cmd->output_file && handle_output_file(cmd->output_file,
			cmd->append_mode, &redir) < 0)
		exit_code = 1;
	if (redir.stdin != -1)
		close(redir.stdin);
	if (redir.stdout != -1)
		close(redir.stdout);
	free_env_list(&env_list);
	free(shell->input);
	free_command_list(cmd);
	exit(exit_code);
}

static void	handle_no_executable_found(t_command *cmd, t_env **env_list, \
				char *cmd_name, t_shell *shell)
{
	char	*path_env;

	path_env = get_env_value(*env_list, "PATH");
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd_name, STDERR_FILENO);
	if ((!path_env || !*path_env) || (cmd_name && \
				ft_strchr(cmd->cmd_name, '/')))
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
	else
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
	free_env_list(env_list);
	free(shell->input);
	free_command_list(shell->commands);
	exit(127);
}

static void	handle_stat_fail(char *path, t_command *cmd, t_env **env_list, \
								char **env_array)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(path, STDERR_FILENO);
	ft_putendl_fd(": No such file or directory", STDERR_FILENO);
	free_str_array(env_array);
	free(path);
	free_env_list(env_list);
	free_command_list(cmd);
	exit(127);
}

static void	handle_no_permission(char *path, t_command *cmd, t_env **env_list, \
									char **env_array)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(path, STDERR_FILENO);
	ft_putendl_fd(": Permission denied", STDERR_FILENO);
	free_str_array(env_array);
	free(path);
	free_env_list(env_list);
	free_command_list(cmd);
	exit(126);
}

void	execute_child_process(t_command *cmd, t_env *env_list, t_shell *shell)
{
	char		**env_array;
	char		*full_path;
	struct stat	st;

	if (!cmd->cmd_name)
		handle_empty_cmd_name(cmd, env_list, shell);
	if (cmd->cmd_name && ft_strcmp(cmd->cmd_name, "..") == 0)
		handle_command_not_found(cmd, &env_list, shell);
	full_path = find_executable(env_list, cmd->cmd_name);
	if (!full_path)
		handle_no_executable_found(cmd, &env_list, cmd->cmd_name, shell);
	env_array = convert_env_list_to_array(env_list);
	if (check_if_directory(full_path, env_array))
	{
		free_env_list(&env_list);
		free_command_list(cmd);
		exit(126);
	}
	if (stat(full_path, &st) < 0)
		handle_stat_fail(full_path, cmd, &env_list, env_array);
	if (access(full_path, X_OK) != 0)
		handle_no_permission(full_path, cmd, &env_list, env_array);
	do_execve(full_path, cmd, env_array, &env_list);
}
