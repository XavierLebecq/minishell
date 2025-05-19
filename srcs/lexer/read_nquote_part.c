/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_nquote_part.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 19:50:03 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 21:51:36 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	handle_backslash(t_shell *shell, char *buffer)
{
	if (shell->input[shell->i + 1])
	{
		buffer[shell->j++] = shell->input[shell->i + 1];
		shell->i += 2;
	}
	else
		shell->i++;
	return (true);
}

static bool	handle_parens(t_shell *shell, char *buffer)
{
	char	tmp[2];

	if (!ft_strchr("()", shell->input[shell->i]))
		return (false);
	if (shell->j > 0)
	{
		buffer[shell->j] = '\0';
		lexer_add(shell, buffer, TOK_WORD);
		shell->j = 0;
		ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	}
	tmp[0] = shell->input[shell->i];
	tmp[1] = '\0';
	lexer_add(shell, tmp, TOK_ERROR);
	shell->i++;
	return (true);
}

void	read_nquote_part(char *buffer, t_shell *shell,
			int *empty_buffer, t_expand *expand, bool in_redir_context)
{
	expand->k = 0;
	expand->delta = 0;
	expand->expanded = NULL;
	expand->tmp_var = NULL;
	while (shell->input[shell->i] && !ft_strchr(" |\t><'\"",
			shell->input[shell->i]))
	{
		if (handle_parens(shell, buffer))
			break ;
		else if (shell->input[shell->i] == '\\')
		{
			handle_backslash(shell, buffer);
			continue ;
		}
		if (shell->input[shell->i] == '$')
		{
			handle_nquote_dollar(buffer, shell, expand, empty_buffer,
				in_redir_context);
			continue ;
		}
		else
		{
			buffer[shell->j++] = shell->input[shell->i];
			(shell->i)++;
		}
	}
}
