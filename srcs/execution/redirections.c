/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 11:04:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 11:07:49 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
