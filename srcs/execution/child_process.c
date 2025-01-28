/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 10:38:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/27 23:50:12 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_child_process(t_command *cmd, t_env *env_list)
{
	char	**env_array;
	char	*full_path;

	if (cmd->input_file && handle_input_file(cmd->input_file) < 0)
		exit(1);
	if (cmd->output_file && handle_output_file(cmd->output_file) < 0)
		exit(1);
	full_path = find_executable(env_list, cmd->cmd_name);
	if (!full_path)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(cmd->cmd_name, STDERR_FILENO);
		ft_putendl_fd(": command not found", STDERR_FILENO);
		exit(127);
	}
	env_array = convert_env_list_to_array(env_list);
	execve(full_path, cmd->args, env_array);
	ft_putstr_fd("execve: ", STDERR_FILENO);
	ft_putstr_fd(full_path, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	perror("");
	free(full_path);
	free_str_array(env_array);
	exit(126);
}

int	wait_for_child(pid_t pid)
{
	int	status;

	if (waitpid(pid, &status, 0) == -1)
	{
		perror("waitpid");
		return (-1);
	}
	return (status);
}
