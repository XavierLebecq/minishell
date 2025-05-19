/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redir_assign.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 15:20:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 14:53:46 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_redir_out(t_command *cmd, const char *value)
{
	if (create_file_if_needed(value, 0) == -1)
		return (0);
	free(cmd->output_file);
	cmd->output_file = ft_strdup(value);
	cmd->append_mode = 0;
	return (1);
}

static int	handle_append(t_command *cmd, const char *value)
{
	if (create_file_if_needed(value, 1) == -1)
		return (0);
	free(cmd->output_file);
	cmd->output_file = ft_strdup(value);
	cmd->append_mode = 1;
	return (1);
}

static int	handle_redir_in(t_command *cmd, const char *value)
{
	if (access(value, F_OK) != 0)
	{
		perror(value);
		cmd->exit_status = 1;
		return (0);
	}
	free(cmd->input_file);
	cmd->input_file = ft_strdup(value);
	return (1);
}

int	parse_redir_assign(t_command *cmd, t_token *tmp, t_token *next)
{
	char	*expanded;

	/* On expand par ex. $HOLA => "bonjour hello" */
	expanded = expand_dollars_in_string(NULL, next->value);
	/* S’il y a un espace => ambiguous */
	if (expanded && ft_strchr(expanded, ' '))
	{
		ft_putstr_fd("bash: ", STDERR_FILENO);
		ft_putstr_fd(next->value, STDERR_FILENO);
		ft_putstr_fd(": ambiguous redirect\n", STDERR_FILENO);
		free(expanded);
		cmd->exit_status = 1;
		return (0);
	}
	/* Sinon, on poursuit */
	if (tmp->type == TOK_REDIR_OUT)
		return (handle_redir_out(cmd, expanded));
	else if (tmp->type == TOK_APPEND)
		return (handle_append(cmd, expanded));
	else if (tmp->type == TOK_REDIR_IN)
		return (handle_redir_in(cmd, expanded));
	else if (tmp->type == TOK_HEREDOC)
	{
		free(cmd->heredoc_delim);
		cmd->heredoc_delim = ft_strdup(expanded);
	}
	free(expanded);
	return (1);
}
