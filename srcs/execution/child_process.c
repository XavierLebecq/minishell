/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 10:38:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/05 23:24:25 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

static void	handle_command_not_found(t_command *cmd, t_env **env_list)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd->cmd_name, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	free_env_list(env_list);
	free_command_list(cmd);
	exit(127);
}

static void	do_execve(char *full_path, t_command *cmd,
	char **env_array, t_env **env_list)
{
	rl_clear_history();
	execve(full_path, cmd->args, env_array);
	ft_putstr_fd("execve: ", STDERR_FILENO);
	ft_putstr_fd(full_path, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	perror("");
	free(full_path);
	free_str_array(env_array);
	free_env_list(env_list);
	free_command_list(cmd);
	exit(126);
}

void	execute_child_process(t_command *cmd, t_env *env_list)
{
	char	**env_array;
	char	*full_path;

	if (ft_strcmp(cmd->cmd_name, "..") == 0)
		handle_command_not_found(cmd, &env_list);
	full_path = find_executable(env_list, cmd->cmd_name);
	if (!full_path)
		handle_command_not_found(cmd, &env_list);
	env_array = convert_env_list_to_array(env_list);
	if (check_if_directory(full_path, env_array))
	{
		free_env_list(&env_list);
		free_command_list(cmd);
		exit(126);
	}
	do_execve(full_path, cmd, env_array, &env_list);
}
