/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_redir.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 22:32:12 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/30 23:48:06 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	parse_redir_error(const char *token_value)
{
	ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
	ft_putstr_fd((char *)token_value, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
	return (0);
}

static int	create_file_if_needed(const char *filename, int append)
{
	int	fd;
	int	flags;

	flags = O_WRONLY | O_CREAT;
	if (append)
		flags |= O_APPEND;
	else
		flags |= O_TRUNC;
	fd = open(filename, flags, 0644);
	if (fd < 0)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		perror(filename);
		return (-1);
	}
	close(fd);
	return (0);
}

static int	parse_redir_assign(t_command *cmd, t_token *tmp, t_token *next)
{
	if (tmp->type == TOK_REDIR_OUT)
	{
		if (create_file_if_needed(next->value, 0) == -1)
			return (0);
		free(cmd->output_file);
		cmd->output_file = ft_strdup(next->value);
		cmd->append_mode = 0;
	}
	else if (tmp->type == TOK_APPEND)
	{
		if (create_file_if_needed(next->value, 1) == -1)
			return (0);
		free(cmd->output_file);
		cmd->output_file = ft_strdup(next->value);
		cmd->append_mode = 1;
	}
	else if (tmp->type == TOK_REDIR_IN)
	{
		free(cmd->input_file);
		cmd->input_file = ft_strdup(next->value);
	}
	else if (tmp->type == TOK_HEREDOC)
	{
		free(cmd->heredoc_delim);
		cmd->heredoc_delim = ft_strdup(next->value);
	}
	return (1);
}

int	parse_redirection(t_command *cmd, t_token **tmp, t_shell *shell,
	t_command *cmd_list)
{
	t_token	*next;
	int		ret;

	(void)cmd_list;
	next = (*tmp)->next;
	if (!next)
	{
		parse_redir_error("new_line");
		shell->exit_status = 2;
		return (0);
	}
	if (next->type == TOK_REDIR_IN || next->type == TOK_REDIR_OUT
		|| next->type == TOK_APPEND || next->type == TOK_HEREDOC
		|| next->type == TOK_PIPE || next->type == TOK_ERROR)
	{
		parse_redir_error(next->value);
		shell->exit_status = 2;
		return (0);
	}
	ret = parse_redir_assign(cmd, *tmp, next);
	return (ret);
}
