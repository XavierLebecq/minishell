/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 18:43:46 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/27 23:32:39 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	print_parse_error(const char *token)
{
	ft_putstr_fd("minishell: parse error near '", 2);
	ft_putstr_fd((char *)token, 2);
	ft_putstr_fd("'\n", 2);
	return (1);
}

int	handle_redir_out(t_command *cmd, char **tok, int *i, int append)
{
	if (!tok[*i + 1])
	{
		ft_putstr_fd("minishell: parse error near '>'\n", STDERR_FILENO);
		return (1);
	}
	cmd->output_file = ft_strdup(tok[*i + 1]);
	if (!cmd->output_file)
		return (1);
	cmd->append_mode = append;
	*i += 2;
	return (0);
}

int	handle_redir_in(t_command *cmd, char **tok, int *i, int heredoc)
{
	if (!tok[*i + 1])
	{
		ft_putstr_fd("minishell: parse error near '<'\n", STDERR_FILENO);
		return (1);
	}
	if (heredoc)
		cmd->heredoc_delim = ft_strdup(tok[*i + 1]);
	else
		cmd->input_file = ft_strdup(tok[*i + 1]);
	if ((!cmd->heredoc_delim && heredoc) || (!cmd->input_file && !heredoc))
		return (1);
	*i += 2;
	return (0);
}
