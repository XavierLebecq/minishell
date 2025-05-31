/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redir_assign.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 15:20:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/31 13:42:13 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_redir_out(t_command *cmd, char *value)
{
	if (create_file_if_needed(value, 0) == -1)
	{
		free(value);
		return (0);
	}
	free(cmd->output_file);
	cmd->output_file = ft_strdup(value);
	free(value);
	cmd->append_mode = 0;
	return (1);
}

static int	handle_append(t_command *cmd, char *value)
{
	if (create_file_if_needed(value, 1) == -1)
		return (0);
	free(cmd->output_file);
	cmd->output_file = ft_strdup(value);
	free(value);
	cmd->append_mode = 1;
	return (1);
}

static int	handle_redir_in(t_command *cmd, char *value)
{
	if (access(value, F_OK) != 0)
	{
		perror(value);
		free(value);
		cmd->exit_status = 1;
		return (0);
	}
	free(cmd->input_file);
	cmd->input_file = ft_strdup(value);
	free(value);
	return (1);
}

static int	handle_heredoc_delims(t_command *cmd, char *expanded)
{
	int	i;

	i = 0;
	while (cmd->heredoc_delim[i] && i + 1 < MAX_HEREDOC)
		i++;
	if (i + 1 == MAX_HEREDOC || cmd->heredoc_delim[i])
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		cmd->exit_status = 1;
		free(expanded);
		return (0);
	}
	cmd->heredoc_delim[i] = ft_strdup(expanded);
	free(expanded);
	return (1);
}

int	parse_redir_assign(t_command *cmd, t_token *tmp, t_token *next,
		t_shell *shell)
{
	char	*expanded;
	int		heredoc_count;

	expanded = expand_dollars_in_string(NULL, next->value);
	if (!shell->tokens->quoted && expanded && ft_strchr(expanded, ' '))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(next->value, STDERR_FILENO);
		ft_putstr_fd(": ambiguous redirect\n", STDERR_FILENO);
		cmd->exit_status = 1;
		return (free(expanded), 0);
	}
	if (tmp->type == TOK_REDIR_OUT)
		return (handle_redir_out(cmd, expanded));
	if (tmp->type == TOK_APPEND)
		return (handle_append(cmd, expanded));
	if (tmp->type == TOK_REDIR_IN)
		return (handle_redir_in(cmd, expanded));
	if (tmp->type == TOK_HEREDOC)
<<<<<<< HEAD
	{
		heredoc_count = 0;
		while (cmd->heredoc_delim[heredoc_count] != NULL && heredoc_count < MAX_HEREDOC)
			heredoc_count++;
		if (cmd->heredoc_delim[heredoc_count] != NULL)
		{
			ft_putstr_fd("bash: too many heredoc", STDERR_FILENO);
			cmd->exit_status = 1;
			return (free(expanded), 0);
		}
		cmd->heredoc_delim[heredoc_count] = ft_strdup(expanded);
	}
=======
		return (handle_heredoc_delims(cmd, expanded));
>>>>>>> temp
	free(expanded);
	return (1);
}
