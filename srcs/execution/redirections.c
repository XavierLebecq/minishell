/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 11:04:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/31 16:40:08 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	open_heredoc_pipe(int *fds)
{
	if (pipe(fds) == -1)
	{
		perror("pipe");
		return (-1);
	}
	return (0);
}

static int	process_heredoc_input(int *fds, const char *delim,
	t_command *cmd, t_shell *shell)
{
	char	*line;
	char	*expanded;

	signal(SIGINT, &handle_subreadline);
	while (1)
	{
		line = readline("> ");
		if (!line || g_signal == 2)
		{
			free(line);
			close(fds[1]);
			close(fds[0]);
			setup_signals();
			return (-1);
		}
		if (ft_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		if (cmd->cmd_name)
		{
			expanded = expand_dollars_in_string(shell, line);
			ft_putendl_fd(expanded, fds[1]);
			free(expanded);
		}
		free(line);
	}
	setup_signals();
	return (0);
}

int	handle_heredoc(const char *delim, t_redir *redir,
	t_command *cmd, t_shell *shell)
{
	int	fds[2];

	if (!delim)
		return (0);
	if (open_heredoc_pipe(fds) < 0)
		return (-1);
	if (process_heredoc_input(fds, delim, cmd, shell) < 0)
		return (-1);
	close(fds[1]);
	if (redir->stdin != -1)
		close(redir->stdin);
	redir->stdin = fds[0];
	return (0);
}

int	handle_input_file(const char *filename, t_redir *redir)
{
	int	fd;

	if (!filename)
		return (0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		perror("open input_file");
		return (-1);
	}
	if (redir->stdin != -1)
		close(redir->stdin);
	redir->stdin = fd;
	return (0);
}

int	handle_output_file(const char *filename, int append, t_redir *redir)
{
	int	fd;
	int	flags;

	if (!filename)
		return (0);
	flags = O_WRONLY | O_CREAT;
	if (append == 1)
		flags = flags | O_APPEND;
	else
		flags = flags | O_TRUNC;
	fd = open(filename, flags, 0644);
	if (fd < 0)
	{
		perror("open output_file");
		return (-1);
	}
	if (redir->stdout != -1)
		close(redir->stdout);
	redir->stdout = fd;
	return (0);
}
