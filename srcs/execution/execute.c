/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/16 19:18:42 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_command(t_command *cmd, t_env *env_list)
{
	pid_t	pid;

	if (handle_input_file(cmd->input_file) == -1)
		return (-1);
	if (handle_output_file(cmd->output_file) == -1)
		return (-1);
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (-1);
	}
	else if (pid == 0)
		execute_child_process(cmd, env_list);
	else
		return (wait_for_child(pid));
	return (0);
}

int	handle_input_file(const char *input_file)
{
	int	input_fd;

	if (input_file)
	{
		input_fd = open(input_file, O_RDONLY);
		if (input_fd < 0)
		{
			perror("open input_file");
			return (-1);
		}
		if (dup2(input_fd, STDIN_FILENO) == -1)
		{
			perror("dup2 input_file");
			close(input_fd);
			return (-1);
		}
		close(input_fd);
	}
	return (0);
}

int	handle_output_file(const char *output_file)
{
	int	output_fd;

	if (output_file)
	{
		output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (output_fd < 0)
		{
			perror("open output_file");
			return (-1);
		}
		if (dup2(output_fd, STDOUT_FILENO) == -1)
		{
			perror("dup2 output_file");
			close(output_fd);
			return (-1);
		}
		close(output_fd);
	}
	return (0);
}

void	execute_child_process(t_command *cmd, t_env *env_list)
{
	char	**convert_env_list;

	convert_env_list = convert_env_list_to_array(env_list);
	execve(cmd->cmd_name, cmd->args, convert_env_list);
	perror("execve");
	exit(EXIT_FAILURE);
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
