/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 20:55:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/31 13:41:39 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_dup_pipes(int **pipes, int nb_pipes, int i, t_command *cmd)
{
	if (i > 0 && cmd->input_file == NULL && cmd->heredoc_delim[0] == NULL)
	{
		if (dup2(pipes[i - 1][0], STDIN_FILENO) < 0)
			perror("dup2 in");
	}
	if (i < nb_pipes && cmd->output_file == NULL)
	{
		if (dup2(pipes[i][1], STDOUT_FILENO) < 0)
			perror("dup2 out");
	}
	close_all_pipes(pipes, nb_pipes);
	free_pipes_array(pipes, nb_pipes);
}

int	redirects_and_heredoc(t_command *cmd, t_redir *fd, t_shell *shell)
{
<<<<<<< HEAD
	char **delims;

	delims = cmd->heredoc_delim;

	while (*delims)
		if (handle_heredoc(*(delims++), fd, cmd, shell) < 0)
=======
	char	**delim;

	delim = cmd->heredoc_delim;
	while (*delim)
		if (handle_heredoc(*(delim++), fd, cmd, shell) < 0)
>>>>>>> temp
			return (-1);
	if (cmd->input_file && handle_input_file(cmd->input_file, fd) < 0)
		return (-1);
	if (cmd->output_file
		&& handle_output_file(cmd->output_file, cmd->append_mode, fd) < 0)
		return (-1);
	return (0);
}

int	setup_redirections(t_command *cmd, t_redir *redir, t_shell *shell)
{
	redir->stdin = -1;
	redir->stdout = -1;
	if (redirects_and_heredoc(cmd, redir, shell) < 0)
	{
		if (redir->stdin != -1)
			close(redir->stdin);
		if (redir->stdout != -1)
			close(redir->stdout);
		return (-1);
	}
	return (0);
}
