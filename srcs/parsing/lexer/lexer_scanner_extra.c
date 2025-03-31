/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner_extra.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 06:03:53 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/31 15:14:12 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_redir_loop(const char *input, int *i, t_token **tokens)
{
	while (input[*i] == '>' || input[*i] == '<')
	{
		if (input[*i] == '>' && input[*i + 1] == '>')
		{
			lexer_add(tokens, ">>", TOK_APPEND);
			(*i) += 2;
		}
		else if (input[*i] == '>')
		{
			lexer_add(tokens, ">", TOK_REDIR_OUT);
			(*i)++;
		}
		else if (input[*i] == '<' && input[*i + 1] == '<')
		{
			lexer_add(tokens, "<<", TOK_HEREDOC);
			(*i) += 2;
		}
		else
		{
			lexer_add(tokens, "<", TOK_REDIR_IN);
			(*i)++;
		}
	}
}

void	handle_multi_redirections(const char *input, int *i, t_token **tokens)
{
	if (input[*i] == '<' && input[*i + 1] == '>')
	{
		lexer_add(tokens, "<>", TOK_ERROR);
		(*i) += 2;
		return ;
	}
	handle_redir_loop(input, i, tokens);
}
