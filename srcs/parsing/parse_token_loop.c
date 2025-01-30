/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_token_loop.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 10:11:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/28 10:41:13 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_and_handle_redirect(t_command *cmd, char **tok, int *i)
{
	if (!ft_strcmp(tok[*i], ">"))
	{
		if (handle_redir_out(cmd, tok, i, 0))
			return (1);
	}
	else if (!ft_strcmp(tok[*i], ">>"))
	{
		if (handle_redir_out(cmd, tok, i, 1))
			return (1);
	}
	else if (!ft_strcmp(tok[*i], "<"))
	{
		if (handle_redir_in(cmd, tok, i, 0))
			return (1);
	}
	else if (!ft_strcmp(tok[*i], "<<"))
	{
		if (handle_redir_in(cmd, tok, i, 1))
			return (1);
	}
	return (0);
}

static int	parse_argument(t_command *cmd, char **tok, int *i, int *j)
{
	cmd->args[*j] = ft_strdup(tok[*i]);
	if (!cmd->args[*j])
		return (1);
	(*j)++;
	(*i)++;
	return (0);
}

int	parse_token_loop(t_command *cmd, char **tok, int *j)
{
	int	i;

	i = 0;
	while (tok[i])
	{
		if (!ft_strcmp(tok[i], ">") || !ft_strcmp(tok[i], ">>")
			|| !ft_strcmp(tok[i], "<") || !ft_strcmp(tok[i], "<<"))
		{
			if (parse_and_handle_redirect(cmd, tok, &i))
				return (i);
		}
		else
		{
			if (parse_argument(cmd, tok, &i, j))
				return (1);
		}
	}
	return (0);
}
