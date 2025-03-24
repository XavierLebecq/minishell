/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser_utils_redir.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 22:32:12 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 14:35:00 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_redir_error(t_token *tok)
{
	ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
	ft_putstr_fd(tok->value, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
	return (0);
}

static int	parse_redir_assign(t_command *cmd, t_token *tmp, t_token *next)
{
	if (tmp->type == TOK_REDIR_OUT)
		cmd->output_file = ft_strdup(next->value);
	else if (tmp->type == TOK_APPEND)
	{
		cmd->output_file = ft_strdup(next->value);
		cmd->append_mode = 1;
	}
	else if (tmp->type == TOK_REDIR_IN)
		cmd->input_file = ft_strdup(next->value);
	else if (tmp->type == TOK_HEREDOC)
		cmd->heredoc_delim = ft_strdup(next->value);
	return (1);
}

int	parse_redirection(t_command *cmd, t_token **tmp, t_shell *shell)
{
	t_token	*next;
	int		ret;

	(void)shell;
	next = (*tmp)->next;
	if (!next)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `newline'\n",
			STDERR_FILENO);
		return (0);
	}
	if (next->type == TOK_REDIR_IN || next->type == TOK_REDIR_OUT
		|| next->type == TOK_APPEND || next->type == TOK_HEREDOC
		|| next->type == TOK_PIPE || next->type == TOK_ERROR)
	{
		ret = parse_redir_error(next);
		return (ret);
	}
	ret = parse_redir_assign(cmd, *tmp, next);
	*tmp = next;
	return (ret);
}
