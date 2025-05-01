/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 11:04:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 05:19:09 by xlebecq          ###   ########.fr       */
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

static void	read_heredoc_input(int *fds, const char *delim, t_command *cmd_list)
{
	char	*line;
	(void)fds;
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
		if (cmd_list->cmd_name)
			ft_putendl_fd(line, fds[1]);
		free(line);
	}
}

int	handle_heredoc(const char *delim, t_redir *fd, t_command *cmd_list)
{
	int	fds[2];
	int	ret;

	if (!delim)
		return (0);
	ret = prepare_heredoc(fds);
	if (ret < 0)
		return (-1);
	read_heredoc_input(fds, delim, cmd_list);
	close(fds[1]);
	if (fd->stdin != -1)
		close(fd->stdin);
	fd->stdin = fds[0];
	return (0);
}

int	handle_input_file(const char *input_file, t_redir *fd)
{
	int	input_fd;

	if (!input_file)
		return (0);
	input_fd = open(input_file, O_RDONLY);
	if (input_fd < 0)
	{
		perror("open input_file");
		return (-1);
	}
	if (fd->stdin != -1)
		close(fd->stdin);
	fd->stdin = input_fd;
	return (0);
}

int	handle_output_file(const char *output_file, int append_mode, t_redir *fd)
{
	int	output_fd;
	int	flags;

	if (!output_file)
		return (0);
	flags = O_WRONLY | O_CREAT;
	if (append_mode)
		flags |= O_APPEND;
	else
		flags |= O_TRUNC;
	output_fd = open(output_file, flags, 0644);
	if (output_fd < 0)
	{
		perror("open output_file");
		return (-1);
	}
	if (fd->stdout != -1)
		close(fd->stdout);
	fd->stdout = output_fd;
	return (0);
}
