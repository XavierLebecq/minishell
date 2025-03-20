/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 11:04:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/20 06:24:29 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	prepare_heredoc(int *fds)
{
	int	ret;

	ret = pipe(fds);
	if (ret == -1)
	{
		perror("pipe");
		return (-1);
	}
	return (0);

}

static void	read_heredoc_input(int *fds, const char *delim)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (ft_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		ft_putendl_fd(line, fds[1]);
		free(line);
	}
}


int	handle_heredoc(const char *delim)
{
	int	fds[2];
	int	ret;

	if (!delim)
		return (0);
	ret = prepare_heredoc(fds);
	if (ret < 0)
		return (-1);
	read_heredoc_input(fds, delim);
	close(fds[1]);
	if (dup2(fds[0], STDIN_FILENO) < 0)
	{
		close(fds[0]);
		perror("dup2 heredoc");
		return (-1);
	}
	close(fds[0]);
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

int	handle_output_file(const char *output_file, int append_mode)
{
	int	output_fd;
	int	flags;

	if (!output_file)
		return (0);
	flags = O_WRONLY;
	flags = flags | O_CREAT;
	if (append_mode)
		flags = flags | O_APPEND;
	else
		flags = flags | O_TRUNC;
	output_fd = open(output_file, flags, 0644);
	if (output_fd < 0)
	{
		perror("open output_file");
		return (-1);
	}
	if (dup2(output_fd, STDOUT_FILENO) < 0)
	{
		perror("dup2 output_file");
		close(output_fd);
		return (-1);
	}
	close(output_fd);
	return (0);
}
