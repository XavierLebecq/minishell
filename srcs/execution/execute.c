/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 08:13:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/06 11:13:03 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_command(t_command *cmd, char **envp)
{
	pid_t	pid;
	int		input_fd;
	int		output_fd;
	int		status;

	if (cmd->input_file)
	{
		input_fd = open(cmd->input_file, O_RDONLY);
		if (input_fd < 0)
		{
			perror("open input_file");
			return (-1);
		}
		dup2(input_fd, STDIN_FILENO);
		close(input_fd);
	}
	if (cmd->output_file)
	{
		output_fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (output_fd < 0)
		{
			perror("opening output_file");
			return (-1);
		}
		dup2(output_fd, STDOUT_FILENO);
		close(output_fd);
	}
	pid = fork();
	if (pid == 0)
	{
		execve(cmd->cmd_name, cmd->args, envp);
		perror("execve");
		exit(EXIT_FAILURE);
	}
	else
	{
		if (waitpid(pid, &status, 0) == -1)
			perror("waitpid");
	}
	return (0);
}
