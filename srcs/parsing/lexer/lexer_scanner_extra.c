/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner_extra.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 06:03:53 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/31 06:02:57 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	unexpected_paren(const char *line, int *i, t_token **tokens,
	char *buffer)
{
	int	buf_i;

	buf_i = 0;
	if (line[*i] == '(')
	{
		(*i)++;
		lexer_add(tokens, ")", TOK_ERROR);
	}
	else
	{
		buffer[buf_i] = line[*i];
		(*i)++;
		buf_i++;
		buffer[buf_i] = '\0';
		lexer_add(tokens, buffer, TOK_ERROR);
	}
}

static void	unexpected_ampersand_semicolon(const char *line, int *i,
	t_token **tokens, char *buffer)
{
	int		buf_i;
	char	current;
	int		count;

	buf_i = 0;
	current = line[*i];
	count = 0;
	while (line[*i] == current)
	{
		if (count < 2)
		{
			buffer[buf_i] = line[*i];
			buf_i++;
		}
		count++;
		(*i)++;
	}
	buffer[buf_i] = '\0';
	lexer_add(tokens, buffer, TOK_ERROR);
}

void	handle_unexpected_symbols(const char *line, int *i, t_token **tokens)
{
	char	buffer[1024];
	int		buf_i;

	buf_i = 0;
	if (line[*i] == '(' || line[*i] == ')')
	{
		unexpected_paren(line, i, tokens, buffer);
		return ;
	}
	if (line[*i] == '&' || line[*i] == ';')
	{
		unexpected_ampersand_semicolon(line, i, tokens, buffer);
		return ;
	}
	buffer[buf_i] = line[*i];
	(*i)++;
	buf_i++;
	buffer[buf_i] = '\0';
	lexer_add(tokens, buffer, TOK_ERROR);
}

static void	handle_redir_loop(const char *line, int *i, t_token **tokens)
{
	while (line[*i] == '>' || line[*i] == '<')
	{
		if (line[*i] == '>' && line[*i + 1] == '>')
		{
			lexer_add(tokens, ">>", TOK_APPEND);
			(*i) += 2;
		}
		else if (line[*i] == '>')
		{
			lexer_add(tokens, ">", TOK_REDIR_OUT);
			(*i)++;
		}
		else if (line[*i] == '<' && line[*i + 1] == '<')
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

void	handle_multi_redirections(const char *line, int *i, t_token **tokens)
{
	if (line[*i] == '<' && line[*i + 1] == '>')
	{
		lexer_add(tokens, "<>", TOK_ERROR);
		(*i) += 2;
		return ;
	}
	handle_redir_loop(line, i, tokens);
}
