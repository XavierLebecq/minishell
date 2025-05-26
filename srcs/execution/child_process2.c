/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 21:15:24 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/14 21:17:16 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	do_execve(char *full_path, t_command *cmd,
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

void	handle_stat_fail(char *path, t_command *cmd, t_env **env_list, \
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

void	handle_no_permission(char *path, t_command *cmd, t_env **env_list, \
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
